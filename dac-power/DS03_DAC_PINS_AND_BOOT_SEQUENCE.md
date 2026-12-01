# How many RT1052 pins go to the DAC, and the exact boot-to-DAC sequence (stock V9.76E)

**Source:** `~/workspace/kh-fw/DS03_FIRMWARE.BIN` (stock V9.76E, 122,880 B; file offset = address, base 0).
**Builds on:** `~/workspace/ds03-dac-power/DS03_DAC_POWER_FINDINGS.md` (855 lines, prior round — DAC power/enable verdict, detect trace, bench checks C1–C11, UNVERIFIED register U1–U13). That report's power, I2C, and board-init conclusions stand unless corrected below.
**Method:** read-only disassembly (Capstone Thumb-2 + GNU objdump cross-checks, `BL` censuses, MOVW/MOVT and literal-pool scans), verified against the NXP MCUX SDK headers on disk and ESS ES9039Q2M datasheet v0.2.3. No firmware written, modified, built or flashed.
**Worker reports:** [worker-d-i2s.md](sandbox://workspace/ds03-dac-power/worker-d-i2s.md) (I2S/FlexIO decode), [worker-e-pins.md](sandbox://workspace/ds03-dac-power/worker-e-pins.md) (32-pin inventory), [worker-f-boot.md](sandbox://workspace/ds03-dac-power/worker-f-boot.md) (boot timeline + checklist). Three workers, each read independently; where they disagree, the reconciliation is in §1 below and the winning reading is used throughout.

## Verdict (one paragraph)

**7 signal pins run from the RT1052 to the ES9039Q2M — 6 proven by firmware, 1 inferred (the enable).** Two are I2C (AD_B1_06 SDA / AD_B1_07 SCL, LPI2C3, 100 kHz, slave 0x48). Four are FlexIO2 audio (B0_12 → DATA1/WS, B0_13 → MCLK, B1_01 → DATA2/DATA, B1_02 → DATA_CLK/BCLK) — the DAC's whole audio port, including a dedicated MCLK from FlexIO timer 2 (24.576 MHz at 48 kHz, 22.5792 MHz at 44.1 kHz, sourced from the Audio PLL) and native DSD on two data lines. The seventh is the enable: GPIO1_IO27 or GPIO1_IO28 (IO27 ranked first for CHIP_EN), driven HIGH before the first I2C read. The other 26 DAC pins are power, ground, straps, analog outputs to the ES9603Q amps, or DAC GPIO1–8 status lines the firmware never touches. The boot sequence is: reset → clock/GPT1 init → main task → board init (all five GPIOs LOW) → FlexIO2 fully configured and FLEXEN set **before any I2C traffic** → I2C init → detect (IO30 LOW, IO28 HIGH, IO27 HIGH, delays 10 ms / 2 ms / ~10 µs / 100 ms, first read reg 0x40) → per-DAC register phase (reg 0 = 0x80, 10 ms, reg 0 = 0x02, 10 ms, 128-register readback, conditional 0x3B write) → USB ADC + LCD threads → IO30 LOW again → volume init → UI event loop, with audio starting only when the USB DMA is armed and IO30 goes HIGH on the stream-start event.

## HEADLINE PIN COUNT

**6 pins proven by firmware + 17 pins inferred (strong evidence, not firmware-proven) + 10 pins needing bench continuity = 33 pins (32 QFN + exposed pad 33).**

| class | count | pins |
|---|---|---|
| PROVEN — firmware instruction(s) + SDK macro byte-match pin the RT1052 pad and its function | 6 | 12 DATA_CLK (B1_02), 13 DATA1 (B0_12), 14 DATA2 (B1_01), 15 SCL (AD_B1_07), 16 SDA (AD_B1_06), 32 MCLK (B0_13) |
| INFERRED — strong firmware+datasheet evidence, PCB net unconfirmed | 17 | 1, 8, 10, 31 (3.3 V rails); 2, 3, 6, 7 (analog outs → ES9603Q amp); 9 (DVDD internal 1.2 V); 17 (RT1 → GND); 18 (CHIP_EN → IO27/IO28); 19, 20 (ADDR → GND); 21, 22 (DAC GPIO1/2 status outputs, no RT1052 reader); 29 (MODE → GND); 33 (exposed pad → GND) |
| NEEDS BENCH — firmware says nothing about the net | 10 | 4, 5, 11, 30 (ground-plane ties — near-certain by design, still unproven); 23, 24, 25, 26, 27, 28 (DAC GPIO3–8 wiring) |

Honest split: **7 signal pins to the RT1052 (6 proven + 1 inferred enable)** + **26 strapped / power / ground / analog / status pins (17 inferred, 10 needing bench)**. Note the enable counts once even though two GPIOs are candidates — only one of IO27/IO28 is CHIP_EN (or both tie to pin 18); the other may be a rail enable or a redundant enable. IO30 (GPIO1_IO30) is **not** a DAC pin — it is the amp-path enable, counted separately in §5. Board init muxes exactly 21 pads; of those, the DAC accounts for 2 (I2C) + 4 (FlexIO2) + 2 (IO27/IO28 enable candidates) = 8 pads, plus IO30 (amp) = 9; the other 12 are OLED I2C (2), buttons (6), GPIO2_IO27 input (1), GPIO2_IO28/29 amp outputs (2), GPIO2_IO19 input (1).

## §1. Reconciliation — where this round corrected earlier readings (read first)

The three workers disagreed in four places. Each was settled by the deeper verification, not by vote. The winning reading is used everywhere below; the losing reading is listed here so nobody re-opens it.

### R1. `0xD6C0` arguments and `0xAAA0` — worker D wins over worker F
Worker F read the main-task call as "heap alloc 48,000 B (`0xAAA0`); `bl 0xD6C0(buf, 48000, 1)`" and TIMCMP1 as `heap_buf_ptr / 48000 − 1`. Worker D proves by emulation that **`0xAAA0` is the sample-rate → master-clock table, not malloc** (compiled switch via perfect-hash muls/ror; returns 24,576,000 for 48,000), and the call is **`0xD6C0(mclk, rate, mode)`** — arg0 = MCLK frequency (24,576,000 at 48 kHz), arg1 = sample rate, arg2 = mode (1 = enable + prime, 0 = configure only). Consequences: **TIMCMP1 = mclk/rate − 1** (511 at 48 kHz), not a heap-address-derived value — worker F's divergence D5 and UNVERIFIED items U-F3 are **resolved, not open**; and **`0x30D0` is the set-audio-clock function** (Audio PLL + FlexIO2 mux/dividers), not the buffer-address validation worker F guessed — U-F11 is **resolved**. Worker F's `0xABA0` reading is also corrected by D: `0xABA0` is a USB-state function (called only from the rate-change path at `0x10156`), not the audio-clock setter.

### R2. FlexIO pin roles — worker D wins over worker F's inference
Worker F left the timer-pin assignment as an inference (U-F1: "timer 0 = BCLK, timer 1 = LRCLK, timer 2 = spare or MCLK — UNVERIFIED"). Worker D decoded it fully from the register values: **timer 0 = BCLK (pin 18), timer 1 = LRCLK/WS (pin 12), timer 2 = MCLK (pin 13)**. D also corrects F's trigger readings: TRGSEL=1 is **shifter 0's** status flag (`SHIFTnSTAT(x) = (x<<2)|1`), not shifter 1; TRGSEL=`0x22`=34 is **PININPUT(17)** — pin 17, the TX data pin (`PININPUT(x) = x<<1`) — not pin 18 BCLK; timer 1 TIMENA=1 is "enabled on previous timer (timer 0) enable", not "on trigger high". U-F1 and U-F4 are **resolved**.

### R3. The 4th FlexIO2 pad — worker D resolves worker E's open item E5
Worker E left the 4th FlexIO2 pad's DAC destination open (E5) and kept DAC pin 32 (MCLK) in "needs bench". Worker D proves **B0_13/FLEXIO2_D13 is MCLK → DAC pin 32** (timer 2, TIMCTL2=`0x01C30D01`, TIMCMP2=`0x3F00`, FlexIO2 clock / 2). The proven count is therefore **6, not 5**, and pin 32 moves out of "needs bench". What still needs bench is only the PCB net (continuity D13 → pin 32, check B-1).

### R4. SD_B1_09/10 are FlexSPI, not reset-default — worker E corrects the prior report
Pin-init fn `0x3A08` (sole caller `0x1036E`, inside clock init `0x10368`, runs at boot before the main task) muxes SD_B1_06–11 mode 1 as FlexSPI-A flash pins (SD_B1_09 = FLEXSPI_A_DATA1, SD_B1_10 = FLEXSPI_A_DATA2; SDK `fsl_iomuxc.h` byte-match) and AD_B0_12/13 mode 2 as LPUART1 TX/RX. So the prior report's bench check **C6 expectation ("SD_B1_09/10 mux = reset default") is wrong** — expect mux `0x01`, pad `0xB9` under stock. The stuck-low SD_B1_10 is a live FlexSPI DATA2 line, not an unmuxed pin and not an I2C fact. The LPI2C2 verdict is unchanged (LPI2C2_SDA on SD_B1_10 is mode 3, daisy `0x401F84D8` — never selected; LPI2C2 remains provably unused).

### R5. Minor corrections carried forward
- CTRL `0x40000000` is **DBGE** (bit 30), not DOZEN (bit 31 = `0x80000000`) — workers D and F agree; the prior report's shorthand is corrected.
- FlexIO `+0x30` is **SHIFTSDEN** (DMA enable), not a reserved register — DMA start writes 1 (PCM) or 5 (DSD).
- CCM map: CSCMR1 `0x400FC01C`, CSCMR2 `0x400FC020`; `0x400FC014` is CBCDR, not CSCMR1.
- GPR1 SAI MCLK3_SEL bits 6/8/10 are written with value **0** (worker D) — inert, since no SAI peripheral is ever touched.
- Worker F's "alternate shifter config B appears dead" (U-F12) is resolved by D: shifter 2 **is** configured on the DSD path (rate ≥ 2,826,240 or arg2 bit 1) — it is the DSD second data shifter, not dead code.
- DSD64 takes the **PCM (single-data-pin) path**, not the dual-data-line path — it is below the 2,826,240 threshold (worker D §5.3).

## §2. Full 32-pin table (DAC pin → name → RT1052 pad/function → evidence → confidence)

Datasheet authority: ESS ES9039Q2M v0.2.3, Table 1 (pp. 11–12). "PROVEN" = firmware instruction(s) at a stated address + SDK macro byte-match. "INFERRED" = firmware behaviour + datasheet logic force the conclusion, but the physical PCB net is unmeasured. "BENCH" = firmware cannot speak to the net at all.

| DAC pin | Name | RT1052 pad / function | Evidence | Confidence |
|---|---|---|---|---|
| 1 | AVCC_DAC1 | — (3.3 V rail, no RT1052 pin) | No PMIC/DCDC/GPIO3/4/5 access anywhere in image (§5). Rail must be powered for the DAC to answer I2C at all; ESS power-up order puts AVCC_DAC1/2 after AVDD/VCCA, before CHIP_EN (datasheet p. 51). Whether it comes straight from USB 3.3 V or through an IO28-driven load switch is a PCB question. | INFERRED — 3.3 V, source UNVERIFIED |
| 2 | DAC1B | — (analog out, ch1 −) → ES9603Q amp input | No firmware can touch an analog pin. DS03 architecture is one ES9039Q2M + dual ES9603Q amps (Omar-verified; Head-Fi review); the differential outputs have no other consumer on this board. | INFERRED — needs continuity to amp |
| 3 | DAC1 | — (analog out, ch1 +) → ES9603Q amp input | As pin 2. | INFERRED — needs continuity to amp |
| 4 | AGND_DAC1 | — (ground) → common ground plane | Firmware cannot prove any ground tie. Only sensible reading: ground plane with pins 5/11/30/33. | BENCH (near-certain by design) |
| 5 | AGND_DAC2 | — (ground) → common ground plane | As pin 4. | BENCH (near-certain by design) |
| 6 | DAC2B | — (analog out, ch2 −) → ES9603Q amp input | As pin 2. | INFERRED — needs continuity to amp |
| 7 | DAC2 | — (analog out, ch2 +) → ES9603Q amp input | As pin 2. | INFERRED — needs continuity to amp |
| 8 | AVCC_DAC2 | — (3.3 V rail, no RT1052 pin) | As pin 1. | INFERRED — 3.3 V, source UNVERIFIED |
| 9 | DVDD | — (1.2 V, internal regulator OUTPUT, not a supply input) | Datasheet Table 1: "Digital Supply, 1.2 V (Internally Supplied)", 1 µF cap to ground. Nothing to connect to the RT1052; firmware has no role. Bench: expect ~1.2 V when the DAC is up (C2 bonus check). | INFERRED — internal, no net |
| 10 | AVDD | — (3.3 V rail, no RT1052 pin) | As pin 1. ESS order: AVDD first (~200 µs before VCCA). | INFERRED — 3.3 V, source UNVERIFIED |
| 11 | GND | — (ground) → common ground plane | As pin 4. | BENCH (near-certain by design) |
| 12 | DATA_CLK | **GPIO_SD_B1_02 → FLEXIO2_D18 → BCLK (PCM) / DSD bit clock** | Board init muxes B1_02 mode 4 (mux `0x401F8184`, pad `0x401F8374` cfg `0x110B9`, call `0xF306`); SDK macro `IOMUXC_GPIO_B1_02_FLEXIO2_D18` byte-match. Timer 0 TIMCTL0=`0x01C31201` PINSEL=18 @ `0xD88C`, TIMCMP0=`0x3F07` @48 kHz. Datasheet Table 11: DATA_CLK = I2S BCLK; Table 13: DSD Clock. DAC always slave (reg 0x39 writes `0xC0` PCM / `0x42` DSD, master bits 0) — RT1052 drives this pin. | PROVEN pad + function; PCB net needs B-1 |
| 13 | DATA1 | **GPIO_SD_B0_12 → FLEXIO2_D12 → LRCLK/WS (PCM) / DSD CH1** | Board init muxes B0_12 mode 4 (mux `0x401F816C`, pad `0x401F835C` cfg `0x110B9`, call `0xF25A`). Timer 1 TIMCTL1=`0x22030C83` PINSEL=12, PINPOL=1 (inverted) @ `0xD7E2`; DSD path shifter 2 SHIFTCTL2=`0x00030C02` PINSEL=12 @ `0xD828`, DMA ch0 → SHIFTBUFBIS2 `0x401B0288`. Datasheet Table 11: DATA1 = I2S WS; Table 13: DSD CH1. Note the counter-intuitive naming: DATA1 is WS, DATA2 is DATA. | PROVEN pad + function; PCB net needs B-1 |
| 14 | DATA2 | **GPIO_SD_B1_01 → FLEXIO2_D17 → DATA/SD out (PCM) / DSD CH2** | Board init muxes B1_01 mode 4 (mux `0x401F8180`, pad `0x401F8370` cfg `0x11049`, call `0xF2E2`). Shifter 0 SHIFTCTL0=`0x00031102` PINSEL=17 @ `0xD75C`, DMA ch1 → SHIFTBUFBIS0 `0x401B0280`. Datasheet Table 11: DATA2 = I2S DATA; Table 13: DSD CH2. | PROVEN pad + function; PCB net needs B-1 |
| 15 | SCL | **AD_B1_07 → LPI2C3_SCL**, mode 1, SION 1 | Board-init call `0xF200`: mux `0x401F8118` mode 1, daisy `0x401F84DC` val 2, pad `0x401F8308` cfg `0x8B8` (open-drain). SDK macro `IOMUXC_GPIO_AD_B1_07_LPI2C3_SCL` byte-match. LPI2C3 base `0x403F8000`. DAC I2C at 100 kHz (`0xF0E2–0xF0EC`: idx 3, `0x186A0`). | PROVEN |
| 16 | SDA | **AD_B1_06 → LPI2C3_SDA**, mode 1, SION 1 | Board-init call `0xF1D4`: mux `0x401F8114` mode 1, daisy `0x401F84E0` val 2, pad `0x401F8304` cfg `0x8B8`. SDK macro `IOMUXC_GPIO_AD_B1_06_LPI2C3_SDA` byte-match. | PROVEN |
| 17 | RT1 | — (reserved) → GND | Datasheet Table 1: "Reserved. Must be connected to GND for normal operation." No RT1052 pin; no firmware role. | INFERRED — GND, needs continuity |
| 18 | CHIP_EN | **GPIO1_IO27 (AD_B1_11) or GPIO1_IO28 (AD_B1_12)** — see §4 ranking; or strapped 3.3 V (H3) | Datasheet: active-HIGH chip enable. Only IO27/IO28 go HIGH before the first I2C read (§4). No string `CHIP_EN` anywhere in the image. | INFERRED — identity UNVERIFIED, C3 settles it |
| 19 | ADDR1 | — (strap) → GND | Stock uses slave `0x90` (8-bit) = 7-bit `0x48` in every DAC read (`0xD238`, `0xD244`) and write (`0xD258`, `0xD272`); no other DAC slave constant exists; no address scan exists. Datasheet Table 3: 0x48 ⇔ ADDR1 = GND, ADDR0 = GND. No firmware GPIO drives this pin (§5). | INFERRED — GND, needs continuity |
| 20 | ADDR0 | — (strap) → GND | As pin 19 (0x48 ⇔ ADDR0 = GND). In I2C mode this pin is ADDR0, not MUTE_CTRL (that role is HW-mode only). | INFERRED — GND, needs continuity |
| 21 | GPIO1 | — (no RT1052 connection proven) | Datasheet: automute-status output (HW) / regular GPIO (SW). At reset: GPIO1_CFG = 13 = "Automute status – output" (reg 0x25 default, p. 68) and GPIO1_OE = 1 (reg 0x29 default `0x03`, p. 72) — a **driven status output**, not an input. Stock never writes any DAC GPIO config register on the 9039 path (§5) and never reads DAC reg 0x2D (GPIO READ). No RT1052 input is wired to it in firmware. It may be NC, or wired to an LED/test point, or to an RT1052 input — bench only. | INFERRED — status output, destination UNVERIFIED |
| 22 | GPIO2 | — (no RT1052 connection proven) | Datasheet: lock-status output. At reset: GPIO2_CFG = 7 = "Lock status – output" (reg 0x25 default) and GPIO2_OE = 1 — a **driven status output**. As pin 21: never configured, never read. One candidate only: the lone RT1052 input read in the whole image is GPIO2_DR bit 19 (`0xD6D0`, inside FlexIO init `0xD6C0`, `ubfx #0x13`), i.e. pad B1_03 / GPIO2_IO19, read once and only printed in the `flex io init = %d,%d,%d,%d` log — never acted on. There is **no evidence** tying B1_03 to DAC GPIO2; it is a candidate net to continuity-check, not a finding. | INFERRED — status output, destination UNVERIFIED |
| 23 | GPIO3 | — (unknown) | Datasheet: TDM daisy-chain data out / regular GPIO. At reset: HiZ (Table 1), mode 0 = "Analog shutdown" (reg 0x26 default 0), OE = 0 (reg 0x29). Stock never writes regs 0x26/0x29/0x2A/0x2B/0x2C/0x2E/0x2F for any DAC, and TDM daisy-chain is never enabled (reg 0x3C `TDM_DAISY_CHAIN` never written; single-DAC design). No firmware evidence of any connection. | BENCH — likely NC |
| 24 | GPIO4 | — (unknown) | Datasheet: S/PDIF input (HW modes 16–18 only) / regular GPIO. At reset HiZ, mode 0, OE 0. S/PDIF is never selected in stock: INPUT_SEL is never 3 (reg 0x39 writes are only `0xC0`/`0x42`), reg 0x59 `SPDIF_SEL` is never written, reg 1 bit 3 `ENABLE_SPDIF_DECODE` is never set (reg 1 low nibble is only ever 1 or 2). No firmware evidence of any connection. | BENCH — likely NC |
| 25 | GPIO5 | — (unknown) | Datasheet: DoP enable (HW only) / regular GPIO. At reset HiZ, mode 0, OE 0. DoP decode (reg 1 bit 2) is never enabled (reg 1 low nibble only 1 or 2). No firmware evidence of any connection. | BENCH — likely NC |
| 26 | GPIO6 | — (unknown) | Datasheet: FIR filter select (HW only) / regular GPIO. At reset HiZ, mode 0, OE 0. Filter is selected by register (reg 0x58 writes at `0xBDA2`), not by this pin. No firmware evidence of any connection. | BENCH — likely NC |
| 27 | GPIO7 | — (unknown) | Datasheet: "Connect to Ground" in **HW mode only**; in SW mode a regular GPIO. At reset HiZ, mode 0, OE 0. Stock is in SW/I2C mode, so the HW-mode GND requirement does not apply; the pin may be GND or NC. No firmware evidence either way. | BENCH — GND or NC |
| 28 | GPIO8 | — (unknown) | Datasheet: CAL_RES — the ~50 kΩ integrated calibration resistor, accessible through GPIO8 and terminated to ground (p. 48, Fig. 19); reg 0x22 bit 6 `CAL_RES_ENB` default 0 = calibration resistor enabled. Stock never writes reg 0x22 (no `0x22` in the DAC-write reg census), so the calibration resistor stays enabled. Whether the PCB wires pin 28 anywhere or leaves it open is unknown — the internal resistor terminates to ground inside the chip either way. | BENCH — likely NC / cal circuit |
| 29 | MODE | — (strap) → GND (I2C mode) | Datasheet Table 2 (p. 13): MODE = GND ⇔ I2C interface. Stock's I2C traffic to the DAC (reg 0x40/0xE1 reads, reg 0 writes, 128-reg readback) only works in I2C mode, and the DAC answers under stock — so MODE is GND on this board. No firmware GPIO drives it (§5). | INFERRED — GND, needs continuity |
| 30 | GND | — (ground) → common ground plane | As pin 4. | BENCH (near-certain by design) |
| 31 | VCCA | — (3.3 V rail, no RT1052 pin) | As pin 1. ESS order: VCCA ~200 µs after AVDD, before AVCC_DAC1/2. | INFERRED — 3.3 V, source UNVERIFIED |
| 32 | MCLK | **GPIO_SD_B0_13 → FLEXIO2_D13 → MCLK** | Board init muxes B0_13 mode 4 (mux `0x401F8170`, pad `0x401F8360` cfg `0x110B9`, call `0xF2A2`). Timer 2 TIMCTL2=`0x01C30D01` PINSEL=13 @ `0xD8E6`, TIMCMP2=`0x3F00` @ `0xD954`. Output = FlexIO2 clock / 2 = the `0xAAA0` mclk value (24.576 MHz @48 kHz). Datasheet: oscillator input, max 50 MHz (p. 50). No SAI involved (§3.3). | PROVEN pad + function; PCB net needs B-1 |
| 33 | Exposed pad | — → GND | Datasheet Table 1 note 1: "Pin 33 is the package pad… Connect to GND." | INFERRED — GND, needs continuity |

### Pins explicitly NOT connected to the DAC (exclusions proven by firmware)
- **SD_B1_09 / SD_B1_10 are NOT DAC I2C.** They are FlexSPI flash data lines under stock (§1 R4): SD_B1_09 mode 1 = `FLEXSPI_A_DATA1`, SD_B1_10 mode 1 = `FLEXSPI_A_DATA2`, set by pin-init fn `0x3A08` (sole BL caller `0x1036E`, inside clock init). LPI2C2_SDA on SD_B1_10 would be mode 3 — never selected.
- **No other RT1052 pad goes to the DAC.** Board init `0xF100` makes exactly 21 SetPinMux calls (`BL → 0x6900`, 21 sites, all inside `0xF100`) and 21 SetPinConfig calls. No pad is muxed for SAI, a DAC reset/mute line, or a second MCLK. SAI1/2/3 bases (`0x40384000`/`0x40388000`/`0x4038C000`) have zero MOVW/MOVT sites and zero literal-pool words in the whole image.

## §3. I2S audio — the full FlexIO2 decode

FlexIO2 base `0x401B0000` (SDK `MIMXRT1052.h`: FLEXIO1 `0x401AC000`, FLEXIO2 `0x401B0000`). Register offsets: CTRL `+0x08`, SHIFTSTAT `+0x10`, SHIFTSIEN `+0x20`, SHIFTSDEN `+0x30`, SHIFTCTLn `+0x80+4n`, SHIFTCFGn `+0x100+4n`, SHIFTBUFn `+0x200+4n`, SHIFTBUFBISn `+0x280+4n`, TIMCTLn `+0x400+4n`, TIMCFGn `+0x480+4n`, TIMCMPn `+0x500+4n`. Helpers: `0x5668` = FLEXIO_SetShifterConfig, `0x56F0` = FLEXIO_SetTimerConfig. Function `0xD6C0` (FlexIO2/audio init), called from the main task at `0xFC9C` as `0xD6C0(mclk, rate, mode)` — at boot mclk=24,576,000, rate=48,000, mode=1.

### §3.1 Per-pin function (the answer table)

| RT1052 pad | FlexIO2 | PCM (I²S) function | DSD function (rate ≥ 2,826,240) | DAC pin |
|---|---|---|---|---|
| GPIO_SD_B0_12 | D12 | **LRCLK / WS** (timer 1 output, inverted) | **DSD data, channel 1** (shifter 2 TX, DMA ch0) | Pin 13 DATA1 |
| GPIO_SD_B0_13 | D13 | **MCLK** (timer 2 output, FlexIO2 clock / 2) | **MCLK** (same) | Pin 32 MCLK |
| GPIO_SD_B1_01 | D17 | **DATA / SD out** (shifter 0 TX, DMA ch1) | **DSD data, channel 2** (shifter 0 TX, DMA ch1) | Pin 14 DATA2 |
| GPIO_SD_B1_02 | D18 | **BCLK** (timer 0 output, dual 8-bit baud) | **DSD bit clock** (same timer 0) | Pin 12 DATA_CLK |

Key DAC-side fact (datasheet Table 11 p.28 / Table 13 p.30): the ES9039Q2M has **no separate LRCK pin and no DATA0** — DATA1 doubles as I²S WS (PCM) / DSD CH1 (DSD), DATA2 as I²S DATA / DSD CH2. The four pads map 1:1 onto the DAC's four audio inputs.

### §3.2 Shifters and timers (decoded values)

- **Shifter 0 — TX data, unconditional** (`0x5668` @ `0xD75C`): SHIFTCTL0 = `0x00031102`, SHIFTCFG0 = `0x00000001`. TIMSEL 0 (timer 0), TIMPOL 0, PINCFG 3 (output), PINSEL 17, PINPOL 0, SMOD 2 (transmit), SSTART 1 (load data on shift), SSTOP 0, PWIDTH 0. Exactly NXP's stock FlexIO I2S TX shifter (`fsl_flexio_i2s.c`).
- **Shifter 2 — TX data, DSD path only** (`0x5668` @ `0xD828`, taken when rate ≥ `0x2B1100` = 2,826,240 or arg3 bit 1): SHIFTCTL2 = `0x00030C02`, SHIFTCFG2 = `0x00000001`. Identical to shifter 0 except PINSEL=12. Shifters 1 and 3 are never configured.
- **Timer 0 — BCLK** (`0x56F0` @ `0xD88C`): TIMCTL0 = `0x01C31201`, TIMCFG0 = `0x00000202`. TRGSEL 1 = `SHIFTnSTAT(0)` (shifter 0 flag, internal, active-low), PINCFG 3, PINSEL 18, PINPOL 0, TIMOD 1 (dual 8-bit baud), TIMDEC 0, TIMENA 2 (enabled on trigger high), TSTART 1. The BCLK timer runs while the TX shifter has data — by design the clocks pause if the TX shifter underruns.
- **Timer 1 — LRCLK / WS, PCM path only** (`0x56F0` @ `0xD7E2`): TIMCTL1 = `0x22030C83`, TIMCFG1 = `0x00000100`. TRGSEL `0x22`=34 = `PININPUT(17)` (pin 17, the TX data pin, external trigger), PINCFG 3, PINSEL 12, **PINPOL 1 (WS inverted)**, TIMOD 3 (single 16-bit counter), TIMENA 1 (enabled on previous timer — timer 0 — enable), TSTART 0. In DSD mode timer 1 is not configured — no word select, as DSD requires. WS polarity: TIMOUT=0 means the timer output is logic one when enabled; PINPOL=1 inverts the pin, so D12 is **LOW** during the first half-frame — left-first, as standard I²S (bench check B-5 confirms it).
- **Timer 2 — MCLK** (`0x56F0` @ `0xD8E6`): TIMCTL2 = `0x01C30D01`, TIMCFG2 = `0x00000200`, TIMCMP2 = `0x3F00` (direct write @ `0xD954`). TRGSEL 1 = `SHIFTnSTAT(0)`, PINCFG 3, PINSEL 13, PINPOL 0, TIMOD 1 (dual 8-bit baud), TIMENA 2. No shifter is clocked by timer 2; it is a dedicated clock output, gated by the TX-shifter flag like BCLK (bench checks B-2/B-4).
- **Entry sequence** (`0xD6C0`): read GPIO2_DR bit 19 (B1_03) and print `flex io init = %d,%d,%d,%d` (`0xD6D0`/`0xD6EC`); `bl 0x30D0(mclk)` set-audio-clock (`0xD6F2`); FlexIO2 clock gate on (`0x3F48(0x300)`, CCGR3 CG0, `0xD6FA`); CTRL = 2 (SWRST) then `0x40000000` (DBGE, FLEXEN = 0) (`0xD6FE–0xD70C`); SHIFTSDEN = 0, SHIFTEIEN = 0 (`0xD70E–0xD720`); shifter/timer configs (above); TIMCMP2 = `0x3F00`; TIMCMP1 = mclk/rate − 1, TIMCMP0 = ((mclk/rate)>>6 − 1) | `0x3F00` (`0xD900–0xD934`); CTRL |= 4 (FASTACC, `0xD962`); **if mode bit 0 set: CTRL |= 1 (FLEXEN = 1, `0xD97C`)** — boot call passes mode 1, so FLEXEN is set inside `0xD6C0`; PCM path primes shifter 0 with `0xFFFFFFFF` to SHIFTBUFBIS0 (`0x401B0280`), DSD path primes shifters 0+2 with `0x55555555`. Mode-0 calls skip FLEXEN and the priming — FLEXEN is re-set by the USB DMA setup `0xD290` instead.
- **DMA data path** (`0xD290`, sole caller `0x1B996` via wrapper `0x1B940`): PCM — eDMA TCD ch1: DADDR=`0x401B0280` (SHIFTBUFBIS0), SADDR=source, ATTR `0x0202`, NBYTES=4, SOFF=4, CITER=BITER=count>>2, CSR=6; SHIFTSDEN=1. DSD — two TCDs: ch1 → SHIFTBUFBIS0 (D17), SADDR=source+4; ch0 → SHIFTBUFBIS2 (`0x401B0288`, D12), SADDR=source; both SOFF=8, CITER=BITER=count>>3; SHIFTSDEN=5. Then CTRL |= 1 (FLEXEN) at `0xD5E6`. No CPU copy of PCM into SHIFTBUF exists anywhere — DMA only.
- **Stop** (`0xD608`): reads SHIFTSDEN; if nonzero, zeroes it, prints `audio DMA Stop`, tears down USB endpoint DMA registers, PRIMASK-guarded.

### §3.3 Clock rates — BCLK / LRCLK / MCLK scale with sample rate

Rate → MCLK table `0xAAA0` (emulated): mclk = max(rate×4, 22,579,200) for rates ≤ 22,579,199; DSD512 → rate×2. Set-audio-clock `0x30D0`: Audio PLL configs at `0x1B654` (722.5344 MHz = 24 MHz × (30 + 1056/10000), 44.1k family) and `0x1B664` (786.432 MHz = 24 MHz × (32 + 0.768), 48k family); FLEXIO2_CLK_SEL = 0 (Audio PLL); FlexIO2 clock = Audio PLL / 16 = **2 × mclk** in all standard cases. (Boot-time transient: boot clock fn `0x3298` sets FlexIO2 mux=3, PRED /2, DIV /8 → 30 MHz from USB1 PLL — overwritten by `0x30D0` on the first `0xD6C0` call, before any audio.)

| Rate | mclk | TIMCMP1 (LRCLK) | TIMCMP0 (BCLK) | BCLK | LRCLK | MCLK (D13) |
|---|---|---|---|---|---|---|
| 44,100 | 22,579,200 | 511 | `0x3F07` | 2.8224 MHz | 44.1 kHz | 22.5792 MHz |
| 48,000 | 24,576,000 | 511 | `0x3F07` | 3.072 MHz | 48 kHz | 24.576 MHz |
| 88,200 | 22,579,200 | 255 | `0x3F03` | 5.6448 MHz | 88.2 kHz | 22.5792 MHz |
| 96,000 | 24,576,000 | 255 | `0x3F03` | 6.144 MHz | 96 kHz | 24.576 MHz |
| 176,400 | 22,579,200 | 127 | `0x3F01` | 11.2896 MHz | 176.4 kHz | 22.5792 MHz |
| 192,000 | 24,576,000 | 127 | `0x3F01` | 12.288 MHz | 192 kHz | 24.576 MHz |
| 352,800 | 45,158,400 | 127 | `0x3F01` | 22.5792 MHz | 352.8 kHz | 45.1584 MHz |
| 384,000 | 49,152,000 | 127 | `0x3F01` | 24.576 MHz | 384 kHz | 49.152 MHz |
| 705,600 | 90,316,800 | 127 | `0x3F01` | 45.1584 MHz | 705.6 kHz | 90.3168 MHz |
| 768,000 | 98,304,000 | 127 | `0x3F01` | 49.152 MHz | 768 kHz | 98.304 MHz |
| DSD64 (2,822,400) | 22,579,200 | — | `0x3F07` | 2.8224 MHz | — | 22.5792 MHz |
| DSD128 (5,644,800) | 22,579,200 | — | `0x3F03` | 5.6448 MHz | — | 22.5792 MHz |
| DSD256 (11,289,600) | 45,158,400 | — | `0x3F03` | 11.2896 MHz | — | 45.1584 MHz |
| DSD512 (22,579,200) | 45,158,400 | — | `0x3F01` | 22.5792 MHz | — | 45.1584 MHz |

How the numbers work: BCLK = F / (2 × (TIMCMP0_low + 1)); at 48 kHz, F = 49.152 MHz, TIMCMP0_low = 7 → 49.152/16 = 3.072 MHz = 64×fs. LRCLK toggles every TIMCMP1+1 FlexIO clocks → period 2×(TIMCMP1+1) clocks → 49.152 MHz / 1024 = 48 kHz. The upper TIMCMP byte `0x3F` = 63 is the frame length (64 bits/frame). **768 kHz / 705.6 kHz caveat (UNVERIFIED, B-7):** the firmware's formulas give MCLK = 98.304 MHz (768 kHz) and 90.3168 MHz (705.6 kHz), which **exceed the datasheet's 50 MHz absolute max MCLK** — either the DAC divides MCLK (ACG), or those rates are never actually driven.

### §3.4 MCLK verdict — YES, dedicated MCLK on GPIO_SD_B0_13
Timer 2 on D13 → DAC pin 32, sourced from the Audio PLL (FlexIO2 clock = PLL/16, then /2), 24.576 MHz at 48k family, 22.5792 MHz at 44.1k family. SAI MCLK3_SEL writes (GPR1 bits 6/8/10 = 0) are inert — SAI is never used; the DAC MCLK is the FlexIO timer, not SAI. The DAC is therefore clocked as an I²S/DSD slave with a real MCLK — **not** BCLK-only slave mode. The MCLKs fit the datasheet's HW slave SYNC modes (I²S mode 8: MCLK ≤ 49.152 MHz; DSD modes 24–25: MCLK ≤ 45.1584 MHz).

### §3.5 DSD verdict — YES, stock drives native DSD
Five independent lines: (1) `0xD6C0` path B (rate ≥ 2,826,240) configures shifter 2 as a second TX data shifter on D12 instead of the LRCLK timer; (2) `0xD290` DSD path uses dual DMA to shifters 0+2; (3) wrapper `0x1B940` classifies rates > 768,000 as DSD (2,822,400 → 64, 5,644,800 → 128, 11,289,600 → 256, else 512); (4) `0xAAA0` returns MCLKs for all four DSD rates; (5) UI strings `"DSD512\0DSD64\0DSD256\0DSD128\0"` at `0x1C251–0x1C269`. DSD pin mapping: D18 = DSD bit clock, D12 = DSD CH1, D17 = DSD CH2, D13 = MCLK. The 8-byte source unit is split: bytes [0:4] → D12, bytes [4:8] → D17. **DSD64 takes the PCM (single-data-pin) path** — it is below the 2,826,240 threshold, carried as DoP-like 32-bit words on D17 only. DSD L/R assignment is UNVERIFIED (B-6).

### §3.6 SAI / SPDIF verdict — FlexIO2 is the only audio path
**SAI1 (`0x40280000`), SAI2 (`0x40290000`), SAI3 (`0x402A0000`), SPDIF (`0x402B0000`): zero references anywhere in the image** (movw/movt + 32-bit-word scans). The only `0x402Axxxx` base present is `0x402A8000` = **FlexSPI1** (external-flash controller). SAI clocks are programmed in the boot clock function and GPR1 SAI MCLK3_SEL bits are written (= 0) — but no SAI peripheral register is ever touched and no SAI MCLK pin is driven, so these settings are **inert**. FlexIO2 + eDMA is the sole audio path to the DAC.

## §4. Enable — IO27 vs IO28, ranked (NOT a fact — C3 continuity settles it)

### §4.1 The sequence (re-disassembled independently by two workers, agrees with the prior report)
Board init `0xF100`, `0xF69C–0xF6BE` — all five outputs LOW. Detect `0xB040`:

| step | addr | action |
|---|---|---|
| S1 | `0xB048` | IO30 LOW (`bl 0xC4D8`, r0 = 1) |
| S2 | `0xB04E` | **IO28 HIGH** (`bl 0xBF80`, sel = 1) |
| S3 | `0xB056` | delay 10 ms (`bl 0x188A0`, r0 = 10) |
| S4 | `0xB05E` | **IO27 HIGH** (`bl 0xBF80`, sel = 0) |
| S5 | `0xB064` | delay 2 ms |
| S6 | `0xB06A` | **IO28 HIGH again** (redundant) |
| S7 | `0xB070` | GPT1 wait 10 counts ≈ **10 µs** (`bl 0xD0B0`) — µs, not ms |
| S8 | `0xB076` | **IO27 HIGH again** (redundant) |
| S9 | `0xB07C` | delay **100 ms** (settle) |
| S10 | `0xB08C` | first I2C read: DAC reg 0x40 (`bl 0xD238`) |

State at first I2C read: **IO30 LOW, IO28 HIGH, IO27 HIGH, GPIO2_IO28/29 LOW.**

### §4.2 The write gate (re-disassembled `0xF6F8–0xF740`)
`0xF6F8(reg)`: reg == 0 → reads GPIO1_DR (`0x401B8000`), tests bit 27; reg != 0 → tests bit 28. Returns `1 ^ bit`. Sole caller `0xD264` inside DAC-write `0xD258`: a write proceeds only if the corresponding GPIO is HIGH — **reg 0 gated on IO27, all other registers gated on IO28**. Reads (`0xD238`) are never gated. Reg 0 is SYSTEM CONFIG: bit 7 SOFT_RESET, bit 6 ENABLE_64FS_MODE, bit 1 DAC_MODE (datasheet p. 60) — the register that resets the core and enables the datapath.

### §4.3 Post-detect behaviour (rules out the alternatives)
- `BL → 0xBF80` census: exactly 6 sites in the whole image — `0xB04E`/`0xB05E`/`0xB06A`/`0xB076` (detect) + `0xF6A6`/`0xF6AE` (board init). **IO27/IO28 are never written again after detect.** A one-time power/enable sequence, not a runtime control.
- `BL → 0xC4D8` census: 10 sites — IO30 is the only GPIO written post-detect (UI loop; LOW after detect, HIGH only while ≥1 audio channel is active — see §6.4). IO30 is amp-path, not DAC enable (LOW at the moment the DAC answers; CHIP_EN is active-HIGH).
- `BL → 0xAA10` census: 2 sites, board init only. GPIO2_IO28/29 never rewritten.
- Helper polarity re-verified: `0xBF80` inverted (level 1 → LOW), `0xC4D8` inverted, `0xAA10` straight.

### §4.4 ESS power order (datasheet p. 51)
Power-up: AVDD enabled ~200 µs before VCCA → then AVCC_DAC1/2 → **then the chip can be enabled (CHIP_EN last)**. Power-down: CHIP_EN disabled first → AVCC_DAC1/2 → VCCA → AVDD last.

### §4.5 Ranking — explicitly NOT a fact; only bench continuity (C3) settles it
**H1 — IO27 = CHIP_EN, IO28 = DAC-rail / load-switch enable. Rank 1st (most likely).**
- For: (a) the order matches the ESS power-up sequence exactly — IO28 rises first (S2), IO27 second (S4/S8): rail up, then chip enable; (b) the 10 ms gap S2→S4 fits a rail/decoupling-capacitor settle, and the 100 ms settle (S9) is timed from IO27's final HIGH (S8) — i.e. from CHIP_EN, as it should be; (c) the write gate special-cases IO27 for reg 0 — the reset/datapath-enable register is gated on the chip-enable line; (d) IO27 is the last line raised before the settle and the first I2C read.
- Against: no PCB continuity yet; the "rail" half has no direct evidence — if the rails measure always-on, IO28's job must be something else (see H1b).
- H1b variant (same rank, different IO28 job): IO27 = CHIP_EN and IO28 = a second / redundant enable (both pads tied to pin 18, or IO28 switching only AVCC_DAC1/2 while AVDD/VCCA are always-on). Firmware cannot distinguish H1 from H1b.

**H2 — IO28 = CHIP_EN, IO27 = rail enable. Rank 2nd (possible, weaker).**
- For: IO28 rises first and the gate polls IO28 for all non-zero registers — the bulk of DAC configuration depends on IO28 being HIGH.
- Against: (a) the order violates the ESS sequence — CHIP_EN would rise while the rails are still down, and the 100 ms settle would follow the rail (IO27), not CHIP_EN; (b) the reg-0 gate is odd under H2 — the reset register gated on a rail line rather than on the enable line; (c) IO27 is written last (S8), immediately before the settle — which reads as "enable last", not "rail last".

**H3 — one or both lines are something else entirely; CHIP_EN is strapped to 3.3 V. Rank 3rd (weakest, not excluded).**
- For: CHIP_EN tied to a rail is a common cheap design; IO27/IO28 could then be a load-switch enable plus a spare, and the `0xF6F8` gate would be a software "DAC powered" interlock rather than a hardware truth.
- Against: (a) if CHIP_EN were strapped HIGH and the rails always-on, the DAC would answer I2C whenever the pads are right — yet the build gets no ACK at any address, which pushes the failure back to pads/levels; (b) IO27/IO28 have no other purpose anywhere in the image — a designer does not dedicate two GPIOs plus a dedicated gate function to lines that do nothing to the DAC; (c) the gate's reg-0-vs-rest split is a strange shape for two unrelated lines.
- Two H3 sub-variants are **excluded** by firmware evidence: (i) *mute line* — the DAC has no external mute pin; mute is via register 0x56 or the "Mute all channels" GPIO input mode (mode 5), and stock never configures any DAC GPIO to mode 5 (regs 0x25–0x28 never written on the 9039 path); (ii) *separate reset line* — the 32-QFN pin table has no RESET pin; CHIP_EN is the only enable/reset mechanism besides the I2C SOFT_RESET bit.
- What settles H3: C7 (DAC pin 18 voltage with no firmware running — ROM SDP mode, Vol Down at boot, VID 1FC9 PID 0x0130: 3.3 V ⇒ strapped/hardware-pulled, 0 V ⇒ firmware-driven) plus C3 continuity.

**What ONLY bench continuity can settle:** which pad DAC pin 18 connects to (AD_B1_11 vs AD_B1_12 vs a 3.3 V rail) — bench check C3. Scope (C1) confirms the rise order on stock; multimeter (C2) shows whether any rail moves with IO28. No firmware argument can close this; the ranking above is an inference from sequence order, not a measurement.

## §5. Power — no firmware-controlled regulator exists (re-verified independently)

| check | result |
|---|---|
| GPIO3/4/5 DR/GDIR/DR_SET/DR_CLEAR (`0x401C0000`/`0x401C4000`/`0x401C8000`) | **Zero** MOVW/MOVT sites and **zero** literal-pool words. No GPIO3/4/5 access exists. |
| DCDC `0x40080000`, PMU `0x400A4000` | **Zero** sites, zero literal words. |
| SAI1/2/3 (`0x40384000`/`0x40388000`/`0x4038C000`) | **Zero** MOVW/MOVT sites and **zero** literal-pool words. SAI is never touched. |
| GPIO1 DR/GDIR/DR_SET/DR_CLEAR | Exactly the prior report's sites: DR 7 sites (all reads), GDIR/SET/CLEAR only inside the three helpers. |
| GPIO2 DR/GDIR/DR_SET/DR_CLEAR | DR: exactly **one** site, `0xD6D0` (FlexIO init, bit 19 read). GDIR/SET/CLEAR only inside helper `0xAA10` + board-init input clear at `0xF54C`. |
| I2C slaves | Only two live slaves: `0x48` (DAC, LPI2C3, 100 kHz) and `0x3C` (OLED, LPI2C1, 400 kHz). I2C init `0xF0E0` creates only idx 1 and idx 3; LPI2C2 base `0x403F4000` appears once (`0x71F2`, dead wrapper); LPI2C4 base `0x403FC000` once (`0x7242`, dead wrapper). |
| GPIO-output census (whole image) | Exactly five outputs: GPIO1_IO27/28/30, GPIO2_IO28/29. `BL` counts: `0xBF80` 6 sites, `0xC4D8` 10 sites, `0xAA10` 2 sites. No fourth helper, no direct DR_SET/DR_CLEAR write outside the three helpers. |
| PMIC/regulator strings (whole image) | Zero hits for PF1550/PCA/TPS/LDO/regulat/PMIC/DCDC/load-switch/BD718/DA906/AXP/SY800/MP216/CHIP_EN. |

**Verdict: no firmware-controlled regulator, PMIC, DCDC, or load-switch enable exists in stock firmware — with exactly one carve-out: IO28 itself, under H1, could be a load-switch enable for one or more DAC rails.** The search rules out every *other* pin; it cannot rule out IO28, because IO28 is one of the five known outputs and its load is a PCB fact.
- What firmware **can** tell us: no PMIC exists, no DCDC/PMU register is touched, no GPIO beyond the five outputs is ever written, and only two I2C slaves exist. There is no firmware-controlled rail enable other than possibly IO28.
- What firmware **cannot** tell us: whether the four 3.3 V rails are tied straight to USB 3.3 V, or pass through a fixed (always-enabled) load switch / ferrite / LDO the firmware never touches, or pass through an IO28-driven switch. That is a PCB question, settled by bench checks C2 (rail voltages stock vs build, and rails vs the IO28 edge) and C3 (continuity from each rail pin to USB 3.3 V vs to a switch whose enable traces to AD_B1_12), not by firmware.
- ESS order constraint: if IO28 does switch a rail, the AVDD→VCCA ~200 µs stagger cannot come from firmware (the firmware's only power timing is the 10 ms / 2 ms / ~10 µs / 100 ms GPIO spacing) — it would have to come from hardware (RC delays or separate switches). If the rails are always-on, the ESS stagger is satisfied trivially by the USB rail rising as one.

### DAC-side register census — what stock ever configures (bounds pins 21–28)
Whole-image `BL → 0xD258` (DAC write) census: **60 sites**. Register immediates: 0x00 (2 sites: `0x80` then `0x02`), 0x01 (4), 0x02 (3, RESERVED — written back from readback), 0x05 (2, CLK GEAR), 0x07/0x08 (5+1, RESERVED), 0x0A/0x0B (2+2, Interrupt MASKP), 0x0D/0x0E (2+3, RESERVED), 0x0F/0x10 (1+1, Interrupt MASKN), 0x27/0x2D (3+3, **9038-only** helper `0xC520`), 0x2A (1, **9018-only**), 0x39 (1, INPUT SELECTION `0xC0` PCM / `0x42` DSD), 0x3A (2), 0x3B (1), 0x40/0x41 (1+1, CH1/CH2 SLOT CONFIG), 0x4A/0x4B (2+2, VOLUME), 0x4C–0x50 (1 each, RESERVED — written back), 0x56 (2, DAC MUTE), 0x58 (1, FILTER SHAPE).
**Never written by any code path: DAC regs 0x25 (GPIO1/2 CONFIG), 0x26 (GPIO3/4), 0x28 (GPIO7/8), 0x29 (GPIO OUTPUT ENABLE), 0x2B (GPIO WK EN), 0x2C (INVERT GPIO), 0x2E/0x2F (GPIO OUTPUT LOGIC / DAC MODE), 0x22 (DATA PATH CONFIG — MONO_MODE / CAL_RES_ENB).** For the DS03's ES9039Q2M, **no DAC GPIO is ever configured, enabled, or read** — pins 21–28 sit at their reset defaults for the whole life of the firmware (GPIO1 = automute output, GPIO2 = lock output, both driven; GPIO3–7 HiZ; GPIO8 calibration resistor enabled). DAC reads: only regs 0x40, 0xE1, 0x3A and the per-DAC readback loops — reg 0x2D (GPIO READ) is never read as a status.

## §6. Exact boot-to-DAC sequence — one ordered timeline

Pin-state columns: IO27 = GPIO1_IO27 (AD_B1_11), IO28 = GPIO1_IO28 (AD_B1_12), IO30 = GPIO1_IO30 (AD_B1_14), G2_28/29 = GPIO2_IO28/29 (B1_12/13). "—" = unchanged from previous row. All delays are `0x188A0` (ms) unless marked GPT1 (µs). FlexIO pin roles are worker D's decoded values (§3), not worker F's earlier inference.

### §6.1 Timeline: reset vector → DAC ready for audio

| # | Address | What happens | IO27 | IO28 | IO30 | G2_28/29 | Delay |
|---|---|---|---|---|---|---|---|
| 0.1 | file `0x2000` | Vector table: SP `0x20020000`, Reset `0x2415` (=`0x2414`), IVT at file `0x1000` | — | — | — | — | — |
| 0.2 | `0x2414` | `Reset_Handler`: VTOR=`0x2000`, SP=`0x20020000`, `blx 0x8E01` SystemInit, `bx 0x2401` C main | — | — | — | — | — |
| 0.3 | `0x8E00` | `SystemInit`: clock tree; WDOG1 unlock/timeout; SysTick off if running | — | — | — | — | — |
| 0.4 | `0x2400` | C `main`: `.init_array` runner (`bl 0x29E4`), `bx 0xF9E1` app entry | — | — | — | — | — |
| 0.5 | `0xF9E0` | App entry: `bl 0x10368` clock init (incl. GPT1 setup `0xEBD8` — CNT ~1 MHz; pin-init fn `0x3A08` muxes FlexSPI + LPUART1, see §1 R4); prints `MIMXRT1052 cpu start`; `bl 0x10D50`; `bl 0x10DC8` SysTick LOAD = CPU_Hz/1000 (**1 ms tick**) | — | — | — | — | — |
| 0.6 | `0xEBD8` | GPT1 setup: prescaler = IPG_Hz/1,000,000 − 1 → GPT1 CNT (`0x401EC024`) ticks at ~1 MHz (**1 count ≈ 1 µs**). Runs before any main-task code | — | — | — | — | — |
| 0.7 | `0xED50`/`0xCC28` | Delay-timer object created (`0xED50`); **"MainTaskApplication"** created (`0xCC28`): stack `0x20003920`, size `0x3000`, priority 8, entry `0xFC29`, handle `0x20000324` | — | — | — | — | — |
| 1.1 | `0xFC52` | `bl 0xF748` flash scan: walks `0x1000` u32 at `0x60020000`, count → `0x200002F4`; 8-entry table at `0x1B5A4` | — | — | — | — | — |
| 1.2 | `0xFC56–0xFC7E` | Settings-RAM init: if `[0x200002F6] != 0`: `[0x2000032A]`/`[0x2000032C]` = `0xC000`, `[0x20000328]` = 0 (volume defaults) | — | — | — | — | — |
| 1.3 | `0xFC82` | `bl 0xF100` **BOARD INIT** — see §6.2 | **LOW** | **LOW** | **LOW** | **LOW/LOW** | — |
| 1.4 | `0xFC86–0xFC9C` | `bl 0xAAA0(48000)` → mclk 24,576,000 (rate→MCLK table, §3.3); `bl 0xD6C0(mclk, 48000, 1)` **FlexIO2/audio init** — see §3.2 / §6.3. No I2C, no DAC-GPIO writes | LOW | LOW | LOW | LOW | — |
| 1.5 | `0xFCA0` | `bl 0xF0E0` **I2C INIT**: idx3 = 100,000 Hz (DAC), idx1 = 400,000 Hz (OLED). No bus traffic | LOW | LOW | LOW | LOW | — |
| 1.6 | `0xFCA4` | `bl 0x10C90` empty stub — nothing | — | — | — | — | — |
| 1.7 | `0xFCA8` | `bl 0x55B8` creates **"Debug UART Thread"** (stack `0x20006920`, size `0x2000`). Blocks on UART RX; no I2C traffic at boot | — | — | — | — | — |
| 1.8 | `0xFCAC` | `bl 0xB040` **DAC DETECT** — see §4.1 + §6.4 | **HIGH** | **HIGH** | **LOW** | LOW | 10 ms + 2 ms + ~10 µs + 100 ms |
| 1.9 | `0xFCB0` | `bl 0xCDA8` creates **"USB ADC data process"** thread: entry `0x8F61`, stack `0x20000718`, size `0x1800`, priority 5; queue handle → `[sp+0x5c]` | HIGH | HIGH | LOW | LOW | — |
| 1.10 | `0xFCB6` | `bl 0xF6C8` creates **"lcd disp thread"** (`0xEDB8` → handle `0x200002E4`; `0xE920` stub → `0x20000710`; `0xEC50` → `0x200002FC`) | HIGH | HIGH | LOW | LOW | — |
| 1.11 | `0xFCBA–0xFCBC` | **IO30 LOW** (`r0` = `[sp+0x28]` = 1 → `bl 0xC4D8`, inverted helper) — amp off after detect | HIGH | HIGH | **LOW** | LOW | — |
| 1.12 | `0xFCC0–0xFD44` | **Volume init** — see §6.5. DAC volume regs written (0x4A/0x4B groups, 9039). `0x16D20(6, vol)` posts UI event 6 (volume display) | HIGH | HIGH | LOW | LOW | — |
| 1.13 | `0xFD4A →` | **UI/event loop**: `0x17978` queue receive (timeout 100 ms / 500 ms / −1), TBH dispatch on event id `[sp+0x40]` (1–12) — see §6.6. IO30 toggles only hereafter | HIGH | HIGH | LOW, HIGH only on stream-start event 11 | LOW (never rewritten) | — |
| 1.14 | (USB thread) `0x9052` | `delay(100)` ms, then `bl 0x130F8` **USB audio init** (sole caller `0x9078`) with buffer table `0x20200000/0x20200400/0x20200600/0x20200680/0x20200A80/0x20214A80` | HIGH | HIGH | LOW | LOW | 100 ms |
| 1.15 | (USB path) `0x1B996` | `bl 0xD290` **USB DMA setup** (reached via `0x1B940`, from main event 6 and from the USB-init tree): FLEXEN cleared then re-set, SHIFTSDEN = 1 or 5, DMA destination = SHIFTBUFBIS0 (`0x401B0280`) — see §6.7 | HIGH | HIGH | LOW until event 11 | LOW | — |
| 1.16 | (first audio) | First USB isochronous packet → endpoint DMA → SHIFTBUF0 → shifter 0 (timer-0 clock) → DATA pin 17 → DAC; amp on only after main event 11 drives IO30 HIGH (§6.6) | HIGH | HIGH | **HIGH** | LOW | — |

### §6.2 Board init `0xF100` (called once, `0xFC82`)
- `0xF108`: `bl 0x3F30(0x11A)` — clock gate **kCLOCK_Gpio1** = CCGR1 CG13. Verified against `fsl_clock.h`: `(1U<<8) | CCM_CCGR1_CG13_SHIFT` = `0x100 | 26` = `0x11A`.
- `0xF10C`: `bl 0x3F30(0x1E)` — clock gate **kCLOCK_Gpio2** = CCGR0 CG15: `(0U<<8) | 30` = `0x1E`. (GPT1's gate `0x3F18(0x114)` likewise verifies: kCLOCK_Gpt1 = `(1U<<8) | CCM_CCGR1_CG10_SHIFT` = `0x100 | 20` = `0x114`.)
- 21 `SetPinMux`/`SetPinConfig` calls (full table in prior report §Q1.4). DAC-relevant rows: AD_B1_06 mode 1 **LPI2C3_SDA**, mux `0x401F8114`, daisy `0x401F84E0` = 2, pad `0x401F8304` = `0x8B8`; AD_B1_07 mode 1 **LPI2C3_SCL**, mux `0x401F8118`, daisy `0x401F84DC` = 2, pad `0x401F8308` = `0x8B8`; AD_B1_11/12/14 mode 5 GPIO1_IO27/28/30, pad `0x8`; B0_12/B0_13/B1_01/B1_02 mode 4 FLEXIO2_D12/D13/D17/D18.
- `0xF69C–0xF6BE`: all five outputs LOW — IO30 (`0xF69E`, helper `0xC4D8`, r0=1, inverted → LOW), IO27 (`0xF6A6`, helper `0xBF80` sel 0, level 1 → LOW), IO28 (`0xF6AE`, sel 1, level 1 → LOW), GPIO2_IO28 (`0xF6B6`, helper `0xAA10` sel 0, level 0 → LOW), GPIO2_IO29 (`0xF6BE`, sel 1, level 0 → LOW). GPIO2_IO27 (B1_11) set as INPUT (GDIR bit 27 cleared at `0xF54C`).

### §6.3 Clock ordering — FlexIO2 runs before the DAC is enabled
- **The FlexIO module is enabled before the DAC is enabled.** Clock gate, reset + DBGE, all shifter/timer configuration, TIMCMP programming, FASTACC + **FLEXEN = 1** all happen inside `0xD6C0` at `0xFC9C`, which runs **before** I2C init (`0xFCA0`) and detect (`0xFCAC`). The DAC is still held off (IO27/IO28 LOW) while this happens.
- **But "FLEXEN = 1" is not "BCLK is toggling".** The timers are trigger-gated: timer 0 TIMENA 2 (enabled on trigger high, internal trigger = shifter-0 flag), timer 1 TIMENA 1 (enabled on timer-0 enable), timer 2 TIMENA 2. Whether the first BCLK edge occurs before, during, or after DAC enable depends on the trigger state at that moment, which static analysis does not pin down. The shifter is primed with `0xFFFFFFFF` as soon as its status flag sets, so if timer 0 runs pre-detect the DAC pins would see clocks (and 0xFF data) while the DAC is still off — electrically harmless, and the DAC ignores it until CHIP_EN rises. **First-BCLK-edge timing vs DAC enable: UNVERIFIED (U-F2) — bench: scope B0_12/B1_02/B0_13 together with IO27/IO28 and I2C SDA from reset.**
- **Reconciliation with the write gate `0xF6F8`:** the gate is satisfied for the entire post-detect phase because detect leaves IO27 and IO28 HIGH and neither is ever written again anywhere in the image. There is no conflict between "FlexIO runs first" and "DAC writes are gated": the gate keys off the GPIO levels, not off FlexIO state.
- **Re-init paths do NOT set FLEXEN in `0xD6C0`:** the UI sample-rate-change calls pass mode = 0 (`0xFE78`, `0x10182`, `0x10194`), so the FLEXEN step is skipped there; on those paths FLEXEN is re-enabled by the USB DMA setup `0xD290` (CTRL |= 1 at `0xD5E6`). A build that copies the boot call with mode = 0, or that drops the FLEXEN step, gets **no clocks at all** (divergence D3 in §7).
- FLEXEN (CTRL bit 0) is set at `0xD97C–0xD988` in `0xD6C0` (boot, mode = 1); cleared at `0xD2E6–0xD2EC` in `0xD290` (before reprogramming descriptors) and re-set at `0xD5E6–0xD5F2` in the same function. No other CTRL writes exist in the image. Shifter enable is by SMOD (SHIFTCTL0 SMOD = 2, transmit); the shifter transmits whenever its timer (timer 0) expires and SHIFTBUF holds data. DMA enable is SHIFTSDEN (`0x401B0030`): 0 in `0xD6C0`, 1 or 5 in `0xD290`, 0 in the DMA-stop helper `0xD608`. **No PCM reaches the shifter until `0xD290` sets SHIFTSDEN.**

### §6.4 DAC detect `0xB040` — identification (after the GPIO sequence in §4.1)
- Read fails → print `audio codec i2c read error!` (`0x1C0F5`), return 0, per-DAC phase skipped entirely.
- `reg64 & 0xFC`: `0x40` → ESS9018Q2C ID `0x9018`; `0x70` → ESS9038Q2M ID `0x9038`; `0xA8` → ES9038PRO (print only, no ID stored); `0xC0` → ESS9118EC ID `0x9118`; `0xD0`/`0xD4` → ES9218P ID `0x9218`; else `(reg64 & 0x1C) == 4` → ESS9028Q2M ID `0x9028`. ID stored at RAM `0x200002DC`.
- If ID still 0: read **reg 0xE1** (`0xB1BA`): `0x50` or `0x52` → **ES9039Q2M ID `0x9039`** (`0xB1E0`); `0x63` → ES9039PRO ID `0x90391` (`0xB1FC`). Read failure skips to `0xB21E`.
- If ID still 0 → return 0. Otherwise fall into the per-DAC register phase (§6.5's first half).
- I2C path (re-verified): `0xD238(reg, buf)` = read, bus 3, slave `0x90`, `bl 0xE5E0` — **no gate, reads always attempt the bus**. `0xD258(reg, value)` = write, `bl 0xF6F8(reg)` first (`0xD264`): if gate returns nonzero, return 0 with **zero bus traffic** (`0xD26C–0xD270`); else `bl 0xE8C8(3, 0x90, reg, value)`.

### §6.5 Per-DAC register phase `0xB412–0xB4F8` (the 9039 case) + volume init
Entry gate (`0xB412–0xB43C`): runs only if `ID == 0x9039` **or** `ID == 0x90391` (PRO). RAM table base is `0x2000032E` throughout.

| # | Address | Instruction / call | Exact value & delay |
|---|---|---|---|
| P1 | `0xB43E–0xB444` | `r0 = 0` (reg 0); `r1 = 0x80`; `bl 0xD258` | **Write reg 0 = 0x80.** Gated on IO27 HIGH. |
| P2 | `0xB448–0xB44C` | `r0 = 10`; `bl 0x188A0` | **Delay 10 ms.** |
| P3 | `0xB450–0xB454` | `r0 = 0` (reg 0); `r1 = 0x02`; `bl 0xD258` | **Write reg 0 = 0x02.** Gated on IO27 HIGH. |
| P4 | `0xB458–0xB45A` | `r0 = [sp+8]` (= 10); `bl 0x188A0` | **Delay 10 ms.** |
| P5 | `0xB45E–0xB486` | Loop `i = 0..0x7F`: `bl 0xD238(i, &table[i])` (`0xB47A`) | **128-register readback, regs 0–127 inclusive, into table `0x2000032E + i`. NO delays between reads.** Reads are not gated. |
| P6 | `0xB488–0xB49A` | `table[0x3B] & 0xF`, `cmp 1`, `beq 0xB4C0` (skip if equal) | **Condition: low nibble of reg 0x3B != 1.** |
| P7 | `0xB49E–0xB4BA` | If condition true: `table[0x3B] = (table[0x3B] & 0xF0) + 1`; `bl 0xD258(0x3B, table[0x3B])` | **Conditional write reg 0x3B = (readback value with low nibble forced to 1).** Gated on IO28 HIGH. **No delay after.** |
| P8 | `0xB4C0–0xB4D4` | `ID == 0x90391`? `bne 0xB4F8` (skip if not PRO) | **Condition: PRO only.** Q2M (ID `0x9039`) skips P9 entirely. |
| P9 | `0xB4D8–0xB4F2` | If PRO: `table[0x3A] \|= 0x40`; `bl 0xD258(0x3A, table[0x3A])` | **PRO-only write reg 0x3A = readback value with bit 6 set.** Gated on IO28 HIGH. **No delay after.** |
| P10 | `0xB4F8 →` | Fall through to `0xB4FA` (ID==`0x9028`? no) → `0xB570` (ID==`0x9038`? no) → `0xB5A6`: `[sp+0x97] = 1`, return 1 | Detect returns 1 (DAC found + configured). |

Notes: the 9039/90391 block is the **only** per-DAC block that writes reg 0, and the only one with 10 ms delays. The two reg-0 writes are the reset/setup pair; their meaning against the ESS register map was **not** verified from the binary (UNVERIFIED U-F8). The 128 readback values are **kept**: they populate the RAM table that later volume/mute/filter code patches (`0xB880` reads `table[0x4A]`/`table[0x4B]`; `0xB5C8` reads `table[0x56]`; `0xC520` reads `table[0x27]`/`table[0x2D]`). Skipping the readback does not just skip configuration — it leaves every later DAC write patching stale/zero bytes. No `0x3A` write happens for the Q2M. No `0x3B` write happens if the readback low nibble is already 1.

Other DAC IDs (same function, for completeness): `0x9118` (`0xB236–0xB2A0`): `memcpy` 0x22 bytes flash `0x19764` → table; loop `i = 1..0x21` (33): `0xD258(i, table[i])`, `delay(5 ms)` after each. `0x9218` (`0xB2A2–0xB30C`): same shape, flash `0x19786`, 0x21 bytes, `delay(5 ms)` each. `0x9018` (`0xB30E–0xB3B6`): read regs `0..0x2A` (43 reads); patch table: `[1]=0x84`, `[7]=0xA0`, `[0xF]=0x40`, `[0x10]=0x40`, `[5]|=0x80`, `[0xD]=0`, `[0xE]=0x6A`, `[0x2A]=0x60`; write regs 7, 1, 5, 0xD, 0xE, 0x2A — **no delays**. `0x9028`/`0x9038` (`0xB3B8–0xB40C`): read regs `0..0x2D` (46 reads into table); no writes in this block. `0x9028` (`0xB4FA–0xB56E`): patch `[1]=0x84`, `[5]|=0x80`, `[7]=0x80`, `[8]=0x8F`, `[0xD]=0`, `[0xE]=0x6A`; write regs 7, 1, 8, 5, 0xD, 0xE — **no delays**. `0x9038` (`0xB570–0xB5A4`): `table[0xE] |= 0x80`; `0xD258(0xE, ...)`; `bl 0xC520(2)` (filter-select: reg 0x27 bits 1:0 → 3, reg 0x2D bit 0 → 1, reg 0x2D written twice). Control-flow note: the blocks fall through into each other, so every ID passes the 9039 gate (no-op unless 9039/90391) and then the 9028 and 9038 gates (no-ops unless matching). A 9039 therefore executes **only** P1–P9 above, nothing else.

**Volume init `0xFCC0–0xFD44`** (runs once, immediately after detect, before the event loop). If `[0x200002F6] != 0` (the settings flag set during the pre-board-init phase): `0xFCDA`: `bl 0xB5C8(0, [0x20000328])` — mute/unmute bit helper. For ID `0x9039` it operates on `table[0x56]`: arg0 = 0 → mask `0xFF`; arg1 != 0 → `table[0x56] |= mask`, else `&= ~mask`; writes reg **0x56** via `0xD258` only if the value changed. `0xFCE6–0xFCFC`: `0xA9D8([0x2000032A])` and `0xA9D8([0x2000032C])` — volume-curve mapping (takes an int16, computes `1 − high_byte`, clamps at `0x80` if ≥ `0x81`). Defaults are `0xC000` → high byte `0xC0` → `1 − 0xC0 = 0x41` (65) for both channels. `0xFD0A`: `bl 0xB880(1, vol)` → for 9039, if `table[0x4A] != vol`, writes regs **0x4A, 0x4C, 0x4E, 0x50** = vol; `0xFD14`: `bl 0xB880(2, vol)` → same for regs **0x4B, 0x4D, 0x4F, 0x51**. `0xB880` first transforms the byte: if the settings flag is set and vol ≤ 0x7F, vol <<= 1 (65 → 130 = `0x82`); then if `[0x200002D5] == 0` and `0xFF − vol > 0x1F`, vol += `0x20` (→ `0xA2` = 162); if `[0x200002D5] == 1` and `0xFF − vol > 0xF`, vol += `0x10` (→ `0x92` = 146). The final written value depends on `[0x200002D5]`, whose writer was not traced (U-F7). If the settings flag is 0: `0xFD1A`: `B5C8(0, 0)`; vol = `[0x20000300]`; `B880(0, vol)`. `0xFD3E–0xFD44`: `bl 0x16D20(6, vol)` — posts UI event 6 (volume display) to the LCD queue.

### §6.6 UI/event loop `0xFD4A–0x10364` and the IO30 behaviour
Loop head: `0x17978` queue receive (timeout 100 ms if the `[sp+0x54]` source-flags word is nonzero, else −1; second receive at `0xFD8A` uses 500 ms if `[0x20000300] != vol`, else −1). Event id = `[sp+0x40]` (1–12); TBH dispatch at `0xFDAC` (table at `0xFDB0`). IO30 call sites in the loop are exactly the ten `BL → 0xC4D8` sites from the prior report; their event mapping:

| Event id | Branch | IO30 action | What the event is |
|---|---|---|---|
| 1 | `0xFF48` | none | Volume/settings restore path (reads `[0x2000032A]`, `B880`, `0x16D20(3, …)`). |
| 2 | `0x10010` | none | Volume up: `B880` + `0x16D20(3, vol)` (cap 0x7F). |
| 3 | `0x100E0` | none | Volume down: `B880` + `0x16D20(3, vol)`. |
| 4 | `0xFE34` | **LOW** (`0xFE38`) | Audio re-init: `D608` (DMA stop) → `D6C0(mclk, 48000, 1)` → `0x16D20(2, 0)`. |
| 5 | `0xFE64` | **LOW** (`0xFE66`) | Sample-rate change: `D608` → `D6C0(buf, size, 0)` (mode 0, no FLEXEN) → `B5B8([sp+0x44])` → send event 4 to USB queue. |
| 6 | `0x1012E` | **LOW** (`0x10138`) if param != 0; **LOW** (`0x101DC`) in the param == 0 sub-branch | Sample-rate/size change: if size changed → realloc + `ABA0` (rate/DSD config, threshold `0x2B10FF`, picks `0xC0` vs `0x42`, compares `table[0x39]`) + delay 2 ms + print `sample rate = %d` + `D608` + delay 2 ms + `D6C0(mclk, size, 0)`; then `0x19A0C`, `0x1B940(size, 0x20204A80, 0x10308A9, 0x10000)` (→ `0xD290` DMA setup), `0x1CC00`, `0x16D20(4, …)`. Param == 0 sub-branch gated on `[sp+0x5b]`, which is only ever written 0 (`0xFC4C`, `0x101D6`) — appears unreachable (U-F6). |
| 7 | `0xFE92` | none | Set source bits in `[sp+0x54]`. |
| 8 | `0xFED4` | none | Mute/unmute per channel: `B5C8(channel, bit)` for channels 0/1/2. |
| 9 | `0x1024C` | none | No-op — straight back to the loop head. |
| 10 | `0xFDC8` | **LOW** (`0xFDD6`) | Firmware update: print `rx update command!`; `0x16D20(0, 0)`; USB-update handshake loop. Amp off before update. |
| 11 | `0x101FE` | **HIGH** (`0x1020E`) then maybe LOW (below) | **Stream start/stop per channel** — see below. |
| 12 | `0x101EE` | none | Set channel-active bit: `[sp+0x60] \|= (1 << [sp+0x44])`. |

**Event 11 in full (`0x101FE–0x1024A`):** sends event `0xB` to the USB queue (`[sp+0x5c]`, `0x179B8`, r1=`0xB`, r2=`[sp+0x44]`); then `r0 = [sp+4]` (= 0, stored at `0x10206`) → `bl 0xC4D8` → **IO30 HIGH** (inverted helper, level 0 → HIGH). Then channel bookkeeping on the active-mask `[sp+0x60]`: if the event's channel bit was set in the mask, clear it; else if the mask is now 0 (no channels active) → **IO30 LOW** (`0x10234–0x10236`, r0=1) and send event 4 to the USB queue (`0x1023A–0x10242`).
**IO30 verdict:** IO30 is the amp-path enable (HIGH = amp on). It is LOW at board init, LOW at detect, LOW again immediately after detect (`0xFCBC`), LOW during every re-init / sample-rate change / firmware update, and HIGH **only while at least one audio channel is active** (event 11 sets it HIGH; the same event's tail sets it LOW again when the last channel stops). It is never HIGH at any point before the first audio stream starts.
**Who posts event 11:** the small function `0x108A8(arg)` — `bl 0x179B8([0x20000324], 0xB, arg & 1, 0)` — i.e. it posts event 11 to the main-task queue with param = arg & 1. It has **no direct `BL` caller** in the image; it is reachable through a function-pointer word `0x000108A9` stored at file offsets `0xD98` and `0x1D434`. Which user/USB action invokes it (USB stream start is the strong candidate, given the channel-bit bookkeeping) was **not** traced — UNVERIFIED (U-F5). The neighbouring function `0x108D0` is called from the SysTick handler (`0x185C6`), which is a separate path and does not post event 11.

### §6.7 Audio-path start — where playback actually begins
Bounded finding (decoder internals not analysed — the question is boot-to-DAC):
1. **USB ADC thread `0x8F61`** (created `0xFCB0`, after detect): builds a buffer table (`0x20200000`, `0x20200400`, `0x20200600`, `0x20200680`, `0x20200A80`, `0x20214A80`; length `0x200`; timeout `0xFFFF`/`-1`), creates its worker via `0x18D78`, delays **100 ms** (`0x9054`), calls `0xCA60`, then `bl 0x130F8` (**USB audio init**; sole caller `0x9078`). Then its event loop (`0x17978` receive, TBH on `[sp+0x30]`, 12 events): USB event 1 (`0x90D4`) = stop (calls `0x12B78`/`0x147A8`, sends **main event 10**, clears run flag); USB event 5 (`0x9108`) = reset state; USB event 7 (`0x911A`) = sample-rate/format parse (bit depth from `[sp+0x37] & 0x7F`: 0x10 = 16, 0x18 = 24, 0x20 = 32; rate value `[sp+0x268]`) → sends **main event 6**; USB event 10 (`0x9234`) = data/buffer handling → sends **main event 12** on watermark conditions; USB event 12 (`0x9364`) = buffer-pointer setup (`0x20204A80` + `0x2000` slots).
2. **USB DMA setup `0xD290`** (sole `BL` caller `0x1B996`; reached via `0x1B940` from main event 6 and from the USB-init tree): this is where PCM meets FlexIO. It **clears FLEXEN first** (CTRL `&= ~1`, `0xD2E6–0xD2EC`), programs USB endpoint DMA descriptors at `0x400E9000 + idx*0x20` with **destination SHIFTBUFBIS0 (`0x401B0280`)** — and, in the large branch (arg0 > `0x2B10FF`), a second channel with destination **SHIFTBUFBIS2 (`0x401B0288`)** — sets **SHIFTSDEN = 1** (small branch, `0xD462–0xD468`) or **SHIFTSDEN = 5** (large branch, `0xD5DA–0xD5E2`, shifters 0+2), then **CTRL |= 1 (FLEXEN) at `0xD5E6–0xD5F2`** and returns 1.
3. **First sample path:** USB isochronous OUT → endpoint DMA → SHIFTBUFBIS0 → shifter 0 (transmit, timer-0 clock) → DATA pin 17 (B1_01) → DAC. No CPU copy of PCM into SHIFTBUF exists anywhere in the image (the only SHIFTBUF writes outside `0xD6C0`'s prime are the DMA-destination pointers in `0xD290`).
4. **Mute/unmute at audio start:** there is **no** mute, unmute, or volume-ramp step on the audio-start path. Mute is `0xB5C8` (reg 0x56 for the 9039), called at volume init and on UI mute events (main event 8) only. The first sample is gated only by (a) IO30 (amp — HIGH only after main event 11) and (b) the DAC's own register state from §6.5. Volume is already applied (regs 0x4A/0x4B groups) before any audio can flow.
5. **What has to have happened first, in order:** board init → FlexIO init (FLEXEN) → I2C init → detect (IO27/IO28 HIGH) → per-DAC register phase → USB ADC thread init (`0x130F8`) → USB host enumerates and sends a sample-rate/format event → main event 6 → `0xD608` + `0xD6C0` (mode 0) + `0x1B940` → `0xD290` (SHIFTSDEN set, FLEXEN re-set) → first USB packet → DMA → SHIFTBUF → DAC, with IO30 HIGH (main event 11) for the amp to pass it.
**Audio-start verdict: PINNED to the mechanism above, with two UNVERIFIED points (U-F9):** whether `0xD290`'s DMA is armed before or after the first USB packet arrives, and whether `0x1B940` / `0x19A0C` reprogram TIMCMP per sample rate (not traced). Bench check: scope the DATA pin (B1_01) and BCLK from USB plug-in, and read TIMCMP0/1/2 (`0x401B0500/04/08`) after a sample-rate change.

## §7. Flagged build divergences (stock vs the build, per the bench facts)

| # | Divergence | Consequence | Severity |
|---|---|---|---|
| D1 | **IO27/IO28 driven LOW** (old docs) instead of HIGH at detect | DAC held off (enable/CHIP_EN low): **no ACK at 0x48, 0x49, or any address, on any bus**. This alone explains the bench symptom. | Fatal |
| D2 | **LPI2C3 muxed onto SD_B1_09/10** (old docs) instead of AD_B1_06/07 | I2C traffic on pads not wired to the DAC (SCL pin 15 / SDA pin 16): **no ACK**, whatever the GPIO levels. Stock: mux `0x401F8114`/`0x401F8118` mode 1, SION 1, daisy 2, pad `0x8B8` (open-drain). | Fatal |
| D3 | **FlexIO init without the FLEXEN set** — e.g. copying the re-init call shape (mode = 0) for the boot call, or dropping the CTRL \|= 1 step | Module never enabled: **no BCLK/LRCLK ever**, silence even with a perfectly configured DAC. The boot call must pass the equivalent of mode = 1 (or set FLEXEN explicitly). | Fatal if present |
| D4 | **`0xD258` writes silently dropped by the `0xF6F8` gate** — follows from D1, listed separately because it survives a pads-only fix | If the build fixes the pads (D2) but keeps IO27/IO28 LOW, the DAC ACKs the reg-0x40 read, but **every** register write returns 0 with zero bus traffic: reg 0 = 0x80/0x02 never lands, 0x3B/0x3A never written, volume regs never written. DAC stays in reset defaults. | Fatal (masked by D1) |
| D5 | **Skipping the 128-register readback** (or the whole per-DAC phase) | RAM table `0x2000032E` unpopulated → later volume (regs 0x4A/0x4B), mute (reg 0x56) and filter writes patch stale/zero bytes. Audio may flow but volume/mute are broken. | High |
| D6 | **Skipping reg 0 = 0x80, 10 ms, reg 0 = 0x02, 10 ms** | DAC never leaves its reset defaults (the two writes are the only reg-0 writes in the whole detect path). | High |
| D7 | **IO30 behaviour not reproduced** — e.g. left HIGH from boot, or never driven HIGH on stream start | HIGH from boot: amp on during detect/plug transients (pop/click, possible speaker stress). Never HIGH: **silence despite DAC output** (amp off). Stock: LOW until first stream event, HIGH only while a channel is active. | Medium |
| D8 | **Clock-gate order** — GPIO writes before the GPIO1/GPIO2 gates, FlexIO writes before the FlexIO2 gate, GPT1 wait before the GPT1 gate | Writes to a gated peripheral are dead: pins never move / timer never runs, which looks exactly like "DAC never ACKs" (GPIOs) or "wait hangs" (GPT1). Stock: gates first (`0xF108`/`0xF10E`, `0xD6F6`, GPT1 gate at clock init). | Fatal if present |

(Worker F's original D5 — "TIMCMP1 computed differently, stock uses heap_buf_ptr / 48000 − 1" — is **resolved by worker D** (§1 R1): TIMCMP1 = mclk/rate − 1. It is not a divergence.)

## §8. Build checklist (ordered — "do this, in this order"; no code, values only)

1. **Reset/clocks.** Boot clock tree; enable GPT1 gate (kCLOCK_Gpt1 = `0x114`, CCGR1 CG10) and set GPT1 prescaler = IPG_Hz/1,000,000 − 1 so CNT ticks at ~1 MHz (1 count ≈ 1 µs); 1 ms SysTick.
2. **Clock gates for GPIO.** Enable kCLOCK_Gpio1 (`0x11A`, CCGR1 CG13) and kCLOCK_Gpio2 (`0x1E`, CCGR0 CG15) **before any GPIO write**.
3. **Pin muxes (board init).** LPI2C3: AD_B1_06 SDA / AD_B1_07 SCL, mode 1, SION 1, daisy 2, pad `0x8B8` (open-drain, external pull-ups). LPI2C1 (OLED): SD_B1_04 SCL / SD_B1_05 SDA, mode 2, daisy 0, pad `0x8B8`. FlexIO2: B0_12 D12, B0_13 D13, B1_01 D17, B1_02 D18, all mode 4. GPIO1_IO27/28/30 (AD_B1_11/12/14) mode 5, pad `0x8`; GPIO2_IO28/29 (B1_12/13) mode 5, pad `0x8`; GPIO2_IO27 (B1_11) mode 5 **input**; buttons AD_B0_01/02/03/09/10 + AD_B1_01 mode 5 input, pad `0xA008`. **Do not mux anything to LPI2C2.** (SD_B1_09/10 are FlexSPI flash data lines under stock — §1 R4 — not DAC pins and not reset-default.)
4. **GPIO init levels.** Drive all five outputs LOW: IO30 LOW, IO27 LOW, IO28 LOW, GPIO2_IO28 LOW, GPIO2_IO29 LOW.
5. **FlexIO2 init (before I2C init).** (a) Enable FlexIO2 clock gate (`0x300`, CCGR3 CG0). (b) CTRL = 2 (SWRST), then CTRL = `0x40000000` (DBGE = 1, FLEXEN = 0). (c) SHIFTSDEN = 0, SHIFTSIEN = 0. (d) Shifter 0: SHIFTCTL0 = `0x00031102` (transmit, timer 0, pin 17 output), SHIFTCFG0 = `0x00000001`. (e) Timer 0: TIMCTL0 = `0x01C31201` (dual 8-bit baud, internal trigger = shifter-0 flag, pin 18 output), TIMCFG0 = `0x00000200` (enable on trigger high), TIMCMP0 = ((mclk/rate)>>6 − 1) | `0x3F00`. (f) Timer 1: TIMCTL1 = `0x22030C83` (single 16-bit counter, external trigger = pin 17, pin 12 output, pin polarity 1), TIMCFG1 = `0x00000100` (enable on timer-0 enable), TIMCMP1 = **mclk/rate − 1** (511 at 48 kHz). (g) Timer 2: TIMCTL2 = `0x01C30D01` (dual 8-bit baud, internal trigger = shifter-0 flag, pin 13 output), TIMCFG2 = `0x00000200`, TIMCMP2 = `0x3F00`. (h) CTRL |= `0x4` (FASTACC). (i) **CTRL |= `0x1` (FLEXEN = 1)** — do not skip this on the boot path. (j) SHIFTSTAT = 1 (clear shifter-0 flag); wait for SHIFTSTAT bit 0; SHIFTBUFBIS0 = `0xFFFFFFFF`. For DSD rates (≥ 2,826,240): also configure shifter 2 (SHIFTCTL2 = `0x00030C02`, SHIFTCFG2 = `0x00000001`, pin 12), skip timer 1, prime SHIFTBUF0/2 with `0x55555555`.
6. **I2C init.** Create only idx3 (DAC) at **100,000 Hz** and idx1 (OLED) at **400,000 Hz**. No idx2/idx4. No bus traffic in init.
7. **Enable sequence (detect), exact order and delays.** (a) IO30 LOW. (b) IO28 **HIGH**. (c) Delay **10 ms**. (d) IO27 **HIGH**. (e) Delay **2 ms**. (f) IO28 HIGH again (redundant, keep it). (g) GPT1 wait **10 counts ≈ 10 µs** (µs, not ms). (h) IO27 HIGH again (redundant, keep it). (i) Delay **100 ms** (settle). Pin state at first read: IO30 LOW, IO28 HIGH, IO27 HIGH, GPIO2_IO28/29 LOW.
8. **First I2C read.** Read DAC reg **0x40**, bus LPI2C3, slave 7-bit **0x48** (8-bit `0x90`). If it fails: stop — DAC not found, do not run the register phase.
9. **Identification.** `reg0x40 & 0xFC`: `0x40`→9018, `0x70`→9038, `0xA8`→9038PRO (print only), `0xC0`→9118, `0xD0`/`0xD4`→9218, else `(reg & 0x1C)==4`→9028. If ID still 0, read reg **0xE1**: `0x50`/`0x52` → **9039 (Q2M)**; `0x63` → 90391 (PRO). If ID still 0, stop (return not-found).
10. **Per-DAC register phase — 9039/90391 only.** (a) Write reg 0 = **0x80** (requires IO27 HIGH). (b) Delay **10 ms**. (c) Write reg 0 = **0x02** (requires IO27 HIGH). (d) Delay **10 ms**. (e) Read regs **0–127** (128 reads, no delays between them) into the RAM table. (f) If `(table[0x3B] & 0xF) != 1`: write reg **0x3B = (table[0x3B] & 0xF0) + 1** (requires IO28 HIGH), no delay after. (g) **PRO only:** write reg **0x3A = table[0x3A] | 0x40** (requires IO28 HIGH), no delay after. (h) For other DAC IDs use their own phase from §6.5 (9118/9218: flash tables + 5 ms per write; 9018: readback + patched writes, no delays; 9028: readback + patched writes; 9038: `table[0xE] |= 0x80` write + filter-select: reg 0x27 bits → 3, reg 0x2D bit 0 → 1).
11. **Post-detect threads.** Create the USB ADC thread and the LCD thread (order: USB first, LCD second, as stock). No I2C traffic from thread creation itself.
12. **IO30 LOW again** immediately after detect (amp stays off).
13. **Volume init.** Mute-bit helper on reg 0x56 (9039, mask `0xFF` for channel 0); map the stored volume words (`0xC000` defaults → volume byte `0x41` = 65 via `1 − high_byte`); write volume regs **0x4A/0x4C/0x4E/0x50** (channel group 1) and **0x4B/0x4D/0x4F/0x51** (channel group 2) with the transformed byte (×2 then +`0x20`/`0x10` per the mute-flag branch — see §6.5); post UI event 6 (volume display). All DAC writes here require IO27/IO28 HIGH (gate `0xF6F8`).
14. **Event loop + audio start.** Run the UI event loop; on USB sample-rate/format events, run DMA-stop → FlexIO re-init **with mode = 0** (no FLEXEN in init) → USB DMA setup: clear FLEXEN, program endpoint descriptors with destination SHIFTBUFBIS0 (`0x401B0280`, second channel SHIFTBUFBIS2 `0x401B0288` in the large branch), SHIFTSDEN = 1 (or 5), **FLEXEN = 1**. First PCM then flows USB → DMA → SHIFTBUF → DATA pin 17. Drive **IO30 HIGH only when a stream/channel starts** (event 11), and LOW again when the last channel stops; keep it LOW during every re-init, sample-rate change, and firmware update.
15. **Never do:** never mux LPI2C3 to SD_B1_09/10; never drive IO27/IO28 LOW after board init; never create LPI2C2; never write a DAC register while IO27/IO28 is LOW (the write will be silently dropped); never set FLEXEN = 0 and forget to re-set it on the re-init path.

## §9. What could NOT be determined (UNVERIFIED register — merged, with resolutions marked)

Items marked **RESOLVED** were settled by a worker in this round; they are listed so the record is complete and nobody re-opens them. The rest need the bench check named.

### From the prior report (carried forward, still open)
- **U1 (E1):** Which physical GPIO is CHIP_EN (IO27 vs IO28), and whether IO28 is a rail enable — H1 ranked 1st, H2 2nd, H3 3rd (§4). Settles by **C3** continuity DAC pin 18 → AD_B1_11 vs AD_B1_12 vs 3.3 V rail (power off) + **C1** scope AD_B1_11/AD_B1_12/AD_B1_14 on stock boot.
- **U2:** Exact link from the 1 ms SysTick to the `0x188A0` delay timer (via `0x17DB8`/`0x18438`). Settles by tracing those functions or measuring a `0x188A0(100)` delay on the bench.
- **U3:** Exact scheduler-start call site after `0xF9E0`/`0x10DC8`. Settles by disassembling the tail of those functions.
- **U4:** Full `SystemInit` (`0x8E00`) clock-tree decode. Settles by disassembly against the RM clock-tree chapter.
- **U5:** Purpose of flash scan `0xF748` and who sets settings flag `0x200002F6`. Settles by tracing consumers/writers.
- **U6 (E12/E13):** Function of input pins GPIO2_IO27 (B1_11) and GPIO2_IO19 (B1_03). B1_03 is read at `0xD6D0` (inside FlexIO init) and only printed; B1_11's input is never read anywhere found. Settles by **C11** scope/logic-probe both pads during stock boot and playback; continuity B1_03 → DAC pin 22 (lock) is the prime suspect for B1_03.
- **U7:** Whether the debug-UART generic I2C commands (`0xCE30`/`0xCEB4`) are reachable at runtime (no direct caller found; computed/indirect call not exhaustively excluded). Settles by runtime trace of command table `0x1c941` or a computed-`BLX` search.
- **U8:** Filter-select helper `0xC520` and the exact GPR2 field written by `0x6838`. Settles by disassembly against the RM GPR2 table. Neither affects DAC power/enable.
- **U9:** Whether the build's 16-combination probe ran on the correct pads (AD_B1_06/07) with correct mux/clock. Settles by C4 + C1.
- **U10 (E3):** DAC rails' actual voltages on this board (always-on 3.3 V, or a hardware enable?). Settles by **C2**.
- **U11:** Exact CCGR bit mapping for the GPIO1/GPIO2 clock gates — **PARTIALLY RESOLVED**: worker F verified kCLOCK_Gpio1 = `0x11A` and kCLOCK_Gpio2 = `0x1E` against `fsl_clock.h`. The GPT1 gate `0x114` likewise verifies.
- **U12:** LPI2C3 daisy mapping (value 2 = AD_B1_06/07 ALT1) as a register-level fact — corroborated (earlier RM read + bench facts) but not independently re-derived here. Settles by re-checking RM §18.4.2 against daisy registers `0x401F84DC`/`0x401F84E0`.
- **U13:** V2.21 cross-check rests on `DS03_V221_GAIN_GPIO_FINDINGS.md`'s byte-identity claim; the V2.21 image was not re-disassembled in this job. Settles by re-disassembling the V2.21 detect/board-init call sites.

### New from worker E (pin inventory)
- **E2:** What IO28's load is (rail switch vs second enable vs spare) — H1 vs H1b indistinguishable in firmware. **C2**: measure each DAC rail (pins 1/8/10/31) against the IO28 rising edge on stock boot; then **C7**: same rails in ROM SDP mode (no firmware). Rail 0 V → 3.3 V with IO28 ⇒ IO28 switches that rail. Rail 3.3 V with no firmware ⇒ always-on, IO28 is not a rail switch.
- **E4: RESOLVED by worker D** — MCLK source is FlexIO2 timer 2 on GPIO_SD_B0_13 (24.576 MHz @48 kHz, 22.5792 MHz @44.1 kHz). What still needs bench is only the PCB net: continuity pin 32 → B0_13 (B-1) and scope pin 32 (B-3/B-4).
- **E5: RESOLVED by worker D** — the 4th FlexIO2 pad (B0_13) is MCLK → DAC pin 32.
- **E6:** ADDR0/ADDR1/MODE/RT1 straps (pins 19/20/29/17 → GND) — inferred from 0x48 + working I2C, unmeasured. **C3**: continuity pins 19/20/29/17 → GND.
- **E7:** Analog-output routing (pins 2/3/6/7 → ES9603Q inputs) — inferred from product architecture, unmeasured. Continuity DAC pins 2/3/6/7 → ES9603Q amp input pins; scope for differential audio.
- **E8:** DAC GPIO1/2 destinations (pins 21/22 — automute/lock outputs) — no RT1052 reader in firmware. Continuity pins 21/22 → RT1052 B1_03 (GPIO2_IO19), B1_11 (GPIO2_IO27), LEDs, test points, or NC. Scope B1_03 during playback (it is read once at `0xD6D0` and printed — if it follows lock/automute, that is the tell).
- **E9:** DAC GPIO3–8 wiring (pins 23–28) + pin 28 calibration circuit — reset HiZ / cal-resistor default, no firmware use. Continuity pins 23–28 → anywhere / NC. Pin 28: check for an external calibration circuit (ES9312-style) vs open.
- **E10:** Ground-plane ties (pins 4/5/11/30/33) — unproven by firmware (near-certain by design). Continuity pins 4/5/11/30/33 → GND plane.
- **E11:** DVDD internal 1.2 V (pin 9) — inferred from datasheet, unmeasured. **C2** bonus: pin 9 ≈ 1.2 V when DAC is up; 0 V ⇒ DAC internal regulator dead.

### New from worker D (I2S)
- **B-1:** PCB continuity: does each RT1052 pad actually reach the DAC pin in §3.1? (D12→pin 13, D13→pin 32, D17→pin 14, D18→pin 12.) Power off, multimeter continuity (beep mode) from each RT1052 pad to the ES9039Q2M pin.
- **B-2:** Is there a continuous MCLK on D13, or does timer 2 pause when the TX shifter empties? Timer 2's enable is gated by the shifter-0 status flag (TIMENA=2) — by design it pauses on TX underrun. Scope GPIO_SD_B0_13 while playing 48 kHz PCM: expect a continuous 24.576 MHz square wave. Any gaps/phase jumps at DMA buffer boundaries show the gating.
- **B-3:** Are BCLK (D18) and LRCLK (D12) bit-exact at the DAC? (BCLK 3.072 MHz, LRCLK 48 kHz, 64 bits/frame at 48 kHz.) Scope D18 + D12 together at 48 kHz PCM: BCLK 3.072 MHz, LRCLK 48 kHz, 32 BCLKs per WS half, WS falling edge aligned to the first bit of the left word. Repeat at 44.1 kHz (BCLK 2.8224 MHz) and 192 kHz (BCLK 12.288 MHz).
- **B-4:** Is timer 2's D13 output a continuous 24.576 MHz clock or a 64-cycle burst? TIMCMP2=`0x3F00` (upper byte 63 = 64 bits/frame) is the baud-mode frame length. Scope D13 alone at 48 kHz PCM over several milliseconds: count edges — continuous 24.576 MHz = 24,576 edges/ms; a 64-cycle burst per frame = 64 edges per 20.8 µs frame with silence between.
- **B-5:** L/R phase: does the first DMA word land in the left channel? Decoded polarity says left-first, but the DAC's TDM_CHx_CONFIG registers (Reg 64–65) or the buffer layout could swap it. Play a file with signal in the left channel only (right silent). Check which DAC output (L or R) carries signal.
- **B-6:** DSD left/right assignment and DSD64 path. Which of D12/D17 is DSD-left? Is DSD64 really DoP on the single DATA pin? Does native DSD actually play? (a) Play a DSD128 file with left-only content; check which output carries it (D12 vs D17). (b) Play a DSD64 file; scope D12 (expect no DSD data — only the LRCLK timer would be absent and D17 carries 32-bit DoP words) vs D17. (c) Read back DAC Reg 64/65 over I²C after DSD playback to see the DSD source mapping.
- **B-7:** 768 kHz / 705.6 kHz MCLK. Firmware formulas give 98.304 MHz (768 kHz) / 90.3168 MHz (705.6 kHz), above the DAC's 50 MHz absolute max MCLK. Is the DAC configured to divide MCLK, or are these rates never driven? Play a 768 kHz file; scope D13 (expect 98.304 MHz if the formula holds) and read back the DAC's clock/ACG registers over I²C (Reg 1 SYS MODE CONFIG, ACG settings) to see whether MCLK is divided. If the player refuses 768 kHz, the rate-change path caps it.
- **B-8:** GPIO_SD_B1_03 (FLEXIO2_D19) board function. Firmware reads it once as a GPIO input and prints it; the image gives no hint what the strap means. With the player powered, measure the voltage on SD_B1_03 (high/low?) and check whether it changes with DAC presence, board revision, or headphone insertion. Compare against the `"flex io init"` log's 4th value.
- **B-9:** FlexIO2_CLK_SEL=0 = Audio PLL vs Video PLL. SDK table says Audio PLL; RM Rev. 5 CSCMR2 field text swaps Audio/Video for SEL=0/2. Scope D13 at 48 kHz: 24.576 MHz proves Audio PLL (786.432/16/2). A Video-PLL source would give a different (non-audio) frequency. Same measurement as B-3/B-4.
- **B-10:** `0x1B940` struct[0] clamp constant 22,577,152 vs DSD512's 22,579,200 (differs by 2,048). Intentional or a firmware quirk? Play DSD512 and read OCRAM `0x2021FF74` (via a debugger or the firmware's own log, if any). The 2,048 difference is 0.009% and likely immaterial.
- **B-11:** `0x1B940` arg3 = `0x100008A9` (from the rate-change path `0x101A8`–`0x101B0`). Meaning undecoded; stored to `[0x200002E8]` and used as a nonzero flag in `0xD290`. Trace the value's origin in the rate-change path — a firmware-reading task, not a bench task. Low priority.
- **B-12:** DMAMUX 32-bit word-access mapping (e.g. `[0x400EC004]` |= `0x80000001`). Immaterial to the pin assignment (the TCDs themselves prove which shifter each DMA channel feeds). No bench check needed; a register-level read of DMAMUX after DMA start would settle it if ever required.
- **B-13:** First/last GPR1 field writes in the `0x6938` sequence (bit positions of the calls at `0x397C` and `0x39AE`). Moot for audio (SAI is unused). A disassembly read of the enclosing function's r2 setup before `0x3970` would settle it; no bench check needed.
- **B-14:** Whether the DAC is in hardware mode or software (I²C) mode, and its exact input-format register settings (INPUT_SEL, DSD_CHx_SOURCE, TDM_CHx_CONFIG, ACG). Read back DAC registers 1, 57, 64, 65 over I²C after playback starts, and check the HW-mode strap pins (SCL/SDA/HW1/HW0, ADDR1/HW2, ADDR0/MUTE_CTRL) on the PCB.

### New from worker F (boot timeline)
- **U-F1: RESOLVED by worker D** — timer-pin roles decoded (§3.2).
- **U-F2:** First BCLK edge timing relative to DAC enable (does any clock edge occur before IO27/IO28 rise?) — timers are trigger-gated (TIMENA 1/2), static analysis cannot pin the trigger state. Scope BCLK + IO27 + IO28 + I2C SDA together from reset; note the first BCLK edge vs the first I2C START.
- **U-F3: RESOLVED by worker D** — TIMCMP1 = mclk/rate − 1 (511 at 48 kHz).
- **U-F4: RESOLVED by worker D** — timer 1 TRGSEL = 34 is PININPUT(17), the TX data pin.
- **U-F5:** Exact trigger that posts main event 11 (IO30 HIGH) — fn `0x108A8` is reached only via function-pointer word `0x000108A9` at file offsets `0xD98` and `0x1D434`. Runtime trace of queue sends to the main-task queue (`0x20000324`): note which USB/button action produces event 11; or identify the owner of the table at `0x1D434`.
- **U-F6:** `[sp+0x5b]` sub-branch in main event 6 (param == 0) — written only as 0 (`0xFC4C`, `0x101D6`), never set to 1 anywhere found. Search all writes to that stack slot's address range; or observe whether event 6 with param 0 ever takes the `0x101D2` path.
- **U-F7:** Writer of `[0x200002D5]` (selects the `+0x20` vs `+0x10` volume offset in `0xB880`). Search writers of `0x200002D5`; read it at volume-init time under stock (decides whether boot volume regs get `0xA2` or `0x92`).
- **U-F8:** Meaning of reg 0 = 0x80/0x02, reg 0x3B low-nibble == 1, reg 0x3A bit 6 (PRO). ESS ES9039Q2M datasheet register map, regs 0x00/0x3A/0x3B.
- **U-F9:** Whether `0xD290` DMA is armed before/after the first USB packet; whether `0x1B940`/`0x19A0C` reprogram TIMCMP per sample rate. Scope DATA (B1_01) + BCLK from USB plug-in; read TIMCMP0/1/2 (`0x401B0500/04/08`) after a sample-rate change.
- **U-F10:** `0xC520` arg-1 branch (filter select). Not traced; 9038-only, not needed for the 9039. Disassemble `0xC5D6–0xC684` if a 9038 build ever needs it.
- **U-F11: RESOLVED by worker D** — `0x30D0` is the set-audio-clock function (Audio PLL + FlexIO2 mux/dividers).
- **U-F12: RESOLVED by worker D** — shifter config B is the DSD path (rate ≥ 2,826,240), not dead code.
- **U-F13:** Exact IPC primitive behind `0x17978`/`0x179B8` (queue send/receive wrappers around `0x18918`/`0x17630`). Event flow is pinned; the FreeRTOS primitive is not. Disassemble `0x18918`/`0x17630` if the build needs an exact IPC match.

### Ranked bench checks that decide the case (from the prior report, updated)
1. **C1 — Scope IO27, IO28, IO30 on STOCK boot.** Probe AD_B1_11 (IO27), AD_B1_12 (IO28), AD_B1_14 (IO30) from power-on through the first I2C transaction. Expect: all three LOW at board init; IO30 stays LOW; IO28 rises HIGH, IO27 rises HIGH (10 ms / 2 ms / ~10 µs spacing), 100 ms settle, then I2C traffic on AD_B1_06/07. Then scope the same three pads under the build: if IO27/IO28 stay LOW, Gap D1 is confirmed. Also scope AD_B1_06/07 during the build's detect attempt — traffic on SD_B1_09/10 instead confirms Gap D2.
2. **C2 — Multimeter: DAC rails + CHIP_EN, stock vs build.** AVCC_DAC1 pin 1, AVCC_DAC2 pin 8, AVDD pin 10, VCCA pin 31 (all expect 3.3 V), CHIP_EN pin 18 (expect 3.3 V under stock at/after detect), DVDD pin 9 (bonus, expect ~1.2 V). Branching: a rail 0 V under build but 3.3 V under stock → a firmware-controlled enable the audit missed (contradicts §5, major finding); all rails 3.3 V both, CHIP_EN 3.3 V stock but 0 V build → enable line is the culprit; all rails + CHIP_EN right under both, still no ACK → DAC chip dead/damaged or SCL/SDA continuity broken (AD_B1_06/07 ↔ DAC pins 15/16); AVDD present but DVDD pin 9 at 0 V → DAC internal regulator dead → dead chip.
3. **C3 — Continuity: DAC pin 18 → which RT1052 pad (settles §4).** Power off: pin 18 → AD_B1_11 (IO27), AD_B1_12 (IO28), or any 3.3 V rail. Also: pin 15 (SCL) → AD_B1_07; pin 16 (SDA) → AD_B1_06; pin 19 (ADDR0) → GND; pin 20 (ADDR1) → GND; pin 29 (MODE) → GND. Single most informative continuity check in the job.
4. **C4 — Which pads does the BUILD mux for LPI2C3 (decides D2).** In the build's source or by reading its mux registers: which pads get mode 1 for LPI2C3, daisy/pad-config values? Compare with stock (mux `0x401F8114`/`0x401F8118` mode 1, daisy 2, pad `0x8B8`, SION 1). Also scope SD_B1_09/10 during the build's detect attempt.
5. **C5 — GPIO clock gates in the build.** Does the build enable GPIO1/GPIO2 clock gates before writing the DAC GPIOs (stock: `0x3F30(0x11A)` / `0x3F30(0x1E)` at `0xF108`/`0xF10E`)? If the build's GPIO writes are dead because the clock gate is off, the pins never move — looks exactly like "DAC never ACKs".
6. **C6 — Mux registers stock vs build, incl. SD_B1_10 (CORRECTED expectation).** Via the stock debug console or a debugger, read `0x401F81FC` (SD_B1_09 mux), `0x401F83EC` (SD_B1_10 pad), `0x401F84D8` (LPI2C2 SDA daisy), `0x400FC070` (CCM_CCGR2) under stock and under the build. Expect stock: SD_B1_09/10 mux = **mode 1 (FlexSPI, pad `0xB9`)**, NOT reset-default (see §1 R4); daisy untouched; CCGR2 CG4 (LPI2C2 gate) off.
7. **C7 — CHIP_EN with no firmware running.** Hold Vol Down at boot to enter ROM SDP mode (VID 1FC9 PID 0x0130) and measure DAC pin 18. 3.3 V with no firmware running → CHIP_EN strapped/hardware-pulled (enable hypothesis H3 gains); 0 V → firmware-driven (IO27/IO28) and the levels are the whole story.
8. **C8 — Console I2C test under stock.** Using the stock debug-UART console, issue `i2c_read_byte` (table `0x1c941`) for bus 3, slave `0x48`, reg `0x40` — and for bus 2, any slave — after boot. Expect bus 3 returns the reg-0x40 value; bus 2 NAKs/errors for every slave.
9. **C9 — SD_B1_10 electrical state under stock + PCB inspection.** Measure SD_B1_10 (voltage, pull-up/down) under stock; inspect the PCB around SD_B1_10 for what is wired to that net. Low priority for the DAC — closes the LPI2C2 anomaly. (Note: it is a live FlexSPI DATA2 line, §1 R4.)
10. **C10 — DAC-write gate sanity (after the ACK is fixed).** Once the DAC ACKs, verify the build's DAC register writes land (read back reg 0 after writing `0x80` then `0x02`, per §6.5). A build that leaves IO27/IO28 LOW will have all writes silently dropped (divergence D4).
11. **C11 — The two unidentified inputs (low priority).** Scope/logic-probe GPIO2_IO27 (B1_11) and GPIO2_IO19 (B1_03) during stock boot and playback. Neither is an output and neither can power the DAC.

## §10. Sources and worker files

- `~/workspace/kh-fw/DS03_FIRMWARE.BIN` — stock V9.76E, 122,880 B (all addresses are file offsets = loaded addresses, base 0).
- `~/workspace/ds03-dac-power/DS03_DAC_POWER_FINDINGS.md` — prior synthesis (power/enable verdict, detect trace, bench checks C1–C11, U1–U13).
- ESS ES9039Q2M datasheet v0.2.3 (https://www.esstech.com/wp-content/uploads/2026/05/ES9039Q2M_Datasheet_v0.2.3.pdf): Table 1 pp. 11–12; Table 2 Mode p. 13; Table 3 I2C addresses p. 13; Tables 11–13 PCM/TDM/DSD pin connections pp. 28–30; GPIO Pin Descriptions p. 26; Calibration Resistor p. 48; Recommended Power Up/Down Sequence p. 51; Register 0 p. 60, Register 1 p. 61, Register 34 p. 67, Registers 37–45 pp. 68–74, Register 57 p. 78, Register 59 p. 79.
- NXP MCUX SDK headers (local copy): `~/workspace/zephyrproject/modules/hal/nxp/mcux/mcux-sdk/devices/MIMXRT1052/MIMXRT1052.h` (FLEXIO1_BASE `0x401AC000`, FLEXIO2_BASE `0x401B0000`, GPIO1_BASE `0x401B8000`, GPIO2_BASE `0x401BC000`, SAI1_BASE `0x40384000`, SAI2_BASE `0x40388000`, SAI3_BASE `0x4038C000`, LPI2C1–4_BASE `0x403F0000`–`0x403FC000`, IOMUXC_GPR_BASE `0x400AC000`); `.../devices/MIMXRT1052/drivers/fsl_iomuxc.h` (all `IOMUXC_GPIO_*` macros cited); `.../drivers/flexio/fsl_flexio.h` (trigger encodings, timer enable conditions); `.../drivers/flexio/i2s/fsl_flexio_i2s.c` (NXP stock FlexIO I2S master config — the PCM config matches it field-for-field); `.../devices/MIMXRT1052/drivers/fsl_clock.h` (clock-gate enums, CCM tuples).
- Worker reports (the synthesis is built from them; read them for the full per-address evidence): [worker-d-i2s.md](sandbox://workspace/ds03-dac-power/worker-d-i2s.md) (475 lines), [worker-e-pins.md](sandbox://workspace/ds03-dac-power/worker-e-pins.md) (369 lines), [worker-f-boot.md](sandbox://workspace/ds03-dac-power/worker-f-boot.md) (498 lines).
- Tooling: Capstone Thumb-2 disassembly (venv at `/home/hatch/workspace/f-audio-pkf/analysis/venv/lib/python3.12/site-packages`) + GNU objdump cross-checks (delay/helper tails verified with `arm-none-eabi-objdump` where noted).

**Scope reminder:** read-only audit. No firmware was written, modified, built or flashed. The next step is bench checks C1–C3, not code.
