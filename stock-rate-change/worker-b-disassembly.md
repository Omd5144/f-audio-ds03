# Worker B — Stock DS03 rate-change path: disassembly trace

**Binary:** `~/workspace/kh-fw/DS03_FIRMWARE.BIN` — stock V9.76E, i.MX RT1052, 122,880 bytes, load base 0 (file offset = address).
**Method:** fresh Capstone 5.0.7 disassembly of the stock binary (`/home/hatch/workspace/f-audio-pkf/analysis/venv/bin/python`), cross-checked against the prior findings files (`ds03-gain/DS03_DAC_DETECT_FINDINGS.md`, `ds03-dac-power/DS03_DAC_PINS_AND_BOOT_SEQUENCE.md`, `DS03_DAC_POWER_FINDINGS.md`, `DS03_DAC_GPIO_AMP_AUDIT.md`) and the NXP MCUX SDK 2.16.000 headers (`~/workspace/ds03-port/mcux-sdk/devices/MIMXRT1052/`). Read-only; nothing was built or modified.
**Date:** 2026-11-23. **Question (Omar):** how did the stock DS03 firmware handle a sample-rate change — FlexIO and frequencies.

## Tag legend

- **VERIFIED** — seen in the disassembly, with an address. (SDK-header cross-checks are named where used.)
- **INFERRED** — follows directly from verified facts (e.g. arithmetic from verified formulas); the derivation is shown.
- **UNKNOWN** — not in the disassembly, or needs a bench capture / RAM or flash contents. Stated plainly, never filled in from v2.28 behaviour.

---

## 1. The three answers, up front

### (a) Is FlexIO stopped before the PLL switch? — NO. VERIFIED.

The PLL switch (`0x30D0`) runs **inside** `0xD6C0` **before** any FlexIO CTRL write, while FLEXEN is still set from the previous rate. The order inside `0xD6C0(mclk, rate, mode)` is:

1. `0x30D0(mclk)` at `0xD6F2` — PLL family switch (bypass → reprogram → unbounded lock poll → unbypass). FlexIO2 still enabled; its root clock drops to the bypass clock (24 MHz crystal) for the duration, so BCLK/LRCLK/MCLK glitch slow by ~32× during the switch.
2. Only afterwards: clock gate on (`0x3F48(0x300)`), CTRL = 2 (SWRST) then CTRL = `0x40000000` (DBGE, FLEXEN = 0) at `0xD706–0xD70C`, SHIFTSDEN = 0, SHIFTSIEN = 0, then the shifter/timer reprogram.

`0xD608` ("audio DMA Stop") also never clears FLEXEN or CTRL — it only stops the eDMA side. The only other FLEXEN clear is inside `0xD290` (DMA re-start) at `0xD2E6–0xD2EC`, which clears it *before* re-setting it at `0xD5E6`. So on a stock rate change, FlexIO timers keep running through the entire PLL reprogram. **INFERRED consequence:** a rate change necessarily glitches the DAC clocks for the PLL lock time; the DAC sees a slow, wrong clock, not a stopped clock.

### (b) Is the DAC re-initialised on rate change? — NO. VERIFIED.

Rate change calls `0xABA0(mclk, rate)` (sole caller `0x10156`, event 6, rate-changed branch only). For the DS03's ES9039Q2M (ID `0x9039`, or PRO `0x90391`) it writes **only**:

- reg `0x39` (INPUT SELECTION): `0xC0` for PCM, `0x42` for DSD — written only if the cached value differs;
- reg `0` (with bit 6 `0x40` set/cleared per a computed flag) — written only if changed;
- reg `1` (low nibble forced to 1 for PCM, 2 for DSD) — written only if changed;
- reg `0x3A` |= `0x40`, **PRO only** (`0x90391`), and only if bit 6 is not already set;
- reg `0x0A` bit 4 (`0x10`) set/cleared per a clock-gear computation (`clz(mclk − rate<<7)>>5` PCM, `clz(mclk − rate<<1)>>5` DSD) — written only if changed.

No reg 0 = `0x80`/`0x02` reset pair, no 128-register readback, no reg 5/29/57/59/86/88/130 writes, no delays inside `0xABA0`. The full per-DAC init phase (`0xB412–0xB4F8`) runs **once at boot only** (called from detect `0xB040`, itself called once at `0xFCAC`). IO27/IO28 stay HIGH from boot detect and are never rewritten on the rate-change path. There is no mute/unmute or volume ramp on the rate-change path (mute is `0xB5C8`, reg `0x56`, only at volume init / UI mute events).

### (c) Per-rate table or computed values? — COMPUTED. VERIFIED.

There is **no per-rate table driving the clocks**. MCLK is computed by `0xAAA0(rate)` — a perfect-hash switch (multiplier `0xB7A32847`, rotate 7) with arithmetic branches, no data table. TIMCMP values are computed by `0xD6C0` from `mclk/rate` by integer division. PLL configs are two 4-word structs (`0x1B654` = 44.1k family, `0x1B664` = 48k family), selected by a second hash test in `0x30D0`.

A rates array **does** exist in the binary at `0x1B614` — 11 words `[44100, 48000, 64000, 88200, 96000, 176400, 192000, 352800, 384000, 705600, 768000]` — but **no code references it**: no `movw #0xB614` anywhere, no literal-pool word `0x0001B614` anywhere (full-image Capstone scan + raw word scan, both empty). The neighbouring settings table at `0x1B5A4` is referenced at 11 sites, but every use bounds its index to 0–7 (max offset 84 → `0x1B5F8`), so it cannot reach `0x1B614`. The array is dead/leftover data as far as any reachable code is concerned. **UNKNOWN** what (if anything) was meant to read it.

---

## 2. End-to-end stock rate-change sequence

### 2.1 Where the rate comes from (USB side)

**VERIFIED.** The NXP USB audio class driver feeds the **"USB ADC data process" thread**, entry `0x8F61` (created at `0xFCB0`). Its loop at `0x9080` receives class-driver events via `0x17978` into `sp+0x2C` and dispatches on the event id (`cmp r0, #0xB; tbh` at `0x90B0–0x90B8`, 12 events).

**USB event 7 (SET_CUR sample rate / format) at `0x911A` — the parse:**

- rate = `[sp+0x34] & 0xFFFFFF` → `[sp+0x268]`; bit depth = `[sp+0x37] & 0x7F` → `[sp+0x292]` (`0x10`=16, `0x18`=24, `0x20`=32); bit 31 of the rate word → `[sp+0x293]`.
- It validates with the same perfect-hash classification used by `0xAAA0`/`0x30D0` (hash constants `0xD3BE25F1`, `0xB7A32847`) plus bit-depth checks, and selects a format thunk pointer `[sp+0x270]`: `0x1DE59` (format 0), `0x1DE5F` (format 1), `0x1DE65` (format 2), `0x1DE6B` (format 3), or `0x1C0F9` / `0x1C281`. Each thunk is `movs r3, #n; b.w #0xF2C`.
- `0xF2C(state, arg, count, format_idx)` calls a per-format callback from the table at `0x1DECC` = [`0xBF21`, `0xC011`, `0xC079`, `0xC221`]: format 0 (`0xBF20`) copies 32-bit words with byte-reversal (`rev`) into the ring buffer at `0x20204A80`; format 1 (`0xC010`) 16-bit; format 2 (`0xC078`) 24-bit (÷3, byte assembly); format 3 (`0xC220`) 32-bit native. Return value converts byte count → sample count (÷4, ÷2, ÷3, ÷4 by format).
- Event 7 itself **never posts a main-task event** (except bit-depth == 0 → `0x9224` posts main event 6 with param 0). The rate reaches the main task through USB event 10.

**USB event 10 (data/buffer event) at `0x9234` — posts main event 6:**

- Normal path (`0x92E6`, when `[sp+0x294] == 0`): posts main event 6 with param = rate (`[sp+0x268]`).
- Special path (`0x92B6`, when `[sp+0x294] != 0`): posts main event 6 with param = `[sp+0x20]` = rate × 32 (or × 16 if `[sp+0x294] == 1` — see §13.2). This block runs only every 8th event-10 (counter `[sp+0x297]`, `0x928A`).
- `[sp+0x294]` is set to 2 **only** in event 7's `0x9184` branch (bit 31 of the SET_CUR word set **and** hash test 1 passes **and** bit depth == `0x20`), and zeroed in event 7's init (`0x91144`). It is never set to 1 anywhere in the image. `[sp+0x294] == 2` also selects the `0x55555555` idle fill (vs `0`) in USB event 12 (`0x9392`), i.e. it marks a DSD-flavoured stream. **UNKNOWN:** what host behaviour sets bit 31 of the SET_CUR word; see §13.2.

Main events are sent by `0x179B8(queue, event_id, param, 0)` (direct) or the wrapper `0x16D20(event, param)`, which posts to the queue at `0x200002E4`. The main task receives into `sp+0x3C` (event id `[sp+0x40]`, param `[sp+0x44]`) and dispatches via TBH at `0xFDAC`, table `0xFDB0` (12 entries, event id − 1 as index; decoded targets below).

### 2.2 Main event 6 handler (`0x1012E`) — the rate-change handler

**VERIFIED.** Full order:

1. `param == 0` → sub-branch `0x101C8`, gated on `[sp+0x5b]` (the "audio was running" flag, set by `0x1CC00`): if 0 → return; if nonzero → clear flag, IO30 LOW via `0xC4D8(1)` (`0x101DC`), post main event 2 (`0x16D20(2, 0)`).
2. `param != 0`: IO30 LOW via `0xC4D8(1)` (`0x10138`).
3. If current rate `[sp+0x50]` != param: store param → `[sp+0x50]`; mclk = `0xAAA0(param)` → `[sp+0x4C]`; `0xABA0(mclk, new rate)` (DAC reg writes, §10); 2 ms delay (`0x188A0`); print `"sample rate = %d\r\n"` (`0x1C521`); then `0xD608` (DMA stop, §8); 2 ms delay; `0xD6C0(mclk, new rate, 0)` (FlexIO reprogram, §7 — mode 0, so **no FLEXEN set** here).
   - If rate unchanged: skip `0xAAA0`/`0xABA0`/delays, still `0xD608` + `0xD6C0(mclk, rate, 0)` with the stored values.
   - Note the ordering: **DAC rate config happens before the DMA stop, while the old clocks and DMA are still running.**
4. `0x19A0C` — zeroes the caller's `[sp+0x60]` (channel mask); writes struct `0x2021FF80`: byte +`0x10` = (rate < `0x30000` ? 1 : 0), word +`0x14` = rate.
5. `0x1B940(new rate, 0x20204A80, 0x10000, 0x10308A9)` → `0xD290` (DMA re-start, §9 — this is where FLEXEN is re-set).
6. `0x1CC00` — sets caller's `[sp+0x5b]` = 1; writes 1 to a byte at a `[pc,#0x14]`-loaded address; byte +`0x10` = (rate < `0x30000` ? 1 : 0).
7. Post main event 4 with param = new rate (`0x16D20(4, [sp+0x50])` at `0x101BE–0x101C2`).

**Restart order, condensed (event 6):** IO30 LOW → [`0xABA0` + 2 ms + print] (only if rate changed) → `0xD608` → 2 ms → `0xD6C0` (mode 0) → `0x19A0C` → `0x1B940` → `0xD290` (FLEXEN re-set, SHIFTSDEN set) → `0x1CC00` → post event 4. No CPU buffer reset/prime (DMA only; the shifter is primed inside `0xD6C0`). No delay/settle after the switch beyond the two 2 ms delays around `0xD608` in the rate-changed branch. IO30 goes HIGH only later, via main event 11 (stream start, `0x1020E`: `0xC4D8(0)`), when a channel becomes active.

### 2.3 The other main events on the rate path

**VERIFIED** (TBH table at `0xFDB0` decoded: target = `0xFDB0 + 2×entry`):

| Main event | Handler | Behaviour |
|---|---|---|
| 4 | `0xFE34` | IO30 LOW (`0xC4D8(1)`); `0xD608`; `[sp+0x50]` = 48000 (`0xBB80`); mclk = `0xAAA0(48000)`; `0xD6C0(mclk, 48000, 1)` (**mode 1 → FLEXEN set**); post UI event 2. I.e. "reset to 48 kHz, FlexIO on". |
| 5 | `0xFE64` | IO30 LOW; `0xD608([sp+0x50])`; `0xD6C0([sp+0x4C] mclk, [sp+0x50] rate, 0)`; `0xB5B8([sp+0x44])`; post main event 4 with param `[sp+0x10]` (= 0). No `0xAAA0`/`0xABA0` — re-inits FlexIO with the stored mclk/rate. |
| 6 | `0x1012E` | §2.2. |
| 11 | `0x101FE` | Stream start: forwards event 11 with param `[sp+0x44]` to the queue at `[sp+0x5c]` (`0x179B8` at `0x10208` — a different queue handle than the main queue, most likely the UI queue); `0xC4D8(0)` → **IO30 HIGH** (`0x1020E`); clears the channel bit in `[sp+0x60]`; when the mask reaches 0, `0xC4D8(1)` → IO30 LOW and posts main event 4 with param 0 (`0x1023A–0x10242`). |
| 12 | `0x101EE` | Sets a channel bit: `[sp+0x60]` \|= `1 << param`. |

**Event 5 has no poster.** A full-image scan of every `bl 0x179B8` (26 sites) and every `bl 0x16D20` (15 sites) finds posters for events 0, 2, 3, 4, 6, 10, 11, 12 — none for event 5. Its handler exists but is unreachable through either queue-send path. **UNKNOWN** whether it is dead code or posted through a path not found (e.g. the function-pointer word `0x000108A9` at file offsets `0xD98`/`0x1D434`, which is the only known poster of main event 11).

**Event 4 posters (VERIFIED):** `0xFE8C` (event 5 handler), `0x10242` (event 11 tail), `0x130DC`/`0x130EA` (USB audio init tree), `0x101C2` (event 6 tail, via `0x16D20`).

**Event 6 posters (VERIFIED):** USB thread `0x922C` (param 0), `0x92BE` (rate×32), `0x92EE` (rate); `0xBE04`, `0xBEBA`, `0xC172`, `0xC312` (in the `0xBD00–0xC400` region — class-driver/UI callbacks, not further traced); boot tail `0xFD44` (param = `[sp+0x59]`, see §13.1).

**Boot (main task init, `0xFC28–0xFD48`, VERIFIED):** `[sp+0x50]` = 48000, `[sp+0x4C]` = `0xAAA0(48000)`, `[sp+0x5B]` = 0, `[sp+0x60]` = 0, `[sp+0x54]` = 0; `0xD6C0(mclk, 48000, 1)` at `0xFC9C` (mode 1 → FLEXEN set); DAC detect `0xB040` at `0xFCAC`; `0xC4D8([sp+0x28])` at `0xFCBC` with `[sp+0x28]` = 1 → IO30 LOW; volume init; then the boot tail posts main event 6 once (see §13.1).

---

## 3. MCLK derivation — `0xAAA0(rate)` (computed, no table)

**VERIFIED** (disassembly + Python emulation of the hash):

- If rate ≤ `0x2B10FF` (2,826,239): hash = `(rate × 0xB7A32847) ror 7`; if hash ≤ `0x15D86` → **48k family**: mclk = rate×128 if rate×128 > `0x176FFFF` (24,575,999), else 24,576,000. Else → **44.1k family**: mclk = rate×128 if rate×128 > `0x15887FF` (22,579,199), else 22,579,200.
- If rate > `0x2B10FF` (DSD): if rate > `0x1588800` (22,579,200) → mclk = rate×2; elif rate×4 > `0x15887FF` → mclk = rate×4; else 22,579,200.
- Prints `"sample rate %d => PLL %d\r\n"` (`0x1C1C9`) via `0x18E44` at `0xAB88`.
- Callers: `0xFC8E` (boot), `0xFE4A` (event 4), `0x1014C` (event 6).

Emulated results (VERIFIED by running the hash):

| Rate | Family | mclk (MCLK) |
|---|---|---|
| 44100, 88200, 176400, 352800, 705600, **64000** | 44.1k | 22,579,200 / 22,579,200 / 22,579,200 / 45,158,400 / 90,316,800 / 22,579,200 |
| 48000, 96000, 192000, 384000, 768000 | 48k | 24,576,000 / 24,576,000 / 24,576,000 / 49,152,000 / 98,304,000 |
| DSD64 2,822,400 | PCM path (below threshold) | 22,579,200 |
| DSD128 5,644,800 | DSD | 22,579,200 |
| DSD256 11,289,600 | DSD | 45,158,400 |
| DSD512 22,579,200 | DSD | 45,158,400 |

So MCLK = rate × 512 for the base rates (44.1k/48k), × 256 for the 2× rates, × 128 for the 4× rates, × 128 for 352.8/384k, × 128 for 705.6/768k — i.e. the MCLK:rate ratio **falls** as the rate rises (512 → 256 → 128), because the timer dividers, not the MCLK, absorb the rate. MCLK is always an exact multiple of the rate.

---

## 4. PLL family switching — `0x30D0(mclk)` (sole caller `0xD6F2`)

**VERIFIED:**

1. **Acceptance:** three perfect-hash tests; accepted if ANY passes (`blo` → `0x3138`). Else `[sp+0x17]` = 0, return 0, no clock change. Emulation: 32000, 44100, 48000, 64000, 88200, 96000, 176400, 192000, 352800, 384000, 705600, 768000 and all DSD rates pass; **8000/11025/16000/22050 fail all three** → `0x30D0` returns 0. **INFERRED consequence:** for an unknown rate `0xD6C0` still continues and programs TIMCMP from `0xAAA0`'s mclk against a stale PLL — wrong clocks. Presumably never reached because the class driver validates first; the `[sp+0x17]` return flag is ignored by `0xD6C0` (its sole caller).
2. Reads current Audio PLL via `CLOCK_GetFreq(0x15 = 21, AudioPllClk)` (`0x4218`) → `[sp+0xC]`; if already 786,432,000 (`0x2EE00000`) or 722,534,400 (`0x2B110000`) → skip the switch.
3. Family decision via hash tests; switch path at `0x31B4`: `[sp+8]` = old PLL; hash2(mclk) (mul `0xD3BE25F1`, ror 2) vs `0x17C70` → lo → config `0x1B654` (44.1k family), else `0x1B664` (48k family); `bl 0x4C10` (`CLOCK_InitAudioPll`); re-read PLL freq; print `"audio clk = %d => %d\r\n"` (`0x1C56B`, old/new PLL).
4. PLL configs (**VERIFIED** data): `0x1B654` = [`0x11E`, `0x420`, `0x2710`, `0x0`] — loopDivider `0x11E & 0x7F` = 30, NUM 1056, DENOM 10000 → 24 MHz × (30 + 1056/10000) = **722.5344 MHz**. `0x1B664` = [`0x120`, `0x1E00`, `0x2710`, `0x0`] — loopDivider 32, NUM 7680, DENOM 10000 → 24 MHz × (32 + 7680/10000) = **786.432 MHz**.
5. `0x4C10` (`CLOCK_InitAudioPll`, **VERIFIED**): sets BYPASS bit 16 (`0x10000`) in PLL_AUDIO_CTRL (`0x400D8070`) at `0x4C30`; programs NUM (`0x400D8080`) / DENOM (`0x400D8090`) masked ~`0xC0000000`; loopDivider + ENABLE bit 13 (`0x2000`) at `0x4C6C`; postDivider-dependent bits via `0x400D8170`; then an **UNBOUNDED lock poll** at `0x4D06–0x4D16` (polls PLL_AUDIO_CTRL bit 31 LOCK, no timeout/counter); then clears BYPASS bit 16 at `0x4D18–0x4D26`. So the PLL **is** bypassed during reprogram and lock **is** awaited (unbounded — if it never locks, the CPU spins here forever; no watchdog is in this path).
6. `0x51D0(0x80007320, 0)` — **VERIFIED as `CLOCK_SetMux(kCLOCK_Flexio2Mux, 0)`**: the tuple `0x80007320` decodes exactly to `CCM_TUPLE(CSCMR2_OFFSET=0x20, FLEXIO2_CLK_SEL_SHIFT=19, MASK 0x180000, NO_BUSY_WAIT)` per `fsl_clock.h` lines 84–92, 737–739. Mux value 0 = "derive clock from PLL4 divided clock" (PLL4 = the audio PLL on RT1050; `MIMXRT1052.h` line 5564–5570).
7. Divider: `[sp+4]` = (PLL / mclk) >> 1; if ≥ 8: `0x50B0(0x8000E928, 7)` then `0x50B0(0x8000F928, (div>>3)−1)`; else pre-div = div−1, post-div 0. Both tuples **VERIFIED as `CLOCK_SetDiv`**: `0x8000E928` = `CCM_TUPLE(CS1CDR_OFFSET=0x28, FLEXIO2_CLK_PRED_SHIFT=9, MASK 0xE00, NO_BUSY_WAIT)` = `kCLOCK_Flexio2PreDiv`; `0x8000F928` = `CCM_TUPLE(CS1CDR_OFFSET=0x28, FLEXIO2_CLK_PODF_SHIFT=25, MASK 0xE000000, NO_BUSY_WAIT)` = `kCLOCK_Flexio2Div` (`fsl_clock.h` lines 841–855). Result in every supported case: FlexIO2 root = **2 × mclk** (see table §11 for the per-rate pre/post values).
8. GPR1 (`0x400AC004`) `bic #0x100000` (bit 20 clear) at `0x3272` — **VERIFIED against `MIMXRT1052.h` line 24108: bit 20 = `SAI2_MCLK_DIR`**. Cleared → SAI2 MCLK set to input direction. Stock has no SAI anywhere, so this is inert leftover (almost certainly copied from an NXP clock-init routine). Return 1.

**CRITICAL, restated:** `0x30D0` is called from `0xD6C0` at `0xD6F2`, before the CTRL SWRST/FLEXEN-clear at `0xD706–0xD70C`. FlexIO is **not** stopped before the PLL switch.

---

## 5. FlexIO reprogramming — `0xD6C0(mclk, rate, mode)`

**VERIFIED** (register addresses and values; FlexIO2 base `0x401B0000`):

- Entry: `0x30D0(mclk)` first (§4), then clock gate on (`0x3F48(0x300)`), CTRL = 2 (SWRST) then CTRL = `0x40000000` (DBGE, FLEXEN = 0) at `0xD706–0xD70C`, SHIFTSDEN = 0, SHIFTSIEN = 0.
- Shifter 0: SHIFTCTL0 = `0x00031102`, SHIFTCFG0 = `0x00000001` (via `0x5668` at `0xD75C`).
- Shifter 2 (DSD only, rate ≥ `0x2B1100` = 2,826,240 or mode bit 1): SHIFTCTL2 = `0x00030C02`.
- Timer 0 (BCLK): TIMCTL0 = `0x01C31201`, TIMCFG0 = `0x00000202` (at `0xD88C`).
- Timer 1 (LRCLK): TIMCTL1 = `0x22030C83`, TIMCFG1 = `0x00000100` (at `0xD7E2`), PINPOL = 1 (inverted, left-first).
- Timer 2 (MCLK): TIMCTL2 = `0x01C30D01`, TIMCFG2 = `0x00000200`, TIMCMP2 = `0x3F00` (at `0xD8E6`/`0xD954`).
- TIMCMP values (**VERIFIED** formulas, `0xD900–0xD952`):
  - TIMCMP1 → `0x401B0504` = mclk/rate − 1 (PCM path only; see quirk §13.3). Written only when mode bit 1 is clear — callers pass mode 0 or 1, so in practice always written on the PCM path.
  - TIMCMP0 → `0x401B0500` = ((mclk/rate) >> 6 − 1) | `0x3F00` (PCM, `0xD916`), or (mclk/rate − 1) | `0x3F00` (DSD, `0xD938`).
  - TIMCMP2 → `0x401B0508` = `0x3F00` (always).
- CTRL |= 4 (FASTACC) at `0xD962`; if mode bit 0: CTRL |= 1 (FLEXEN) at `0xD97C`.
- PCM: SHIFTSTAT clear + wait flag + prime SHIFTBUFBIS0 (`0x401B0280`) = `0xFFFFFFFF`.
- DSD: SHIFTSTAT = 5, wait bits 0 & 2, prime SHIFTBUF2 (`0x401B0208`) and SHIFTBUF0 (`0x401B0200`) with `0x55555555`.
- Callers: `0xFC9C` (boot, mode 1), `0xFE56` (event 4, mode 1), `0xFE78` (event 5, mode 0), `0x10182`/`0x10194` (event 6, mode 0).
- Prints `"flex io init = %d,%d,%d,%d\r\n"` (`0x1C582`).

Derived clock formulas (**INFERRED**, but they reproduce all 10 good PCM rates exactly): BCLK = FlexIO_root / (2 × (TIMCMP0[7:0] + 1)) = rate × 64; LRCLK = FlexIO_root / (2 × (TIMCMP1 + 1)) = rate; MCLK = FlexIO_root / 2 = mclk (timer 2, TIMCMP2 = `0x3F00`, lower byte 0).

---

## 6. Audio stop — `0xD608`

**VERIFIED** (exact writes; eDMA base `0x400E8000`, register names per `MIMXRT1052.h` DMA_Type):

- `cpsid i`; if SHIFTSDEN (`0x401B0030`) == 0 → restore PRIMASK, return. Else SHIFTSDEN = 0; print `"audio DMA Stop\r\n"` (`0x1C534`).
- CERQ (`0x400E801A`): strb 1, then strb 0 — clear enable-request for ch1, then ch0.
- TCD1 BITER (`0x400E903C`): strh 0; TCD0 CSR (`0x400E901C`): strh 0; TCD1 DLAST_SGA (`0x400E9038`): str 0; TCD0 DLAST_SGA (`0x400E9018`): str 0. (Asymmetric: TCD1 CSR and TCD0 BITER are **not** cleared.)
- CINT (`0x400E801F`): strb 1; CDNE (`0x400E801C`): strb 1; CEEI (`0x400E8018`): strb `0x40`.
- Calls `0xA150` and `0xA078(1)` (FlexIO shifter-stop helpers — `0xA078`/`0xA248`/`0xA398`/`0xA150` themselves not fully decoded; their dumps exist in `/tmp/ratechange/` as `a078.txt`/`a150.txt`).
- Restores PRIMASK from the value passed in r0 by the caller. Callers pass the rate (`0xD608([sp+0x50])`); all rates are even, so PRIMASK is restored to 0 (interrupts enabled). **INFERRED:** the r0 argument is really the PRIMASK restore value, and passing the rate works only because rates are even.
- Does **NOT** touch CTRL/FLEXEN, does **NOT** touch eDMA TCDs' SADDR/DADDR/CITER. Callers: `0xFE3E` (event 4), `0xFE6C` (event 5), `0x10172`/`0x1018A` (event 6).

Correction to the earlier summary note: the `0x400E90xx` writes are **eDMA TCDs**, not USB endpoint registers (`0x400E8000` is eDMA; TCDs at `0x400E9000 + ch×0x20`).

---

## 7. DMA teardown / re-start — `0xD290` (sole caller `0x1B996` via `0x1B940`)

**VERIFIED:**

- Entry guard: return 0 if source-ptr bit 1 or count bit 1 set (4-byte alignment check). Prints `"audio dma start = %d,0x%x,0x%x,0x%x\r\n"` (`0x1C545`).
- `cpsid i`; CTRL &= ~1 (**FLEXEN CLEAR at `0xD2E6–0xD2EC`** — the only FLEXEN clear outside `0xD6C0`'s SWRST); DMAMUX write at `0x400E4004` (DMAMUX0 CHCFG1, 32-bit: |= `0x80000000`, &= ~`0x7E`); if r3 (flag `0x10308A9`) != 0 → `0xA078(1)`, `0xA248(1)`, `0xA398(1, 0)`; zero RAM `0x200002F0`, write `0xDA01` to `0x200002EC`, store r3 to `0x200002E8`.
- PCM (rate ≤ `0x2B10FF`): DMA ch1 TCD at `0x400E9000+0x20`: SADDR = source, DADDR = `0x401B0280` (SHIFTBUFBIS0), ATTR `0x0202`, NBYTES = 4, SOFF = 4, CITER/BITER = count>>2, CSR = 6; `0x400E801B` (SERQ) strb 1; SHIFTSDEN = 1.
- DSD (rate > `0x2B10FF`): ch1 DADDR = SHIFTBUFBIS0, SADDR = source+4; ch0 DADDR = `0x401B0288` (SHIFTBUFBIS2), SADDR = source; both SOFF = 8, CITER/BITER = count>>3, CSR = 6; SHIFTSDEN = 5.
- Then CTRL |= 1 (FLEXEN) at `0xD5E6`, return 1. `0xD290` does **NOT** reprogram TIMCMP.
- `0x1B940` wrapper (sole caller `0x101B4`, event 6 tail): writes audio-state struct at `0x2021FF74`: [0] = rate (or 768000 if rate > 768000), [4] = DSD code (0 if ≤ 768000; `0x40` DSD64, `0x80` DSD128, `0x100` DSD256, `0x200` else), [6] = 1 if rate > 768000 else 0, [8] = literal at `0x1B9B4` = `0x56363541` (bytes `41 35 36 56` = "A56V", purpose **UNKNOWN**); then `bl 0xD290(rate, buffer, count, flag)`.
- Data at `0x1B9A0` (**VERIFIED**): 768000 (`0xBB800`), 22577152 (`0x1588000`), 2822400 (`0x2B1100`, DSD64), 5644800 (`0x562200`, DSD128), 11289600 (`0xAC4400`, DSD256).

---

## 8. DAC handling on rate change — `0xABA0(mclk, rate)` (sole caller `0x10156`)

**VERIFIED:**

- Gate: runs the 9039 path only if DAC ID (`0x200002DC`) == `0x9039` or `0x90391`; else (`0xADC2`) only a reg-1 path for other DACs.
- For 9039/90391: reg `0x39` (INPUT SELECTION): `0xC0` if rate ≤ `0x2B10FF` else `0x42` (DSD), written via `0xD258` only if `table[0x39]` differs, cache updated. Then reg 0: computed flag `[sp+0x5]` (from mclk vs rate<<6 and rate vs `0x5DC00` = 384000) and `[sp+0x6]`; reg 0 = `table[0]` with bit 6 (`0x40`) set/cleared per `[sp+0x5]`, written if changed. Then reg 1: low nibble forced to 1 (rate ≤ `0x2B10FF`) or 2 (DSD), written if changed. PRO only (ID == `0x90391`): read reg `0x3A` via `0xD238` (`0xAD98`); if bit 6 not set → write reg `0x3A` |= `0x40`. Non-9039 path (`0xADC2`): reg 1 = `0x80` if rate > `0x2B10FF` else `0x83`, written if changed. Then clock-gear: `[sp+4]` = `clz(mclk − rate<<7)>>5` (PCM) or `clz(mclk − rate<<1)>>5` (DSD); reg `0x0A` bit 4 (`0x10`) set/cleared per `[sp+4]`, written if changed. Then ID == `0x9028`/`0x9018`: reg `0x0B` = (`table[0x0B] & 0xFC`) + (2 or 1 per `[0x200002D8]`); ID == `0x9038`: reg 2 = (`table[2] & 0xF0`) + (4 or 1); ID == `0x9118`/`0x9218`: same reg-2 formula. Return (`0xB038`).
- DAC writes are gated by `0xF6F8` (IO27 for reg 0, IO28 others); IO27/IO28 stay HIGH from boot detect, never rewritten on this path.
- `0xD258` (DAC reg write) has 60 call sites; `0xD238` (DAC reg read) has 6 (`0xAD9E`, `0xB08C`, `0xB1BA`, `0xB33E`, `0xB3FC`, `0xB47A`).

---

## 9. IO30 (amp) helper — `0xC4D8(arg)`

**VERIFIED** (this confirms the prior report's polarity; the decode is: arg bit 0 = 1 → write bit 30 to `0x401B8088` = GPIO1 DR_CLEAR → IO30 **LOW**; arg bit 0 = 0 → write bit 30 to `0x401B8084` = GPIO1 DR_SET → IO30 **HIGH**; then GDIR bit 30 set, i.e. IO30 as output):

- `0xC4D8(1)` = IO30 LOW. Call sites: `0xB048` (detect start), `0xFDD6`, `0xFE38` (event 4), `0xFE66` (event 5), `0x10138` (event 6), `0x101DC` (event 6 param-0 branch), `0x10236` (event 11 tail, mask → 0).
- `0xC4D8(0)` = IO30 HIGH. Call site: `0x1020E` (event 11, stream start) with `[sp+0x4]` = 0.
- So on the rate-change path IO30 is driven LOW at the start (event 6) and goes HIGH only when event 11 fires (a channel becomes active). Consistent with the prior audit: IO30 HIGH only while a channel is active (best-fit shared PDB).

---

## 10. Function reference (all VERIFIED addresses)

| Function | Address | Role |
|---|---|---|
| USB ADC data process thread | `0x8F61` | Receives class-driver events; event 7 parses rate/format, event 10 posts main event 6, event 12 idle-fills the ring |
| `0xF2C` | `0xF2C` | Format worker: per-format callback via table `0x1DECC`, byte→sample conversion |
| Format callbacks | `0xBF20` / `0xC010` / `0xC078` / `0xC220` | Ring-buffer copy: 32-bit REV / 16-bit / 24-bit / 32-bit native |
| Main task | `0xFC28` | Boot init + event loop; TBH dispatch `0xFDAC`, table `0xFDB0` |
| Event 4 / 5 / 6 / 11 / 12 | `0xFE34` / `0xFE64` / `0x1012E` / `0x101FE` / `0x101EE` | §2.3 |
| `0xAAA0` | `0xAAA0` | mclk from rate (perfect-hash switch) |
| `0xABA0` | `0xABA0` | DAC reg writes on rate change |
| `0x30D0` | `0x30D0` | Audio PLL family switch + FlexIO2 mux/div |
| `0x4C10` | `0x4C10` | `CLOCK_InitAudioPll` (bypass → reprogram → unbounded lock poll → unbypass) |
| `0xD6C0` | `0xD6C0` | FlexIO2 reprogram (calls `0x30D0` first) |
| `0xD608` | `0xD608` | "audio DMA Stop" (eDMA teardown only) |
| `0xD290` | `0xD290` | DMA (re-)start, FLEXEN re-set |
| `0x1B940` | `0x1B940` | DMA-start wrapper (audio-state struct `0x2021FF74`) |
| `0xC4D8` | `0xC4D8` | IO30 HIGH/LOW helper |
| `0xB5B8` | `0xB5B8` | Stub (dead store: `strb r0,[sp,#3]`; sole caller `0xFE80`) — purpose **UNKNOWN** |
| `0x19A0C` / `0x1CC00` | `0x19A0C` / `0x1CC00` | Event-6 tail helpers (channel mask, `[sp+0x5b]` flag) |
| `0x179B8` / `0x16D20` | `0x179B8` / `0x16D20` | Queue send / queue-send wrapper (queue `0x200002E4`) |
| `0xB040` | `0xB040` | DAC detect (boot only) |
| `0xB412–0xB4F8` | `0xB412` | Per-DAC init phase (boot only) |

BL-census (fixed 32-bit BL scanner, matches prior work): `0xAAA0` ← `0xFC8E`, `0xFE4A`, `0x1014C`; `0xABA0` ← `0x10156` only; `0x30D0` ← `0xD6F2` only; `0xD6C0` ← `0xFC9C`, `0xFE56`, `0xFE78`, `0x10182`, `0x10194`; `0xD608` ← `0xFE3E`, `0xFE6C`, `0x10172`, `0x1018A`; `0xD290` ← `0x1B996` only; `0x1B940` ← `0x101B4` only; `0x4C10` ← `0x31E6` only; `0xB040` ← `0xFCAC` only.

Strings (**VERIFIED**): `0x1C521` `"sample rate = %d\r\n"`; `0x1C534` `"audio DMA Stop\r\n"`; `0x1C545` `"audio dma start = %d,0x%x,0x%x,0x%x\r\n"`; `0x1C56B` `"audio clk = %d => %d\r\n"`; `0x1C582` `"flex io init = %d,%d,%d,%d\r\n"`; `0x1C1C9` `"sample rate %d => PLL %d\r\n"`.

---

## 11. Per-rate table (stock)

Formulas (**VERIFIED**): mclk from `0xAAA0` (§3); FlexIO2 root = 2 × mclk (divider math in `0x30D0`, §4); pre/post div from `0x30D0` (div = (PLL/mclk)>>1; div ≥ 8 → pre 7, post (div>>3)−1; else pre div−1, post 0); TIMCMP1 = mclk/rate − 1; TIMCMP0 = ((mclk/rate)>>6 − 1) | `0x3F00` (PCM); TIMCMP2 = `0x3F00` always; BCLK/LRCLK from the divider formulas in §5 (**INFERRED**, exact for all 10 PCM rates).

### 11.1 PCM rates — all supported by stock

| Rate (Hz) | PLL (Hz) | FlexIO root (Hz) | Pre / Post div | TIMCMP1 | TIMCMP0 | MCLK (Hz) | BCLK (Hz) | LRCLK (Hz) |
|---|---|---|---|---|---|---|---|---|
| 44100 | 722,534,400 | 45,158,400 | 7 / 1 | 511 (`0x1FF`) | `0x3F07` | 22,579,200 | 2,822,400 | 44,100 |
| 48000 | 786,432,000 | 49,152,000 | 7 / 1 | 511 (`0x1FF`) | `0x3F07` | 24,576,000 | 3,072,000 | 48,000 |
| 88200 | 722,534,400 | 45,158,400 | 7 / 1 | 255 (`0x0FF`) | `0x3F03` | 22,579,200 | 5,644,800 | 88,200 |
| 96000 | 786,432,000 | 49,152,000 | 7 / 1 | 255 (`0x0FF`) | `0x3F03` | 24,576,000 | 6,144,000 | 96,000 |
| 176400 | 722,534,400 | 45,158,400 | 7 / 1 | 127 (`0x07F`) | `0x3F01` | 22,579,200 | 11,289,600 | 176,400 |
| 192000 | 786,432,000 | 49,152,000 | 7 / 1 | 127 (`0x07F`) | `0x3F01` | 24,576,000 | 12,288,000 | 192,000 |
| 352800 | 722,534,400 | 90,316,800 | 7 / 0 | 127 (`0x07F`) | `0x3F01` | 45,158,400 | 22,579,200 | 352,800 |
| 384000 | 786,432,000 | 98,304,000 | 7 / 0 | 127 (`0x07F`) | `0x3F01` | 49,152,000 | 24,576,000 | 384,000 |
| 705600 | 722,534,400 | 180,633,600 | 3 / 0 | 127 (`0x07F`) | `0x3F01` | 90,316,800 | 45,158,400 | 705,600 |
| 768000 | 786,432,000 | 196,608,000 | 3 / 0 | 127 (`0x07F`) | `0x3F01` | 98,304,000 | 49,152,000 | 768,000 |

Notes:
- **MCLK caveat (UNKNOWN, from prior report, bench B-7):** the firmware's own formulas give MCLK 90.3168 / 98.304 MHz at 705.6/768 kHz, above the ES9039Q2M's 50 MHz absolute maximum. Whether the DAC divides MCLK internally (ACG) or those rates are never actually driven is not decidable from disassembly.
- **Rates stock does NOT support:** 8000, 11025, 16000, 22050 Hz are rejected by `0x30D0` (all three hash tests fail → return 0, no PLL change; `0xD6C0` still programs TIMCMP from `0xAAA0`'s mclk against the stale PLL). The class driver presumably never sends them; no validation against the `0x1B614` array was found (see §12).

### 11.2 64 kHz — listed, but its clocks come out wrong

| Rate | PLL | FlexIO root | Pre/Post | TIMCMP1 | TIMCMP0 | MCLK | BCLK | LRCLK |
|---|---|---|---|---|---|---|---|---|
| 64000 | 722,534,400 | 45,158,400 | 7 / 1 | 351 (`0x15F`) | `0x3F04` | 22,579,200 | **4,515,840 (actual) vs 4,096,000 (ideal)** | **64,128 (actual) vs 64,000 (ideal)** |

**VERIFIED** computation: mclk/rate = 352.8 → integer division gives 352 → TIMCMP1 = 351; TIMCMP0 = ((352)>>6 − 1) | `0x3F00` = `0x3F04`. **INFERRED** consequence from the §5 divider formulas: BCLK = 45,158,400 / (2 × 5) = 4,515,840 Hz (~10% fast) and LRCLK = 45,158,400 / (2 × 352) = 64,128 Hz — the two timers disagree (70.4 BCLKs per LRCLK period instead of 64), so the frame is broken. 64 kHz is in the `0x1B614` array and passes both hashes, but it cannot be exact because mclk/rate is not an integer (and not divisible by 64).

### 11.3 DSD rates

| Rate | mclk (Hz) | TIMCMP1 | TIMCMP0 | BCLK (Hz) |
|---|---|---|---|---|
| DSD64 2,822,400 | 22,579,200 | **not written** (stale, §13.3) | `0x3F07` | 2,822,400 |
| DSD128 5,644,800 | 22,579,200 | not written | `0x3F03` | 5,644,800 |
| DSD256 11,289,600 | 45,158,400 | not written | `0x3F03` | 11,289,600 |
| DSD512 22,579,200 | 45,158,400 | not written | `0x3F01` | 22,579,200 |

DSD uses two DMA channels (ch1 → SHIFTBUFBIS0, ch0 → SHIFTBUFBIS2, SOFF 8, CITER/BITER count>>3, SHIFTSDEN = 5) and the DSD shifter/timer setup in `0xD6C0` (shifter 2, `0x55555555` prime). DSD64 takes the PCM branch in `0xAAA0` (rate below the `0x2B10FF` threshold).

---

## 12. The `0x1B614` rates array — present, unreferenced

**VERIFIED** contents (11 words): `[44100, 48000, 64000, 88200, 96000, 176400, 192000, 352800, 384000, 705600, 768000]`.

**VERIFIED** non-reference: full-image Capstone scan for `movw #0xB614` → none; raw scan for literal word `0x0001B614` → none; the neighbouring settings table `0x1B5A4` (11 `movw` sites) is always indexed 0–7 (max offset 84 → `0x1B5F8`), so it cannot reach `0x1B614`. Neighbouring data: `0x1B5A4–0x1B604` = 8-entry settings table (key, RAM addr, RAM addr triples — e.g. entry 5 is the gain byte `0x200002D5`); `0x1B604` = bytes `00 01 03 07 0F 1F 3F 7F FF 00 00 00 00 7D 00 00` (a 2^k−1 table, purpose **UNKNOWN**); `0x1B640` = gain-name table {ptr "low" `0x1C37C`, ptr "normal" `0x1C324`, ptr "high" `0x1C31F`, `0x10`, 0} (loaded via `movw` at `0x10A34`); `0x1B610` loaded at `0x2E9E`/`0x2F18`.

So: the clocks are **computed** (§3, §5); the array is not the source of any clock value in reachable code. Who validates SET_CUR against anything is **UNKNOWN** — presumably the NXP USB audio class driver, whose SET_CUR handler was not traced in this session.

---

## 13. Quirks and UNKNOWNs (do not fill from v2.28)

### 13.1 Boot tail posts main event 6 with a volume byte as the "rate"

**VERIFIED** mechanism; consequence **UNKNOWN**. The main task's one-time boot tail (`0xFD3E–0xFD44`, after volume init) posts main event 6 with param = `[sp+0x59]`. `[sp+0x59]` is a left-channel volume byte: either byte `[0x20000300]` (settings entry 0) in the flag==0 branch, or `0xA9D8(halfword [0x2000032A])` = `1 − (halfword>>8)`, clamped to `0x80`, in the flag!=0 branch (`0xA9D8` at `0xA9D8–0xAA0A`, **VERIFIED**). Event 6 interprets its param as a sample rate. If the byte is 0, the post is a no-op (param==0 branch, `[sp+0x5b]` == 0 at boot → return). If it is nonzero, event 6 would reprogram the clocks for a "rate" equal to that small byte value (e.g. param 1 → `0xAAA0(1)` = 24,576,000, TIMCMP1 = 24,575,999, LRCLK = 1 Hz). Whether the byte is 0 in normal operation depends on the settings loaded from flash by `0xF6C8`/`0xCDA8` — not decidable from disassembly. (Correction to the earlier session summary: `0xFD1C` is **not** an event handler — it is inside this boot tail; the TBH table maps event ids 1–12, and there is no event 0.)

### 13.2 The rate×32 post (USB event 10, `0x92B6`)

**VERIFIED** mechanism; trigger **UNKNOWN**. When `[sp+0x294] == 2`, event 10 posts main event 6 with param = rate × 32 (the ×16 sub-branch for `[sp+0x294] == 1` is dead — `[sp+0x294]` is never set to 1). `[sp+0x294]` becomes 2 only in event 7's `0x9184` branch: bit 31 of the SET_CUR word set **and** hash test 1 passes **and** bit depth == `0x20`. If that post ever fires for a 48 kHz 32-bit stream, event 6 receives param 1,536,000 and `0xAAA0(1536000)` = 196,608,000 (hash bucket 1, rate×128 above threshold) — garbage clocks (TIMCMP1 = 127, TIMCMP0 = `0x3F01`, LRCLK = FlexIO_root/(2×128) = 192 kHz). What host behaviour sets bit 31 of the SET_CUR word is not in the disassembly traced here (it is set by the class driver, whose SET_CUR handler was not traced). The `[sp+0x20]`/`[sp+0x1C]` computation in that block (`[sp+0x1C]` = ((rate×32) × `0xBE37C63B`) >> 51 ≈ rate/22050) is likewise not fully traced — its consumer was not found in the USB thread.

### 13.3 DSD path never writes TIMCMP1

**VERIFIED** (`0xD938` jumps to `0xD954`, skipping the TIMCMP1 write at `0xD900`). On a PCM→DSD switch, TIMCMP1 keeps the previous PCM value. **INFERRED** consequence: the DSD word-select rate depends on the previous PCM rate's TIMCMP1 — correct by luck if the previous rate was 44.1/48 kHz (TIMCMP1 = 511 → WS 44,100 Hz at the DSD FlexIO root), wrong otherwise (e.g. previous 96 kHz → TIMCMP1 = 255 → WS 88,200 Hz for a DSD64 stream that wants 44,100 Hz).

### 13.4 Other UNKNOWNs

- **GPR1 bit 20** — now **VERIFIED**: `SAI2_MCLK_DIR`, cleared (`MIMXRT1052.h` line 24108). Inert (no SAI on the DS03).
- **`0x50B0` / `0x51D0`** — now **VERIFIED** as `CLOCK_SetDiv` / `CLOCK_SetMux` (exact tuple match against `fsl_clock.h`, §4).
- **eDMA register names** — now **VERIFIED** against `MIMXRT1052.h` DMA_Type (§6, §7); DMAMUX0 CHCFG1 is a 32-bit register (`DMAMUX_Type`).
- **`0x1B940` struct+8 literal `0x1B9B4` = `0x56363541`** ("A56V") — purpose unknown. (Correction: the earlier summary's `0x56354141` was a transcription slip; the fresh read is `0x56363541`.)
- **`0xB5B8` stub** — dead store, purpose unknown.
- **`0x1B604` 2^k−1 byte table** — purpose unknown.
- **`0xA078` / `0xA248` / `0xA398` / `0xA150`** — FlexIO shifter-stop helpers, not fully decoded.
- **Who posts main event 5** — none found (§2.3).
- **Who posts main event 11** — only via the function-pointer word `0x000108A9` (file offsets `0xD98`, `0x1D434`); the posting thread was not traced.
- **First-BCLK-edge timing vs DAC enable** — bench-only (prior U-F2).
- **Whether 705.6/768 kHz actually play** (MCLK > 50 MHz) — bench-only.

---

## 14. Corrections to prior work made in this session

1. `0xC4D8` polarity **confirmed, not corrected**: arg 1 → DR_CLEAR (`0x401B8088`) → IO30 LOW; arg 0 → DR_SET (`0x401B8084`) → IO30 HIGH. The prior "IO30 HIGH only while a channel is active" stands.
2. `0xFD1C` is **not** an event-0 handler — it is the main task's one-time boot tail (volume init → single event-6 post). The TBH table has 12 entries for event ids 1–12; there is no event 0.
3. `0x400E90xx` writes in `0xD608` are **eDMA TCDs** (DLAST_SGA/CSR), not USB endpoint registers.
4. `0x1B9B4` literal is `0x56363541`, not `0x56354141`.
5. Event 5's handler exists but **no poster was found** — it is unreachable through both queue-send paths.
6. The `[sp+0x294]` lifecycle is now closed: values are only {0, 2}; the ×16 sub-branch is dead code; the ×32 branch fires only for the bit31+hashA+32-bit SET_CUR shape.

---

## 15. What needs the bench (for the parent / Worker A comparison)

- The actual SET_CUR word bit 31 behaviour: does a real host ever set it, and does the stock log ever print `"sample rate = 1536000"` (or another rate×32 value)?
- Whether the boot event-6 post is a no-op in practice (is `[sp+0x59]` 0 at boot with stock settings?) — a boot log showing the first `"sample rate = ..."` line settles it.
- 705.6/768 kHz: does the DAC lock at MCLK 90.3/98.3 MHz, or do those rates fail on the bench despite the firmware accepting them?
- 64 kHz: confirm the clocks come out as computed (BCLK ~4.516 MHz, LRCLK ~64.13 kHz, frame broken).
- DSD after a non-48k PCM rate: confirm the word-select rate follows the stale TIMCMP1.
- PLL switch glitch: scope MCLK/BCLK across a rate change to measure the bypass window (FlexIO keeps running on the 24 MHz bypass clock).
