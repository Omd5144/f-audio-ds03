# Worker F — Boot-to-DAC timeline + build checklist (stock V9.76E)

**Source:** `~/workspace/kh-fw/DS03_FIRMWARE.BIN` (stock V9.76E, 122,880 B; file offset = address, base 0).
**Method:** read-only Capstone Thumb-2 disassembly (venv `/home/hatch/workspace/f-audio-pkf/analysis/venv/bin/python`,
Capstone 5.0.7) + whole-image `BL` scan + register-map cross-check against the MCUX SDK device header
`~/workspace/zephyrproject/modules/hal/nxp/mcux/mcux-sdk/devices/MIMXRT1052/MIMXRT1052.h`
(FLEXIO_Type layout, CTRL/TIMCTL/TIMCFG masks) and `devices/MIMXRT1052/drivers/fsl_clock.h`
(clock-gate enum values). No firmware written, modified, built or flashed.
**Builds on:** `DS03_DAC_POWER_FINDINGS.md` (§Q3 sequence, §Q4 CHIP_EN, §Q5 straps, ranked bench checks C1–C11).
That report's facts are taken as given and not re-derived, except where this worker re-verified a value
(clock-gate enums, CTRL bit meanings, `0xD258`/`0xF6F8`).

## Verdict (one paragraph)

Stock brings the DAC up in this order: reset → clock/GPT1 init → main task → board init (all five
GPIOs LOW, I2C + FlexIO pins muxed) → **FlexIO2 fully configured and FLEXEN set, before any I2C
traffic** → I2C init (LPI2C3 100 kHz, LPI2C1 400 kHz) → detect (IO30 LOW, IO28 HIGH, IO27 HIGH,
delays 10 ms / 2 ms / ~10 µs / 100 ms, first read reg 0x40) → per-DAC register phase (9039: reg 0 =
0x80, 10 ms, reg 0 = 0x02, 10 ms, 128-register readback, conditional 0x3B write, PRO-only 0x3A
write) → USB ADC + LCD threads → IO30 LOW again → volume init (DAC regs 0x4A/0x4B groups) → UI
event loop. Audio itself starts later and separately: the USB ADC thread's init arms a USB-endpoint
DMA whose destination is the FlexIO shifter buffer; the first PCM sample can only flow once the DAC
is detected **and** configured **and** FlexIO is running **and** the USB DMA is armed **and** the amp
is on (IO30 HIGH, which happens only on the stream-start event). The two known build divergences
(IO27/IO28 LOW, LPI2C3 on SD_B1_09/10) each independently produce "no ACK", and the LOW levels
additionally make every later DAC register write silently dropped by the `0xF6F8` gate — so even a
build that fixed the pads but kept the levels would get an ACK and then a DAC stuck in reset defaults.

---

## §1. Complete ordered boot-to-DAC timeline

Pin-state columns: IO27 = GPIO1_IO27 (AD_B1_11), IO28 = GPIO1_IO28 (AD_B1_12), IO30 = GPIO1_IO30
(AD_B1_14), G2_28/29 = GPIO2_IO28/29 (B1_12/13). "—" = unchanged from previous row. All delays are
`0x188A0` (ms) unless marked GPT1 (µs).

| # | Address | What happens | IO27 | IO28 | IO30 | G2_28/29 | Delay |
|---|---|---|---|---|---|---|---|
| 0.1 | file `0x2000` | Vector table: SP `0x20020000`, Reset `0x2415` (=`0x2414`), IVT at file `0x1000` | — | — | — | — | — |
| 0.2 | `0x2414` | `Reset_Handler`: VTOR=`0x2000`, SP=`0x20020000`, `blx 0x8E01` SystemInit, `bx 0x2401` C main | — | — | — | — | — |
| 0.3 | `0x8E00` | `SystemInit`: clock tree; WDOG1 unlock/timeout; SysTick off if running | — | — | — | — | — |
| 0.4 | `0x2400` | C `main`: `.init_array` runner (`bl 0x29E4`), `bx 0xF9E1` app entry | — | — | — | — | — |
| 0.5 | `0xF9E0` | App entry: `bl 0x10368` clock init (incl. GPT1 setup `0xEBD8` — CNT ~1 MHz, see 0.7); prints `MIMXRT1052 cpu start`; `bl 0x10D50`; `bl 0x10DC8` SysTick LOAD = CPU_Hz/1000 (**1 ms tick**) | — | — | — | — | — |
| 0.6 | `0xEBD8` | GPT1 setup: prescaler = IPG_Hz/1,000,000 − 1 → GPT1 CNT (`0x401EC024`) ticks at ~1 MHz (**1 count ≈ 1 µs**). Runs before any main-task code | — | — | — | — | — |
| 0.7 | `0xED50`/`0xCC28` | Delay-timer object created (`0xED50`); **"MainTaskApplication"** created (`0xCC28`): stack `0x20003920`, size `0x3000`, priority 8, entry `0xFC29`, handle `0x20000324` | — | — | — | — | — |
| 1.1 | `0xFC52` | `bl 0xF748` flash scan: walks `0x1000` u32 at `0x60020000`, count → `0x200002F4`; 8-entry table at `0x1B5A4` | — | — | — | — | — |
| 1.2 | `0xFC56–0xFC7E` | Settings-RAM init: if `[0x200002F6] != 0`: `[0x2000032A]`/`[0x2000032C]` = `0xC000`, `[0x20000328]` = 0 (volume defaults) | — | — | — | — | — |
| 1.3 | `0xFC82` | `bl 0xF100` **BOARD INIT** — see §1.1 | **LOW** | **LOW** | **LOW** | **LOW/LOW** | — |
| 1.4 | `0xFC86–0xFC9C` | Heap alloc 48,000 B (`0xAAA0`); `bl 0xD6C0(buf, 48000, 1)` **FlexIO2/audio init** — see §3. No I2C, no DAC-GPIO writes | LOW | LOW | LOW | LOW | — |
| 1.5 | `0xFCA0` | `bl 0xF0E0` **I2C INIT**: idx3 = 100,000 Hz (DAC), idx1 = 400,000 Hz (OLED). No bus traffic | LOW | LOW | LOW | LOW | — |
| 1.6 | `0xFCA4` | `bl 0x10C90` empty stub — nothing | — | — | — | — | — |
| 1.7 | `0xFCA8` | `bl 0x55B8` creates **"Debug UART Thread"** (stack `0x20006920`, size `0x2000`). Blocks on UART RX; no I2C traffic at boot | — | — | — | — | — |
| 1.8 | `0xFCAC` | `bl 0xB040` **DAC DETECT** — see §1.2 + §2 | **HIGH** | **HIGH** | **LOW** | LOW | 10 ms + 2 ms + ~10 µs + 100 ms |
| 1.9 | `0xFCB0` | `bl 0xCDA8` creates **"USB ADC data process"** thread: entry `0x8F61`, stack `0x20000718`, size `0x1800`, priority 5; queue handle → `[sp+0x5c]` | HIGH | HIGH | LOW | LOW | — |
| 1.10 | `0xFCB6` | `bl 0xF6C8` creates **"lcd disp thread"** (`0xEDB8` → handle `0x200002E4`; `0xE920` stub → `0x20000710`; `0xEC50` → `0x200002FC`) | HIGH | HIGH | LOW | LOW | — |
| 1.11 | `0xFCBA–0xFCBC` | **IO30 LOW** (`r0` = `[sp+0x28]` = 1 → `bl 0xC4D8`, inverted helper) — amp off after detect | HIGH | HIGH | **LOW** | LOW | — |
| 1.12 | `0xFCC0–0xFD44` | **Volume init** — see §4.2. DAC volume regs written (0x4A/0x4B groups, 9039). `0x16D20(6, vol)` posts UI event 6 (volume display) | HIGH | HIGH | LOW | LOW | — |
| 1.13 | `0xFD4A →` | **UI/event loop**: `0x17978` queue receive (timeout 100 ms / 500 ms / −1), TBH dispatch on event id `[sp+0x40]` (1–12) — see §4.3. IO30 toggles only hereafter | HIGH | HIGH | LOW, HIGH only on stream-start event 11 | LOW (never rewritten) | — |
| 1.14 | (USB thread) `0x9052` | `delay(100)` ms, then `bl 0x130F8` **USB audio init** (sole caller `0x9078`) with buffer table `0x20200000/0x20200400/0x20200600/0x20200680/0x20200A80/0x20214A80` | HIGH | HIGH | LOW | LOW | 100 ms |
| 1.15 | (USB path) `0x1B996` | `bl 0xD290` **USB DMA setup** (reached via `0x1B940`, from main event 6 and from the USB-init tree): FLEXEN cleared then re-set, SHIFTSDEN = 1 or 5, DMA destination = SHIFTBUFBIS0 (`0x401B0280`) — see §5 | HIGH | HIGH | LOW until event 11 | LOW | — |
| 1.16 | (first audio) | First USB isochronous packet → endpoint DMA → SHIFTBUF0 → shifter0 (timer0 clock) → DATA pin 17 → DAC; amp on only after main event 11 drives IO30 HIGH (§4.3) | HIGH | HIGH | **HIGH** | LOW | — |

### §1.1 Board init `0xF100` (called once, `0xFC82`)

- `0xF108`: `bl 0x3F30(0x11A)` — clock gate **kCLOCK_Gpio1** = CCGR1 CG13. Verified against
  `fsl_clock.h`: `(1U<<8) | CCM_CCGR1_CG13_SHIFT` = `0x100 | 26` = `0x11A`.
- `0xF10C`: `bl 0x3F30(0x1E)` — clock gate **kCLOCK_Gpio2** = CCGR0 CG15: `(0U<<8) | 30` = `0x1E`.
  (Resolves prior-report U11 for these two gates. GPT1's gate `0x3F18(0x114)` likewise verifies:
  kCLOCK_Gpt1 = `(1U<<8) | CCM_CCGR1_CG10_SHIFT` = `0x100 | 20` = `0x114`.)
- 21 `SetPinMux`/`SetPinConfig` calls (full table in prior report §Q1.4). DAC-relevant rows:
  AD_B1_06 mode 1 **LPI2C3_SDA**, mux `0x401F8114`, daisy `0x401F84E0` = 2, pad `0x401F8304` = `0x8B8`;
  AD_B1_07 mode 1 **LPI2C3_SCL**, mux `0x401F8118`, daisy `0x401F84DC` = 2, pad `0x401F8308` = `0x8B8`;
  AD_B1_11/12/14 mode 5 GPIO1_IO27/28/30, pad `0x8`; B0_12/B0_13/B1_01/B1_02 mode 4 FLEXIO2_D12/D13/D17/D18.
- `0xF69C–0xF6BE`: all five outputs LOW — IO30 (`0xF69E`, helper `0xC4D8`, r0=1, inverted → LOW),
  IO27 (`0xF6A6`, helper `0xBF80` sel 0, level 1 → LOW), IO28 (`0xF6AE`, sel 1, level 1 → LOW),
  GPIO2_IO28 (`0xF6B6`, helper `0xAA10` sel 0, level 0 → LOW), GPIO2_IO29 (`0xF6BE`, sel 1, level 0 → LOW).
  GPIO2_IO27 (B1_11) set as INPUT (GDIR bit 27 cleared at `0xF54C`).

### §1.2 DAC detect `0xB040` — GPIO sequence + identification (summary; full decode in prior report §Q3.4)

| # | Address | Action | Net pin state after |
|---|---|---|---|
| S1 | `0xB048` | `bl 0xC4D8` (r0=1) → **IO30 LOW** | IO30 LOW |
| S2 | `0xB04E` | `bl 0xBF80` (sel 1 = IO28, residue r1 bit0=0) → **IO28 HIGH** | IO28 HIGH |
| S3 | `0xB056` | `bl 0x188A0(10)` → **delay 10 ms** | — |
| S4 | `0xB05E` | `bl 0xBF80` (sel 0 = IO27, residue r1=0) → **IO27 HIGH** | IO27 HIGH |
| S5 | `0xB064` | `bl 0x188A0(2)` → **delay 2 ms** | — |
| S6 | `0xB06A` | `bl 0xBF80` (sel 1 = IO28, residue r1=0) → **IO28 HIGH** (redundant) | — |
| S7 | `0xB070` | `bl 0xD0B0(10)` → **GPT1 wait 10 counts ≈ 10 µs** (NOT ms) | — |
| S8 | `0xB076` | `bl 0xBF80` (sel 0 = IO27, residue r1=10, bit0=0) → **IO27 HIGH** (redundant) | — |
| S9 | `0xB07C` | `bl 0x188A0(100)` → **delay 100 ms** (settle) | — |
| S10 | `0xB08C` | `bl 0xD238(0x40, &buf)` → **first I2C transaction: read DAC reg 0x40**, bus 3, slave `0x90` (7-bit `0x48`) | IO30 LOW, IO28 HIGH, IO27 HIGH, G2_28/29 LOW |

Identification (`0xB090` onward, verified by re-disassembly this round):
- Read fails → print `audio codec i2c read error!` (`0x1C0F5`), return 0, per-DAC phase skipped entirely.
- `reg64 & 0xFC`: `0x40` → ESS9018Q2C ID `0x9018`; `0x70` → ESS9038Q2M ID `0x9038`;
  `0xA8` → ES9038PRO (print only, no ID stored); `0xC0` → ESS9118EC ID `0x9118`;
  `0xD0`/`0xD4` → ES9218P ID `0x9218`; else `(reg64 & 0x1C) == 4` → ESS9028Q2M ID `0x9028`.
  ID stored at RAM `0x200002DC`.
- If ID still 0: read **reg 0xE1** (`0xB1BA`): `0x50` or `0x52` → **ES9039Q2M ID `0x9039`** (`0xB1E0`);
  `0x63` → ES9039PRO ID `0x90391` (`0xB1FC`). Read failure skips to `0xB21E`.
- If ID still 0 → return 0. Otherwise fall into the per-DAC register phase (§2).

I2C path (re-verified): `0xD238(reg, buf)` = read, bus 3, slave `0x90`, `bl 0xE5E0` — **no gate,
reads always attempt the bus**. `0xD258(reg, value)` = write, `bl 0xF6F8(reg)` first (`0xD264`):
if gate returns nonzero, return 0 with **zero bus traffic** (`0xD26C–0xD270`); else `bl 0xE8C8(3, 0x90, reg, value)`.
Gate `0xF6F8` (re-disassembled `0xF6F8–0xF740`): reg == 0 → tests GPIO1_DR bit 27 (IO27), returns
`1 ^ bit27`; reg != 0 → tests bit 28 (IO28), returns `1 ^ bit28`. **A write proceeds only while the
corresponding GPIO is HIGH.**

---

## §2. Per-DAC register phase `0xB412–0xB4F8` — full decode (the 9039 case)

Entry gate (`0xB412–0xB43C`): runs only if `ID == 0x9039` **or** `ID == 0x90391` (PRO).
RAM table base is `0x2000032E` throughout.

| # | Address | Instruction / call | Exact value & delay |
|---|---|---|---|
| P1 | `0xB43E–0xB444` | `r0 = 0` (reg 0, from `[sp+0xC]` = 0); `r1 = 0x80`; `bl 0xD258` | **Write reg 0 = 0x80.** Gated on IO27 HIGH (`0xF6F8`, reg 0). |
| P2 | `0xB448–0xB44C` | `r0 = 10`; `bl 0x188A0` | **Delay 10 ms.** |
| P3 | `0xB450–0xB454` | `r0 = 0` (reg 0); `r1 = 0x02`; `bl 0xD258` | **Write reg 0 = 0x02.** Gated on IO27 HIGH. |
| P4 | `0xB458–0xB45A` | `r0 = [sp+8]` (= 10); `bl 0x188A0` | **Delay 10 ms.** |
| P5 | `0xB45E–0xB486` | Loop `i = 0..0x7F`: `bl 0xD238(i, &table[i])` (`0xB47A`) | **128-register readback, regs 0–127 inclusive, into table `0x2000032E + i`. NO delays between reads.** Reads are not gated. |
| P6 | `0xB488–0xB49A` | `table[0x3B] & 0xF`, `cmp 1`, `beq 0xB4C0` (skip if equal) | **Condition: low nibble of reg 0x3B != 1.** |
| P7 | `0xB49E–0xB4BA` | If condition true: `table[0x3B] = (table[0x3B] & 0xF0) + 1`; `bl 0xD258(0x3B, table[0x3B])` | **Conditional write reg 0x3B = (readback value with low nibble forced to 1).** Gated on IO28 HIGH (reg != 0). **No delay after.** |
| P8 | `0xB4C0–0xB4D4` | `ID == 0x90391`? `bne 0xB4F8` (skip if not PRO) | **Condition: PRO only.** Q2M (ID `0x9039`) skips P9 entirely. |
| P9 | `0xB4D8–0xB4F2` | If PRO: `table[0x3A] \|= 0x40`; `bl 0xD258(0x3A, table[0x3A])` | **PRO-only write reg 0x3A = readback value with bit 6 set.** Gated on IO28 HIGH. **No delay after.** |
| P10 | `0xB4F8 →` | Fall through to `0xB4FA` (ID==`0x9028`? no) → `0xB570` (ID==`0x9038`? no) → `0xB5A6`: `[sp+0x97] = 1`, return 1 | Detect returns 1 (DAC found + configured). |

Notes on §2:
- The 9039/90391 block is the **only** per-DAC block that writes reg 0, and the only one with
  10 ms delays. The two reg-0 writes are the reset/setup pair; their meaning against the ESS
  register map was **not** verified from the binary (UNVERIFIED U-F8 — see §8).
- The 128 readback values are **kept**: they populate the RAM table that later volume/mute/filter
  code patches (B880 reads `table[0x4A]`/`table[0x4B]`; B5C8 reads `table[0x56]`; C520 reads
  `table[0x27]`/`table[0x2D]`). Skipping the readback does not just skip configuration — it leaves
  every later DAC write patching stale/zero bytes.
- No `0x3A` write happens for the Q2M. No `0x3B` write happens if the readback low nibble is already 1.

### Other DAC IDs (same function, for completeness — all re-disassembled this round)

| ID | Block | Register phase |
|---|---|---|
| `0x9118` | `0xB236–0xB2A0` | `memcpy` 0x22 bytes flash `0x19764` → table; loop `i = 1..0x21` (33): `0xD258(i, table[i])`, `delay(5 ms)` after each. Flash bytes at `0x19764`: `00 84 34 4c ff 7a 02 c0 88 22 02 00 1a 00 0a 10 10 ff ff ff 7f 00 6e 00 df ff 62 d4 f0 0d 00 03 83 3c`. |
| `0x9218` | `0xB2A2–0xB30C` | Same shape, flash `0x19786`, 0x21 bytes, loop `i = 1..0x21`, `delay(5 ms)` each. Flash bytes at `0x19786`: `00 8c 84 40 00 7a 02 80 40 22 02 00 1a 00 0a 50 50 ff ff ff 7f 0d 60 02 80 00 62 d4 f0 0d 00 00 03`. |
| `0x9018` | `0xB30E–0xB3B6` | Read regs `0..0x2A` (43 reads); patch table: `[1]=0x84`, `[7]=0xA0`, `[0xF]=0x40`, `[0x10]=0x40`, `[5]\|=0x80`, `[0xD]=0`, `[0xE]=0x6A`, `[0x2A]=0x60`; write regs 7, 1, 5, 0xD, 0xE, 0x2A — **no delays**. |
| `0x9028`/`0x9038` | `0xB3B8–0xB40C` | Read regs `0..0x2D` (46 reads into table); no writes in this block. |
| `0x9028` | `0xB4FA–0xB56E` | Patch `[1]=0x84`, `[5]\|=0x80`, `[7]=0x80`, `[8]=0x8F`, `[0xD]=0`, `[0xE]=0x6A`; write regs 7, 1, 8, 5, 0xD, 0xE — **no delays**. |
| `0x9038` | `0xB570–0xB5A4` | `table[0xE] \|= 0x80`; `0xD258(0xE, ...)`; `bl 0xC520(2)` (filter-select, see below). |
| — | `0xB5A6` | Return 1 for every ID that reaches here. |

Filter helper `0xC520(arg)` (called only with arg 2, at `0xB59E`, i.e. **9038 only**; re-disassembled
`0xC520–0xC728`): arg 2 → `table[0x27]` bits 1:0 forced to 3 (write reg 0x27 if changed),
`table[0x2D]` bit 0 forced to 1 (write reg 0x2D **twice**, second return checked, table updated).
Arg 0 → reg 0x27 bits → 1, reg 0x2D bit 0 → 0. Arg 1 branch (`0xC5D6–0xC684`) not traced —
9038-only, not needed for the 9039 (UNVERIFIED U-F10).

**Control-flow note:** the blocks fall through into each other (`0x9118 → b 0xB412`,
`0x9218 → b 0xB410 → 0xB412`, `0x9018 → b 0xB40E → 0xB410 → 0xB412`, `0x9028/0x9038` readback →
`0xB40C → 0xB40E → 0xB410 → 0xB412`), so every ID passes the 9039 gate (no-op unless 9039/90391)
and then the 9028 and 9038 gates (no-ops unless matching). A 9039 therefore executes **only**
P1–P9 above, nothing else.

---

## §3. Clock ordering — FlexIO2/audio init `0xD6C0` (called `0xFC9C`, BEFORE I2C init `0xFCA0` and detect `0xFCAC`)

Call: `D6C0(buf, 48000, 1)` — r0 = heap buffer, r1 = 48000, r2 = 1.
Register map verified against `MIMXRT1052.h` FLEXIO_Type: CTRL `+0x08`, SHIFTSTAT `+0x10`,
SHIFTSIEN `+0x20`, SHIFTSDEN `+0x30`, SHIFTSTATE `+0x40`, SHIFTCTL `+0x80`, SHIFTCFG `+0x100`,
SHIFTBUF `+0x200`, SHIFTBUFBIS `+0x280`, TIMCTL `+0x400`, TIMCFG `+0x480`, TIMCMP `+0x500`
(4 shifters / 4 timers on this chip — **not** the 8-channel layout of some other FLEXIO parts).
CTRL bits: FLEXEN bit 0, SWRST bit 1, FASTACC bit 2, DBGE bit 30 (`0x40000000`), DOZEN bit 31
(`0x80000000`). **Correction to the prior report's shorthand:** the `0x40000000` written at `0xD70C`
is DBGE, not DOZEN.

### §3.1 What `0xD6C0` does, in order (boot path, arg2 = 1)

| # | Address | Action (verified by disassembly) |
|---|---|---|
| F1 | `0xD6D0` | Read GPIO2_DR bit 19 (B1_03 input pin); print `flex io init = %d,%d,%d,%d` (`0x1C582`). |
| F2 | `0xD6F2` | `bl 0x30D0(buf)` — buffer-address validation (magic-multiply checks); return value discarded. Purpose UNVERIFIED (U-F11). |
| F3 | `0xD6F6–0xD6FA` | `bl 0x3F48(0x300)` — **FlexIO2 clock gate on**. Verified: kCLOCK_Flexio2 = `(3U<<8) \| CCM_CCGR3_CG0_SHIFT` = `0x300` (CCGR3 CG0). |
| F4 | `0xD6FE–0xD70C` | FLEXIO2 CTRL (`0x401B0008`) = **2** (SWRST) then **0x40000000** (DBGE = 1, **FLEXEN = 0**). Module is reset, then held with FLEXEN clear. |
| F5 | `0xD70E–0xD720` | SHIFTSDEN (`0x401B0030`) = 0 (no shifter DMA); SHIFTSIEN (`0x401B0020`) = 0 (no status interrupts). |
| F6 | `0xD722–0xD75C` | **Shifter 0 config** via `0x5668(base, idx 0, sp+0x94)` → SHIFTCTL0 = **`0x00031102`**, SHIFTCFG0 = **`0x00000001`**. Decoded: TIMSEL 0 (timer 0), TIMPOL 0, PINCFG 3 (output), PINSEL 17, PINPOL 0, **SMOD 2 = transmit**; SSTART 1, SSTOP 0, INSRC 0, PWIDTH 0. |
| F7 | `0xD78C–0xD7E2` | **Timer 1 config** via `0x56F0(base, idx 1, sp+0x74)` → TIMCTL1 = **`0x22030C83`**, TIMCFG1 = **`0x00000100`**, TIMCMP1 = 0 (overwritten at F11). Decoded: TRGSEL 34, TRGPOL 0, TRGSRC 0 (external), PINCFG 3 (output), PINSEL 12, PINPOL 1, **TIMOD 3 = single 16-bit counter**; TIMENA 1 = enabled on timer N−1 enable; TIMDIS/TIMRST/TIMDEC/TIMOUT/TSTART/TSTOP all 0. |
| F8 | `0xD82E–0xD88C` | **Timer 0 config** via `0x56F0(base, idx 0, sp+0x40)` → TIMCTL0 = **`0x01C31201`**, TIMCFG0 = **`0x00000200`**, TIMCMP0 = 0. Decoded: TRGSEL 1, TRGPOL 1, TRGSRC 1 (internal), PINCFG 3, PINSEL 18, PINPOL 0, **TIMOD 1 = dual 8-bit counters baud mode**; TIMENA 2 = enabled on trigger high. |
| F9 | `0xD890–0xD8E6` | **Timer 2 config** via `0x56F0(base, idx 2, sp+0x24)` → TIMCTL2 = **`0x01C30D01`**, TIMCFG2 = **`0x00000200`**, TIMCMP2 = 0 (overwritten at F10). Decoded: TRGSEL 1, TRGPOL 1, TRGSRC 1 (internal), PINCFG 3, PINSEL 13, PINPOL 0, TIMOD 1 (dual 8-bit baud); TIMENA 2. |
| F10 | `0xD954–0xD960` | TIMCMP2 (`0x401B0508`) = **`0x3F00`**. |
| F11 | `0xD8EA–0xD912` | Flag `[sp+0x93]` = 1 iff size < `0x2B1100` (48000 → 1). Boot path: TIMCMP1 (`0x401B0504`) = **`buf / 48000 − 1`** (`0xD900–0xD912`, unsigned divide of the **heap buffer pointer** by 48000, minus 1). Value is heap-address-dependent — see U-F3. |
| F12 | `0xD962–0xD96E` | CTRL \|= **0x4** (FASTACC = 1). CTRL is now `0x40000004`. |
| F13 | `0xD970–0xD988` | **If arg2 != 0: CTRL \|= 0x1 (FLEXEN = 1).** Boot call passes arg2 = 1 → FLEXEN set here, inside `0xD6C0`, before I2C init and detect. CTRL is now `0x40000005` (DBGE | FASTACC | FLEXEN). |
| F14 | `0xD98A–0xD9BC` | Flag = 1 path: SHIFTSTAT (`0x401B0010`) = 1 (W1C clear shifter-0 flag); **poll SHIFTSTAT bit 0 until set** (`0xD9A0–0xD9AE`); SHIFTBUFBIS0 (`0x401B0280`) = **`0xFFFFFFFF`** (primes shifter 0). Flag = 0 path (not taken at boot): SHIFTSTAT = 5, poll until bits 0/2 set, SHIFTBUF2 = SHIFTBUF0 = `0x55555555`. |
| F15 | `0xD9FA` | Return. |

Branch note: the alternate shifter config B (struct sp+0x5c, shifter idx 2: SHIFTCTL2 =
`0x00030C02`, SHIFTCFG2 = 1, transmit on pin 12, timer 0) at `0xD7E8–0xD828` is taken only if
flag == 0 **or** arg2 bit 1 set. At boot (flag 1, arg2 1) it is **not** taken, and no `0xD6C0`
call site in the image passes arg2 ≥ 2 (sites: `0xFC9C` arg2=1, `0xFE56` arg2=1, `0xFE78`/`0x10182`/
`0x10194` arg2=0) — that branch appears dead (U-F12).

Pin roles (from PINSEL values + board-init muxes): shifter 0 DATA = **pin 17** (B1_01,
FLEXIO2_D17); timer 0 = **pin 18** (B1_02, FLEXIO2_D18); timer 1 = **pin 12** (B0_12,
FLEXIO2_D12); timer 2 = **pin 13** (B0_13, FLEXIO2_D13). The shifter is clocked by timer 0
(TIMSEL 0), and timer 0 is the dual-8-bit-baud divider — the standard reading is timer 0 = BCLK,
timer 1 (single 16-bit counter, enabled on timer-0 enable) = LRCLK/frame sync, timer 2 = spare
or MCLK. **That assignment is an inference, UNVERIFIED (U-F1)** — the binary does not name the pins.

### §3.2 Clock-ordering verdict

- **The FlexIO module is enabled before the DAC is enabled.** Clock gate (F3), reset + DBGE (F4),
  all shifter/timer configuration (F6–F9), TIMCMP programming (F10–F11), FASTACC + **FLEXEN = 1**
  (F12–F13) all happen inside `0xD6C0` at `0xFC9C`, which runs **before** I2C init (`0xFCA0`) and
  detect (`0xFCAC`). The DAC is still held off (IO27/IO28 LOW) while this happens.
- **But "FLEXEN = 1" is not "BCLK is toggling".** The timers are trigger-gated: timer 0 TIMENA 2
  (enabled on trigger high, internal trigger 1), timer 1 TIMENA 1 (enabled on timer-0 enable),
  timer 2 TIMENA 2. Whether the first BCLK edge occurs before, during, or after DAC enable depends
  on the trigger state at that moment, which static analysis does not pin down. The shifter is
  primed with `0xFFFFFFFF` (F14) as soon as its status flag sets, so if timer 0 runs pre-detect the
  DAC pins would see clocks (and 0xFF data) while the DAC is still off — electrically harmless,
  and the DAC ignores it until CHIP_EN rises. **First-BCLK-edge timing vs DAC enable: UNVERIFIED
  (U-F2) — bench: scope B0_12/B1_02/B0_13 together with IO27/IO28 and I2C SDA from reset.**
- **Reconciliation with the write gate `0xF6F8`:** the gate is satisfied for the entire post-detect
  phase because detect leaves IO27 and IO28 HIGH and neither is ever written again anywhere in the
  image (only six `BL → 0xBF80` sites: `0xB04E`/`0xB05E`/`0xB06A`/`0xB076` + `0xF6A6`/`0xF6AE`).
  There is no conflict between "FlexIO runs first" and "DAC writes are gated": the gate keys off
  the GPIO levels, not off FlexIO state, and the levels are HIGH from the end of detect onward.
- **Re-init paths do NOT set FLEXEN in `0xD6C0`:** the UI sample-rate-change calls pass arg2 = 0
  (`0xFE78`, `0x10182`, `0x10194`), so F13 is skipped there; on those paths FLEXEN is re-enabled
  by the USB DMA setup `0xD290` (CTRL \|= 1 at `0xD5E6`, see §5). A build that copies the boot
  call with arg2 = 0, or that drops the F13 step, gets **no clocks at all** (D3 in §6).

### §3.3 Where the transmitter is actually enabled/started

- FLEXEN (CTRL bit 0): set at `0xD97C–0xD988` in `0xD6C0` (boot, arg2 = 1); cleared at `0xD2E6–0xD2EC`
  in `0xD290` (USB DMA setup, before reprogramming descriptors) and re-set at `0xD5E6–0xD5F2` in
  the same function. No other CTRL writes exist in the image (verified by the `0x401B` constant scan:
  CTRL touched only at `0xD700`/`0xD706`/`0xD70C`, `0xD962`/`0xD96E`, `0xD97C`/`0xD988`, `0xD2E6`/`0xD2EC`,
  `0xD5E6`/`0xD5F2`).
- Shifter enable is by SMOD: SHIFTCTL0 SMOD = 2 (transmit) from F6; the shifter transmits whenever
  its timer (timer 0) expires and SHIFTBUF holds data.
- DMA enable is SHIFTSDEN (`0x401B0030`): 0 in `0xD6C0` (F5), 1 or 5 in `0xD290` (§5), 0 in the
  DMA-stop helper `0xD608` (see §4.4). **No PCM reaches the shifter until `0xD290` sets SHIFTSDEN.**

---

## §4. Post-detect

### §4.1 Threads created after detect

- `0xFCB0` `bl 0xCDA8` → "USB ADC data process": entry `0x8F61`, stack `0x20000718`, size `0x1800`,
  priority 5, name string `0x1C0E0`. Its queue handle is stored to `[sp+0x5c]` in the main task and
  is the target of the main task's `0x179B8` sends (events 4, 10, 11 to the USB thread).
- `0xFCB6` `bl 0xF6C8` → "lcd disp thread": queue/object `0xEDB8` → `0x200002E4` (the target of
  `0x16D20` UI-event posts), stub `0xE920` → `0x20000710`, timer-like object `0xEC50` → `0x200002FC`.

### §4.2 Volume init `0xFCC0–0xFD44` (runs once, immediately after detect, before the event loop)

If `[0x200002F6] != 0` (the settings flag set during the pre-board-init phase):
- `0xFCDA`: `bl 0xB5C8(0, [0x20000328])` — mute/unmute bit helper. For ID `0x9039` it operates on
  `table[0x56]`: arg0 = 0 → mask `0xFF`; arg1 != 0 → `table[0x56] |= mask`, else `&= ~mask`;
  writes reg **0x56** via `0xD258` only if the value changed. (Other DACs: 9038/9118/9218 use
  `table[7]` bit 0; 9018/9028 use `table[7]` bits 1:0.)
- `0xFCE6–0xFCFC`: `A9D8([0x2000032A])` and `A9D8([0x2000032C])` — volume-curve mapping. `0xA9D8`
  takes an int16, computes `1 − high_byte`, clamps at `0x80` if ≥ `0x81`. Defaults are `0xC000` →
  high byte `0xC0` → `1 − 0xC0 = 0x41` (65) for both channels → `[sp+0x59]` / `[sp+0x5A]`.
- `0xFD0A`: `bl 0xB880(1, vol)` → for 9039, if `table[0x4A] != vol`, writes regs **0x4A, 0x4C,
  0x4E, 0x50** = vol, updates `table[0x4A]`. `0xFD14`: `bl 0xB880(2, vol)` → same for regs
  **0x4B, 0x4D, 0x4F, 0x51** (`table[0x4B]`). `0xB880` first transforms the byte: if the settings
  flag is set and vol ≤ 0x7F, vol <<= 1 (65 → 130 = `0x82`); then if `[0x200002D5] == 0` and
  `0xFF − vol > 0x1F`, vol += `0x20` (→ `0xA2` = 162); if `[0x200002D5] == 1` and `0xFF − vol > 0xF`,
  vol += `0x10` (→ `0x92` = 146). The final written value therefore depends on `[0x200002D5]`,
  whose writer was not traced (U-F7) — the chain is exact, the last branch is not.
- If the settings flag is 0: `0xFD1A`: `B5C8(0, 0)`; vol = `[0x20000300]`; `B880(0, vol)`.
- `0xFD3E–0xFD44`: `bl 0x16D20(6, vol)` — posts UI event 6 (volume display) to the LCD queue
  (`0x200002E4`). `0x16D20(type, value)` = queue-send wrapper (`0x179B8([0x200002E4], type, value, 0)`).

### §4.3 UI/event loop `0xFD4A–0x10364` and the IO30 behaviour

Loop head: `0x17978` queue receive into the event struct at `sp+0x3c` (timeout 100 ms if the
`[sp+0x54]` source-flags word is nonzero, else −1; second receive at `0xFD8A` uses 500 ms if
`[0x20000300] != vol`, else −1). Event id = `[sp+0x40]` (1–12); TBH dispatch at `0xFDAC`
(table at `0xFDB0`, verified by decoding the 12 halfword offsets). IO30 call sites in the loop
are exactly the ten `BL → 0xC4D8` sites from the prior report; their event mapping is now pinned:

| Event id | Branch | IO30 action | What the event is |
|---|---|---|---|
| 1 | `0xFF48` | none | Volume/settings restore path (reads `[0x2000032A]`, `B880`, `0x16D20(3, …)`). |
| 2 | `0x10010` | none | Volume up: `B880` + `0x16D20(3, vol)` (cap 0x7F). |
| 3 | `0x100E0` | none | Volume down: `B880` + `0x16D20(3, vol)`. |
| 4 | `0xFE34` | **LOW** (`0xFE38`, r0=1) | Audio re-init: `D608` (DMA stop) → alloc 48,000 → `D6C0(buf, 48000, 1)` → `0x16D20(2, 0)`. |
| 5 | `0xFE64` | **LOW** (`0xFE66`, r0=1) | Sample-rate change: `D608` → `D6C0(buf, size, 0)` (arg2=0, no FLEXEN) → `B5B8([sp+0x44])` → send event 4 to USB queue. |
| 6 | `0x1012E` | **LOW** (`0x10138`, r0=1) if param != 0; **LOW** (`0x101DC`, r0=1) in the param == 0 sub-branch | Sample-rate/size change: if size changed → realloc + `ABA0` (rate/DSD config, threshold `0x2B10FF`, picks `0xC0` vs `0x42`, compares `table[0x39]`) + delay 2 ms + print `sample rate = %d` (`0x1C521`) + `D608` + delay 2 ms + `D6C0(buf, size, 0)`; then `0x19A0C`, `0x1B940(size, 0x20204A80, 0x10308A9, 0x10000)` (→ `0xD290` DMA setup), `0x1CC00`, `0x16D20(4, …)`. Param == 0 sub-branch gated on `[sp+0x5b]`, which is only ever written 0 (`0xFC4C`, `0x101D6`) — appears unreachable (U-F6). |
| 7 | `0xFE92` | none | Set source bits in `[sp+0x54]`. |
| 8 | `0xFED4` | none | Mute/unmute per channel: `B5C8(channel, bit)` for channels 0/1/2. |
| 9 | `0x1024C` | none | No-op — straight back to the loop head. |
| 10 | `0xFDC8` | **LOW** (`0xFDD6`, r0=1) | Firmware update: print `rx update command!` (`0x1BFE2`); `0x16D20(0, 0)`; USB-update handshake loop (send event 10 to USB queue, delay 100 ms, check reply byte, delay 200 ms, print `now enter usb update` (`0x1C014`), `bl 0x1DE2C(0x20200000)`). Amp off before update. |
| 11 | `0x101FE` | **HIGH** (`0x1020E`, r0=`[sp+4]`=0) then maybe LOW (below) | **Stream start/stop per channel** — see below. |
| 12 | `0x101EE` | none | Set channel-active bit: `[sp+0x60] \|= (1 << [sp+0x44])`. |

**Event 11 in full (`0x101FE–0x1024A`):** sends event `0xB` to the USB queue (`[sp+0x5c]`,
`0x179B8`, r1=`0xB`, r2=`[sp+0x44]`); then `r0 = [sp+4]` (= 0, stored at `0x10206`) →
`bl 0xC4D8` → **IO30 HIGH** (inverted helper, level 0 → HIGH). Then channel bookkeeping on the
active-mask `[sp+0x60]`: if the event's channel bit was set in the mask, clear it; else if the
mask is now 0 (no channels active) → **IO30 LOW** (`0x10234–0x10236`, r0=1) and send event 4 to
the USB queue (`0x1023A–0x10242`).

**IO30 verdict:** IO30 is the amp-path enable (HIGH = amp on). It is LOW at board init, LOW at
detect, LOW again immediately after detect (`0xFCBC`), LOW during every re-init / sample-rate
change / firmware update, and HIGH **only while at least one audio channel is active** (event 11
sets it HIGH; the same event's tail sets it LOW again when the last channel stops). It is never
HIGH at any point before the first audio stream starts.
**Who posts event 11:** the small function `0x108A8(arg)` — `bl 0x179B8([0x20000324], 0xB, arg & 1, 0)`
— i.e. it posts event 11 to the main-task queue with param = arg & 1. It has **no direct `BL`
caller** in the image; it is reachable through a function-pointer word `0x000108A9` stored at file
offsets `0xD98` and `0x1D434`. Which user/USB action invokes it (USB stream start is the strong
candidate, given the channel-bit bookkeeping) was **not** traced — UNVERIFIED (U-F5).
The neighbouring function `0x108D0` is called from the SysTick handler (`0x185C6`), which is a
separate path and does not post event 11.

### §4.4 DMA-stop helper `0xD608` (called before every FlexIO re-init: `0xFE3E`, `0xFE6C`, `0x10172`, `0x1018A`)

PRIMASK-guarded (`mrs r0, PRIMASK` / `cpsid i` / `msr PRIMASK, r0`). Reads SHIFTSDEN
(`0x401B0030`): if 0, returns immediately; if nonzero, zeroes it, prints `audio DMA Stop`
(`0x1C534`), tears down USB endpoint DMA registers (`0x400E8018/1A/1C/1F`, `0x400E9018/1C/38/3C`),
calls `0xA150` and `0xA078(1)`, restores PRIMASK, returns. Its argument (buffer size) is saved
and restored but not otherwise used.

---

## §5. Audio-path start — where playback actually begins

Bounded finding (decoder internals not analysed — the question is boot-to-DAC):

1. **USB ADC thread `0x8F61`** (created `0xFCB0`, after detect): builds a buffer table
   (`0x20200000`, `0x20200400`, `0x20200600`, `0x20200680`, `0x20200A80`, `0x20214A80`; length
   `0x200`; timeout `0xFFFF`/`-1`), creates its worker via `0x18D78`, delays **100 ms** (`0x9054`),
   calls `0xCA60`, then `bl 0x130F8` (**USB audio init**; sole caller `0x9078`). Then its event loop
   (`0x17978` receive, TBH on `[sp+0x30]`, 12 events):
   - USB event 1 (`0x90D4`) = stop: calls `0x12B78`/`0x147A8`, sends **main event 10** to the main
     queue, clears its run flag.
   - USB event 5 (`0x9108`) = reset state (clears `[sp+0x295]`/`[sp+0x290]`/`[sp+0x297]`/`[sp+0x28c]`).
   - USB event 7 (`0x911A`) = sample-rate/format parse: bit depth from `[sp+0x37] & 0x7F`
     (0x10 = 16, 0x18 = 24, 0x20 = 32) → `[sp+0x292]`; rate value `[sp+0x268]`; rate-string pointer
     `[sp+0x270]` (`0x1DE59`/`0x1DE5F`/`0x1DE65`/`0x1DE6B` by range checks) → sends **main event 6**
     (`0x922C`/`0x92BE`/`0x92EE`, with a computed size param).
   - USB event 10 (`0x9234`) = data/buffer handling → sends **main event 12** (`0x9330`/`0x9358`)
     on watermark conditions (counter `[sp+0x290]` vs `[sp+0x24]`, threshold `0x2000`).
   - USB event 12 (`0x9364`) = buffer-pointer setup (`0x20204A80` + `0x2000` slots).
2. **USB DMA setup `0xD290`** (sole `BL` caller `0x1B996`; reached via `0x1B940` from main event 6
   and from the USB-init tree): this is where PCM meets FlexIO. It **clears FLEXEN first**
   (CTRL `&= ~1`, `0xD2E6–0xD2EC`), programs USB endpoint DMA descriptors at `0x400E9000 + idx*0x20`
   with **destination SHIFTBUFBIS0 (`0x401B0280`)** — and, in the large branch (arg0 > `0x2B10FF`),
   a second channel with destination **SHIFTBUFBIS2 (`0x401B0288`)** — sets **SHIFTSDEN = 1**
   (small branch, `0xD462–0xD468`) or **SHIFTSDEN = 5** (large branch, `0xD5DA–0xD5E2`, shifters 0+2),
   then **CTRL |= 1 (FLEXEN) at `0xD5E6–0xD5F2`** and returns 1.
3. **First sample path:** USB isochronous OUT → endpoint DMA → SHIFTBUFBIS0 → shifter 0 (transmit,
   timer-0 clock) → DATA pin 17 (B1_01) → DAC. No CPU copy of PCM into SHIFTBUF exists anywhere in
   the image (verified: the only SHIFTBUF writes outside `0xD6C0`'s prime are the DMA-destination
   pointers in `0xD290`).
4. **Mute/unmute at audio start:** there is **no** mute, unmute, or volume-ramp step on the
   audio-start path. Mute is `0xB5C8` (reg 0x56 for the 9039), called at volume init and on UI mute
   events (main event 8) only. The first sample is gated only by (a) IO30 (amp — HIGH only after
   main event 11) and (b) the DAC's own register state from §2. Volume is already applied (regs
   0x4A/0x4B groups, §4.2) before any audio can flow.
5. **What has to have happened first, in order:** board init → FlexIO init (FLEXEN) → I2C init →
   detect (IO27/IO28 HIGH) → per-DAC register phase → USB ADC thread init (`0x130F8`) → USB host
   enumerates and sends a sample-rate/format event → main event 6 → `0xD608` + `0xD6C0` (arg2=0)
   + `0x1B940` → `0xD290` (SHIFTSDEN set, FLEXEN re-set) → first USB packet → DMA → SHIFTBUF →
   DAC, with IO30 HIGH (main event 11) for the amp to pass it.

**Audio-start verdict: PINNED to the mechanism above, with two UNVERIFIED points (U-F9):** whether
`0xD290`'s DMA is armed before or after the first USB packet arrives, and whether `0x1B940` /
`0x19A0C` reprogram TIMCMP per sample rate (not traced). Bench check: scope the DATA pin (B1_01)
and BCLK from USB plug-in, and read TIMCMP0/1/2 (`0x401B0500/04/08`) after a sample-rate change.

---

## §6. Flagged build divergences (stock vs the build, per the bench facts)

| # | Divergence | Consequence | Severity |
|---|---|---|---|
| D1 | **IO27/IO28 driven LOW** (old docs) instead of HIGH at detect | DAC held off (enable/CHIP_EN low): **no ACK at 0x48, 0x49, or any address, on any bus**. This alone explains the bench symptom. | Fatal |
| D2 | **LPI2C3 muxed onto SD_B1_09/10** (old docs) instead of AD_B1_06/07 | I2C traffic on pads not wired to the DAC (SCL pin 15 / SDA pin 16): **no ACK**, whatever the GPIO levels. Stock: mux `0x401F8114`/`0x401F8118` mode 1, SION 1, daisy 2, pad `0x8B8` (open-drain). | Fatal |
| D3 | **(new) FlexIO init without the FLEXEN set** — e.g. copying the re-init call shape (arg2 = 0) for the boot call, or dropping the CTRL \|= 1 step | Module never enabled: **no BCLK/LRCLK ever**, silence even with a perfectly configured DAC. The boot call must pass the equivalent of arg2 = 1 (or set FLEXEN explicitly). | Fatal if present |
| D4 | **(new) `0xD258` writes silently dropped by the `0xF6F8` gate** — follows from D1, listed separately because it survives a pads-only fix | If the build fixes the pads (D2) but keeps IO27/IO28 LOW, the DAC ACKs the reg-0x40 read, but **every** register write returns 0 with zero bus traffic: reg 0 = 0x80/0x02 never lands, 0x3B/0x3A never written, volume regs never written. DAC stays in reset defaults. | Fatal (masked by D1) |
| D5 | **(new) TIMCMP1 computed differently** — stock uses `heap_buf_ptr / 48000 − 1` (a heap-address-derived value, §3.1 F11) | Wrong timer-1 compare → wrong LRCLK/frame rate (or a compare that changes run-to-run if the heap layout differs). DAC receives the wrong sample rate or no lock. | High |
| D6 | **(new) Skipping the 128-register readback** (or the whole per-DAC phase) | RAM table `0x2000032E` unpopulated → later volume (regs 0x4A/0x4B), mute (reg 0x56) and filter writes patch stale/zero bytes. Audio may flow but volume/mute are broken. | High |
| D7 | **(new) Skipping reg 0 = 0x80, 10 ms, reg 0 = 0x02, 10 ms** | DAC never leaves its reset defaults (the two writes are the only reg-0 writes in the whole detect path). | High |
| D8 | **(new) IO30 behaviour not reproduced** — e.g. left HIGH from boot, or never driven HIGH on stream start | HIGH from boot: amp on during detect/plug transients (pop/click, possible speaker stress). Never HIGH: **silence despite DAC output** (amp off). Stock: LOW until first stream event, HIGH only while a channel is active. | Medium |
| D9 | **(new) Clock-gate order** — GPIO writes before the GPIO1/GPIO2 gates, FlexIO writes before the FlexIO2 gate, GPT1 wait before the GPT1 gate | Writes to a gated peripheral are dead: pins never move / timer never runs, which looks exactly like "DAC never ACKs" (GPIOs) or "wait hangs" (GPT1). Stock: gates first (`0xF108`/`0xF10E`, `0xD6F6`, GPT1 gate at clock init). | Fatal if present |

---

## §7. Build checklist (ordered — "do this, in this order"; no code, values only)

1. **Reset/clocks.** Boot clock tree; enable GPT1 gate (kCLOCK_Gpt1 = `0x114`, CCGR1 CG10) and set
   GPT1 prescaler = IPG_Hz/1,000,000 − 1 so CNT ticks at ~1 MHz (1 count ≈ 1 µs); 1 ms SysTick.
2. **Clock gates for GPIO.** Enable kCLOCK_Gpio1 (`0x11A`, CCGR1 CG13) and kCLOCK_Gpio2 (`0x1E`,
   CCGR0 CG15) **before any GPIO write**.
3. **Pin muxes (board init).** LPI2C3: AD_B1_06 SDA / AD_B1_07 SCL, mode 1, SION 1, daisy 2,
   pad `0x8B8` (open-drain, external pull-ups). LPI2C1 (OLED): SD_B1_04 SCL / SD_B1_05 SDA, mode 2,
   daisy 0, pad `0x8B8`. FlexIO2: B0_12 D12, B0_13 D13, B1_01 D17, B1_02 D18, all mode 4.
   GPIO1_IO27/28/30 (AD_B1_11/12/14) mode 5, pad `0x8`; GPIO2_IO28/29 (B1_12/13) mode 5, pad `0x8`;
   GPIO2_IO27 (B1_11) mode 5 **input**; buttons AD_B0_01/02/03/09/10 + AD_B1_01 mode 5 input,
   pad `0xA008`. **Do not mux anything to LPI2C2.**
4. **GPIO init levels.** Drive all five outputs LOW: IO30 LOW, IO27 LOW, IO28 LOW, GPIO2_IO28 LOW,
   GPIO2_IO29 LOW.
5. **FlexIO2 init (before I2C init).** (a) Enable FlexIO2 clock gate (`0x300`, CCGR3 CG0).
   (b) CTRL = 2 (SWRST), then CTRL = `0x40000000` (DBGE = 1, FLEXEN = 0). (c) SHIFTSDEN = 0,
   SHIFTSIEN = 0. (d) Shifter 0: SHIFTCTL0 = `0x00031102` (transmit, timer 0, pin 17 output),
   SHIFTCFG0 = `0x00000001` (start bit enabled). (e) Timer 0: TIMCTL0 = `0x01C31201` (dual 8-bit
   baud, internal trigger 1, pin 18 output), TIMCFG0 = `0x00000200` (enable on trigger high),
   TIMCMP0 = 0. (f) Timer 1: TIMCTL1 = `0x22030C83` (single 16-bit counter, external trigger 34,
   pin 12 output, pin polarity 1), TIMCFG1 = `0x00000100` (enable on timer-0 enable), TIMCMP1 =
   `buffer_pointer / 48000 − 1` (see note below). (g) Timer 2: TIMCTL2 = `0x01C30D01` (dual 8-bit
   baud, internal trigger 1, pin 13 output), TIMCFG2 = `0x00000200`, TIMCMP2 = `0x3F00`.
   (h) CTRL |= `0x4` (FASTACC). (i) **CTRL |= `0x1` (FLEXEN = 1)** — do not skip this on the boot
   path. (j) SHIFTSTAT = 1 (clear shifter-0 flag); wait for SHIFTSTAT bit 0; SHIFTBUFBIS0 =
   `0xFFFFFFFF`. — *Note on TIMCMP1: stock derives it from the heap buffer address; reproduce the
   value stock produces on the bench (read `0x401B0504` after a stock boot) rather than copying the
   pointer arithmetic blindly — see U-F3.*
6. **I2C init.** Create only idx3 (DAC) at **100,000 Hz** and idx1 (OLED) at **400,000 Hz**.
   No idx2/idx4. No bus traffic in init.
7. **Enable sequence (detect), exact order and delays.** (a) IO30 LOW. (b) IO28 **HIGH**.
   (c) Delay **10 ms**. (d) IO27 **HIGH**. (e) Delay **2 ms**. (f) IO28 HIGH again (redundant, keep
   it). (g) GPT1 wait **10 counts ≈ 10 µs** (µs, not ms). (h) IO27 HIGH again (redundant, keep it).
   (i) Delay **100 ms** (settle). Pin state at first read: IO30 LOW, IO28 HIGH, IO27 HIGH,
   GPIO2_IO28/29 LOW.
8. **First I2C read.** Read DAC reg **0x40**, bus LPI2C3, slave 7-bit **0x48** (8-bit `0x90`). If it
   fails: stop — DAC not found, do not run the register phase.
9. **Identification.** `reg0x40 & 0xFC`: `0x40`→9018, `0x70`→9038, `0xA8`→9038PRO (print only),
   `0xC0`→9118, `0xD0`/`0xD4`→9218, else `(reg & 0x1C)==4`→9028. If ID still 0, read reg **0xE1**:
   `0x50`/`0x52` → **9039 (Q2M)**; `0x63` → 90391 (PRO). If ID still 0, stop (return not-found).
10. **Per-DAC register phase — 9039/90391 only.** (a) Write reg 0 = **0x80** (requires IO27 HIGH).
    (b) Delay **10 ms**. (c) Write reg 0 = **0x02** (requires IO27 HIGH). (d) Delay **10 ms**.
    (e) Read regs **0–127** (128 reads, no delays between them) into the RAM table. (f) If
    `(table[0x3B] & 0xF) != 1`: write reg **0x3B = (table[0x3B] & 0xF0) + 1** (requires IO28 HIGH),
    no delay after. (g) **PRO only:** write reg **0x3A = table[0x3A] | 0x40** (requires IO28 HIGH),
    no delay after. (h) For other DAC IDs use their own phase from §2's table (9118/9218: flash
    tables + 5 ms per write; 9018: readback + patched writes, no delays; 9028: readback + patched
    writes; 9038: `table[0xE] |= 0x80` write + filter-select: reg 0x27 bits → 3, reg 0x2D bit 0 → 1).
11. **Post-detect threads.** Create the USB ADC thread and the LCD thread (order: USB first, LCD
    second, as stock). No I2C traffic from thread creation itself.
12. **IO30 LOW again** immediately after detect (amp stays off).
13. **Volume init.** Mute-bit helper on reg 0x56 (9039, mask `0xFF` for channel 0); map the stored
    volume words (`0xC000` defaults → volume byte `0x41` = 65 via `1 − high_byte`); write volume
    regs **0x4A/0x4C/0x4E/0x50** (channel group 1) and **0x4B/0x4D/0x4F/0x51** (channel group 2)
    with the transformed byte (×2 then +`0x20`/`0x10` per the mute-flag branch — see §4.2);
    post UI event 6 (volume display). All DAC writes here require IO27/IO28 HIGH (gate `0xF6F8`).
14. **Event loop + audio start.** Run the UI event loop; on USB sample-rate/format events, run
    DMA-stop → FlexIO re-init **with arg2 = 0** (no FLEXEN in init) → USB DMA setup: clear FLEXEN,
    program endpoint descriptors with destination SHIFTBUFBIS0 (`0x401B0280`, second channel
    SHIFTBUFBIS2 `0x401B0288` in the large branch), SHIFTSDEN = 1 (or 5), **FLEXEN = 1**. First PCM
    then flows USB → DMA → SHIFTBUF → DATA pin 17. Drive **IO30 HIGH only when a stream/channel
    starts** (event 11), and LOW again when the last channel stops; keep it LOW during every
    re-init, sample-rate change, and firmware update.
15. **Never do:** never mux LPI2C3 to SD_B1_09/10; never drive IO27/IO28 LOW after board init;
    never create LPI2C2; never write a DAC register while IO27/IO28 is LOW (the write will be
    silently dropped); never set FLEXEN = 0 and forget to re-set it on the re-init path.

---

## §8. What could NOT be determined (UNVERIFIED register — each with the exact bench check)

| # | Item | Status | Bench check that settles it |
|---|---|---|---|
| U-F1 | Which timer pin is BCLK vs LRCLK (timer 0/pin 18 vs timer 1/pin 12; timer 2/pin 13 role) | UNVERIFIED — inference from TIMOD/PINSEL only | Scope B0_12, B1_02, B0_13 from reset through USB audio: the pin toggling at the bit rate is BCLK, the one at the frame rate is LRCLK; the third is MCLK or idle. |
| U-F2 | First BCLK edge timing relative to DAC enable (does any clock edge occur before IO27/IO28 rise?) | UNVERIFIED — timers are trigger-gated (TIMENA 1/2), static analysis cannot pin the trigger state | Scope BCLK + IO27 + IO28 + I2C SDA together from reset; note the first BCLK edge vs the first I2C START. |
| U-F3 | TIMCMP1 value at boot (stock: `heap_buf_ptr / 48000 − 1` — heap-address-dependent) | UNVERIFIED — value cannot be computed statically | Via debugger, read FLEXIO2 TIMCMP0/1/2 (`0x401B0500`/`04`/`08`) after a stock boot; repeat across boots to see if it varies. |
| U-F4 | Timer 1 TRGSEL = 34, external trigger source | UNVERIFIED — trigger 34 is not a FlexIO pin | Check the RT1052 RM TRGMUX/FLEXIO trigger table for trigger input 34; or scope pin 12 vs timer-0 activity. |
| U-F5 | Exact trigger that posts main event 11 (IO30 HIGH) — fn `0x108A8` is reached only via function-pointer word `0x000108A9` at file offsets `0xD98` and `0x1D434` | UNVERIFIED — caller chain not traced | Runtime trace of queue sends to the main-task queue (`0x20000324`): note which USB/button action produces event 11; or identify the owner of the table at `0x1D434`. |
| U-F6 | `[sp+0x5b]` sub-branch in main event 6 (param == 0) — written only as 0 (`0xFC4C`, `0x101D6`), never set to 1 anywhere found | UNVERIFIED — may be set via a pointer alias, or the branch is dead | Search all writes to that stack slot's address range; or observe whether event 6 with param 0 ever takes the `0x101D2` path. |
| U-F7 | Writer of `[0x200002D5]` (selects the `+0x20` vs `+0x10` volume offset in `0xB880`) | UNVERIFIED — not traced | Search writers of `0x200002D5`; read it at volume-init time under stock (decides whether boot volume regs get `0xA2` or `0x92`). |
| U-F8 | Meaning of reg 0 = 0x80/0x02, reg 0x3B low-nibble == 1, reg 0x3A bit 6 (PRO) | UNVERIFIED vs the ESS register map (values and order are exact; semantics are not) | ESS ES9039Q2M datasheet register map, regs 0x00/0x3A/0x3B. |
| U-F9 | Whether `0xD290` DMA is armed before/after the first USB packet; whether `0x1B940`/`0x19A0C` reprogram TIMCMP per sample rate | UNVERIFIED — not traced | Scope DATA (B1_01) + BCLK from USB plug-in; read TIMCMP0/1/2 after a sample-rate change. |
| U-F10 | `0xC520` arg-1 branch (filter select) | UNVERIFIED — not traced; 9038-only, not needed for the 9039 | Disassemble `0xC5D6–0xC684` if a 9038 build ever needs it. |
| U-F11 | Purpose of `0x30D0(buf)` in `0xD6C0` (return value discarded) | UNVERIFIED — appears to be a buffer-address-range validation | Trace its return/branches against known RAM ranges; low priority (no observable effect). |
| U-F12 | Alternate shifter config B (idx 2, pin 12, transmit) — branch taken only if flag == 0 or arg2 bit 1 set; no call site passes arg2 ≥ 2 | UNVERIFIED — appears dead | Confirm from the five `0xD6C0` call sites (`0xFC9C` arg2=1, `0xFE56` arg2=1, `0xFE78`/`0x10182`/`0x10194` arg2=0); no bench check needed unless a new call site appears. |
| U-F13 | Exact IPC primitive behind `0x17978`/`0x179B8` (queue send/receive wrappers around `0x18918`/`0x17630`) | UNVERIFIED — event flow is pinned; the FreeRTOS primitive is not | Disassemble `0x18918`/`0x17630` if the build needs an exact IPC match. |

---

## Sources

- `~/workspace/kh-fw/DS03_FIRMWARE.BIN` — stock V9.76E (all addresses are file offsets = loaded addresses, base 0).
- `~/workspace/ds03-dac-power/DS03_DAC_POWER_FINDINGS.md` — prior synthesis (sequence to detect, CHIP_EN, straps, bench checks C1–C11).
- `~/workspace/zephyrproject/modules/hal/nxp/mcux/mcux-sdk/devices/MIMXRT1052/MIMXRT1052.h` — FLEXIO_Type layout
  (CTRL/SHIFTSTAT/SHIFTSIEN/SHIFTSDEN/SHIFTCTL/SHIFTCFG/SHIFTBUF/TIMCTL/TIMCFG/TIMCMP offsets and masks).
- `~/workspace/zephyrproject/modules/hal/nxp/mcux/mcux-sdk/devices/MIMXRT1052/drivers/fsl_clock.h` — clock-gate enum
  (kCLOCK_Gpio1 `0x11A`, kCLOCK_Gpio2 `0x1E`, kCLOCK_Gpt1 `0x114`, kCLOCK_Flexio2 `0x300`).
- `~/workspace/zephyrproject/modules/hal/nxp/mcux/mcux-sdk/drivers/flexio/fsl_flexio.h` — `FLEXIO_SetShifterConfig` /
  `FLEXIO_SetTimerConfig` shapes (matched to `0x5668` / `0x56F0` by their struct-field access patterns).

**Scope reminder:** read-only audit. No firmware was written, modified, built or flashed. Disassembly
artefacts used for this worker live in `/tmp/worker-f/` (ephemeral); this report is the durable record.
