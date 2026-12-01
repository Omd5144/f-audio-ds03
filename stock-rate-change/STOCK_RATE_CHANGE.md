# DS03 stock rate change — how F.Audio's firmware switches sample rate

**Status: analysis only. No code changed, no .bin built.** The prompt for coding meow is the deliverable; she does the fixing.
**Question (Omar, 2026-11-23 13:20 IST):** "how did f.audio ds03 rate change worked … like flexio and freq we saw in uart" — written as a prompt for coding meow.
**Sources:** stock UART capture `~/workspace/your_files/ds03-uart-output.txt` (452 lines, Omar's 2026-10-26 captures, firmware V9.76); stock binary `~/workspace/kh-fw/DS03_FIRMWARE.BIN` (V9.76E, i.MX RT1052, 122,880 B, load base 0); v2.28 tree `~/workspace/meow-v228/ds03-meow-mclk45/` + `~/workspace/meow-v228/ANALYSIS.md`.
**Worker reports:** `worker-a-uart.md` (UART evidence), `worker-b-disassembly.md` (disassembly trace), `worker-c-comparison.md` (stock vs v2.28).
**Prompt for coding meow:** `~/workspace/your_files/ds03-rate-fix-prompt/DS03_STOCK_RATE_CHANGE_PROMPT.md` (paste-ready, self-contained).

**Labels:** **VERIFIED** = seen in the disassembly with an address, or quoted from the UART capture. **INFERRED** = follows from verified facts. **UNKNOWN** = cannot be settled from the tree or the logs; a bench check is named.

**UART evidence is NOT thin.** A rate-change capture exists on disk: Omar's 2026-10-26 captures contain live, hot rate switches with no reboot and no USB drop. Every quoted line below was verified against the file by grep. What the UART cannot show (no SET_CUR/SetInterface lines, no BCLK/LRCK values, no DAC register traffic) is stated as a gap, not filled in by inference.

---

## 1. What the UART logs show (exact quotes)

**File:** `~/workspace/your_files/ds03-uart-output.txt` (452 lines, 9,702 B; source doc `~/workspace/flexio-notes/ds03-flexio-sessions-and-meoow-dac-plan.md` §1). Places checked with nothing: `~/workspace/bench-logs/` (8 files, all Maestro/Teensy logs, zero stock strings), `~/workspace/kh-fw/` (firmware + READMEs only), `~/workspace/user/files/` (no stock strings in any paste), `~/workspace/ds03-gain/` + `~/workspace/ds03-dac-power/` (disassembly analysis only, no raw logs).

**Boot banner — identical on all 4 fresh boots (VERIFIED):**
```
MIMXRT1052 cpu start
cpu freq = 96 MHz
USB-ADC main thread start!
sample rate 48000 => PLL 24576000
flex io init = 24576000,48000,1,0
audio clk = 24000000 => 786432000
ESS reg 64 = 0x0
CODEC:ESS9039Q2M
```
Default rate 48 kHz, boot MCLK 24.576 MHz, Audio PLL 786.432 MHz (48k family).

**Per-switch block — fixed order (VERIFIED, 27 `flex io init` lines, 16 `audio dma start` lines, 12 `audio DMA Stop` lines). Two examples:**

48 kHz → 96 kHz, stream idle (note: NO `audio DMA Stop`):
```
sample rate 96000 => PLL 24576000
sample rate = 96000
flex io init = 24576000,96000,0,0
audio dma start = 96000,0x20204a80,0x10000,0x108a9
```

48 kHz → 44.1 kHz, stream running (WITH `audio DMA Stop`, PLL-family change):
```
sample rate 44100 => PLL 22579200
sample rate = 44100
audio DMA Stop
flex io init = 22579200,44100,0,1
audio clk = 786432000 => 722534400
audio dma start = 44100,0x20204a80,0x10000,0x108a9
```

**Rules read off the capture (VERIFIED):**
- `sample rate <new> => PLL <mclk>` prints first, on every switch.
- `sample rate = <new>` prints second, on the format-change path only (never at boot/resume).
- `audio DMA Stop` prints **only if a stream was actually running**; absent when idle.
- `flex io init = <mclk>,<rate>,<c>,<d>` prints on every switch. **The c/d fields' meanings are UNKNOWN — do not guess.** Empirically c = 1 only at 48 kHz; d flips within the same rate (96k, 384k, 768k, DSD512 seen with both 0 and 1), so d is state-dependent, not rate-dependent.
- `audio clk = <old> => <new>` prints **only on an Audio PLL family change** (786,432,000 = 48k family, 722,534,400 = 44.1k family). Absent on same-family switches and on DSD64→DSD512.
- `audio dma start = <rate>,0x20204a80,0x10000,0x108a9` — buffer address, 64 KiB size, and 4th field `0x108a9` **never vary**. The 4th field is undecoded; do not assume it is a count.
- **No DAC re-init is ever printed on a rate change.** `ESS reg 64 = 0x0` / `CODEC:ESS9039Q2M` appear exactly 4× each, once per fresh boot, never next to a switch.
- **No** SET_CUR / SetInterface / alt / PLL-lock / register-dump line exists anywhere in the 452 lines. **No BCLK/LRCK values are ever printed** (only the MCLK, via the `sample rate => PLL` line).

**MCLK observed live (VERIFIED):** 48k → 24.576M, 96k → 24.576M, 44.1k → 22.5792M, 384k → 49.152M, 768k → 98.304M, DSD64 → 22.5792M, DSD256 → 45.1584M, DSD512 → 45.1584M.

**Rates NOT in the logs:** 88.2k, 176.4k, 192k, 352.8k, 705.6k, and DSD128 never appear as a switch; 48 kHz is never a switch *target* (boot/resume only). The DSD256 block is garbled in the paste (only `sample rate 11289600 => PLL 45158400` + a fragment survive, lines 367–368).

**One stale annotation flagged:** the capture file's header says "dual ES9039Q2M" — superseded by Omar's verified one-Q2M + dual-ES9603Q-amps finding; it is not firmware output.

---

## 2. The stock rate-change sequence, step by step (disassembly, VERIFIED)

**Handler:** main event 6, `0x1012E` — the rate-change handler, full order:
1. IO30 LOW via `0xC4D8(1)` (`0x10138`). IO30 = amp PDB: HIGH only while a channel is active; it goes HIGH again only via main event 11, stream start (`0x1020E`).
2. If the rate changed: store the new rate; mclk = `0xAAA0(new rate)`; `0xABA0(mclk, new rate)` — the DAC per-rate writes (§2.1); 2 ms delay; print `"sample rate = %d"`; then `0xD608` (DMA stop, §2.3); 2 ms delay; `0xD6C0(mclk, new rate, 0)` — FlexIO reprogram, mode 0, so **no FLEXEN set here** (§2.2). If the rate is unchanged: skip the DAC writes and delays, but still do `0xD608` + `0xD6C0` with the stored values.
3. `0x19A0C` (channel mask / audio-state struct writes), then `0x1B940(new rate, 0x20204A80, 0x10000, 0x10308A9)` → `0xD290` (DMA re-start — **this is where FLEXEN is re-set**, §2.3), then `0x1CC00` (sets the "audio was running" flag), then post main event 4 with the new rate.

**Condensed: IO30 LOW → DAC per-rate writes → 2 ms → print → DMA stop → 2 ms → FlexIO reprogram (PLL switch inside, FlexIO still running) → DMA restart (FLEXEN re-set) → flag set → post event 4.** No CPU buffer reset/prime (DMA only; the shifter is primed inside `0xD6C0`). No delay/settle after the switch beyond the two 2 ms delays. The rate reaches the main task from the USB thread's event-10 path (USB event 7, SET_CUR, only parses rate/format and never posts main event 6 directly, except bit-depth == 0 → param 0); the exact firing conditions of USB event 10 were not fully traced — do not copy the event-10 trigger, only the handler's internal order once triggered.

### 2.1 DAC per-rate writes — `0xABA0(mclk, rate)` (sole caller `0x10156`, event 6, rate-changed branch only)

For the DS03's ES9039Q2M (ID `0x9039`, or PRO `0x90391`), it writes **only** these, each **gated on "changed"** (written via `0xD258` only if the cached table value differs, cache updated):
- reg `0x39` (INPUT SELECTION, = decimal 57): `0xC0` for PCM, `0x42` for DSD.
- reg `0` with bit 6 (`0x40`) set/cleared per a computed flag (from mclk vs rate<<6 and rate vs 384000).
- reg `1`, low nibble forced to 1 for PCM, 2 for DSD (upper bits preserved from the cached value — **not** a full-byte write).
- reg `0x3A` |= `0x40`, **PRO only** (`0x90391`), and only if bit 6 is not already set.
- reg `0x0A` bit 4 (`0x10`) set/cleared per a clock-gear computation (`clz(mclk − rate<<7)>>5` PCM, `clz(mclk − rate<<1)>>5` DSD).

No reg 0 = `0x80`/`0x02` reset pair, no 128-register readback, no reg 5/29/57/59/86/88/130 writes, no delays inside `0xABA0`. The full per-DAC init phase (`0xB412`) runs **once at boot only**. IO27/IO28 stay HIGH from boot detect and are never rewritten on the rate-change path. No mute/unmute or volume ramp on the rate-change path. **Note the ordering: the DAC rate config happens BEFORE the DMA stop, while the old clocks and DMA are still running.**

### 2.2 FlexIO reprogram — `0xD6C0(mclk, rate, mode)` (FlexIO2 base `0x401B0000`)

Order (VERIFIED):
1. `0x30D0(mclk)` FIRST (`0xD6F2`) — the PLL family switch (bypass → reprogram → **unbounded lock poll** → unbypass). **FlexIO is NOT stopped before the PLL switch**: FLEXEN is still set from the previous rate, so FlexIO keeps running on the 24 MHz bypass clock while the audio PLL is reprogrammed — BCLK/LRCK/MCLK glitch slow by ~32× during every rate change. The DAC sees a slow, wrong clock, not a stopped clock. Stock ships with this behaviour; the DAC tolerates it.
2. Only afterwards: clock gate on, CTRL = 2 (SWRST) then CTRL = `0x40000000` (DBGE, FLEXEN = 0) at `0xD706–0xD70C`, SHIFTSDEN = 0, SHIFTSIEN = 0, then the full shifter/timer reprogram: shifter 0 SHIFTCTL0 = `0x00031102`, SHIFTCFG0 = `0x00000001`; timer 0 (BCLK) TIMCTL0 = `0x01C31201`, TIMCFG0 = `0x00000202`; timer 1 (LRCLK) TIMCTL1 = `0x22030C83`, TIMCFG1 = `0x00000100`, PINPOL = 1 (inverted, left-first); timer 2 (MCLK) TIMCTL2 = `0x01C30D01`, TIMCFG2 = `0x00000200`, TIMCMP2 = `0x3F00` (always).
3. TIMCMP values are **computed from mclk/rate by integer division**: TIMCMP1 = mclk/rate − 1 (PCM path only); TIMCMP0 = ((mclk/rate)>>6 − 1) | `0x3F00` (PCM) or (mclk/rate − 1) | `0x3F00` (DSD); TIMCMP2 = `0x3F00` always. CTRL |= 4 (FASTACC); if mode bit 0, CTRL |= 1 (FLEXEN) — mode 0 on the rate path, so FLEXEN stays clear until the DMA restart re-sets it.
4. PCM: SHIFTSTAT clear + wait flag + prime SHIFTBUFBIS0 = `0xFFFFFFFF`. DSD: SHIFTSTAT = 5, prime SHIFTBUF2 and SHIFTBUF0 with `0x55555555`, shifter 2 SHIFTCTL2 = `0x00030C02`.

Derived clock formulas (reproduce all 10 good PCM rates exactly): BCLK = FlexIO_root / (2 × (TIMCMP0[7:0] + 1)) = rate × 64; LRCLK = FlexIO_root / (2 × (TIMCMP1 + 1)) = rate; MCLK = FlexIO_root / 2 = mclk (timer 2, TIMCMP2 = `0x3F00`, lower byte 0). **Stock MCLK therefore scales with the rate** (22.5792M @ 44.1k → 98.304M @ 768k); see §4 for the v2.28 MCLK discrepancy this exposes.

### 2.3 DMA stop / restart

- `0xD608` ("audio DMA Stop"): eDMA side only — SHIFTSDEN = 0, CERQ ch1 then ch0, TCD1 BITER = 0, TCD0 CSR = 0, TCD1/TCD0 DLAST_SGA = 0, CINT/CDNE/CEEI, then the FlexIO shifter-stop helpers. **It never touches CTRL/FLEXEN, never touches TCD SADDR/DADDR/CITER.** Callers: event 4, event 5, event 6.
- `0xD290` (DMA re-start, sole caller via `0x1B940`): clears FLEXEN first (`0xD2E6–0xD2EC`, the only FLEXEN clear outside `0xD6C0`'s SWRST), programs the DMA channel TCDs (PCM: ch1 SADDR = source, DADDR = SHIFTBUFBIS0 `0x401B0280`, NBYTES = 4, SOFF = 4, CITER/BITER = count>>2, CSR = 6; DSD: two channels, ch1 → SHIFTBUFBIS0, ch0 → SHIFTBUFBIS2 `0x401B0288`, SOFF = 8, CITER/BITER = count>>3), SHIFTSDEN = 1 (PCM) or 5 (DSD), then CTRL |= 1 (FLEXEN) at `0xD5E6`. It does NOT reprogram TIMCMP.

### 2.4 Clocks — computed, not table-driven

- MCLK from `0xAAA0(rate)` — a perfect-hash switch, no data table. 48k family: mclk = rate×128 if rate×128 > 24,575,999, else 24,576,000. 44.1k family: mclk = rate×128 if rate×128 > 22,579,199, else 22,579,200. DSD (rate > 2,826,239): rate×2 if rate > 22,579,200, else rate×4 if rate×4 > 22,579,199, else 22,579,200. The MCLK:rate ratio **falls** as the rate rises (512 → 256 → 128).
- PLL configs (two 4-word structs): 44.1k family `0x1B654` = loopDivider 30, NUM 1056, DENOM 10000 → 24 MHz × (30 + 1056/10000) = **722.5344 MHz**; 48k family `0x1B664` = loopDivider 32, NUM 7680, DENOM 10000 → **786.432 MHz**. `0x30D0` reads the current Audio PLL and **skips the switch if already in the target family**. FlexIO2 mux = Audio PLL (`CLOCK_SetMux(kCLOCK_Flexio2Mux, 0)`), divider = (PLL/mclk)>>1, giving **FlexIO2 root = 2 × mclk in every supported case** (pre/post: 7/1 at base rates, 7/0 at 352.8/384k, 3/0 at 705.6/768k). `0x30D0` accepts 32000, 44100, 48000, 64000, 88200, 96000, 176400, 192000, 352800, 384000, 705600, 768000 and all DSD rates; **8000/11025/16000/22050 fail all three hash tests** → return 0, no clock change (and `0xD6C0` still programs TIMCMP from `0xAAA0`'s mclk against the stale PLL — wrong clocks; presumably never reached because the class driver validates first).
- The rates array at `0x1B614` (11 words incl. 64 kHz) is **UNREFERENCED** — no code reads it. Do not build a table from it; the clocks are computed.

### 2.5 Quirks found in the disassembly (flag, do not silently copy)

- **64 kHz is broken in stock:** `0xAAA0(64000)` = 22,579,200, but mclk/rate = 352.8 is not an integer (and not divisible by 64): TIMCMP1 = 351, TIMCMP0 = `0x3F04`, giving BCLK 4,515,840 Hz (vs ideal 4,096,000) and LRCLK 64,128 Hz (vs 64,000) — the two timers disagree (70.4 BCLKs per LRCLK period instead of 64), so the frame is broken.
- **DSD never writes TIMCMP1** (`0xD938` skips it), so the DSD word-select rate inherits the previous PCM rate's value.
- **Boot tail posts main event 6 with a volume byte as the "rate"** (`0xFD3E–0xFD44`, param = `[sp+0x59]`, a left-channel volume byte); harmless if that byte is 0 (likely), catastrophic if not — needs a boot log to settle.
- **Rate×32 post** (USB event 10, `0x92B6`): fires only when `[sp+0x294]` == 2 (bit 31 of SET_CUR + hash + 32-bit); if it ever fires for 48 kHz, event 6 gets param 1,536,000 → `0xAAA0` = 196,608,000. What host behaviour sets bit 31 is UNKNOWN.
- **Main event 5 has no poster** anywhere (26 `0x179B8` + 15 `0x16D20` sites scanned) — dead handler.
- Corrections to prior work: `0xFD1C` is boot init, not an event handler; `0x400E90xx` writes are eDMA TCDs; `0x1B9B4` literal is `0x56363541`. Caveats: eDMA helpers `0xA078`/`0xA248`/`0xA398`/`0xA150` not fully decoded; the class driver's SET_CUR handler (which sets bit 31 and validates rates) was not traced.

---

## 3. Per-rate table (stock, VERIFIED formulas; BCLK/LRCK match v2.28 exactly)

| Rate | PLL | FlexIO root | Pre/Post | TIMCMP1 | TIMCMP0 | MCLK | BCLK | LRCLK |
|---|---|---|---|---|---|---|---|---|
| 44.1k | 722.5344M | 45.1584M | 7/1 | 511 (0x1FF) | 0x3F07 | 22.5792M | 2.8224M | 44.1k |
| 48k | 786.432M | 49.152M | 7/1 | 511 (0x1FF) | 0x3F07 | 24.576M | 3.072M | 48k |
| 88.2k | 722.5344M | 45.1584M | 7/1 | 255 (0x0FF) | 0x3F03 | 22.5792M | 5.6448M | 88.2k |
| 96k | 786.432M | 49.152M | 7/1 | 255 (0x0FF) | 0x3F03 | 24.576M | 6.144M | 96k |
| 176.4k | 722.5344M | 45.1584M | 7/1 | 127 (0x07F) | 0x3F01 | 22.5792M | 11.2896M | 176.4k |
| 192k | 786.432M | 49.152M | 7/1 | 127 (0x07F) | 0x3F01 | 24.576M | 12.288M | 192k |
| 352.8k | 722.5344M | 90.3168M | 7/0 | 127 (0x07F) | 0x3F01 | 45.1584M | 22.5792M | 352.8k |
| 384k | 786.432M | 98.304M | 7/0 | 127 (0x07F) | 0x3F01 | 49.152M | 24.576M | 384k |
| 705.6k | 722.5344M | 180.6336M | 3/0 | 127 (0x07F) | 0x3F01 | 90.3168M | 45.1584M | 705.6k |
| 768k | 786.432M | 196.608M | 3/0 | 127 (0x07F) | 0x3F01 | 98.304M | 49.152M | 768k |
| DSD64 2.8224M | — | — | — | not written (stale) | 0x3F07 | 22.5792M | 2.8224M | — |
| DSD128 5.6448M | — | — | — | not written | 0x3F03 | 22.5792M | 5.6448M | — |
| DSD256 11.2896M | — | — | — | not written | 0x3F03 | 45.1584M | 11.2896M | — |
| DSD512 22.5792M | — | — | — | not written | 0x3F01 | 45.1584M | 22.5792M | — |

---

## 4. What stock does differently from v2.28 (mechanism by mechanism)

| # | Mechanism | Stock (VERIFIED) | v2.28 (VERIFIED in source) | Verdict |
|---|---|---|---|---|
| 1 | FlexIO through the PLL switch | **Left running.** `0x30D0` runs inside `0xD6C0` before any CTRL write; FlexIO glitches slow (~32×) on the 24 MHz bypass clock, then SWRST + full reprogram. | Also left running through the switch (`AUDIO_Stop` never writes CTRL/FLEXEN; the "FlexIO is stopped here" comment at `audio_engine.c:1161-1162` is false) — **but never reset afterwards**: only TIMCMP0/1 are rewritten live while the timers run. No SWRST, no SHIFTCTL/TIMCTL/TIMCFG rewrite, FLEXEN never cleared on the rate path. | **Divergence: the reset, not the switch.** Copy stock: after the PLL switch, SWRST + full FlexIO reprogram, FLEXEN re-set only in the DMA restart. This corrects the earlier prompt's fix 6(a) ("stop FlexIO before the PLL switch") — the new prompt defaults to stock order. |
| 2 | DAC per-rate writes | `0xABA0`, BEFORE the DMA stop, while old clocks run. Regs 0x39 (0xC0 PCM / 0x42 DSD), reg 0 bit 6, reg 1 low nibble (1 PCM / 2 DSD), PRO-only 0x3A \|= 0x40, reg 0x0A bit 4 (clock gear). All gated on "changed". No delays, no reads except PRO reg 0x3A. | `dac_set_mode` (`audio_engine.c:490-521`), AFTER the PLL switch and after `AUDIO_Stop`, before TIMCMP. Reg 1 = full byte 0x81 PCM / 0x83 DSD, reg 57 (= 0x39) = 0xC0/0x42, reg 86 = 0x00 unmute. Failure swallowed silently (`audio_engine.c:1192-1199`). **Reg 0 and reg 0x0A are never written on the rate path; reg 1 is a full-byte write, not a low-nibble write.** | **Gap: copy reg 0 bit 6 + reg 0x0A bit 4, gated on "changed"; move the DAC writes to BEFORE the DMA stop (stock order); make failure loud.** Reg 1/57 values already agree in effect — keep them, but prefer stock's low-nibble write for reg 1. |
| 3 | DMA stop | `0xD608`: eDMA-only, never touches FLEXEN/CTRL/TCD SADDR/DADDR/CITER. | `AUDIO_Stop` (`audio_engine.c:1453-1500`): DMA IRQ off, `s_running = false`, PendSV cleared, triple-buffer reset, `FLEXIO_I2S_TransferAbortSendEDMA`, `AMP_Power(false)`. Also never touches FLEXEN/CTRL. | Same shape (eDMA abort, FlexIO untouched). Keep. |
| 4 | DMA restart / FLEXEN | `0xD290`: FLEXEN cleared, TCDs programmed, SHIFTSDEN set, **then FLEXEN re-set**. Shifter primed inside `0xD6C0` (0xFFFFFFFF PCM / 0x55555555 DSD). | `AUDIO_Start` submits two silence-primed buffers via the SDK; FLEXEN is never cleared or set anywhere on the rate path (only at boot in `AUDIO_StockClocks`). | **Divergence.** Copy stock: clear FLEXEN in the stop/reprogram window, re-set it only when the DMA restart submits. |
| 5 | Endpoint teardown vs EHCI flush | Stock evidently survives the same host SETUP burst (alt 0 → SET_CUR → alt 1) against a live endpoint — every captured switch completes with `audio dma start`. **What in stock's ordering avoids the spin is NOT visible in the evidence**: stock's SetInterface handler, class-driver endpoint teardown, and EHCI driver were not traced, and the stock binary's USB stack version is unverified. | Rank-1 freeze: unbounded EPFLUSH/EPSR spin in `USB_DeviceEhciCancelControlPipe` (`usb_device_ehci.c:544-555`, twice per EP0 SETUP) and `USB_DeviceEhciCancel` (`:1781, :1789`), reached via endpoint teardown on SetInterface (`usb_device_ch9.c:794-841`) synchronously in the control path **while the OUT endpoint is still primed** (the app's `stream_stop()` is deferred to the main loop and has not run yet). | **Cannot be decided from the evidence — do not force a contrast.** The prompt assigns coding meow a stock-binary disassembly task to settle it; the bounded-EHCI fix stands regardless. |
| 6 | Deferred-event shape | Main-task event queue (`0x179B8`/`0x16D20`, queue `0x200002E4`): the USB thread posts, the main task drains. One event-6 handler does **one** stop + reprogram + restart per rate post. SET_CUR (event 7) only records rate/format; it never triggers a reprogram directly. | Two single-slot flags: `s_setIfPending`/`s_setIfAlt` and `s_rateChangePending`/`s_rateChangeAlt`. One host rate change can run **two full stop/start cycles** (SetInterface alt-1 restart, then SET_CUR restart — or the reverse order), and two SetInterfaces between main-loop iterations collapse to the last one (alt-1 lost, alt-0 wins → stopped while the host believes it is streaming). | **Divergence: copy stock's single-reprogram shape.** Coalesce: drain both flags, then run ONE stop/start at the latest rate. Queue or coalesce correctly and log any collapse. |
| 7 | Clocks: computed vs table | Computed (`0xAAA0` hash + arithmetic; TIMCMP from mclk/rate). No table drives the clocks; the `0x1B614` rates array is unreferenced dead data. | Computed (family by `rate % 44100 == 0`, PLL configs identical values: 30/66/625 and 32/768/1000; `timDiv = root / (rate × 64)`; TIMCMP from the SDK's `FLEXIO_I2S_MasterSetFormat` formula). | Same approach, same PLL values, same BCLK/LRCK at every rate. Keep. Do not build a rate table. |
| 8 | FlexIO root | **Scales with the rate: root = 2 × mclk** (45.1584M @ 44.1k → 196.608M @ 768k). TIMCMP1 = mclk/rate − 1 (511/255/127). | **Fixed per family: 98.304M / 90.3168M** (Audio PLL /4 /2). TIMCMP1 = 32×timDiv − 1 (0x03FF/0x01FF/0x00FF/0x007F/0x003F). | BCLK/LRCK identical at every rate (the dividers absorb the 2× root difference). Keep v2.28's root — do not "fix" it toward stock's. The difference that matters is MCLK (§4.1). |
| 9 | PLL switch | Bypass → reprogram → **UNBOUNDED lock poll** (`0x4C10`, `0x4D06–0x4D16`) → unbypass. Skipped if already in the target family. | Same register sequence, but **BOUNDED 1M-poll wait** (`audio_pll_set_family`, `audio_engine.c:278-337`), returns false on timeout. | **Keep v2.28's bound — do NOT copy stock's unbounded poll.** This is the one place v2.28 is strictly better than stock. |
| 10 | I2C on the rate path | `0xABA0`: only changed regs written, one write each, no delays, no reads (except PRO reg 0x3A). The I2C write helper's own retry behaviour was not traced — UNKNOWN whether it retries. Two 2 ms delays sit around the DMA stop, not around I2C. | `dac_set_mode`: 3 blocking writes, each up to 10 attempts × 10 ms apart, each attempt bounded by `I2C_RETRY_TIMES = 100000` — worst case **seconds** of main-loop stall if the DAC NAKs. Plus 5 blocking reads in `stream_start` (regs 74/75/86/1/57, new in v2.28). | **Divergence: copy stock's frugality.** Write only changed regs, move the 5-read readback off the start path (or bound it hard), log failure with register + attempt count, fail the start loudly instead of continuing silently. |
| 11 | Feedback | **NOT established.** No feedback mechanism was traced in the stock binary and no feedback line exists in the UART capture. Do not claim stock has, or lacks, feedback. | FRINDEX-measured rate + ring-level trim (`usb_audio.c:570-640`). Trim collapses with rate: ±4.17% @48k → ±0.26% @768k (`corr = err × 4`, rate-independent); cadence 8 ms vs a 10.7 ms ring at 768 kHz. | **No stock copy available.** Keep the earlier prompt's fix 4 (rate-proportional trim + rate-dependent cadence) as a v2.28-side improvement, not a stock copy. |
| 12 | Rate validation | Class driver validates SET_CUR by hash; `0x30D0` rejects 8/11/16/22.05k (no PLL change). 64 kHz passes both hashes (see §2.5 quirk). | Exact-match against the 10-rate list (`g_ds03AudioRates`, `audio_engine.c:56-60`); anything else is logged "unsupported, ignored". DSD rates (2.8224M–22.5792M) are **not** in the list, so a DSD SET_CUR is rejected even though alt 4 (DSD raw) exists. | Same practical effect for PCM. Do not add 64 kHz or low rates. DSD is out of scope for this prompt (PCM rate change is the task); note the DSD-rate rejection in the report, do not "fix" it here. |
| 13 | Amp (IO30/PDB) | IO30 LOW at the start of event 6; HIGH only later, via main event 11 when a channel becomes active (`0x1020E`). | `AMP_Power(false)` in `AUDIO_Stop`, `AMP_Power(true)` at the end of `AUDIO_Start` — amp off across the switch, on unconditionally at start end. | Same shape (off across the switch). Keep. Do not gate amp-on on a separate event unless a bench reading shows the unconditional-on causes a pop. |
| 14 | Boot / resume | Resume re-runs the boot-rate FlexIO init at 48 kHz without re-printing `audio clk` or re-running DAC identification. | Bus reset only clears `s_streamAlt` (`usb_audio.c:1215-1225`) — never calls `AUDIO_Stop`, so the engine keeps draining an empty ring into silence with the amp on. Stock's bus-reset behaviour was not traced — UNKNOWN. | Keep the earlier prompt's fix: call `AUDIO_Stop` on bus reset. Do not claim stock does this. |

### 4.1 MCLK — a real discrepancy the stock evidence exposes (new finding)

v2.28's own comment (`audio_engine.c:989-993`, `AUDIO_StockClocks`/`AUDIO_RestoreMclk`) claims TIMCMP2 0x7F00 gives "/128 → 768 kHz" MCLK, and the v2.28 ANALYSIS §5 repeated "fixed-MCLK design matches stock". **Both claims are wrong under the timer rule that the SDK and the bench both confirm.** The SDK's `FLEXIO_I2S_MasterSetFormat` (`fsl_flexio_i2s.c:371-375`) writes TIMCMP0 = `((timDiv/2 − 1) | ((bitWidth×2 − 1) << 8))` — the HIGH byte (0x3F for 32-bit) is a constant, the LOW byte is the divider — and the bench-proven 48 kHz BCLK (3.072 MHz from TIMCMP0 0x3F0F at a 98.304 MHz root) confirms the pin frequency follows the LOW byte: BCLK = root / (2 × (TIMCMP0[7:0] + 1)). Timer 2 uses the same timer mode (TIMCTL2 `0x01C30D01`, same TIMOD as timer 0), so the same rule applies to the MCLK pin: stock TIMCMP2 = `0x3F00` (low byte 0) gives MCLK = FlexIO_root / 2 = mclk — **stock MCLK scales with the rate** (22.5792M @ 44.1k → 98.304M @ 768k, §3), while v2.28's TIMCMP2 = `0x7F00` (low byte also 0) gives MCLK = root / 2 = **49.152 MHz (48k family) / 45.1584 MHz (44.1k family), fixed per family** — i.e. 2× stock's MCLK at the same rate, because v2.28's root is doubled. It is NOT 768/705.6 kHz. (A third candidate formula, dividing by the high byte too, would give 384 kHz in both — also not 768 kHz. The exact pin frequency is therefore **UNRESOLVED from documents alone**.) The prompt makes a D13 scope reading at 48 kHz and 768 kHz the deciding check and forbids blindly "fixing" TIMCMP2. Note the side-effect in stock's favour at the top end: stock's MCLK at 705.6/768 kHz (90.3168/98.304 MHz) exceeds the ES9039Q2M's 50 MHz absolute maximum — whether the DAC divides MCLK internally or those rates never actually play on stock is UNKNOWN and bench-only. v2.28's fixed-per-family MCLK stays inside 50 MHz at every rate, which may be an advantage, not a bug.

### 4.2 Corrections to the earlier rate-stability prompt (stated in the new prompt)

- Its fix 6(a) said "stop the FlexIO timers before the PLL switch". Stock does the opposite — it leaves FlexIO running through the PLL switch and only resets it afterwards — and stock ships and works. The default is now **stock order**; stop-before-switch is a deliberate deviation needing a bench observation to justify it.
- Its "re-run the DAC init after a cross-family switch" is downgraded to a DAC state re-check (reg 0 + reg 1/57 readback, logged); a full re-init only if that readback shows lost state.
- Everything else in the earlier prompt stands: the EHCI-spin freeze mechanism, the feedback rescale, and the acceptance bar.

---

## 5. What is still unknown — and which capture/log settles it

| # | Unknown | Bench check that settles it |
|---|---|---|
| U1 | Rates never switched live on UART: 88.2k, 176.4k, 192k, 352.8k, 705.6k, DSD128 (disassembly predicts their MCLKs; no live capture) | Fresh stock capture: play/switch to each of 88200, 176400, 192000, 352800, 705600 in turn from 48 kHz, plus 44.1k → 88.2k (same-family) and 48k → 176.4k (cross-family); record the full `sample rate => PLL` / `sample rate =` / `flex io init` / `audio dma start` block for each. **705.6k/768k matter most** — the firmware programs MCLK 90.3168/98.304 MHz there, above the DAC's 50 MHz max. |
| U2 | A switch back to 48 kHz as a target; clean DSD256 block | Capture 96k → 48k and 768k → 48k (does `sample rate = 48000` print, what are c/d, does `audio clk` print on the way back to the 48k family?). Re-capture DSD256 cleanly (existing block garbled) plus a DSD128 switch (never captured). |
| U3 | Whether the DAC registers actually change per rate on stock (UART silence ≠ proof; disassembly says `0xABA0` writes regs 0x39/0/1/0x3A/0x0A gated on "changed") | Interactive console (RX proven working — Omar typed `help`, firmware replied `unkonw read buf = help`): dump DAC regs 0x00, 0x05, 0x39, 0x3A, 0x3B, 0x0A at 48 kHz and at 768 kHz and record the replies. If the console cannot dump them, use the v2.28 reg 1/57 readback + T-bit as the proxy. |
| U4 | SET_CUR / SetInterface timing vs the first `sample rate => PLL` line | Fresh capture with a simultaneous USB trace (or timestamped host log, e.g. USBPcap) aligned with the UART. The UART alone can never show it. |
| U5 | What fires stock's USB event 10 (the trigger that posts main event 6); whether the boot event-6 post is a no-op in practice (is `[sp+0x59]` 0 at boot with stock settings?) | A boot log showing the first `"sample rate = ..."` line settles the second; the first needs the disassembly trace assigned in the prompt (§3 task 2). |
| U6 | The `flex io init` c/d fields | Capture switches that flip d within the same rate with a note of what the host was doing at that moment (stream running vs idle, first switch after boot vs repeat, resume vs fresh switch). Do not guess c/d in the meantime. |
| U7 | What in stock's ordering avoids the EHCI EPFLUSH/EPSR spin (if anything) — stock's SetInterface handler, class-driver endpoint teardown, and EHCI driver were not traced | Disassembly task in the prompt: locate stock's SetInterface handler and endpoint-teardown path in the stock binary and compare with v2.28. The bounded-EHCI fix stands regardless of the answer. |
| U8 | Exact MCLK pin frequency on v2.28 (49.152M vs 768 kHz vs 384 kHz at 48 kHz) | Scope the MCLK pin (D13) on the v2.28 build at 48 kHz and at 768 kHz; scope BCLK/LRCK at the same time. |
| U9 | Whether stock's MCLK above 50 MHz at 705.6/768 kHz is divided by the DAC internally or those rates never play on stock | Stock bench at 705.6/768 kHz: T-bit + sound. Same check on v2.28 after the fix. |

**No claim in this report is dressed up beyond its evidence.** The UART lines are quoted from a capture on disk; the sequence is traced in the disassembly with addresses; the comparison marks what could not be decided (notably the EHCI ordering question, U7) as UNKNOWN rather than forcing a contrast.
