# Worker D — I2S audio pins (DS03 stock firmware forensics)

**Task:** which RT1052 pads carry the I2S audio signals to the ES9039Q2M DAC, and what is each pin's exact function?
**Source image:** `~/workspace/kh-fw/DS03_FIRMWARE.BIN` (stock V9.76E, 122,880 B; file offset = address, base 0).
**Method:** read-only audit. Capstone Thumb-2 disassembly of the `.BIN` directly; register meanings verified against the NXP MCUX SDK headers on disk (`~/workspace/zephyrproject/modules/hal/nxp/mcux/mcux-sdk/`) and the ES9039Q2M datasheet v0.2.3. No firmware was written, built, or flashed.
**Date:** 2026-11-22.

---

## 0. Answer in one table

| RT1052 pad | FlexIO2 signal | PCM (I²S) function | DSD function (rate ≥ 2,826,240) | DAC pin (ES9039Q2M v0.2.3) | Evidence |
|---|---|---|---|---|---|
| GPIO_SD_B0_12 | FLEXIO2_D12 | **LRCLK / WS** (timer 1 output, inverted) | **DSD data, channel 1** (shifter 2 TX, DMA ch0) | Pin 13 **DATA1** = I²S WS in PCM; DSD CH1 in DSD | TIMCTL1 `0x22030C83` PINSEL=12 @ `0xD7E2`; SHIFTCTL2 `0x00030C02` PINSEL=12 @ `0xD828`; DMA TCD ch0 → SHIFTBUFBIS2 `0x401B0288` @ `0xD46C` |
| GPIO_SD_B0_13 | FLEXIO2_D13 | **MCLK** (timer 2 output, FlexIO2 clock / 2) | **MCLK** (same) | Pin 32 **MCLK** (oscillator input) | TIMCTL2 `0x01C30D01` PINSEL=13 @ `0xD8E6`; TIMCMP2=`0x3F00` @ `0xD954` |
| GPIO_SD_B1_01 | FLEXIO2_D17 | **DATA / SD out** (shifter 0 TX, DMA ch1) | **DSD data, channel 2** (shifter 0 TX, DMA ch1) | Pin 14 **DATA2** = I²S DATA in PCM; DSD CH2 in DSD | SHIFTCTL0 `0x00031102` PINSEL=17 @ `0xD75C`; DMA TCD ch1 → SHIFTBUFBIS0 `0x401B0280` @ `0xD36A` |
| GPIO_SD_B1_02 | FLEXIO2_D18 | **BCLK** (timer 0 output, dual 8-bit baud) | **DSD bit clock** (same timer 0) | Pin 12 **DATA_CLK** = I²S BCLK in PCM; DSD clock in DSD | TIMCTL0 `0x01C31201` PINSEL=18 @ `0xD88C`; TIMCMP0=`0x3F07` @ `0xD916` |

Key DAC-side fact (datasheet v0.2.3, Table 11 p.28 / Table 13 p.30): the ES9039Q2M has **no separate LRCK pin and no DATA0 pin**. Its audio port is three pins — DATA_CLK (pin 12), DATA1 (pin 13), DATA2 (pin 14) — and DATA1 changes role with the format: **I²S WS in PCM, DSD CH1 in DSD**; DATA2 is **I²S DATA in PCM, DSD CH2 in DSD**. The four RT1052 pads map 1:1 onto the DAC's four audio inputs (BCLK, WS/DATA1, DATA/DATA2, MCLK).

**MCLK verdict: YES, dedicated MCLK.** Timer 2 on D13 → DAC pin 32. 24.576 MHz at 48/96/192 kHz, 22.5792 MHz at 44.1/88.2/176.4 kHz (see §4 for the full table). Source is the Audio PLL, not SAI.
**DSD verdict: YES, stock firmware drives native DSD** on D12 + D17 with the bit clock on D18, for DSD128/256/512; DSD64 takes the single-data-pin PCM path (§5).
**SAI verdict: FlexIO2 is the only audio path.** No SAI1/2/3 or SPDIF register is ever touched (§6).

---

## 1. Method, sources, and scope

### 1.1 Sources read

- `~/workspace/ds03-dac-power/DS03_DAC_POWER_FINDINGS.md` (855 lines) — prior worker report; its §Q1.4 board-init mux table, §Q3.1 main-task table, §Q3.4 per-DAC register phase, and §Q4 were the starting point. Several of its readings are **corrected** here (see §8).
- `~/workspace/kh-fw/DS03_FIRMWARE.BIN` — disassembled directly with Capstone Thumb-2 (Python venv `/home/hatch/workspace/f-audio-pkf/analysis/venv/bin/python`, Capstone 5.0.7). `~/workspace/ds03-gain/dis_ds03.txt` (139 bytes) is not a disassembly and was not used.
- NXP MCUX SDK headers on disk (used to verify every register field, tuple, and trigger encoding — not taken from memory):
  - `~/workspace/zephyrproject/modules/hal/nxp/mcux/mcux-sdk/devices/MIMXRT1052/MIMXRT1052.h` — CCM, FlexIO, IOMUXC_GPR register/bit definitions.
  - `~/workspace/zephyrproject/modules/hal/nxp/mcux/mcux-sdk/drivers/flexio/fsl_flexio.h` — `FLEXIO_TIMER_TRIGGER_SEL_*` macros, `flexio_timer_enable_condition_t`, `flexio_timer_output_t`, `flexio_timer_mode_t`, shifter start/stop enums.
  - `~/workspace/zephyrproject/modules/hal/nxp/mcux/mcux-sdk/drivers/flexio/i2s/fsl_flexio_i2s.c` — NXP's stock FlexIO I2S master driver, used as the reference configuration.
  - `~/workspace/zephyrproject/modules/hal/nxp/mcux/mcux-sdk/devices/MIMXRT1052/drivers/fsl_clock.h` — `CCM_TUPLE` encoding, `kCLOCK_Flexio2Mux`, `kCLOCK_Sai1/2/3Mux`, Audio PLL clock tuple `0x15`.
- ES9039Q2M datasheet v0.2.3 (fetched 2026-11-22, `https://www.esstech.com/wp-content/uploads/2026/05/ES9039Q2M_Datasheet_v0.2.3.pdf`): Table 1 pin list (pp.11–12), Table 11 PCM pin connections (p.28), Table 12 TDM (p.29), Table 13 DSD pin connections (p.30), Table 14 S/PDIF (p.30), hardware-mode table (pp.24–26), "System Clock and Reset" (p.50, max MCLK 50 MHz).
- IMXRT1050RM Rev. 5 (09/2021), NXP community PDF copy (crawled 2026-05-23; ends at Ch 36, so the FlexIO Ch 49 body was **not** available in that copy — all FlexIO field meanings below are verified against the SDK headers instead, which are generated from the same register definitions).

### 1.2 Scope and limits

- Read-only audit of the stock firmware image. No code was written, no build was run, no flash was attempted.
- Everything below is what the **firmware configures**. What the PCB actually routes (pad → DAC pin continuity) is not in the image and can only be settled on the bench (§9).
- The prior report's board-init mux table (§Q1.4) was taken as verified and not re-derived: GPIO_SD_B0_12 → FLEXIO2_D12 (mux `0x401F816C`, pad `0x401F835C` cfg `0x110B9`), GPIO_SD_B0_13 → FLEXIO2_D13 (mux `0x401F8170`, pad `0x401F8360` cfg `0x110B9`), GPIO_SD_B1_01 → FLEXIO2_D17 (mux `0x401F8180`, pad `0x401F8370` cfg `0x11049`), GPIO_SD_B1_02 → FLEXIO2_D18 (mux `0x401F8184`, pad `0x401F8374` cfg `0x110B9`). All four in FlexIO2 mode (ALT4).

---

## 2. Per-pin function table (detail)

### GPIO_SD_B0_12 → FLEXIO2_D12 → DAC pin 13 (DATA1)

- **PCM:** LRCLK / WS. Driven by **timer 1** (single 16-bit counter, TIMCTL1=`0x22030C83`, PINSEL=12, PINPOL=1 inverted). Timer 1 toggles every 512 FlexIO clocks at 48 kHz → 48 kHz frame clock. See §3.3.
- **DSD (rate ≥ 2,826,240):** DSD data channel 1. Driven by **shifter 2** (transmit, SHIFTCTL2=`0x00030C02`, PINSEL=12, clocked by timer 0), fed by **eDMA channel 0** to SHIFTBUFBIS2 (`0x401B0288`). See §3.2, §3.5.
- **DAC side:** pin 13 DATA1 = I²S WS (PCM, datasheet Table 11 p.28) / DSD CH1 (DSD, Table 13 p.30).
- **L/R assignment in DSD: UNVERIFIED.** D12 carries the first 32-bit word of each 8-byte source unit (DMA ch0 SADDR = buffer base). Whether that word is DSD-left depends on the source file interleave layout and on the DAC's DSD_CH1_SOURCE register (Reg 64[7:5]) setting — see §9, check B-6.

### GPIO_SD_B0_13 → FLEXIO2_D13 → DAC pin 32 (MCLK)

- **PCM and DSD:** MCLK. Driven by **timer 2** (dual 8-bit baud, TIMCTL2=`0x01C30D01`, PINSEL=13, TIMCMP2=`0x3F00`). Output = FlexIO2 clock / 2 = the `0xAAA0` mclk value (24.576 MHz at 48 kHz). See §4.
- **DAC side:** pin 32 MCLK, "Oscillator input" (datasheet Table 1 p.11). Max 50 MHz (p.50).
- **Note:** no shifter is clocked by timer 2 and no DMA touches it; timer 2 is a free-running clock generator whose only job is MCLK.

### GPIO_SD_B1_01 → FLEXIO2_D17 → DAC pin 14 (DATA2)

- **PCM:** DATA / SD out. Driven by **shifter 0** (transmit, SHIFTCTL0=`0x00031102`, PINSEL=17, clocked by timer 0), fed by **eDMA channel 1** to SHIFTBUFBIS0 (`0x401B0280`). See §3.2, §3.5.
- **DSD (rate ≥ 2,826,240):** DSD data channel 2. Same shifter 0, fed by eDMA channel 1 to SHIFTBUFBIS0 with SADDR = buffer base + 4 (the second 32-bit word of each 8-byte unit).
- **DAC side:** pin 14 DATA2 = I²S DATA (PCM, Table 11) / DSD CH2 (DSD, Table 13).
- **L/R assignment in DSD: UNVERIFIED** (same caveat as D12; §9, check B-6).

### GPIO_SD_B1_02 → FLEXIO2_D18 → DAC pin 12 (DATA_CLK)

- **PCM:** BCLK. Driven by **timer 0** (dual 8-bit baud, TIMCTL0=`0x01C31201`, PINSEL=18, TIMCMP0=`0x3F07` at 48 kHz). Output = FlexIO2 clock / 16 = 3.072 MHz at 48 kHz (64×fs, 32-bit stereo). See §3.3.
- **DSD:** DSD bit clock. Same timer 0; TIMCMP0 low byte = mclk/rate − 1 (7 for DSD64 → 2.8224 MHz; 3 for DSD128 → 5.6448 MHz; 3 for DSD256 → 11.2896 MHz; 1 for DSD512 → 22.5792 MHz). See §5.
- **DAC side:** pin 12 DATA_CLK = I²S BCLK (PCM, Table 11) / DSD Clock (DSD, Table 13). "Data is latched on the positive edge of BCLK" (datasheet p.28).

### GPIO_SD_B1_03 → FLEXIO2_D19 — NOT an audio signal

- Read once at `0xD6D0` as a GPIO input (`GPIO2_DR` bit 19, `ubfx #0x13`) and printed as the 4th value of `"flex io init = %d,%d,%d,%d"` (string `0x1C582`, printed at `0xD6EC`). It carries no audio output in this firmware. Its board function (strap / board-ID / DAC-presence) is **UNVERIFIED** — see §9, check B-8.

---

## 3. Full decoded FlexIO2 register configuration

Function `0xD6C0` (FlexIO2/audio init). FlexIO2 base `0x401B0000`. Register offsets (SDK `MIMXRT1052.h`, FLEXIO_Type — verified):
CTRL `+0x08`, SHIFTSTAT `+0x10`, SHIFTEIEN `+0x20`, SHIFTSDEN `+0x30`, SHIFTCTLn `+0x80+4n`, SHIFTCFGn `+0x100+4n`, SHIFTBUFn `+0x200+4n`, SHIFTBUFBISn `+0x280+4n`, TIMCTLn `+0x400+4n`, TIMCFGn `+0x480+4n`, TIMCMPn `+0x500+4n`.

Helpers (identified from their bit operations — they are the NXP SDK helpers):
- `0x5668` = FLEXIO_SetShifterConfig (writes SHIFTCFG `+0x100+4n`, then SHIFTCTL `+0x80+4n`).
- `0x56F0` = FLEXIO_SetTimerConfig (writes TIMCFG `+0x480+4n`, TIMCMP `+0x500+4n`, TIMCTL `+0x400+4n`).

### 3.1 Entry sequence (`0xD6C0`–`0xD720`)

| Address | Operation | Meaning |
|---|---|---|
| `0xD6C0` | entry; args (r0=mclk, r1=rate, r2=mode) | Called from main task `0xFC9C` (mclk=24,576,000, rate=48,000, mode=1), from `0xFE56` (mode 1), and from `0xFE78`, `0x10182`, `0x10194` (mode 0, after `bl 0xD608` stop). |
| `0xD6D0` | read GPIO2_DR bit 19 (B1_03) | Input strap read; printed, not used for audio. |
| `0xD6EC` | print `"flex io init = %d,%d,%d,%d"` (`0x1C582`) via `0x18E44` | Logs (mclk, rate, mode, B1_03). |
| `0xD6F2` | `bl 0x30D0(mclk)` | Set-audio-clock (Audio PLL + FlexIO2 mux/dividers); return ignored. See §7. |
| `0xD6FA` | `bl 0x3F48(0x300)` | Enable FlexIO2 clock gate (CCGR3 CG0). SDK `fsl_clock.h`: `kCLOCK_Flexio2 = (3U<<8) \| CCM_CCGR3_CG0_SHIFT`. |
| `0xD6FE`–`0xD70C` | CTRL = 2, then CTRL = `0x40000000` | CTRL=2 is SWRST (bit 1); `0x40000000` is DBGE (bit 30). FLEXEN (bit 0) is **not** set yet. |
| `0xD70E`–`0xD720` | `[0x401B0030]` (SHIFTSDEN) = 0; `[0x401B0020]` (SHIFTEIEN) = 0 | DMA and interrupt enables cleared. |

### 3.2 Shifters

**Shifter 0 — TX data, unconditional** (configured via `0x5668` at `0xD75C`, config at sp+`0x94`):

| Field | Value | Meaning |
|---|---|---|
| TIMSEL | 0 | Clocked by timer 0 (BCLK) |
| TIMPOL | 0 | Shift on timer 0 output (not inverted) |
| PINCFG | 3 | Pin configured as output |
| PINSEL | 17 | FLEXIO2_D17 = GPIO_SD_B1_01 |
| PINPOL | 0 | Data pin not inverted |
| SMOD | 2 | Transmit mode |
| PWIDTH | 0 | 1 bit per shift (serial) |
| INSRC | 0 | Input from pin (n/a for TX; standard) |
| SSTOP | 0 | Shifter stop bit disabled |
| SSTART | 1 | Start bit disabled, transmitter loads data on first shift (SDK `kFLEXIO_ShifterStartBitDisabledLoadDataOnShift`) |

Result: **SHIFTCTL0 = `0x00031102`, SHIFTCFG0 = `0x00000001`.**
This is exactly NXP's stock FlexIO I2S TX shifter (`fsl_flexio_i2s.c` lines 130–150: timerSelect=bclkTimerIndex, pinSelect=txPinIndex, pinConfig=output, shifterMode=transmit, shifterStart=LoadDataOnShift in master mode).

**Shifter 2 — TX data, DSD path only** (configured via `0x5668` at `0xD828`, config at sp+`0x5C`; taken only when rate ≥ `0x2B1100` = 2,826,240 **or** arg3 bit 1 set):

Identical to shifter 0 except PINSEL=12.
Result: **SHIFTCTL2 = `0x00030C02`, SHIFTCFG2 = `0x00000001`.** Pin = FLEXIO2_D12 = GPIO_SD_B0_12.

Paths A and B are mutually exclusive (branch structure re-verified at `0xD760`–`0xD82E`): flag [sp+`0x93`] = (rate < `0x2B1100`); if flag≠0 **and** arg3 bit 1 == 0 → path A (timer 1, LRCLK); else → path B (shifter 2, DSD data). In DSD mode timer 1 is **not** configured — there is no LRCLK output, because DSD has no word select.

Shifters 1 and 3 are never configured (their SHIFTCTL/SHIFTCFG are never written).

### 3.3 Timers

Field layout (SDK `MIMXRT1052.h`, verified): TIMCTL — TIMOD [1:0], PINPOL bit 7, PINSEL [12:8], PINCFG [17:16], TRGSRC bit 22, TRGPOL bit 23, TRGSEL [29:24]. TIMCFG — TSTART bit 1, TSTOP [5:4], TIMENA [10:8], TIMDIS [14:12], TIMRST [18:16], TIMDEC [21:20], TIMOUT [23:22].

Trigger encodings (SDK `fsl_flexio.h`, verified — **these correct the earlier readings**):
- `FLEXIO_TIMER_TRIGGER_SEL_PININPUT(x) = (x) << 1` — external pin trigger for pin x has TRGSEL = 2x.
- `FLEXIO_TIMER_TRIGGER_SEL_SHIFTnSTAT(x) = ((x) << 2) | 1` — internal shifter-flag trigger for shifter x has TRGSEL = 4x+1.
- `FLEXIO_TIMER_TRIGGER_SEL_TIMn(x) = ((x) << 2) | 3` — internal timer-flag trigger for timer x has TRGSEL = 4x+3.

**Timer 0 — BCLK** (configured via `0x56F0` at `0xD88C`, config at sp+`0x40`):

| Field | Value | Meaning |
|---|---|---|
| TRGSEL | 1 | `SHIFTnSTAT(0)` — shifter 0 status flag (internal) |
| TRGPOL | 1 | Trigger active-low |
| TRGSRC | 1 | Internal trigger |
| PINCFG | 3 | Pin configured as output |
| PINSEL | 18 | FLEXIO2_D18 = GPIO_SD_B1_02 = BCLK |
| PINPOL | 0 | BCLK pin not inverted |
| TIMOD | 1 | Dual 8-bit baud/bit mode |
| TIMDEC | 0 | Decrement on FlexIO clock, shift clock = timer output |
| TIMOUT | 0 | Logic one when enabled, not affected by reset |
| TIMRST | 0 | Never reset |
| TIMDIS | 0 | Never disabled |
| TIMENA | 2 | Enabled on trigger high |
| TSTOP | 0 | Stop bit disabled |
| TSTART | 1 | Start bit enabled |

Result: **TIMCTL0 = `0x01C31201`, TIMCFG0 = `0x00000202`.**
This is exactly NXP's stock FlexIO I2S-master BCLK timer (`fsl_flexio_i2s.c` lines 200–217: triggerSelect=SHIFTnSTAT(txShifterIndex), triggerPolarity=ActiveLow, triggerSource=Internal, timerMode=Dual8BitBaudBit, timerEnable=OnTriggerHigh, timerStart=Enabled). The BCLK timer runs while the TX shifter has data (its status flag, active-low, enables the timer) — by design the clocks pause if the TX shifter underruns.

**Timer 1 — LRCLK / WS (PCM path only)** (configured via `0x56F0` at `0xD7E2`, config at sp+`0x74`):

| Field | Value | Meaning |
|---|---|---|
| TRGSEL | `0x22` = 34 | `PININPUT(17)` — FlexIO2 pin 17 (D17, the TX data pin), external trigger |
| TRGPOL | 0 | Trigger active-high |
| TRGSRC | 0 | External trigger |
| PINCFG | 3 | Pin configured as output |
| PINSEL | 12 | FLEXIO2_D12 = GPIO_SD_B0_12 = LRCLK/WS |
| PINPOL | 1 | **WS pin inverted** |
| TIMOD | 3 | Single 16-bit counter mode |
| TIMDEC | 0 | Decrement on FlexIO clock, shift clock = timer output |
| TIMOUT | 0 | Logic one when enabled, not affected by reset |
| TIMRST | 0 | Never reset |
| TIMDIS | 0 | Never disabled |
| TIMENA | 1 | **Enabled on previous timer (timer 0) enable** |
| TSTOP | 0 | Stop bit disabled |
| TSTART | 0 | Start bit disabled |

Result: **TIMCTL1 = `0x22030C83`, TIMCFG1 = `0x00000100`.**
This is NXP's stock FlexIO I2S-master frame-sync timer (`fsl_flexio_i2s.c` lines 163–180: triggerSelect=PININPUT(txPinIndex), triggerSource=External, timerMode=Single16Bit, timerEnable=OnPrevTimerEnable, timerStart=Disabled). The trigger (TX data pin) is not used for any enable/disable/reset condition here — it is the SDK's convention; the timer counts FlexIO clocks directly (TIMDEC=0) and toggles WS every TIMCMP1+1 clocks, gated only by timer 0 being enabled.

**WS polarity / L-R phase (decoded, UNVERIFIED on bench):** TIMOUT=0 means the timer output is logic **one** when enabled; PINPOL=1 inverts the pin, so D12 is **LOW** during the first half-frame. In standard I²S, WS low = left channel, and the first word the DMA primes is the left sample — so the decoded polarity gives left-first, as standard. Whether the DAC's channel-mapping registers (TDM_CHx_CONFIG, Reg 64–65) or the buffer layout alter this is UNVERIFIED (§9, check B-5).

**Timer 2 — MCLK** (configured via `0x56F0` at `0xD8E6`, config at sp+`0x24`):

| Field | Value | Meaning |
|---|---|---|
| TRGSEL | 1 | `SHIFTnSTAT(0)` — shifter 0 status flag (internal) |
| TRGPOL | 1 | Trigger active-low |
| TRGSRC | 1 | Internal trigger |
| PINCFG | 3 | Pin configured as output |
| PINSEL | 13 | FLEXIO2_D13 = GPIO_SD_B0_13 = MCLK |
| PINPOL | 0 | MCLK pin not inverted |
| TIMOD | 1 | Dual 8-bit baud/bit mode |
| TIMDEC | 0 | Decrement on FlexIO clock |
| TIMOUT | 0 | Logic one when enabled |
| TIMRST | 0 | Never reset |
| TIMDIS | 0 | Never disabled |
| TIMENA | 2 | Enabled on trigger high |
| TSTOP | 0 | Stop bit disabled |
| TSTART | 0 | Start bit disabled |

Result: **TIMCTL2 = `0x01C30D01`, TIMCFG2 = `0x00000200`, TIMCMP2 = `0x3F00`** (direct write at `0xD954`–`0xD960`).

Timer 2 is a free-running clock generator (no shifter is clocked by it). Its trigger/enable config is the same as timer 0's, so — like BCLK — it is gated by the TX shifter's data availability by design. Whether D13 is bit-continuous or has micro-pauses at DMA buffer boundaries is **UNVERIFIED** (§9, check B-4).

### 3.4 Timer compare values (TIMCMP) — rate-dependent

Computed in the tail of `0xD6C0` from mclk and rate (`0xD8F0`–`0xD934`):

- **PCM path (flag=1):** TIMCMP1 (`0x504`) = mclk/rate − 1; TIMCMP0 (`0x500`) = ((mclk/rate)>>6 − 1) | `0x3F00`.
- **DSD path (flag=0):** TIMCMP0 = ((mclk/rate − 1) | `0x3F00`) & 0xFFFF. TIMCMP1 is not set (timer 1 is unconfigured in DSD mode).

Values (FlexIO2 clock F = 2 × mclk in all cases; see §7):

| Rate | mclk | TIMCMP1 (LRCLK) | TIMCMP0 (BCLK/DSD clk) | BCLK | LRCLK | MCLK (D13) |
|---|---|---|---|---|---|---|
| 44,100 | 22,579,200 | 511 (`0x1FF`) | `0x3F07` | 2.8224 MHz | 44.1 kHz | 22.5792 MHz |
| 48,000 | 24,576,000 | 511 (`0x1FF`) | `0x3F07` | 3.072 MHz | 48 kHz | 24.576 MHz |
| 88,200 | 22,579,200 | 255 | `0x3F03` | 5.6448 MHz | 88.2 kHz | 22.5792 MHz |
| 96,000 | 24,576,000 | 255 | `0x3F03` | 6.144 MHz | 96 kHz | 24.576 MHz |
| 176,400 | 22,579,200 | 127 | `0x3F01` | 11.2896 MHz | 176.4 kHz | 22.5792 MHz |
| 192,000 | 24,576,000 | 127 | `0x3F01` | 12.288 MHz | 192 kHz | 24.576 MHz |
| 352,800 | 45,158,400 | 127 | `0x3F01` | 22.5792 MHz | 352.8 kHz | 45.1584 MHz |
| 384,000 | 49,152,000 | 127 | `0x3F01` | 24.576 MHz | 384 kHz | 49.152 MHz |
| 705,600 | 90,316,800 | 127 | `0x3F01` | 45.1584 MHz | 705.6 kHz | 90.3168 MHz |
| 768,000 | 98,304,000 | 127 | `0x3F01` | 49.152 MHz | 768 kHz | 98.304 MHz |
| DSD64 (2,822,400) | 22,579,200 | — (no LRCLK) | `0x3F07` | 2.8224 MHz | — | 22.5792 MHz |
| DSD128 (5,644,800) | 22,579,200 | — | `0x3F03` | 5.6448 MHz | — | 22.5792 MHz |
| DSD256 (11,289,600) | 45,158,400 | — | `0x3F03` | 11.2896 MHz | — | 45.1584 MHz |
| DSD512 (22,579,200) | 45,158,400 | — | `0x3F01` | 22.5792 MHz | — | 45.1584 MHz |

How the numbers work: BCLK = F / (2 × (TIMCMP0_low + 1)); at 48 kHz, F = 49.152 MHz, TIMCMP0_low = 7 → 49.152/16 = 3.072 MHz = 64×fs. LRCLK toggles every TIMCMP1+1 FlexIO clocks → period 2×(TIMCMP1+1) clocks → 49.152 MHz / 1024 = 48 kHz. The upper TIMCMP byte `0x3F` = 63 is the frame length (64 bits/frame) for the dual 8-bit baud timers. The 768 kHz / 705.6 kHz rows are computed from the firmware's formulas, not observed — see the 768 kHz MCLK caveat in §4.

### 3.5 Tail, priming, and stop (`0xD962`–`0xD9F4`, `0xD608`)

- `0xD962`–`0xD96E`: CTRL |= 4 (FASTACC, bit 2).
- If arg3 (mode) bit 0 set (mode 1): CTRL |= 1 (FLEXEN, bit 0) at `0xD97C`.
  - If flag=1 (PCM): SHIFTSTAT (`0x10`) = 1; poll SHIFTSTAT bit 0; write SHIFTBUFBIS0 (`0x280`) = `0xFFFFFFFF` (prime shifter 0 with all-ones) at `0xD994`–`0xD9BC`.
  - If flag=0 (DSD): SHIFTSTAT = 5; poll & 5; SHIFTBUF2 (`0x208`) = `0x55555555` and SHIFTBUF0 (`0x200`) = `0x55555555` (prime both shifters with alternating bits) at `0xD9C0`–`0xD9F4`.
- If arg3 bit 0 = 0 (mode 0): CTRL |= 1 and the priming are **skipped** entirely — the FlexIO is configured but not enabled; the DMA start (`0xD290`) sets FLEXEN later (`0xD5E6`).
- Stop function `0xD608`: reads `[0x401B0030]` (SHIFTSDEN); if nonzero, prints `'audio DMA Stop'` (string `0x1C534`) and stops eDMA ch1 (CERQ=1 at `0x400E801A`, TCD0/1 CSR=0, DLASTSGA=0, CINT=1, CDNE=1, CEEI=`0x40`).

### 3.6 DMA data path (`0xD290`, called only from `0x1B940` at `0x1B996`)

Args: arg0 = sample rate, arg1 = source buffer, arg2 = byte count, arg3 = flags. Proceeds only if arg1 bit 1 == 0 and arg2 bit 1 == 0; then `cpsid i`, FLEXIO2 CTRL &= ~1 (FLEXEN=0), DMAMUX word at `0x400EC004` |= `0x80000001` &= ~`0x7E`; writes globals `[0x200002F0]`=0, `[0x200002EC]`=`0xDA01`, `[0x200002E8]`=arg3.

- **PCM path** (rate ≤ 2,826,239; `0xD36A`–`0xD46A`): eDMA TCD ch1: DADDR=`0x401B0280` (SHIFTBUFBIS0), SADDR=arg1, ATTR `0x0202` (32-bit/32-bit), NBYTES=4, SOFF=4, DOFF=0, SLAST=−arg2, CITER=BITER=arg2>>2, CSR=6; SERQ=1; SHIFTSDEN=1. Confirms shifter 0 (DATA on D17) is the audio data shifter, fed by DMA to its bit-swapped buffer.
- **DSD path** (rate > 2,826,239; `0xD46C`–`0xD5E4`): TWO TCDs — ch1 → SHIFTBUFBIS0 (`0x401B0280`, D17), SADDR=arg1+4; ch0 → SHIFTBUFBIS2 (`0x401B0288`, D12), SADDR=arg1; both ATTR `0x0202`, NBYTES=4, SOFF=8, DOFF=0, SLAST=−arg2, CITER=BITER=arg2>>3, CSR=6. SERQ=1 then SERQ=0; SHIFTSDEN=5 (shifters 0+2). The 8-byte source unit is split: bytes [0:4] → D12, bytes [4:8] → D17 — stereo DSD, one data line per channel, sharing the bit clock on D18.
- Then `0xD5E6`: CTRL |= 1 (FLEXEN); returns 1.

### 3.7 Relationship to NXP's stock driver

The PCM configuration is NXP's stock FlexIO I2S master driver (`fsl_flexio_i2s.c`, `FLEXIO_I2S_TxConfig`, master mode) field-for-field: TX shifter 0 on timer 0, BCLK timer 0 (dual 8-bit baud, trigger = TX shifter flag, active-low, enable-on-trigger-high, start bit enabled), frame-sync timer 1 (single 16-bit, trigger = TX pin, external, enable-on-previous-timer, start bit disabled). The DS03 firmware adds two things the stock driver does not have: **timer 2 (MCLK generator on D13)** and **shifter 2 + dual DMA (native DSD on D12)**.

---

## 4. MCLK verdict — YES, dedicated MCLK on GPIO_SD_B0_13 (FLEXIO2_D13)

### 4.1 The MCLK source

- **Pad:** GPIO_SD_B0_13 → FLEXIO2_D13 → DAC pin 32 (MCLK).
- **Generator:** FlexIO2 **timer 2**, dual 8-bit baud mode, TIMCMP2=`0x3F00` (low byte 0 → divide by 1; output toggles every FlexIO clock → F/2). No shifter is clocked by timer 2; it is a dedicated clock output.
- **Clock source:** the FlexIO2 clock root, which `0x30D0` sets to **the Audio PLL** (CSCMR2 FLEXIO2_CLK_SEL = 0; SDK `fsl_clock.h` CLOCK_ROOT_SOURCE table, FLEXIO2 row: SEL 0 = Audio PLL). See §7. **Not** SAI MCLK, **not** a CCM clock output, **not** USB1 PLL (the boot-time SEL=3 is transient — see §7).
- **Frequency:** MCLK on D13 = FlexIO2 clock / 2 = the `0xAAA0` mclk value for the current rate:

| Sample rate | Audio PLL | FlexIO2 clock | MCLK on D13 | = ×fs |
|---|---|---|---|---|
| 44,100 / 88,200 / 176,400 | 722.5344 MHz | 45.1584 MHz | **22.5792 MHz** | 512× |
| 48,000 / 96,000 / 192,000 | 786.432 MHz | 49.152 MHz | **24.576 MHz** | 512× |
| 352,800 | 722.5344 MHz | 90.3168 MHz | **45.1584 MHz** | 128× |
| 384,000 | 786.432 MHz | 98.304 MHz | **49.152 MHz** | 128× |
| 705,600 | 722.5344 MHz | 180.6336 MHz | **90.3168 MHz** | 128× |
| 768,000 | 786.432 MHz | 196.608 MHz | **98.304 MHz** | 128× |
| DSD64 / DSD128 | 722.5344 MHz | 45.1584 MHz | **22.5792 MHz** | — |
| DSD256 / DSD512 | 722.5344 MHz | 90.3168 MHz | **45.1584 MHz** | — |

### 4.2 Reconciliation with the DAC's clocking requirements

Datasheet v0.2.3, p.50: max MCLK 50 MHz. Hardware modes (pp.24–26): I²S Slave SYNC MCLK/1 (HW mode 8) requires 64×FS ≤ MCLK ≤ 49.152 MHz; DSD Slave SYNC MCLK/1 (HW modes 24–25) requires 64×FS ≤ MCLK ≤ 45.1584 MHz; ACG (automatic clock gearing) gears MCLK down to ≥128×FS (SYNC) / ≥2×DSDCLK (DSD). The firmware's MCLKs fit: 24.576/22.5792 MHz for ≤192 kHz PCM and DSD64/128, 45.1584 MHz for DSD256/512 (= the HW-mode-24/25 limit exactly), 49.152 MHz for 384 kHz (= the HW-mode-8 limit exactly). The DAC is therefore clocked as an I²S/DSD slave with a real MCLK — **not** BCLK-only slave mode, and the ESS internal PLL (if used) has a proper reference.

**768 kHz / 705.6 kHz caveat (UNVERIFIED):** the firmware's formulas give MCLK = 98.304 MHz (768 kHz) and 90.3168 MHz (705.6 kHz), which **exceed the datasheet's 50 MHz absolute max MCLK**. Either the DAC is configured (software mode / ACG) to divide MCLK, or 705.6/768 kHz is never actually driven in practice (the USB max-rate path may cap it), or the rate-change path never reaches these rows. Bench check B-7 (§9).

### 4.3 The SAI MCLK3_SEL writes — checked, and NOT the DAC MCLK

- Boot clock function `0x3298` writes IOMUXC_GPR1 fields via the 2-bit-field helper `0x6938` (confirmed: `0x6938` reads [base+4] = GPR1 `0x400AC004`, clears bits [bit+1:bit], ORs (value & 3) << bit; GPR base `0x400AC000` per SDK `MIMXRT1052.h:26081`).
- Calls at `0x397C`–`0x39A4` write bits **6, 8, 10** (SAI1/2/3_MCLK3_SEL per SDK `MIMXRT1052.h:24044–24062`) with value **[sp+`0x10`] = 0** (set at `0x3880`–`0x3882`: `movs r2,#0; str r2,[sp,#0x10]`). So SAI1_MCLK3_SEL = SAI2_MCLK3_SEL = SAI3_MCLK3_SEL = 0 (SAI MCLK sourced from the CCM SAI clock root).
- The first/last calls in that sequence write two further GPR1 2-bit fields (bit positions not fully resolved in this pass) also with value 0.
- **These settings are inert:** no SAI peripheral register is ever touched and no SAI MCLK pin is driven (§6). `0x30D0`'s tail also clears IOMUXC_GPR1 bit 20 (SAI2_MCLK_DIR, `0x3272`–`0x3280`), i.e. SAI2 MCLK is an **input**, not driven. The DAC MCLK comes from the FlexIO2 timer, not from any SAI MCLK output.

---

## 5. DSD verdict — YES, stock firmware drives native DSD

### 5.1 Evidence (five independent lines)

1. **`0xD6C0` path B** (rate ≥ 2,826,240): configures shifter 2 as a second TX data shifter on D12 instead of the LRCLK timer (§3.2). In DSD mode timer 1 is not configured — no word select, as DSD requires.
2. **`0xD290` DSD path** (rate > 2,826,239): dual DMA to shifters 0+2 (D17+D12), 8-byte units split L/R across the two data lines (§3.6).
3. **Wrapper `0x1B940`** (sole caller of `0xD290`, at `0x1B996`; its own sole caller is the rate-change path at `0x101B4`): classifies rates > 768,000 as DSD — 2,822,400 → 64, 5,644,800 → 128, 11,289,600 → 256, anything else → 512 — and writes a struct at OCRAM `0x2021FF74` with [0]=rate (clamped to 22,577,152 for DSD), [4]=DSD code, [6]=1, [8]=`0x56363541` ("A56V" magic).
4. **`0xAAA0`** returns MCLKs for all four DSD rates (DSD64/128 → 22,579,200; DSD256/512 → 45,158,400; §7).
5. **UI strings** at `0x1C251`–`0x1C269`: `"DSD512\0DSD64\0DSD256\0DSD128\0"` (no direct code reference found by 32-bit-word or movw/movt scans — referenced via a table/index; immaterial to the verdict).
6. **`0x30D0`** recognises the DSD MCLKs (22,579,200 and 45,158,400) and programs the matching Audio PLL family (§7).

### 5.2 DSD pin mapping

| RT1052 pad | DSD function | DAC pin |
|---|---|---|
| GPIO_SD_B1_02 (D18) | DSD bit clock (timer 0) | Pin 12 DATA_CLK = DSD Clock |
| GPIO_SD_B0_12 (D12) | DSD data channel 1 (shifter 2, DMA ch0, SADDR = buffer base) | Pin 13 DATA1 = DSD CH1 |
| GPIO_SD_B1_01 (D17) | DSD data channel 2 (shifter 0, DMA ch1, SADDR = buffer base + 4) | Pin 14 DATA2 = DSD CH2 |
| GPIO_SD_B0_13 (D13) | MCLK (timer 2) | Pin 32 MCLK |

Datasheet Table 13 (p.30): "DSD format requires a DSD clock, and each data channel requires its own independent DSD data line." Default: DATA_CLK = DSD Clock, DATA1 = DSD CH1, DATA2 = DSD CH2. The DAC's DSD channels are routable via Reg 64[7:5] DSD_CH1_SOURCE / Reg 65[7:5] DSD_CH2_SOURCE (pins choosable from DATA1, DATA2, or GPIO inputs) — whether the firmware remaps them is **UNVERIFIED** (§9, check B-6).

### 5.3 DSD64 split — single data pin

DSD64 (2,822,400) is **below** the 2,826,240 threshold, so it takes the **PCM path** (shifter 0 / D17 only, 32-bit words) — i.e. DSD64 is carried as DoP-like 32-bit words on the single DATA pin, while DSD128/256/512 use the dual-data-line path. This split is inferred from the threshold; bench confirmation is an open item (§9, check B-6). The datasheet supports DoP up to DoP512 (24-bit, 1.4112 MHz PCM) and native DSD64–DSD1024 (p.27).

### 5.4 DSD clocking check

Timer 0 TIMCMP0 low byte = mclk/rate − 1 → DSD64: 7 → BCLK = 45.1584/16 = 2.8224 MHz; DSD128: 3 → 5.6448 MHz; DSD256: 3 (F=90.3168 MHz) → 11.2896 MHz; DSD512: 1 → 22.5792 MHz. All match the DSD rates exactly. MCLKs (22.5792 MHz for DSD64/128, 45.1584 MHz for DSD256/512) fit the datasheet's HW DSD Slave SYNC modes 24–25 (MCLK ≤ 45.1584 MHz).

---

## 6. SAI / SPDIF / other audio paths verdict — FlexIO2 is the only audio path

- **SAI1 (`0x40280000`), SAI2 (`0x40290000`), SAI3 (`0x402A0000`), SPDIF (`0x402B0000`): zero references anywhere in the image** (raw movw/movt scan + 32-bit word scan of the whole 122,880 B). No SAI/SPDIF register is ever written or read.
- The only `0x402Axxxx` base present is `0x402A8000` = **FlexSPI1** (external-flash controller), used by functions `0x6170` (FlexSPI init/config), `0xDAB0`, `0x5930`, `0x5970`, `0x5948`; string evidence `'instance < ARRAY_SIZE(s_flexspiBases)'` + `'../../Device/MIMXRT1052/drivers/fsl_flexspi.c'` at `0x1BDB8`/`0x1BDF6`; the only `0x402A8000` 32-bit word in the image is at `0x1BAD8` (literal pool). FlexSPI1 base `0x402A8000` confirmed against the RM memory map.
- SAI clocks **are** programmed in the boot clock function (SAI1/2/3_CLK_SEL=0 → PLL3 PFD2; PRED /4, PODF /2) and GPR1 SAI MCLK3_SEL bits 6/8/10 are written (= 0, §4.3) — but no SAI peripheral register is ever touched and no SAI MCLK pin is driven, so these settings are **inert**.
- No `'mclk'` / `'i2s'` / `'flexio'` strings in the image (except `'flex io init'`).
- **Conclusion:** FlexIO2 (plus eDMA) is the sole audio path to the DAC. There is no SAI, SPDIF, or second audio peripheral feeding the ES9039Q2M.

---

## 7. Clock-rate path — how BCLK / LRCLK / MCLK switch with sample rate

### 7.1 Rate → MCLK table (`0xAAA0`)

`0xAAA0` is a sample-rate → master-clock table (compiled switch via perfect-hash muls/ror), **not** malloc. It also prints a format string at `0x10001C1C9` with (rate, mclk). Emulated 2026-11-22:

| Rate | mclk returned | = ×fs |
|---|---|---|
| 48,000 / 96,000 / 192,000 | 24,576,000 | 512× |
| 384,000 | 49,152,000 | 128× |
| 768,000 | 98,304,000 | 128× |
| 44,100 / 88,200 / 176,400 | 22,579,200 | 512× |
| 352,800 | 45,158,400 | 128× |
| 705,600 | 90,316,800 | 128× |
| DSD64 (2,822,400) | 22,579,200 | — |
| DSD128 (5,644,800) | 22,579,200 | — |
| DSD256 (11,289,600) | 45,158,400 | — |
| DSD512 (22,579,200) | 45,158,400 | — |

Logic: mclk = max(rate×4, 22,579,200) for rates ≤ 22,579,199; DSD512 → rate×2.

### 7.2 Main task and rate-change path

- **Main task `0xFC82`–`0xFC9C`:** `bl 0xF100` (board init) at `0xFC82`; r0 = `0xBB80` = 48,000 at `0xFC86`; `bl 0xAAA0` at `0xFC8E` → 24,576,000; `bl 0xD6C0(mclk=24576000, rate=48000, mode=1)` at `0xFC9C`. There is **no** 48,000-byte heap alloc. Arg0 of `0xD6C0` is the MCLK frequency, not a buffer pointer.
- **Rate-change path `0x10146`:** new rate from [sp+`0x44`] → `0xAAA0` → [sp+`0x4C`] (mclk); `bl 0xABA0` at `0x10156` (USB-state function, see §8); delay 2 ms (`0x188A0`); print `'USB ADC max sample rate = %d'` (string `0x1C521` at `0x10164`); `bl 0xD608` at `0x10172` (stop); delay 2 ms; `bl 0xD6C0(mclk, rate, 0)` at `0x10182` (mode 0 — configured, not enabled); `bl 0x19A0C` at `0x1019A`; then `bl 0x1B940(rate, 0x20204A80, 0x10000, 0x100008A9)` at `0x101B4` (DMA start wrapper); `bl 0x1CC00` at `0x101B8`. The equal-rate branch at `0x10188` also re-inits via `0xD608` + `0xD6C0(mode 0)`.
- Rate is stored in [sp+`0x50`] (rate) and [sp+`0x4C`] (mclk) in the main task and rate-change path. **BCLK, LRCLK, and MCLK all scale with the sample rate** on every `0xD6C0` call: the Audio PLL family switches (48k vs 44.1k) and the FlexIO2 PRED/PODF dividers are recomputed (§7.3), and the TIMCMP values are recomputed from mclk/rate (§3.4).

### 7.3 Set-audio-clock (`0x30D0`) and the Audio PLL

Function starts at `0x30D0` (`push {r7, lr}`). Called from inside `0xD6C0` at `0xD6F2` with r0=mclk; its return (1 = did setup, 0 = unrecognized mclk) is ignored by `0xD6C0`.

- It first checks (three perfect-hash tests at `0x30D6`–`0x312C`) whether mclk is recognized; if the current Audio PLL frequency (via `CLOCK_GetFreq(0x15)` = kCLOCK_AudioPllClk at `0x4218`) already matches the family (786,432,000 or 722,534,400), it skips reprogramming; otherwise it selects the config by hash2 (`ror(mclk × 0xD3BE25F1, 2)` vs `0x17C70` = 97,392; < → `0x10001B654`, else `0x10001B664`) and calls `CLOCK_InitAudioPll` (`0x4C10`). It prints `'audio clk = %d => %d'` (string `0x1C56B`) via `0x18E44` at `0x31FE`.
- It then **always** sets **FLEXIO2_CLK_SEL = 0** (`0x51D0` at `0x320E`), i.e. Audio PLL per the SDK table.
- It computes (PLL_freq / mclk) >> 1: if ≥ 8, Flexio2PreDiv = 7 (/8) and Flexio2Div = ((ratio/2)>>3) − 1; if < 8, Flexio2PreDiv = ratio/2 − 1 and Flexio2Div = 0 (/1).
- It clears IOMUXC_GPR1 bit 20 (SAI2_MCLK_DIR) at `0x3272`–`0x3280` and returns 1.

**Audio PLL configs (`.rodata`):**
- `0x1B654`: loopDivider=30, postDivider=1, numerator=1056, denominator=10000, src=0 → 24 MHz × (30 + 1056/10000) = **722.5344 MHz** (44.1k family).
- `0x1B664`: loopDivider=32, postDivider=1, numerator=7680, denominator=10000, src=0 → 24 MHz × (32 + 0.768) = **786.432 MHz** (48k family).
- Hash verification (Python, 2026-11-22): 22,579,200 → 722.5344 MHz; 24,576,000 → 786.432 MHz; 45,158,400 → 722.5344 MHz; 49,152,000 → 786.432 MHz; 98,304,000 → 786.432 MHz; 90,316,800 → 722.5344 MHz. All recognised.

**Resulting FlexIO2 clock (after audio init):** Audio PLL / 16 in all standard cases — **49.152 MHz** (48k family) or **45.1584 MHz** (44.1k family); for DSD256/512 the divider split is PRED /8, PODF /1 (total /8 from 722.5344 MHz → 90.3168 MHz). In every case the FlexIO2 clock = **2 × mclk**.

**Boot-time transient:** boot clock function `0x3298` sets Flexio2PreDiv=1 (/2) at `0x3716`, Flexio2Div=7 (/8) at `0x3724`, **Flexio2Mux=3 at `0x3732`** → 480 MHz / 2 / 8 = **30 MHz**, SEL=3 (USB1 PLL per SDK). This is overwritten by `0x30D0` (SEL=0, Audio PLL) on the first `0xD6C0` call, before any audio is output. It also sets SAI1/2/3_CLK_SEL=0 (PLL3 PFD2), SAI PRED /4 + PODF /2, PERIPH_CLK_SEL=1, PERIPH_CLK2_SEL=1, PERIPH_CLK2_PODF=1 (/2), AHB_PODF=0 (/1), IPG_PODF=3 (/4), ARM_PODF=1 (/2), SEMC_PODF=7 (/8), CCOSR/CLPCR/CGPR writes, and clears IOMUXC_GPR5 bits 28/29 (VREF_1M_CLK_GPT1/GPT2 — unrelated to audio).

**FlexIO2_CLK_SEL=0 discrepancy (noted, not blocking):** the SDK `fsl_clock.h` CLOCK_ROOT_SOURCE table (FLEXIO2 row: {AudioPll, Usb1PllPfd2, VideoPll, Usb1Pll}) says SEL=0 is the Audio PLL; the IMXRT1050RM Rev. 5 CSCMR2 field text lists SEL=3 as pll3_sw_clk and swaps Audio/Video for SEL=0/2. The SDK reading is trusted because the firmware programs the Audio PLL and then selects SEL=0, and the resulting timer math (48 kHz LRCLK, 64-bit frames) is exact under the Audio-PLL reading.

### 7.4 Generic CCM tuple helpers

- `0x5140` = CLOCK_SetMux, `0x5020` = CLOCK_SetDiv, `0x51D0` and `0x50B0` = identical tuple read-modify-write helpers (three copies of the same code; functional distinction immaterial). Tuple encoding (SDK `CCM_TUPLE`): reg offset in low byte, shift in bits [12:8], mask in bits [25:13], busy-shift in bits [31:26] (`0x20` = no busy wait). Key tuples: Flexio2Mux `0x80007320` (CSCMR2 [20:19]), Flexio2PreDiv `0x8000E928` (CS1CDR [11:9]), Flexio2Div `0x8000F928` (CS1CDR [27:25]).
- CCM register map (SDK `MIMXRT1052.h`, verified): CBCDR `0x400FC014`, CBCMR `0x400FC018`, CSCMR1 `0x400FC01C`, CSCMR2 `0x400FC020`, CSCDR1 `0x400FC024`, CS1CDR `0x400FC028`, CS2CDR `0x400FC02C`, CDCDR `0x400FC030`, CLPCR `0x400FC054`, CCOSR `0x400FC060`, CGPR `0x400FC064`, CCGR0 `0x400FC068`, CCGR3 `0x400FC074`.

---

## 8. Corrections to the prior report (`DS03_DAC_POWER_FINDINGS.md`)

These correct readings in the prior report that this pass re-derived and found wrong. The prior report's DAC-power, DAC-I²C, and board-init conclusions are not affected.

1. **`0xAAA0` is NOT malloc.** It is the sample-rate → master-clock table (§7.1). The main task does not allocate a 48,000-byte heap buffer.
2. **Main-task args are (mclk, rate, mode), not (buf, 48000, 1).** `0xD6C0` arg0 is the MCLK frequency (24,576,000 at 48 kHz), arg1 is the sample rate, arg2 is the mode (1 = enable + prime, 0 = configure only).
3. **`0x30D0` IS the set-audio-clock function** (Audio PLL + FlexIO2 mux/dividers), called from `0xD6C0` at `0xD6F2`. `0xABA0` is **not** the audio-clock setter — it reads `[0x200002DC]`, compares against `0x9039` and `0x90000391`, and calls `0xD258`: a USB-state function, called only from the rate-change path at `0x10156`.
4. **CCM map:** CSCMR1 is at `0x400FC01C` and CSCMR2 at `0x400FC020`; `0x400FC014` is CBCDR, not CSCMR1.
5. **CTRL bit 0 = FLEXEN; `0x40000000` = DBGE (bit 30), not FLEXEN.** `0xD6C0` writes CTRL=2 (SWRST), then CTRL=`0x40000000` (DBGE), and sets FLEXEN only at the tail (`0xD97C`) and in DMA start (`0xD5E6`).
6. **FlexIO `+0x30` = SHIFTSDEN** (not a reserved register). DMA start writes 1 (PCM) or 5 (DSD); `0xD608` reads it as the "DMA running" flag.
7. **Timer 0/2 TRGSEL=1 is NOT shifter 1.** The trigger encoding is `SHIFTnSTAT(x) = (x<<2)|1`, so TRGSEL=1 is **shifter 0's** status flag — the TX shifter, which is configured. There is no unconfigured-shifter trigger puzzle.
8. **Timer 1 TRGSEL=`0x22`=34 is NOT pin 18 (BCLK).** The external-pin trigger encoding is `PININPUT(x) = x<<1`, so TRGSEL=34 is **pin 17 (D17, the TX data pin)** — exactly as NXP's stock I2S-master frame-sync timer does. The "16+pin" reading was wrong.
9. **Timer 1 TIMENA=1 is NOT "enabled on trigger high".** It is "enabled on previous timer (timer 0) enable" (SDK `kFLEXIO_TimerEnableOnPrevTimerEnable`). Timer 0/2 TIMENA=2 is "enabled on trigger high" (not "trigger high and pin high" — that is TIMENA=3).
10. **Getter `0x4420` is the PERIPH-clock getter, not FlexIO** (it reads CBCDR/CBCMR). The FlexIO clock is programmed via the generic tuple-RMW helpers, not via that getter.
11. **GPR1 SAI MCLK3_SEL values: 0.** Written via helper `0x6938` at `0x397C`–`0x39A4` with value [sp+`0x10`] = 0 (§4.3). (The prior report noted the writes but not the value.)
12. **DSD64 takes the PCM (single-data-pin) path**, not the dual-data-line path — it is below the 2,826,240 threshold (§5.3).

---

## 9. NOT determinable from the firmware image — exact bench check for each

| # | What is NOT determinable | Why | Exact bench check that settles it |
|---|---|---|---|
| B-1 | **PCB continuity: does each RT1052 pad actually reach the DAC pin in §2?** (e.g. is D12 really wired to DAC pin 13, D17 to pin 14, D13 to pin 32, D18 to pin 12?) | The image configures the pads; it cannot prove the PCB routes them to those DAC pins. A swapped DATA1/DATA2 route would still "work" in PCM (channels swapped) and would be silent in the firmware. | Power off, multimeter continuity (beep mode) from each RT1052 pad to the ES9039Q2M pin: SD_B0_12→pin 13, SD_B0_13→pin 32, SD_B1_01→pin 14, SD_B1_02→pin 12. |
| B-2 | **Is there a continuous MCLK on D13, or does timer 2 pause when the TX shifter empties?** | Timer 2's enable is gated by the shifter-0 status flag (TIMENA=2, trigger = shifter-0 flag, active-low) — by design it pauses on TX underrun. The image cannot show how often that happens in steady playback. | Scope GPIO_SD_B0_13 while playing 48 kHz PCM: expect a continuous 24.576 MHz square wave. Any gaps/phase jumps at DMA buffer boundaries show the gating. |
| B-3 | **Are BCLK (D18) and LRCLK (D12) bit-exact at the DAC?** (BCLK 3.072 MHz, LRCLK 48 kHz, 64 bits/frame at 48 kHz) | The timer model (F=49.152 MHz, TIMCMP values) is derived from the firmware's formulas; the FlexIO2 clock and the baud-mode divider semantics were not observed. | Scope D18 + D12 together at 48 kHz PCM: BCLK 3.072 MHz, LRCLK 48 kHz, 32 BCLKs per WS half, WS falling edge aligned to the first bit of the left word. Repeat at 44.1 kHz (BCLK 2.8224 MHz) and 192 kHz (BCLK 12.288 MHz). |
| B-4 | **Is timer 2's D13 output a continuous 24.576 MHz clock or a 64-cycle burst?** | TIMCMP2=`0x3F00` (upper byte 63 = 64 bits/frame) is the baud-mode frame length; the image cannot show whether the output pin toggles continuously or only during a frame. | Scope D13 alone at 48 kHz PCM over several milliseconds: count edges — continuous 24.576 MHz = 24,576 edges/ms; a 64-cycle burst per frame = 64 edges per 20.8 µs frame with silence between. |
| B-5 | **L/R phase: does the first DMA word land in the left channel?** | Decoded polarity (TIMOUT=0 → output one when enabled; PINPOL=1 → pin LOW in the first half-frame) says left-first, but the DAC's TDM_CHx_CONFIG registers (Reg 64–65) or the buffer layout could swap it. | Play a file with signal in the left channel only (right silent). Check which DAC output (L or R) carries signal. If swapped, the DAC channel-map registers or the buffer order is the cause. |
| B-6 | **DSD left/right assignment and DSD64 path.** Which of D12/D17 is DSD-left? Is DSD64 really DoP on the single DATA pin? Does native DSD actually play? | Depends on the source-file interleave layout and on the DAC's DSD_CH1_SOURCE / DSD_CH2_SOURCE registers (Reg 64[7:5] / 65[7:5]) — neither is in the FlexIO config. | (a) Play a DSD128 file with left-only content; check which output carries it (D12 vs D17). (b) Play a DSD64 file; scope D12 (expect no DSD data — only the LRCLK timer would be absent and D17 carries 32-bit DoP words) vs D17. (c) Read back DAC Reg 64/65 over I²C after DSD playback to see the DSD source mapping. |
| B-7 | **768 kHz / 705.6 kHz MCLK.** Firmware formulas give 98.304 MHz (768 kHz) / 90.3168 MHz (705.6 kHz), above the DAC's 50 MHz absolute max MCLK. Is the DAC configured to divide MCLK, or are these rates never driven? | The image gives the formulas, not the DAC's register configuration at those rates (the per-DAC register phase in the prior report §Q3.4 was not re-derived here for 705.6/768 kHz). | Play a 768 kHz file; scope D13 (expect 98.304 MHz if the formula holds) and read back the DAC's clock/ACG registers over I²C (Reg 1 SYS MODE CONFIG, ACG settings) to see whether MCLK is divided. If the player refuses 768 kHz, the rate-change path caps it. |
| B-8 | **GPIO_SD_B1_03 (FLEXIO2_D19) board function.** | Firmware reads it once as a GPIO input and prints it; the image gives no hint what the strap means. | With the player powered, measure the voltage on SD_B1_03 (high/low?) and check whether it changes with DAC presence, board revision, or headphone insertion. Compare against the `"flex io init"` log's 4th value. |
| B-9 | **FlexIO2_CLK_SEL=0 = Audio PLL vs Video PLL.** | SDK table says Audio PLL; RM Rev. 5 CSCMR2 field text swaps Audio/Video for SEL=0/2. Firmware behaviour (Audio PLL programmed, then SEL=0, exact timer math) supports the SDK reading, but the RM text is the only conflicting source. | Scope D13 at 48 kHz: 24.576 MHz proves Audio PLL (786.432/16/2). A Video-PLL source would give a different (non-audio) frequency. This is the same measurement as B-3/B-4 and settles it. |
| B-10 | **`0x1B940` struct[0] clamp constant 22,577,152 vs DSD512's 22,579,200** (differs by 2,048). Intentional or a firmware quirk? | The constant is in the image (`0x1B9A4`); its purpose is not. It is stored to OCRAM `0x2021FF74`[0] and used as the "rate" for DSD playback. | Play DSD512 and read OCRAM `0x2021FF74` (via a debugger or the firmware's own log, if any) to see whether the stored rate affects the DSD512 BCLK (should be 22.5792 MHz either way; the 2,048 difference is 0.009% and likely immaterial). |
| B-11 | **`0x1B940` arg3 = `0x100008A9`** (from the rate-change path `0x101A8`–`0x101B0`). Meaning undecoded; stored to `[0x200002E8]` and used as a nonzero flag in `0xD290`. | No string or comment identifies it. | Trace the value's origin in the rate-change path (which function builds `0x100008A9`?) — a firmware-reading task, not a bench task. Low priority: it only gates "flags ≠ 0" behaviour in `0xD290` (`0xA078(1)`, `0xA248(1)`, `0xA398(1,0)`). |
| B-12 | **DMAMUX 32-bit word-access mapping** (e.g. `[0x400EC004]` |= `0x80000001`, `[0x400EC000]` |= `0x80000041` then BIC `0x3E`). | 32-bit accesses over byte-wide CHCFG registers; exact channel/source mapping not fully resolved. | Immaterial to the pin assignment (the TCDs themselves prove which shifter each DMA channel feeds). No bench check needed; a register-level read of DMAMUX after DMA start would settle it if ever required. |
| B-13 | **First/last GPR1 field writes in the `0x6938` sequence** (bit positions of the calls at `0x397C` and `0x39AE`). | Both write value 0 to GPR1 2-bit fields; the exact bit positions were not resolved in this pass. | Moot for audio (SAI is unused). A disassembly read of the enclosing function's r2 setup before `0x3970` would settle it; no bench check needed. |
| B-14 | **Whether the DAC is in hardware mode or software (I²C) mode, and its exact input-format register settings** (INPUT_SEL, DSD_CHx_SOURCE, TDM_CHx_CONFIG, ACG). | The FlexIO config fixes the signals; the DAC's interpretation of them is set by its I²C registers (prior report §Q3.4) or by its HW-mode strapping (pins 15/16/19/20) — not by FlexIO. | Read back DAC registers 1, 57, 64, 65 over I²C after playback starts, and check the HW-mode strap pins (SCL/SDA/HW1/HW0, ADDR1/HW2, ADDR0/MUTE_CTRL) on the PCB. |

---

## 10. Evidence index (addresses in `DS03_FIRMWARE.BIN`, file offset = address)

| Item | Address(es) |
|---|---|
| Board init (muxes four pins to FlexIO2 ALT4) | `0xF100` (see prior report §Q1.4) |
| FlexIO2/audio init | `0xD6C0` |
| Main task: `bl 0xF100`, r0=48000, `bl 0xAAA0`, `bl 0xD6C0` | `0xFC82`, `0xFC86`, `0xFC8E`, `0xFC9C` |
| `"flex io init = %d,%d,%d,%d"` string / print | `0x1C582` / `0xD6EC` |
| GPIO2_DR bit 19 (B1_03) read | `0xD6D0` |
| Set-audio-clock | `0x30D0` (called at `0xD6F2`) |
| FlexIO2 clock gate (`0x3F48(0x300)`) | `0xD6FA` |
| CTRL SWRST / DBGE | `0xD6FE`–`0xD70C` |
| SHIFTSDEN=0 / SHIFTEIEN=0 | `0xD70E`–`0xD720` |
| Shifter 0 config (`0x5668`) | `0xD75C` (SHIFTCTL0=`0x00031102`, SHIFTCFG0=1) |
| Timer 1 config (`0x56F0`, PCM path) | `0xD7E2` (TIMCTL1=`0x22030C83`, TIMCFG1=`0x00000100`) |
| Shifter 2 config (`0x5668`, DSD path) | `0xD828` (SHIFTCTL2=`0x00030C02`, SHIFTCFG2=1) |
| Timer 0 config (`0x56F0`) | `0xD88C` (TIMCTL0=`0x01C31201`, TIMCFG0=`0x00000202`) |
| Timer 2 config (`0x56F0`) | `0xD8E6` (TIMCTL2=`0x01C30D01`, TIMCFG2=`0x00000200`) |
| TIMCMP2=`0x3F00` direct write | `0xD954`–`0xD960` |
| TIMCMP1 = mclk/rate − 1; TIMCMP0 = ((mclk/rate)>>6 − 1)\|`0x3F00` | `0xD900`–`0xD934` |
| CTRL \|= FASTACC; CTRL \|= FLEXEN; PCM prime (`0xFFFFFFFF` to SHIFTBUFBIS0); DSD prime (`0x55555555` to SHIFTBUF0/2) | `0xD962`–`0xD9F4` |
| FlexIO/DMA stop | `0xD608` (`'audio DMA Stop'` string `0x1C534`) |
| Audio DMA start | `0xD290` (PCM TCD `0xD36A`; DSD TCDs `0xD46C`; FLEXEN at `0xD5E6`) |
| DMA start wrapper (DSD classification) | `0x1B940` (called at `0x101B4`; calls `0xD290` at `0x1B996`) |
| Rate → MCLK table | `0xAAA0` (format string `0x10001C1C9`) |
| Rate-change path | `0x10146`–`0x101B8` (`'USB ADC max sample rate = %d'` string `0x1C521`) |
| USB-state function (not audio-clock) | `0xABA0` (called at `0x10156`) |
| Audio PLL configs | `0x1B654` (722.5344 MHz), `0x1B664` (786.432 MHz) |
| `'audio clk = %d => %d'` string / print | `0x1C56B` / `0x31FE` |
| Boot clock function (FlexIO2 mux/div, SAI clocks, GPR1 writes) | `0x3298` (Flexio2PreDiv `0x3716`, Flexio2Div `0x3724`, Flexio2Mux `0x3732`, GPR1 helper calls `0x397C`–`0x39A4`) |
| GPR1 2-bit-field helper | `0x6938` |
| DSD UI strings | `0x1C251`–`0x1C269` (`"DSD512\0DSD64\0DSD256\0DSD128\0"`) |
| `0xD6C0` other callers | `0xFE56` (mode 1), `0xFE78`, `0x10182`, `0x10194` (mode 0) |
| SAI/SPDIF absence | No `0x40280000` / `0x40290000` / `0x402A0000` / `0x402B0000` reference in the image (movw/movt + 32-bit-word scans) |
| FlexSPI1 (`0x402A8000`) — the only `0x402Axxxx` base | Literal pool `0x1BAD8`; functions `0x6170`, `0xDAB0`, `0x5930`, `0x5970`, `0x5948`; strings `0x1BDB8`/`0x1BDF6` |

---

## 11. Standing caveats

- **Inferences are marked UNVERIFIED where they depend on hardware the image cannot see** (PCB routing, DAC register state, actual clock waveforms). The firmware-side decodes (register values, timer math, DMA targets) are exact from the image; the bench checks in §9 are what turn them into hardware facts.
- **Timer-rate model:** BCLK = F/(2×(TIMCMP0_low+1)), LRCLK = F/(2×(TIMCMP1+1)), MCLK = F/2, with F = Audio PLL / 16 (or /8 for DSD256/512). This is consistent with every rate in the `0xAAA0` table and with the DAC's clocking limits, but it is a model of the FlexIO baud-mode semantics, not a measurement — scope checks B-3/B-4 settle it.
- **"FlexIO2 clock = Audio PLL / 16"** rests on the SDK's CSCMR2 FLEXIO2_CLK_SEL table (SEL=0 = Audio PLL) against the RM Rev. 5 field text, which swaps Audio/Video for SEL=0/2 (§7.3). The firmware's behaviour and the exact timer math support the SDK reading.
