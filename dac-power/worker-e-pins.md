# Worker E — RT1052 → ES9039Q2M pin inventory (stock V9.76E)

**Source image:** `~/workspace/kh-fw/DS03_FIRMWARE.BIN` (stock V9.76E, 122,880 B; file offset = address, base 0).
**Method:** read-only audit. Capstone Thumb-2 disassembly (venv
`/home/hatch/workspace/f-audio-pkf/analysis/venv/`), raw-halfword MOVW/MOVT scan,
32-bit literal-pool word scan, whole-image `BL` census. Cross-checked against the
NXP MCUX SDK headers in `~/workspace/zephyrproject/modules/hal/nxp/mcux/mcux-sdk/devices/MIMXRT1052/`
(`MIMXRT1052.h`, `drivers/fsl_iomuxc.h`) and ESS ES9039Q2M datasheet v0.2.3, Table 1
(32 QFN Pin Descriptions, p. 11–12). No firmware written, modified, built or flashed.
No worker-D result had landed when this was written — I2S function column is marked
"see worker D" as instructed; the pad assignment itself is proven here.

## HEADLINE COUNT

**5 pins proven by firmware + 17 pins inferred (strong evidence, not firmware-proven)
+ 11 pins needing bench continuity = 33 pins (32 QFN + exposed pad 33).**

In the honest split the task asks for: **6 signal pins to the RT1052
(5 proven + 1 inferred, the enable) + 27 strapped / power / ground / analog / status
pins (16 of them inferred — including the 4 analog outputs — and 11 needing bench)**. Detail:

| class | count | pins |
|---|---|---|
| PROVEN — firmware + SDK header pin the RT1052 pad | 5 | 12 DATA_CLK, 13 DATA1, 14 DATA2 (FlexIO2 pads; exact I2S function see worker D), 15 SCL, 16 SDA |
| INFERRED — strong firmware+datasheet evidence, PCB net unconfirmed | 17 | 1, 8, 10, 31 (3.3 V rails); 2, 3, 6, 7 (analog outs → amp); 9 (DVDD internal 1.2 V); 17 (RT1 → GND); 18 (CHIP_EN → IO27/IO28); 19, 20 (ADDR → GND); 21, 22 (GPIO1/2 status outputs, no RT1052 reader); 29 (MODE → GND); 33 (exposed pad → GND) |
| NEEDS BENCH — firmware says nothing about the net | 11 | 4, 5, 11, 30 (ground-plane ties — near-certain by design, still unproven by firmware); 23, 24, 25, 26, 27, 28 (DAC GPIO3–8 wiring); 32 (MCLK source) |

One open item inside the proven count: board init muxes **four** FlexIO2 pads
(B0_12, B0_13, B1_01, B1_02) but the DAC needs only three audio lines
(DATA_CLK, DATA1, DATA2). The 4th FlexIO2 pad's DAC destination — if any —
is pending worker D. If it turns out to be MCLK (DAC pin 32), the proven count
becomes 6 and pin 32 moves out of "needs bench". Until then, pin 32 stays in K.

---

## 1. FULL 32-PIN TABLE (DAC pin → name → RT1052 pad/function → evidence → confidence)

Datasheet authority: ESS ES9039Q2M v0.2.3, Table 1 (pp. 11–12). "PROVEN" =
firmware instruction(s) at a stated address + SDK macro byte-match.
"INFERRED" = firmware behaviour + datasheet logic force the conclusion, but the
physical PCB net is unmeasured. "BENCH" = firmware cannot speak to the net at all.

| DAC pin | Name (datasheet) | RT1052 pad / function | Evidence | Confidence |
|---|---|---|---|---|
| 1 | AVCC_DAC1 | — (3.3 V rail, no RT1052 pin) | No PMIC/DCDC/GPIO3/4/5 access anywhere in image (see §3). Rail must be powered for the DAC to answer I2C at all; ESS power-up order puts AVCC_DAC1/2 after AVDD/VCCA, before CHIP_EN (datasheet p. 51). Whether it comes straight from USB 3.3 V or through an IO28-driven load switch is a PCB question (§3). | INFERRED — 3.3 V, source UNVERIFIED |
| 2 | DAC1B | — (analog out, ch1 −) → ES9603Q amp input | No firmware can touch an analog pin. DS03 architecture is one ES9039Q2M + dual ES9603Q amps (Omar-verified; Head-Fi review); the DAC's differential outputs have no other consumer on this board. Routing DAC→amp input is product-architecture inference, not firmware. | INFERRED — needs continuity to amp |
| 3 | DAC1 | — (analog out, ch1 +) → ES9603Q amp input | As pin 2. | INFERRED — needs continuity to amp |
| 4 | AGND_DAC1 | — (ground) → common ground plane | Firmware cannot prove any ground tie. Only sensible reading: ground plane with pins 5/11/30/33. | BENCH (near-certain by design) |
| 5 | AGND_DAC2 | — (ground) → common ground plane | As pin 4. | BENCH (near-certain by design) |
| 6 | DAC2B | — (analog out, ch2 −) → ES9603Q amp input | As pin 2. | INFERRED — needs continuity to amp |
| 7 | DAC2 | — (analog out, ch2 +) → ES9603Q amp input | As pin 2. | INFERRED — needs continuity to amp |
| 8 | AVCC_DAC2 | — (3.3 V rail, no RT1052 pin) | As pin 1. | INFERRED — 3.3 V, source UNVERIFIED |
| 9 | DVDD | — (1.2 V, internal regulator OUTPUT, not a supply input) | Datasheet Table 1: "Digital Supply, 1.2 V (Internally Supplied)", 1 µF cap to ground. Nothing to connect to the RT1052; firmware has no role. Bench: expect ~1.2 V when the DAC is up (C2 bonus check). | INFERRED — internal, no net |
| 10 | AVDD | — (3.3 V rail, no RT1052 pin) | As pin 1. ESS order: AVDD first (~200 µs before VCCA). | INFERRED — 3.3 V, source UNVERIFIED |
| 11 | GND | — (ground) → common ground plane | As pin 4. | BENCH (near-certain by design) |
| 12 | DATA_CLK | FlexIO2 pad — one of B0_12 / B0_13 / B1_01 / B1_02, mode 4 (see worker D for which) | Board init muxes all four pads mode 4 (mux regs `0x401F816C`/`0x401F8170`/`0x401F8180`/`0x401F8184`, pad cfgs `0x110B9`/`0x110B9`/`0x11049`/`0x110B9`, calls `0xF25A`/`0xF2A2`/`0xF2E2`/`0xF306`); SDK macros `IOMUXC_GPIO_B0_12_FLEXIO2_D12`, `B0_13_FLEXIO2_D13`, `B1_01_FLEXIO2_D17`, `B1_02_FLEXIO2_D18` match byte-for-byte. Audio engine base is `0x401B0000` = FLEXIO2_BASE per `MIMXRT1052.h` (`FLEXIO1_BASE 0x401AC000`, `FLEXIO2_BASE 0x401B0000`); FlexIO init `0xD6C0` writes CTRL at `0x401B0008` (SWRST then FLEXEN) and calls shifter builder `0x5668` with base `0x401B0000` (`0xD754–0xD75C`). Datasheet default: DATA_CLK = I2S BCLK (PCM, Table 11) / DSD clock (Table 13) / TDM BCLK (Table 12). DAC is always slave in stock: reg 0x39 writes are `0xC0` (PCM) and `0x42` (DSD) — PCM_MASTER_MODE bit 4 = 0 and DSD_MASTER_MODE bit 5 = 0 in both (datasheet p. 78) — so RT1052 drives this pin. | PROVEN pad; function see worker D |
| 13 | DATA1 | FlexIO2 pad — one of B0_12 / B0_13 / B1_01 / B1_02, mode 4 (see worker D) | As pin 12. Datasheet default: DATA1 = I2S WS (PCM) / DSD CH1 (DSD) / TDM WS. Note the counter-intuitive naming: DATA1 is WS, DATA2 is DATA (Table 11). Runtime format switch proven: fn `0xABA0` (gated on DAC ID `0x9039`/`0x90391`, `0xABB2`/`0xABC6`) writes reg 0x39 = `0x42` (INPUT_SEL = DSD) when rate > `0x2B10FF` (≈ DSD64 2.8224 MHz) and `0xC0` (INPUT_SEL = PCM) otherwise (`0xABF4–0xAC08`); reg 1 low nibble is set to 2 (DSD decode) for DSD rates, 1 (TDM decode) for PCM (`0xAD1E–0xAD68`). | PROVEN pad; function see worker D |
| 14 | DATA2 | FlexIO2 pad — one of B0_12 / B0_13 / B1_01 / B1_02, mode 4 (see worker D) | As pin 12. Datasheet default: DATA2 = I2S DATA (PCM) / DSD CH2 (DSD) / TDM DATA. DSD sources default to DATA1/DATA2 (regs 0x40/0x41 `DSD_CHx_SOURCE` defaults 0/1, datasheet pp. 81–82). | PROVEN pad; function see worker D |
| 15 | SCL | **AD_B1_07 → LPI2C3_SCL**, mode 1, SION 1 | Board-init call `0xF200`: mux `0x401F8118` mode 1, daisy `0x401F84DC` val 2, pad `0x401F8308` cfg `0x8B8` (open-drain). SDK macro `IOMUXC_GPIO_AD_B1_07_LPI2C3_SCL` (`0x401F8118U, 0x1U, 0x401F84DCU, 0x2U, 0x401F8308U`) matches byte-for-byte. LPI2C3 base `0x403F8000` (3 movw/movt sites: `0x66CE`, `0x720A`, `0x722C`). DAC I2C at 100 kHz (`0xF0E2–0xF0EC`: idx 3, `0x186A0`). | PROVEN |
| 16 | SDA | **AD_B1_06 → LPI2C3_SDA**, mode 1, SION 1 | Board-init call `0xF1D4`: mux `0x401F8114` mode 1, daisy `0x401F84E0` val 2, pad `0x401F8304` cfg `0x8B8`. SDK macro `IOMUXC_GPIO_AD_B1_06_LPI2C3_SDA` matches byte-for-byte. | PROVEN |
| 17 | RT1 | — (reserved) → GND | Datasheet Table 1: "Reserved. Must be connected to GND for normal operation." No RT1052 pin; no firmware role. | INFERRED — GND, needs continuity |
| 18 | CHIP_EN | **GPIO1_IO27 (AD_B1_11) or GPIO1_IO28 (AD_B1_12)** — see §2 ranking; or strapped 3.3 V (H3) | Datasheet: active-HIGH chip enable. Only IO27/IO28 go HIGH before the first I2C read (§2). No string `CHIP_EN` anywhere in the image. | INFERRED — identity UNVERIFIED, C3 settles it |
| 19 | ADDR1 | — (strap) → GND | Stock uses slave `0x90` (8-bit) = 7-bit `0x48` in every DAC read (`0xD238`, `0xD244`) and write (`0xD258`, `0xD272`); no other DAC slave constant exists; no address scan exists. Datasheet Table 3: 0x48 ⇔ ADDR1 = GND, ADDR0 = GND. No firmware GPIO drives this pin (§3). | INFERRED — GND, needs continuity |
| 20 | ADDR0 | — (strap) → GND | As pin 19 (0x48 ⇔ ADDR0 = GND). In I2C mode this pin is ADDR0, not MUTE_CTRL (that role is HW-mode only). | INFERRED — GND, needs continuity |
| 21 | GPIO1 | — (no RT1052 connection proven) | Datasheet: automute-status output (HW) / regular GPIO (SW). At reset: GPIO1_CFG = 13 = "Automute status – output" (reg 0x25 default, datasheet p. 68) and GPIO1_OE = 1 (reg 0x29 default `0x03`, p. 72) — a **driven status output**, not an input. Stock never writes any DAC GPIO config register on the 9039 path (see §4) and never reads DAC reg 0x2D (GPIO READ). No RT1052 input is wired to it in firmware. It may be NC, or wired to an LED/test point, or to an RT1052 input — bench only. | INFERRED — status output, destination UNVERIFIED |
| 22 | GPIO2 | — (no RT1052 connection proven) | Datasheet: lock-status output. At reset: GPIO2_CFG = 7 = "Lock status – output" (reg 0x25 default) and GPIO2_OE = 1 — a **driven status output**. As pin 21: never configured, never read. One candidate only: the lone RT1052 input read in the whole image is GPIO2_DR bit 19 (`0xD6D0`, inside FlexIO init `0xD6C0`, `ubfx #0x13`), i.e. pad B1_03 / GPIO2_IO19, read once and only printed in the `flex io init = %d,%d,%d,%d` log (`0xD6E4–0xD6EC`) — never acted on. There is **no evidence** tying B1_03 to DAC GPIO2; it is a candidate net to continuity-check, not a finding. | INFERRED — status output, destination UNVERIFIED |
| 23 | GPIO3 | — (unknown) | Datasheet: TDM daisy-chain data out / regular GPIO. At reset: HiZ (Table 1), mode 0 = "Analog shutdown" (reg 0x26 default 0), OE = 0 (reg 0x29). Stock never writes regs 0x26/0x29/0x2A/0x2B/0x2C/0x2E/0x2F for any DAC, and TDM daisy-chain is never enabled (reg 0x3C `TDM_DAISY_CHAIN` never written; single-DAC design). No firmware evidence of any connection. | BENCH — likely NC |
| 24 | GPIO4 | — (unknown) | Datasheet: S/PDIF input (HW modes 16–18 only) / regular GPIO. At reset HiZ, mode 0, OE 0. S/PDIF is never selected in stock: INPUT_SEL is never 3 (reg 0x39 writes are only `0xC0`/`0x42`), reg 0x59 `SPDIF_SEL` is never written, reg 1 bit 3 `ENABLE_SPDIF_DECODE` is never set (reg 1 low nibble is only ever 1 or 2). No firmware evidence of any connection. | BENCH — likely NC |
| 25 | GPIO5 | — (unknown) | Datasheet: DoP enable (HW only) / regular GPIO. At reset HiZ, mode 0, OE 0. DoP decode (reg 1 bit 2) is never enabled (reg 1 low nibble only 1 or 2). No firmware evidence of any connection. | BENCH — likely NC |
| 26 | GPIO6 | — (unknown) | Datasheet: FIR filter select (HW only) / regular GPIO. At reset HiZ, mode 0, OE 0. Filter is selected by register (reg 0x58 writes at `0xBDA2`), not by this pin. No firmware evidence of any connection. | BENCH — likely NC |
| 27 | GPIO7 | — (unknown) | Datasheet: "Connect to Ground" in **HW mode only**; in SW mode a regular GPIO. At reset HiZ, mode 0, OE 0. Stock is in SW/I2C mode, so the HW-mode GND requirement does not apply; the pin may be GND or NC. No firmware evidence either way. | BENCH — GND or NC |
| 28 | GPIO8 | — (unknown) | Datasheet: CAL_RES — the ~50 kΩ integrated calibration resistor, accessible through GPIO8 and terminated to ground (p. 48, Fig. 19); reg 0x22 bit 6 `CAL_RES_ENB` default 0 = calibration resistor enabled. Stock never writes reg 0x22 (no `0x22` in the DAC-write reg census, §4), so the calibration resistor stays enabled. Whether the PCB wires pin 28 anywhere (e.g. to an ES9312-style calibration circuit) or leaves it open is unknown — the internal resistor terminates to ground inside the chip either way. | BENCH — likely NC / cal circuit |
| 29 | MODE | — (strap) → GND (I2C mode) | Datasheet Table 2 (p. 13): MODE = GND ⇔ I2C interface. Stock's I2C traffic to the DAC (reg 0x40/0xE1 reads, reg 0 writes, 128-reg readback) only works in I2C mode, and the DAC answers under stock — so MODE is GND on this board. No firmware GPIO drives it (§3). (Pull-low/pull-high select HW modes; a plain GND tie selects I2C software mode.) | INFERRED — GND, needs continuity |
| 30 | GND | — (ground) → common ground plane | As pin 4. | BENCH (near-certain by design) |
| 31 | VCCA | — (3.3 V rail, no RT1052 pin) | As pin 1. ESS order: VCCA ~200 µs after AVDD, before AVCC_DAC1/2. | INFERRED — 3.3 V, source UNVERIFIED |
| 32 | MCLK | — (oscillator input) → **source unknown** | Datasheet: oscillator input, max 50 MHz. **No RT1052 pad is muxed for MCLK** in the 21 board-init calls, and **no SAI peripheral is ever touched**: SAI1/2/3 bases (`0x40384000`/`0x40388000`/`0x4038C000` per `MIMXRT1052.h`) have zero MOVW/MOVT sites and zero literal-pool words in the whole image — so no SAI1_MCLK output is configured. Clock init does set GPR1 SAI MCLK source selects (`0x6938` calls at `0x397C–0x39A4`, base `0x400AC000` = IOMUXC_GPR_BASE, shifts 6/8/10), but that is NXP clock boilerplate with no SAI behind it. The MCLK source is therefore either an on-board crystal/oscillator (most likely — fixed-frequency, e.g. 45.1584/49.152 MHz class) or the 4th FlexIO2 pad (pending worker D). "A system clock must be present to access registers" (datasheet p. 57) — MCLK is live before detect, from hardware, not firmware. | BENCH — scope pin 32 + continuity to oscillator vs RT1052 pads |
| 33 | Exposed pad | — → GND | Datasheet Table 1 note 1: "Pin 33 is the package pad… Connect to GND." | INFERRED — GND, needs continuity |

### Pins explicitly NOT connected to the DAC (exclusions proven by firmware)

- **SD_B1_09 / SD_B1_10 are NOT DAC I2C.** They are FlexSPI flash data lines under
  stock (see §5 correction): SD_B1_09 mode 1 = `FLEXSPI_A_DATA1`, SD_B1_10 mode 1 =
  `FLEXSPI_A_DATA2` (SDK `fsl_iomuxc.h`), set by pin-init fn `0x3A08` (sole BL caller
  `0x1036E`, inside clock init). LPI2C2_SDA on SD_B1_10 would be mode 3, daisy
  `0x401F84D8` — never used. LPI2C2 base `0x403F4000` has exactly one movw site
  (`0x71F2`, the dead wrapper); no LPI2C2 handle, init, or transfer exists.
- **No other RT1052 pad goes to the DAC.** Board init `0xF100` makes exactly 21
  SetPinMux calls (`BL → 0x6900`, 21 sites, all inside `0xF100`) and 21 SetPinConfig
  calls — the full list is §Q1.4 of the prior report. Of those 21, the DAC accounts
  for 2 (I2C) + 4 (FlexIO2) + 3 (IO27/IO28/IO30 GPIO outputs, of which IO30 is
  amp-path, not DAC) = 9 pads; the other 12 are OLED I2C (2), buttons (6),
  GPIO2_IO27 input (1), GPIO2_IO28/29 amp outputs (2), GPIO2_IO19 input (1).
  No pad is muxed for SAI, MCLK, SPI, or a DAC reset/mute line.

---

## 2. ENABLE — IO27 vs IO28: the evidence, ranked

### The sequence (re-disassembled independently here, agrees with prior report §Q3.4.1)

Board init `0xF100`, `0xF69C–0xF6BE` — all five outputs LOW
(re-disassembled: `0xF69E` IO30 with r0 = 1; `0xF6A6` IO27 with r0 = 0, r1 = 1;
`0xF6AE` IO28 with r0 = 1, r1 = 1; `0xF6B6` GPIO2_IO28 with r0 = 0, r1 = 0;
`0xF6BE` GPIO2_IO29 with r0 = 1, r1 = 0; helpers inverted for GPIO1, straight for GPIO2).

Detect `0xB040` (re-disassembled `0xB040–0xB08C`):

| step | addr | action |
|---|---|---|
| S1 | `0xB048` | IO30 LOW (`bl 0xC4D8`, r0 = 1) |
| S2 | `0xB04E` | **IO28 HIGH** (`bl 0xBF80`, sel = 1, r1 residue = `0x401B8004`, bit 0 = 0 → HIGH) |
| S3 | `0xB056` | delay 10 ms (`bl 0x188A0`, r0 = 10) |
| S4 | `0xB05E` | **IO27 HIGH** (`bl 0xBF80`, sel = 0, r1 = 0 from delay return) |
| S5 | `0xB064` | delay 2 ms |
| S6 | `0xB06A` | **IO28 HIGH again** |
| S7 | `0xB070` | GPT1 wait 10 counts ≈ 10 µs (`bl 0xD0B0`) |
| S8 | `0xB076` | **IO27 HIGH again** (r1 = 10, bit 0 = 0) |
| S9 | `0xB07C` | delay 100 ms — settle |
| S10 | `0xB08C` | first I2C read: DAC reg 0x40 (`bl 0xD238`) |

State at first I2C read: **IO30 LOW, IO28 HIGH, IO27 HIGH, GPIO2_IO28/29 LOW.**

### The write gate (re-disassembled `0xF6F8–0xF740` here)

`0xF6F8(reg)`: reg == 0 → reads GPIO1_DR (`0x401B8000`), tests bit 27
(`and r1, r0, #0x08000000`; `eor r0, r0, r1, lsr #27`); reg != 0 → tests bit 28
(`#0x10000000`, `lsr #28`). Returns `1 ^ bit`. Sole caller `0xD264` inside DAC-write
`0xD258`: a write proceeds only if the corresponding GPIO is HIGH — **reg 0 gated
on IO27, all other registers gated on IO28**. Reads (`0xD238`) are never gated.
Reg 0 is SYSTEM CONFIG: bit 7 SOFT_RESET, bit 6 ENABLE_64FS_MODE, bit 1 DAC_MODE
(datasheet p. 60) — the register that resets the core and enables the datapath.

### Post-detect behaviour (rules out the alternatives)

- `BL → 0xBF80` census: exactly 6 sites in the whole image — `0xB04E`/`0xB05E`/
  `0xB06A`/`0xB076` (detect) + `0xF6A6`/`0xF6AE` (board init). **IO27/IO28 are never
  written again after detect.** A one-time power/enable sequence, not a runtime control.
- `BL → 0xC4D8` census: 10 sites — IO30 is the only GPIO written post-detect
  (UI loop `0xFCBC` LOW after detect; `0xFDD6`/`0xFE38`/`0xFE66`/`0x10138`/
  `0x101DC`/`0x10236` LOW, `0x1020E` HIGH). IO30 is amp-path, not DAC enable
  (LOW at the moment the DAC answers; CHIP_EN is active-HIGH).
- `BL → 0xAA10` census: 2 sites, board init only. GPIO2_IO28/29 never rewritten.
- Helper polarity re-verified by full disassembly of `0xBF80–0xC00A`: sel = 0 → IO27
  mask `0x08000000`, DR_CLEAR `0x401B8088` when level bit 0 = 1 (LOW), DR_SET
  `0x401B8084` when 0 (HIGH); sel ≠ 0 → IO28 mask `0x10000000`, same inversion;
  GDIR ORs the mask → output on every call.

### ESS power order (datasheet p. 51, "Recommended Power Up/Down Sequence")

- Power-up: AVDD enabled ~200 µs before VCCA → then AVCC_DAC1/2 → **then the chip
  can be enabled (CHIP_EN last)**.
- Power-down: CHIP_EN disabled first → AVCC_DAC1/2 → VCCA → AVDD last.

### Ranking — explicitly NOT a fact; only bench continuity (C3) settles it

**H1 — IO27 = CHIP_EN, IO28 = DAC-rail / load-switch enable. Rank 1st (most likely).**
- For: (a) the order matches the ESS power-up sequence exactly — IO28 rises first
  (S2), IO27 second (S4/S8): rail up, then chip enable, exactly as ESS prescribes;
  (b) the 10 ms gap S2→S4 fits a rail/decoupling-capacitor settle, and the 100 ms
  settle (S9) is timed from IO27's final HIGH (S8) — i.e. from CHIP_EN, as it
  should be (the DAC needs time after CHIP_EN before its I2C block answers);
  (c) the write gate special-cases IO27 for reg 0 — the reset/datapath-enable
  register is gated on the chip-enable line, the line the DAC's state depends on;
  (d) IO27 is the last line raised before the settle and the first I2C read.
- Against: no PCB continuity yet; the "rail" half has no direct evidence — if the
  rails measure always-on, IO28's job must be something else (see H1b).
- H1b variant (same rank, different IO28 job): IO27 = CHIP_EN and IO28 = a second /
  redundant enable (both pads tied to pin 18, or IO28 switching only AVCC_DAC1/2
  while AVDD/VCCA are always-on). Firmware cannot distinguish H1 from H1b.

**H2 — IO28 = CHIP_EN, IO27 = rail enable. Rank 2nd (possible, weaker).**
- For: IO28 rises first and the gate polls IO28 for all non-zero registers — the
  bulk of DAC configuration depends on IO28 being HIGH, consistent with "the DAC
  must be enabled for any register write".
- Against: (a) the order violates the ESS sequence — CHIP_EN would rise while the
  rails are still down, and the 100 ms settle would follow the rail (IO27), not
  CHIP_EN; (b) the reg-0 gate is odd under H2 — the reset register gated on a rail
  line rather than on the enable line; (c) IO27 is written last (S8), immediately
  before the settle — which reads as "enable last", not "rail last".

**H3 — one or both lines are something else entirely; CHIP_EN is strapped to 3.3 V.
Rank 3rd (weakest, not excluded).**
- For: CHIP_EN tied to a rail (directly or through a pull-up) is a common cheap
  design; IO27/IO28 could then be a load-switch enable plus a spare, and the
  `0xF6F8` gate would be a software "DAC powered" interlock rather than a hardware
  truth. The gate reads the *live* GPIO levels, so it would still work as an
  interlock even if the lines drove nothing on the DAC.
- Against: (a) if CHIP_EN were strapped HIGH and the rails always-on, the DAC
  would answer I2C whenever the pads are right — yet the build gets no ACK at any
  address, which pushes the failure back to pads/levels rather than to the enable;
  (b) IO27/IO28 have no other purpose anywhere in the image — a designer does not
  dedicate two GPIOs plus a dedicated gate function to lines that do nothing to
  the DAC; (c) the gate's reg-0-vs-rest split (IO27 vs IO28) is a strange shape for
  two unrelated lines.
- Two H3 sub-variants are **excluded** by firmware evidence: (i) *mute line* —
  the DAC has no external mute pin; mute is via register 0x56 or the "Mute all
  channels" GPIO input mode (mode 5), and stock never configures any DAC GPIO to
  mode 5 (regs 0x25–0x28 never written on the 9039 path, §4); (ii) *separate reset
  line* — the 32-QFN pin table has no RESET pin; CHIP_EN is the only enable/reset
  mechanism besides the I2C SOFT_RESET bit.
- What settles H3: C7 (DAC pin 18 voltage with no firmware running — ROM SDP mode,
  Vol Down at boot, VID 1FC9 PID 0x0130: 3.3 V ⇒ strapped/hardware-pulled, 0 V ⇒
  firmware-driven) plus C3 continuity.

**What ONLY bench continuity can settle:** which pad DAC pin 18 connects to
(AD_B1_11 vs AD_B1_12 vs a 3.3 V rail) — bench check C3. Scope (C1) confirms the
rise order on stock; multimeter (C2) shows whether any rail moves with IO28.
No firmware argument can close this; the ranking above is an inference from
sequence order, not a measurement.

---

## 3. POWER — verification that no other RT1052 pin is involved in DAC power

Re-verified here (not re-derived at length); every check below is an independent
re-run against the image, and each agrees with prior report §Q1:

| check | result |
|---|---|
| GPIO3/4/5 DR/GDIR/DR_SET/DR_CLEAR (`0x401C0000`/`0x401C4000`/`0x401C8000`) | **Zero** MOVW/MOVT sites and **zero** literal-pool words for any of the three bases. No GPIO3/4/5 access exists. |
| DCDC `0x40080000`, PMU `0x400A4000` | **Zero** sites, zero literal words. |
| SAI1/2/3 (`0x40384000`/`0x40388000`/`0x4038C000` per `MIMXRT1052.h` — note the prior report's Q1.2 table did not list SAI; this is a new check with the correct bases) | **Zero** MOVW/MOVT sites and **zero** literal-pool words. SAI is never touched. |
| GPIO1 DR `0x401B8000` / GDIR `0x401B8004` / DR_SET `0x401B8084` / DR_CLEAR `0x401B8088` | Exactly the prior report's sites: DR 7 sites (`0x65EA`, `0xE54A`, `0xE576`, `0xE5A4`, `0xEB6C`, `0xF706`, `0xF720` — all reads), GDIR/SET/CLEAR only inside the three helpers. |
| GPIO2 DR `0x401BC000` / GDIR `0x401BC004` / DR_SET `0x401BC084` / DR_CLEAR `0x401BC088` | DR: exactly **one** site, `0xD6D0` (FlexIO init, bit 19 read). GDIR/SET/CLEAR only inside helper `0xAA10` + board-init input clear at `0xF54C`. |
| I2C slaves | Only two live slaves: `0x48` (DAC, LPI2C3, 100 kHz) and `0x3C` (OLED, LPI2C1, 400 kHz). I2C init `0xF0E0` creates only idx 1 and idx 3 (`BL → 0xEC90`: 2 sites, `0xF0EC`/`0xF0FA`); LPI2C2 base `0x403F4000` appears once (`0x71F2`, dead wrapper); LPI2C4 base `0x403FC000` once (`0x7242`, dead wrapper). |
| GPIO-output census (whole image) | Exactly five outputs: GPIO1_IO27/28/30, GPIO2_IO28/29. `BL` counts: `0xBF80` 6 sites, `0xC4D8` 10 sites, `0xAA10` 2 sites. No fourth helper, no direct DR_SET/DR_CLEAR write outside the three helpers. |
| PMIC/regulator strings (whole image) | Zero hits for PF1550/PCA/TPS/LDO/regulat/PMIC/DCDC/load-switch/BD718/DA906/AXP/SY800/MP216/CHIP_EN (prior report §Q1.1; not re-run word-for-word, but the register scan above is the stronger check and agrees). |

### Verdict

**No firmware-controlled regulator, PMIC, DCDC, or load-switch enable exists in stock
firmware — with exactly one carve-out: IO28 itself, under H1, could be a load-switch
enable for one or more DAC rails.** The Q1 search rules out every *other* pin; it
cannot rule out IO28, because IO28 is one of the five known outputs and its load is
a PCB fact. So the precise statement is:

- What firmware **can** tell us: no PMIC exists, no DCDC/PMU register is touched,
  no GPIO beyond the five outputs is ever written, and only two I2C slaves exist.
  There is no firmware-controlled rail enable other than possibly IO28.
- What firmware **cannot** tell us: whether the four 3.3 V rails are tied straight to
  USB 3.3 V, or pass through a fixed (always-enabled) load switch / ferrite / LDO the
  firmware never touches, or pass through an IO28-driven switch. That is a PCB
  question, settled by bench checks C2 (rail voltages stock vs build, and rails vs
  the IO28 edge) and C3 (continuity from each rail pin to USB 3.3 V vs to a switch
  whose enable traces to AD_B1_12), not by firmware.
- Note the ESS order constraint: if IO28 does switch a rail, the AVDD→VCCA ~200 µs
  stagger in the ESS power-up sequence cannot come from firmware (the firmware's
  only power timing is the 10 ms / 2 ms / ~10 µs / 100 ms GPIO spacing) — it would
  have to come from hardware (RC delays or separate switches). If the rails are
  always-on, the ESS stagger is satisfied trivially by the USB rail rising as one.

---

## 4. DAC-side register census — what stock ever configures (bounds pins 21–28)

Whole-image `BL → 0xD258` (DAC write) census: **60 sites** (agrees with prior report).
Register immediates at those sites (lookback ≤ 26 bytes; `ldr` = value from a table/register):

| DAC reg | sites | meaning (datasheet) |
|---|---|---|
| 0x00 | 2 (`0xACD2`, `0xB444` = `0x80` then `0x02`) | SYSTEM CONFIG: `0x80` soft-reset, then `0x02` = DAC_MODE enable |
| 0x01 | 4 | SYS MODE CONFIG (decode enables, SYNC_MODE) |
| 0x02 | 3 | RESERVED (datasheet Register 2: RESERVED) — written back from the readback table |
| 0x05 | 2 | CLK GEAR SELECT |
| 0x07, 0x08 | 5+1 | RESERVED (regs 6–9) — per-DAC patch blocks |
| 0x0A, 0x0B | 2+2 | Interrupt MASKP (regs 10–11) |
| 0x0D, 0x0E | 2+3 | RESERVED (regs 12–14) — written back from the readback table |
| 0x0F, 0x10 | 1+1 | Interrupt MASKN (regs 15–16) |
| 0x27, 0x2D | 3+3 (all inside fn `0xC520`) | GPIO5/6 CONFIG, GPIO READ — **9038-only**: sole `BL → 0xC520` caller is `0xB59E`, inside the ID-0x9038 block |
| 0x2A | 1 (`0xB3B2`) | GPIO INPUT — **9018-only** block |
| 0x39 | 1 (`0xAC08`) | INPUT SELECTION (`0xC0` PCM / `0x42` DSD, fn `0xABA0`) |
| 0x3A | 2 | MASTER ENCODER CONFIG |
| 0x3B | 1 (`0xB4BA`) | TDM CONFIG (low nibble forced to 1 = 2 slots, stereo) |
| 0x40, 0x41 | 1+1 | CH1/CH2 SLOT CONFIG (DSD source / TDM slot) |
| 0x4A, 0x4B | 2+2 | VOLUME CH1 / CH2 (regs 74–75) |
| 0x4C–0x50 | 1+1+1+1+1 | Regs 76–80 (RESERVED per datasheet — written back from the readback table) |
| 0x56 | 2 | DAC MUTE |
| 0x58 | 1 (`0xBDA2`) | FILTER SHAPE |

**Never written by any code path: DAC regs 0x25 (GPIO1/2 CONFIG), 0x26 (GPIO3/4),
0x28 (GPIO7/8), 0x29 (GPIO OUTPUT ENABLE), 0x2B (GPIO WK EN), 0x2C (INVERT GPIO),
0x2E/0x2F (GPIO OUTPUT LOGIC / DAC MODE), 0x22 (DATA PATH CONFIG — MONO_MODE /
CAL_RES_ENB).** The only GPIO-register writes in the image are 0x27/0x2D (9038-only
helper) and 0x2A (9018-only block). For the DS03's ES9039Q2M, **no DAC GPIO is ever
configured, enabled, or read** — pins 21–28 sit at their reset defaults for the
whole life of the firmware (GPIO1 = automute output, GPIO2 = lock output, both
driven; GPIO3–7 HiZ; GPIO8 calibration resistor enabled). DAC reads: only regs
0x40, 0xE1, 0x3A and the per-DAC readback loops (`BL → 0xD238`: 6 sites) — reg 0x2D
(GPIO READ) is never read as a status.

---

## 5. CORRECTION to the prior report — SD_B1_09/10 ARE muxed under stock (FlexSPI, not reset-default)

New finding from this round (not in the prior report). The pin-init function at
`0x3A08` (sole `BL` caller `0x1036E`, inside clock init `0x10368`, i.e. it runs at
boot before the main task) configures:

- AD_B0_12 / AD_B0_13, mode 2, pad cfg `0x10B0`, pad regs `0x401F82DC`/`0x401F82E0`
  = `IOMUXC_GPIO_AD_B0_12_LPUART1_TXD` / `AD_B0_13_LPUART1_RXD` (debug UART) — SDK
  header byte-match.
- SD_B1_06–11, mode 1, pad cfg `0xB9`, daisy regs `0x401F84C8`/`0x401F84A8`/
  `0x401F84AC`/`0x401F84B0`/`0x401F84B4` = FlexSPI-A flash pins:
  SD_B1_06 `FLEXSPI_A_SS0_B`, SD_B1_07 `FLEXSPI_A_SCLK`, SD_B1_08 `FLEXSPI_A_DATA00`,
  SD_B1_09 `FLEXSPI_A_DATA1`, SD_B1_10 `FLEXSPI_A_DATA2`, SD_B1_11 `FLEXSPI_A_DATA3`
  (SDK `fsl_iomuxc.h`; the mux/daisy/pad addresses in the disassembly match the
  macros exactly, e.g. SD_B1_10: mux `0x401F81FC`, daisy `0x401F84B0`, pad `0x401F83EC`).

Consequences:
- Prior report bench check **C6's expectation is wrong**: SD_B1_09/10 mux is NOT
  reset-default under stock — it is FlexSPI mode 1. The C6 check should expect
  mux `0x01`, pad `0xB9` under stock, and compare against the build.
- This does **not** change the LPI2C2 verdict: LPI2C2_SDA on SD_B1_10 is mode 3,
  daisy `0x401F84D8` — never selected. LPI2C2 remains provably unused.
- It **does** change the stuck-low-SDA story on SD_B1_10: the pin is a live FlexSPI
  data line (DATA2), not an unmuxed pin — a low level there is a FlexSPI/flash
  electrical fact (or the build's doing), not an I2C fact. Flagged for worker B.
- It strengthens the exclusion in §1: SD_B1_09/10 are definitively not DAC pins.

---

## 6. WHAT COULD NOT BE DETERMINED (UNVERIFIED register — new items E1–E13)

| # | Item | Status | Exact bench check that settles it |
|---|---|---|---|
| E1 | Which physical GPIO is CHIP_EN (IO27 vs IO28), and whether IO28 is a rail enable | UNVERIFIED — H1 ranked 1st, H2 2nd, H3 3rd (§2); inference from order only | **C3**: continuity DAC pin 18 → AD_B1_11 vs AD_B1_12 vs 3.3 V rail (power off). **C1**: scope AD_B1_11/AD_B1_12/AD_B1_14 on stock boot (expect IO28 HIGH, then IO27 HIGH, 10 ms apart). |
| E2 | What IO28's load is (rail switch vs second enable vs spare) | UNVERIFIED — H1 vs H1b indistinguishable in firmware | **C2**: measure each DAC rail (pins 1/8/10/31) against the IO28 rising edge on stock boot; then **C7**: same rails in ROM SDP mode (no firmware). Rail 0 V → 3.3 V with IO28 ⇒ IO28 switches that rail. Rail 3.3 V with no firmware ⇒ always-on, IO28 is not a rail switch. |
| E3 | Rail source: USB 3.3 V direct vs fixed switch vs IO28 switch | UNVERIFIED — firmware cannot see the PCB | **C2/C3**: continuity from DAC pins 1/8/10/31 to USB 3.3 V vs to a load-switch output; measure rails in ROM SDP mode. |
| E4 | MCLK source and frequency (DAC pin 32) | UNVERIFIED — no RT1052 pad muxed, no SAI touched | Scope DAC pin 32 (expect a fixed clock, likely 45.1584/49.152 MHz class, ≤ 50 MHz); continuity pin 32 → oscillator/crystal can vs any RT1052 pad. Decides together with worker D's 4th-FlexIO-pin result. |
| E5 | The 4th FlexIO2 pad's DAC destination (B0_12/B0_13/B1_01/B1_02 — one pad beyond DATA_CLK/DATA1/DATA2) | UNVERIFIED — pending worker D | Worker D's shifter/timer decode + continuity from the 4th pad to DAC pins 12/13/14/32. |
| E6 | ADDR0/ADDR1/MODE/RT1 straps (pins 19/20/29/17 → GND) | INFERRED from 0x48 + working I2C, unmeasured | **C3**: continuity pins 19/20/29/17 → GND. |
| E7 | Analog-output routing (pins 2/3/6/7 → ES9603Q inputs) | INFERRED from product architecture, unmeasured | Continuity DAC pins 2/3/6/7 → ES9603Q amp input pins; scope for differential audio. |
| E8 | DAC GPIO1/2 destinations (pins 21/22 — automute/lock outputs) | UNVERIFIED — no RT1052 reader in firmware | Continuity pins 21/22 → RT1052 B1_03 (GPIO2_IO19), B1_11 (GPIO2_IO27), LEDs, test points, or NC. Scope B1_03 during playback (it is read once at `0xD6D0` and printed — if it follows lock/automute, that is the tell). |
| E9 | DAC GPIO3–8 wiring (pins 23–28) + pin 28 calibration circuit | UNVERIFIED — reset HiZ / cal-resistor default, no firmware use | Continuity pins 23–28 → anywhere / NC. Pin 28: check for an external calibration circuit (ES9312-style) vs open. |
| E10 | Ground-plane ties (pins 4/5/11/30/33) | UNVERIFIED by firmware (near-certain by design) | Continuity pins 4/5/11/30/33 → GND plane. |
| E11 | DVDD internal 1.2 V (pin 9) | INFERRED from datasheet, unmeasured | **C2** bonus: pin 9 ≈ 1.2 V when DAC is up; 0 V ⇒ DAC internal regulator dead. |
| E12 | Function of the RT1052 input GPIO2_IO19 (B1_03) | UNVERIFIED (prior U6) — read once at `0xD6D0`, only printed | **C11**: scope/logic-probe B1_03 during stock boot and playback; continuity B1_03 → DAC pin 22 (lock) is the prime suspect. |
| E13 | Function of the RT1052 input GPIO2_IO27 (B1_11) | UNVERIFIED (prior U6) — configured as input (`0xF54C` clears GDIR bit 27; mux `0x401F81A8` mode 5, pad `0x401F8398` cfg `0xB008`), never read anywhere found | **C11**: scope B1_11 during boot/playback; continuity to DAC pins / buttons / test points. |

---

## Sources

- `~/workspace/kh-fw/DS03_FIRMWARE.BIN` — stock V9.76E, 122,880 B (all addresses are
  file offsets = loaded addresses, base 0).
- `~/workspace/ds03-dac-power/DS03_DAC_POWER_FINDINGS.md` — prior synthesis (§Q1.4 mux
  table lines 136–187, §Q4 CHIP_EN, §Q5 straps, bench checks C1–C11, U1–U13);
  worker reports worker-a/b/c in the same directory.
- ESS ES9039Q2M datasheet v0.2.3
  (https://www.esstech.com/wp-content/uploads/2026/05/ES9039Q2M_Datasheet_v0.2.3.pdf):
  Table 1 pp. 11–12; Table 2 Mode p. 13; Table 3 I2C addresses p. 13; Tables 11–13
  PCM/TDM/DSD pin connections pp. 28–30; GPIO Pin Descriptions p. 26; Calibration
  Resistor p. 48; Recommended Power Up/Down Sequence p. 51; Register 0 p. 60,
  Register 1 p. 61, Register 34 p. 67, Registers 37–45 pp. 68–74, Register 57
  p. 78, Register 59 p. 79.
- NXP MCUX SDK headers (local copy):
  `~/workspace/zephyrproject/modules/hal/nxp/mcux/mcux-sdk/devices/MIMXRT1052/MIMXRT1052.h`
  (`FLEXIO1_BASE 0x401AC000`, `FLEXIO2_BASE 0x401B0000`, `GPIO1_BASE 0x401B8000`,
  `GPIO2_BASE 0x401BC000`, `SAI1_BASE 0x40384000`, `SAI2_BASE 0x40388000`,
  `SAI3_BASE 0x4038C000`, `LPI2C1–4_BASE 0x403F0000–0x403FC000`,
  `IOMUXC_GPR_BASE 0x400AC000`, `OCOTP_BASE 0x401F4000`);
  `.../devices/MIMXRT1052/drivers/fsl_iomuxc.h` (all `IOMUXC_GPIO_*` macros cited).
- Tooling: Capstone 5.0.7 Thumb-2 (venv
  `/home/hatch/workspace/f-audio-pkf/analysis/venv/`); raw-halfword MOVW/MOVT scan
  and literal-pool word scan written for this job (`/tmp/worker_e_scan*.py`, scratch).

**Scope reminder:** read-only audit. No firmware was written, modified, built or
flashed. The next step is bench checks C1–C3 (in that order), not code.
