# Worker I — DAC GPIO → amp mapping, bias mode, old-claims audit (stock V9.76E)

**Binary:** `~/workspace/kh-fw/DS03_FIRMWARE.BIN` (stock V9.76E, 122,880 B, load base 0; all addresses are file offsets).
**Datasheet authority:** ESS ES9039Q2M v0.1.3, read live from Mouser during this audit
(`ES9039Q2M_Datasheet_v0_1_3-3168946.pdf`). Register listings Reg 37–47 (pp. 60–67),
Register Overview p. 50, GPIO Configuration Table 8 p. 18, GPIO Pin Descriptions Table 9 p. 20,
32-QFN Pin Descriptions p. 8. No C2M / ES9028 / ES9038 map was used.
**Method:** read-only Capstone Thumb-2 disassembly of the binary + BL-target censuses by
instruction-encoding scan (robust to data regions) + raw `movs r0,#imm` scans.
No firmware written, modified, built or flashed. No DAC registers written.

**Provenance note:** `~/workspace/ds03-gain/dis_ds03.txt` is **not** a disassembly — it is a
139-byte file containing a single failed-objdump error line
(`/bin/bash: line 1: .../arm-none-eabi-objdump: No such file or directory`).
Every address cited below was re-disassembled from the binary in this job
(Capstone 5.0.7, venv `~/workspace/f-audio-pkf/analysis/venv/`).

## Verdict (one paragraph)

**No DAC GPIO pin drives any ES9603Q amp pin on the DS03's ES9039Q2M path — not at init,
not later, not ever.** The 9039 code path writes **nothing** to DAC registers 0x25–0x2F,
so all eight DAC GPIOs sit at their v0.1.3 reset defaults for the whole life of the
firmware (GPIO1 = automute-status output, GPIO2 = lock-status output, both driven;
GPIO3–7 HiZ/shutdown; GPIO8 calibration resistor). The only firmware lines that can
touch the amps are RT1052 GPIOs: **GPIO1_IO30** (dynamic — HIGH only while an audio
channel is active, LOW otherwise) is the best-fit candidate for shared **AMP_PDB**
(active-low power-down, HIGH = amp on), and **GPIO2_IO28/IO29** (set LOW once at board
init, never changed) are the best-fit candidates for shared **BIAS_CTRL1/2**. If the
GPIO2 lines are the bias lines, the amps run in **Low Power mode (−98 dB)** from boot to
shutdown — the old "best performance via DAC registers" claim is dead on three
independent grounds (§5a). **Only PCB continuity can prove any of the amp wiring** —
the disassembly proves what the firmware drives, never what a pad is wired to.

---

## §1. The v0.1.3 GPIO register map, reset defaults, and how a DAC GPIO level is (and is not) driven

### §1.1 Map (v0.1.3, Register Overview p. 50 + Reg 37–47, pp. 60–67)

| Reg | Name | Bits | Default | Notes |
|---|---|---|---|---|
| 0x25 | GPIO1/2 CONFIG | [3:0] GPIO1_CFG, [7:4] GPIO2_CFG | **0x7D** | Low nibble = GPIO1 (odd pin), high nibble = GPIO2 (even pin). **Nibble order VERIFIED from the v0.1.3 register map itself** (map table: `GPIO2_CFG GPIO1_CFG`, `GPIO6_CFG GPIO5_CFG`, `GPIO8_CFG GPIO7_CFG`; Reg 37 listing: bits [7:4] = GPIO2_CFG, [3:0] = GPIO1_CFG). Disassembly alone cannot verify nibble order — no code touches these registers on the 9039 path — but the datasheet settles it. |
| 0x26 | GPIO3/4 CONFIG | [3:0] GPIO3_CFG, [7:4] GPIO4_CFG | **0x00** | |
| 0x27 | GPIO5/6 CONFIG | [3:0] GPIO5_CFG, [7:4] GPIO6_CFG | **0x00** | Low nibble = GPIO5. This is the register 0xC520 patches (low 2 bits only). |
| 0x28 | GPIO7/8 CONFIG | [3:0] GPIO7_CFG, [7:4] GPIO8_CFG | **0x00** | |
| 0x29 | GPIO OUTPUT ENABLE | bit 7 = GPIO8_OE … bit 0 = GPIO1_OE | **0x03** | Only GPIO1_OE + GPIO2_OE = 1 at reset. |
| 0x2A | GPIO INPUT (SDB) | bit 7 = GPIO8_SDB … bit 0 = GPIO1_SDB | **AMBIGUOUS — see §1.3** | 1 = enable that pin's input buffer. |
| 0x2B | GPIO WK EN | bit 7 = GPIO8 … bit 0 = GPIO1 | **0x00** | Weak keeper, all disabled. |
| 0x2C | INVERT GPIO | bit 7 = GPIO8 … bit 0 = GPIO1 | **0x00** | 1 = invert that pin's output. |
| 0x2D | GPIO READ (readback enable) | bit 7 = GPIO8_READ … bit 0 = GPIO1_READ | **0x00** | 1 = allow readback of GPIOx_I. **WRITABLE** (see §1.4) — it is a config register, not a pin-level register. |
| 0x2E/0x2F | GPIO OUTPUT LOGIC (16-bit pair, MSB in 0x2F) | [15] GPIO_DAC_MODE, [6] GPIO_SEL, [5:0] AND/OR selectors | **0x0007** (bits 2,1,0 = 1) | Bits [6:0] select AND vs OR vs per-channel for the **status-flag** outputs (vol_min / automute / soft-ramp-done). **Not per-pin output data.** |
| 0xF0 | GPIO READ (live levels, **read-only**) | bit 7 = GPIO8_I_READ … bit 0 = GPIO1_I_READ | — (live) | This is the actual read-only pin-level register. **Firmware never reads it** (D238 census §8: no 0xF0 read anywhere). |

Per-pin config values (Table 8, p. 18; Reg 37–40 listings): **0** = analog shutdown,
**1** = Output 0 (constant 0), **2** = Output 1 (constant 1), **3** = clock output
(GPIO1/5: CLKEN_1FS 1×FS pulse; GPIO2/6: CLK_BCK; GPIO3/7: CLK_DAC; GPIO4/8: CLK_IDAC),
**4** = interrupt, **5** = mute-all-channels (input), **6** = system-mode control (input),
**7** = lock status, **8** = Reserved, **9–11** = PWM1–3, **12** = minimum volume,
**13** = automute status, **14** = soft-ramp-done, **15** = Reserved.
Value 8 never appears anywhere in the firmware (no GPIO-config writes exist on the 9039 path at all).

### §1.2 The key mechanism: there is no GPIO output-data register

On this chip the **only** way firmware can drive a DAC GPIO pin to a level is its
4-bit config nibble: **1 = drive LOW, 2 = drive HIGH**. Registers 0x2E/0x2F do not
carry pin levels — they only choose AND/OR/per-channel combination for status-flag
outputs. Register 0x29 only enables/tristates the output driver; 0x2A only enables
the input buffer; 0x2D only enables readback. So any claim of the form "firmware sets
amp bias by writing register X" must show a write to a **config nibble** (0x25–0x28)
with value 1 or 2 — and on the 9039 path no such write exists (§2).

### §1.3 Reg 0x2A reset default — genuinely ambiguous in the v0.1.3 text

The Reg 42 listing's **Default row reads all 1'b0 (0x00)**, but the per-bit descriptions
mark the 1'b1 (enable) value as "(default)" for **GPIO7_SDB, GPIO5_SDB and GPIO4_SDB**
— which would imply a default of **0x58** (bits 6, 4, 3). The two cannot both be right;
the PDF text extraction does not let me tell which line the "(default)" markers belong
to. I report both readings and do **not** pick one. It changes no verdict in this audit:
the 9039 path never writes 0x2A, no code ever reads 0xF0, so the input-enable state at
reset has no firmware-observable consequence. (Plausibility note, not a finding: bits
6/4/3 = GPIO7/5/4, the pins with HW-mode input/strap roles — GPIO4 S/PDIF input,
GPIO5 DoP enable, GPIO7 GND strap — which would make 0x58 a sensible silicon default.
But that is inference from the pin table, not a verified default.)

### §1.4 Correction to the task brief's shorthand: 0x2D is NOT read-only

The brief called 0x2D "GPIO read, READ ONLY". Per v0.1.3 p. 50, **registers 0x00–0x8E
are read/write; only 0xE0–0xFB are read-only**. Register 0x2D (45) is therefore a
**writable** readback-enable config register: writing bit 0 = 1 enables readback of
GPIO1's input level (which requires GPIO1_SDB set, and is observed at 0xF0 bit 0).
Writing it drives **no pin** and sets **no level**. The genuinely read-only live-level
register is **0xF0** — which the firmware never reads. §6 spells out what 0xC520's
0x2D writes actually do.

---

## §2. Per-pin decode, GPIO1–8, on the 9039 path — VERIFIED: nothing is ever written

**Headline census (encoding-scan, §8):** across the whole image there are exactly
**60** `BL → 0xD258` (DAC write) sites. Writes to registers 0x25–0x2F are:

| DAC reg | Write sites | Where |
|---|---|---|
| 0x27 | 3 | all inside fn 0xC520 (0xC564, 0xC612, 0xC6B4) — 9038-only, never called on the 9039 path |
| 0x2D | 6 | all inside fn 0xC520 (0xC5AE, 0xC5B8, 0xC65C, 0xC666, 0xC6FE, 0xC708) — 9038-only |
| 0x2A | 1 | 0xB3B2, inside the 9018-only block — never executed on the 9039 path |
| 0x25, 0x26, 0x28, 0x29, 0x2B, 0x2C, 0x2E, 0x2F | **0** | **never written by any code path in the image** |

The two loop-variable `BL → 0xD258` sites (0xB28C, 0xB2F8 — the 9118/9218 flash-table
loops) iterate registers 1..0x21 only and cannot reach 0x25–0x2F. The only other raw
I2C-write sites (`BL → 0xE8C8`: 0x8D9E = OLED bus 1 slave 0x78; 0xCEB4 = debug-console
generic I2C write with register/value parsed from UART input, reachability unproven)
carry no fixed DAC GPIO register. **So on the 9039 path, registers 0x25–0x2F are
written zero times.** The 9039 per-DAC block (0xB412–0xB4F8) writes only reg 0
(0x80, then 0x02), conditional reg 0x3B, and (PRO-only) reg 0x3A — then falls through
the 9028 gate (0xB4FA, no) and the 9038 gate (0xB570, no) to return. Later DAC writes
(volume 0x4A/0x4B groups, mute 0x56, filter 0x58, input-select 0x39, reg 1, reg 0x3A)
are all outside 0x25–0x2F (verified by the same census).

The 9039 path **does** read regs 0x25–0x2F once each, as part of the 128-register
readback loop (0xB45E–0xB486, `BL → 0xD238` at 0xB47A, regs 0–0x7F into RAM table
0x2000032E) — so the chip's live reset values land in RAM — but no code on the 9039
path ever consults table[0x25]/[0x26]/[0x28]/[0x29]/[0x2A]/[0x2B]/[0x2C]/[0x2E]/[0x2F].
(The only readers of table[0x27]/table[0x2D] are inside 0xC520 itself.)

### Per-pin final state on the 9039 path (all = reset default, firmware never changes it)

| DAC pin | GPIO | Config reg / value written by 9039 path | OE (0x29) | Input-en (0x2A) | WK (0x2B) / Invert (0x2C) | Output logic (0x2E/0x2F) | Final level / function — VERIFIED (reset default, v0.1.3) |
|---|---|---|---|---|---|---|---|
| 21 | GPIO1 | 0x25 low nibble — **never written** | bit 0 = 1 (default) | bit 0 = 0 (default row; see §1.3) | 0x00 / 0x00 (defaults) | never written (default 0x0007) | **Automute-status output, driven** (config 13, OE 1). Level = live automute flag (HIGH when automute active, Table 8/Reg 37). Firmware never reads it. |
| 22 | GPIO2 | 0x25 high nibble — **never written** | bit 1 = 1 (default) | bit 1 = 0 (default) | 0x00 / 0x00 | never written | **Lock-status (SRC lock) output, driven** (config 7, OE 1). Level = src_locked flag (0 in synchronous mode). Firmware never reads it. |
| 23 | GPIO3 | 0x26 low nibble — **never written** | bit 2 = 0 (default) | bit 2 = 0 (default) | 0x00 / 0x00 | never written | **HiZ / analog shutdown** (config 0, OE 0). Pin-table reset state: HiZ. TDM daisy-chain out only if Reg 60[5] set — never set (reg 0x3C never written). |
| 24 | GPIO4 | 0x26 high nibble — **never written** | bit 3 = 0 | bit 3 = 0 (default row) / 1 (per-bit text — ambiguous, §1.3) | 0x00 / 0x00 | never written | **HiZ / analog shutdown** (config 0, OE 0). S/PDIF input only in HW modes 16–18; stock is SW/I2C mode and never selects S/PDIF (reg 0x39 writes are only 0xC0/0x42; reg 1 bit 3 never set). |
| 25 | GPIO5 | 0x27 low nibble — **never written** | bit 4 = 0 | bit 4 = 0 (default row) / 1 (per-bit text — ambiguous) | 0x00 / 0x00 | never written | **HiZ / analog shutdown** (config 0, OE 0). DoP-enable only in HW mode; stock never enables DoP (reg 1 bit 2 never set). |
| 26 | GPIO6 | 0x27 high nibble — **never written** | bit 5 = 0 | bit 5 = 0 | 0x00 / 0x00 | never written | **HiZ / analog shutdown** (config 0, OE 0). FIR-filter-select is a HW-mode function of this pin; stock selects filter by register (0x58), never by this pin. |
| 27 | GPIO7 | 0x28 low nibble — **never written** | bit 6 = 0 | bit 6 = 0 (default row) / 1 (per-bit text — ambiguous) | 0x00 / 0x00 | never written | **HiZ / analog shutdown** (config 0, OE 0). "Connect to Ground" applies in HW mode only; stock is SW mode, so no GND requirement — pin may be GND or NC (bench only). |
| 28 | GPIO8 | 0x28 high nibble — **never written** | bit 7 = 0 | bit 7 = 0 | 0x00 / 0x00 | never written | **Calibration resistor** (pin-table reset state: "Res. to Ground"; reg 0x22 bit 6 CAL_RES_ENB default 0 = resistor enabled; reg 0x22 never written). Whether the PCB wires it anywhere is bench-only. |

Reset register values (v0.1.3): 0x25 = **0x7D**, 0x26 = **0x00**, 0x27 = **0x00**,
0x28 = **0x00**, 0x29 = **0x03**, 0x2A = **0x00 or 0x58 (ambiguous, §1.3)**,
0x2B = **0x00**, 0x2C = **0x00**, 0x2D = **0x00**, 0x2E/0x2F = **0x0007**.
These match the values prior workers cited from v0.2.3 — now re-grounded in v0.1.3
itself (Reg 37–47 listings), so the earlier "defaults" were right in substance;
the version discipline is what this audit adds.

**What this means:** on the DS03, the DAC's GPIOs are pure status/shutdown pins at
reset. None is an output 0, none is an output 1, none is a firmware-driven level.
Any amp control attributed to a DAC GPIO on this path is impossible — there is no
write to make it happen.

---

## §3. Amp mapping — which DAC GPIO drives AMP_PDB / BIAS_CTRL1 / BIAS_CTRL2?

**Answer: none of them.** Trace, per the §1.2 mechanism:

| ES9603Q pin | Function | DAC GPIO candidate | Firmware evidence | Verdict |
|---|---|---|---|---|
| 23 (×2 chips) | AMP_PDB, active-low power-down (HIGH = normal operation) | None — no DAC GPIO is ever configured as Output 0/1 on the 9039 path (§2) | No write to 0x25–0x28, 0x29, 0x2E/0x2F anywhere on the path | **No DAC GPIO drives PDB.** Best-fit driver is RT1052 **GPIO1_IO30** (see below). |
| 27 (×2) | BIAS_CTRL1 | None — same | Same | **No DAC GPIO drives BIAS_CTRL1.** Best-fit driver is RT1052 **GPIO2_IO28** (see below). |
| 28 (×2) | BIAS_CTRL2 | None — same | Same | **No DAC GPIO drives BIAS_CTRL2.** Best-fit driver is RT1052 **GPIO2_IO29** (see below). |
| 25 (×2) | FSYNC (charge-pump sync, ~120 kHz) | None — and no DAC register is FSYNC at all | 0x27/0x28 are GPIO5/6 and GPIO7/8 config (§5c); the 9038-only 0xC520 never runs on the 9039 path anyway | **No firmware driver.** The two chips' FSYNC pins must be tied together on the PCB (hardware), or one/both free-run. Disassembly cannot speak to it. |

### What DOES drive the amps, per the disassembly (RT1052 GPIOs — the complete output census)

The image has exactly five GPIO outputs, via three helpers (BL censuses re-verified
in this job, counts identical to prior reports):

| RT1052 line | Helper / polarity | Driven | Behaviour — VERIFIED |
|---|---|---|---|
| GPIO1_IO30 (AD_B1_14) | 0xC4D8, **inverted** (level 1 → LOW, 0 → HIGH); 10 call sites | Board init LOW (0xF69E, level 1); detect LOW (0xB048); LOW again after detect (0xFCBC); LOW on re-init / rate-change / update (0xFDD6, 0xFE38, 0xFE66, 0x10138, 0x101DC); **HIGH only in main event 11** (0x1020E, level 0 from [sp+4] = 0), then LOW again when the last channel stops (0x10236, level 1, mask == 0) | **Dynamic, HIGH only while ≥1 audio channel is active.** This is the only line in the firmware with the shape of an amp on/off control, and PDB is the only amp input that needs dynamic control. **INFERRED: shared AMP_PDB for both chips.** Not proven — only continuity from AD_B1_14 to ES9603Q pin 23 (both chips) proves it. |
| GPIO2_IO28 (B1_12) | 0xAA10 sel 0, **straight** (level 0 → LOW, 1 → HIGH); mask 0x10000000; GDIR OR | Board init LOW (0xF6B6, level 0) | **Set once at boot, never changed** — `BL → 0xAA10` has exactly 2 sites in the whole image (0xF6B6, 0xF6BE), both board init. Static LOW for the entire run. |
| GPIO2_IO29 (B1_13) | 0xAA10 sel 1, **straight**; mask 0x20000000 | Board init LOW (0xF6BE, level 0) | Same: set once, never changed, static LOW. |
| GPIO1_IO27 / IO28 | 0xBF80, inverted | DAC enable sequence (detect 0xB04E–0xB076), never after | DAC-side (CHIP_EN / rail candidate), not amp — see pins report §4. LOW at board init, HIGH after detect, never rewritten. |

Board-init levels re-verified here: A = [sp+0xD8] = 1 (0xF114–0xF116),
B = [sp+0xDC] = 0 (0xF13E–0xF140); the five drive sites 0xF69C–0xF6BE give
IO30 LOW, IO27 LOW, IO28 LOW, GPIO2_IO28 LOW, GPIO2_IO29 LOW — all five LOW at boot.

**The wiring disclaimer, stated plainly as required:** disassembly shows what each
line is *driven to*; it **cannot** prove a DAC GPIO pin (or an RT1052 pad) is
physically wired to an ES9603Q pin. Only continuity on the board settles wiring —
DAC GPIO1–8 → anywhere/NC, AD_B1_14 → ES9603Q pin 23, B1_12/B1_13 → ES9603Q pins
27/28. The firmware facts above constrain the possibilities (a DAC GPIO cannot drive
an amp pin it was never configured to drive), but the positive wiring claims remain
inference until the meter says so.

---

## §4. Bias mode

### At init

GPIO2_IO28 = LOW, GPIO2_IO29 = LOW (board init, 0xF6B6/0xF6BE, straight polarity,
level 0). **If** these are the shared BIAS_CTRL1 / BIAS_CTRL2 lines (the
`DS03_ES9603Q_CONTROL_FINDINGS.md` inference), then per the ES9603Q table
(CTRL1 Low / CTRL2 Low):

| Mode | BIAS_CTRL1 | BIAS_CTRL2 | THD+N (32 Ω) |
|---|---|---|---|
| **Low Power** | **Low** | **Low** | **−98 dB** |
| Normal Power | Low | High | −106 dB |
| Best Performance | High | High | −112 dB |

**Bias at init = Low Power (−98 dB), conditional on the GPIO2 wiring hypothesis.**
Quiescent current would be 63 µA per the datasheet table (vs 1.25 mA Normal,
3 mA Best Performance) — a bench-measurable consequence if the hypothesis holds.

### Later — does stock ever change the bias?

**No.** Three independent checks:

1. **GPIO2 lines:** `BL → 0xAA10` = exactly 2 sites (0xF6B6, 0xF6BE), both board
   init. There is no other writer to GPIO2 DR_SET/DR_CLEAR/GDIR anywhere in the
   image. The lines cannot change after boot.
2. **DAC-GPIO path:** the 9039 path never writes 0x25–0x2F (§2), and 0xC520 — the
   only function that touches 0x27/0x2D — is unreachable on the 9039 path (§6).
   There is no mode-change path, no stream-start path, and no UI path that touches
   any bias candidate. (The UI "gain" setting only changes DAC digital volume via
   0xB880 → regs 0x4A/0x4B; it never touches a GPIO.)
3. **"Best Performance" has no driver anywhere on the 9039 path.** It would require
   BIAS_CTRL1 = HIGH **and** BIAS_CTRL2 = HIGH. No candidate line ever goes HIGH:
   GPIO2_IO28/29 are LOW for the entire run; the DAC GPIOs are unconfigured
   (GPIO5/6 HiZ); IO30 is the PDB candidate, not a bias line. The old claim's
   mode 2 therefore cannot be the bias state of this hardware under any wiring
   consistent with the firmware.

**So: bias is static from boot, whatever it is.** If the GPIO2 lines are the bias
lines it is Low Power forever; if they are not, the bias is fixed by PCB strapping
(pull-up/down on the ES9603Q pins) and the firmware never touches it at all. Either
way, stock firmware does not — and cannot — select "best performance" on the DS03.

---

## §5. Old-claims audit — `DS03_MCLK_AMP_VERDICT.md`, point by point

### (a) "Amp bias is set through DAC regs 0x27 and 0x2D via function 0xC520" + mode table + "sole caller at 0xB59E passing mode 2 (best performance)"

**OLD CLAIM → CORRECTED READING: the code facts are right; the interpretation is wrong on three independent grounds.**

What is **confirmed** (re-disassembled here, 0xC520–0xC72A):

- 0xC520(r0) has three branches. Mode 0 (0xC532–0xC57E): `table[0x27] = (table[0x27] & 0xFC) | 1`,
  write DAC reg **0x27** once (0xC564); `table[0x2D] &= ~1`, write DAC reg **0x2D** twice
  (0xC5AE, 0xC5B8). Mode 1 (0xC5E0–0xC62E / 0xC62E–0xC682): same 0x27 patch (`| 1`,
  write 0xC612); `table[0x2D] |= 1`, write reg **0x2D** twice (0xC65C, 0xC666).
  Else-branch, i.e. any r0 ∉ {0,1} (0xC684–0xC6CE / 0xC6D0–0xC724): `table[0x27] |= 3`
  (ORR #3 at 0xC6A6 — sets low bits to 11, preserving bits 2–7), write reg **0x27** once
  (0xC6B4); `table[0x2D] |= 1`, write reg **0x2D** twice (0xC6FE, 0xC708).
  Each write goes through 0xD258 (so it is gated on IO28 HIGH by 0xF6F8), and the RAM
  cache is updated only if the write returns success (0x27: single-write check;
  0x2D: the **second** write's return gates the cache update).
- Sole caller: `0xB59C: movs r0, #2; 0xB59E: bl 0xC520` — `BL → 0xC520` census = **1 site**,
  and a whole-image 32-bit-word scan finds **zero** literals 0xC520/0xC521 (no function
  pointer reaches it). The "sole caller, mode 2" facts are **CORRECT**.

What is **wrong** — three independent failures, any one of which kills the claim:

1. **Wrong DAC.** The caller at 0xB59E sits inside the **9038-gated block**
   (0xB570–0xB5A4; gate 0xB57A–0xB580: ID == 0x9038; the block also does
   `table[0xE] |= 0x80` → write reg 0x0E at 0xB598). The DS03's DAC identifies as
   **0x9039** (reg 0xE1 == 0x50/0x52), and the 9039 path — 0xB412 gate, P1–P9,
   fall through 0xB4FA (9028? no) → 0xB570 (9038? no) → 0xB5A6 return — **never
   executes 0xB59E**. 0xC520 is dead code on the DS03. (The 9028 block at
   0xB50E–0xB56E also jumps straight to 0xB5A6, skipping the 9038 block.)
2. **Wrong register semantics.** Under v0.1.3, **0x27 is GPIO5/6 config** — its low
   two bits are the low two bits of **GPIO5's 4-bit config field**, not a bias
   field. With the reset default 0x27 = 0x00, mode 0/1 would set GPIO5 config to
   **1 = Output 0 (drive LOW)** and mode 2 to **3 = CLKEN_1FS clock output** —
   and even that is conditional on the readback's upper nibble bits (the code
   preserves bits 2–7 from the chip readback; the config value is
   `(readback & 0xFC) | 1` or `readback | 3`, so the full nibble depends on the
   live chip value). There is no bias encoding in 0x27[1:0]. And **0x2D is the
   GPIO-readback-enable config** (bit 0 = allow readback of GPIO1_I, §1.4) —
   writing bit 0 = 1 enables a readback nobody ever performs (0xF0 is never read);
   it sets no level, drives no pin, and has nothing to do with bias.
3. **Wrong function.** 0xC520 is the per-DAC **filter-select** helper for the 9038
   family (pins report §6.5 step h; worker F U-F10), not an amp-bias function —
   consistent with what it touches: a GPIO config nibble (GPIO5, whose HW-mode
   neighbour GPIO6 is the FIR filter-select pin) and a readback-enable bit. The
   "low / normal / best performance" table was matched to it from outside the
   disassembly; nothing in the function, its caller, or the registers it touches
   encodes an ES9603Q bias mode.

**Corrected statement:** 0xC520(mode) patches DAC regs 0x27[1:0] and 0x2D[0] as coded,
is called exactly once with mode 2, and only for ID 0x9038. On the DS03 (ID 0x9039)
it never runs, and even where it runs it configures DAC GPIO5 + GPIO1 readback —
not amp bias. The DS03's amp bias is **not** set through DAC registers at all.

### (b) "Reg 0x2A = 0x60 (amp enable)" — flagged NOT confirmed in that file

**OLD CLAIM → CORRECTED READING: the write is real and the value is now confirmed — but it is 9018-only, and it is not an amp enable.**

- **Verified, with a better provenance than the file had:** the 9018 block
  (gate 0xB31E: ID == 0x9018) reads regs 0–0x2A into the table (loop 0xB328–0xB34A),
  then patches the table with **immediates** — `[1]=0x84, [7]=0xA0, [0xF]=0x40,
  [0x10]=0x40, [5]|=0x80, [0xD]=0, [0xE]=0x6A, [0x2A]=0x60`
  (`movs r1, #0x60; strb [r0, #0x2A]` at **0xB374–0xB376**) — then writes regs
  7, 1, 5, 0xD, 0xE, **0x2A** (`movs r0, #0x2a` 0xB3B0, `bl 0xD258` **0xB3B2**).
  So 0x60 does **not** come from an untraced cache init — it is a hardcoded patch
  immediate. The file's "NOT confirmed" is resolved: **the value 0x60 is confirmed
  for the 9018 path.**
- **But it never executes on the DS03:** the 9039 path skips the 9018 block entirely
  (0xB30E gate fails → 0xB3B8 → 9028/9038 readback gate → 0xB412 9039 gate). The
  9039 path never writes 0x2A (§2).
- **And under v0.1.3 it is not an amp enable:** 0x2A = GPIO INPUT enable, bit n−1 ↔
  GPIO n (bit 7 = GPIO8_SDB … bit 0 = GPIO1_SDB, same order as 0x29).
  **0x60 = bits 6 + 5 = GPIO7_SDB + GPIO6_SDB = enable the GPIO7 and GPIO6 input
  buffers.** It enables two DAC GPIO inputs on a 9018; it touches no amp, no PDB,
  no bias line, on any DAC.

### (c) "Reg 0x2A bit 6 = HPSDb, regs 0x27/0x28 = FSYNC" — flagged as C2M, unconfirmed

**OLD CLAIM → CORRECTED READING: all three mappings are wrong under v0.1.3; the C2M import is discarded.**

- **0x2A bit 6 = GPIO7_SDB** (enable GPIO7 input buffer), not HPSDb. There is no
  HPSDb bit anywhere in the v0.1.3 GPIO registers; "HPSDb" is not a 9039 concept
  in this map.
- **0x27 = GPIO5/6 CONFIG** (low nibble GPIO5, high nibble GPIO6), not FSYNC.
  Its low two bits are GPIO5's config field (§5a).
- **0x28 = GPIO7/8 CONFIG**, not FSYNC.
- **FSYNC is an ES9603Q amp pin (pin 25), not a DAC register.** No DAC register
  drives it, no firmware line drives it, and the dual-chip charge-pump sync must
  be a PCB tie between the two amps' pin 25 (or free-running). The nearest
  clock-output concept in the DAC map is config value 3 (GPIO5: CLKEN_1FS, a 1×FS
  pulse) — not a 120 kHz charge-pump sync, and it is never selected on the 9039
  path in any case.

### (d) The "GPIO2 IO28/29 withdrawn" note — does the withdrawal still stand?

**OLD CLAIM (MCLK verdict) → CORRECTED READING: the withdrawal does NOT stand.
Its premise is gone, and the GPIO2-as-BIAS inference is reinstated to its prior
status: plausible, consistent with the firmware, but unproven — continuity decides.**

- The withdrawal rested entirely on (a): "the amp bias is set via DAC regs 0x27/0x2D."
  §5a shows that premise fails three ways (9038-only, wrong register semantics,
  filter-select not bias). A withdrawal built on a false premise does not stand as
  a disproof.
- What the disassembly **does** show about GPIO2_IO28/29 (re-verified here):
  set **LOW once at board init** (0xF6B6/0xF6BE, level 0, straight polarity via
  0xAA10) and **never changed again** (`BL → 0xAA10` = exactly 2 sites, both board
  init). That is *exactly* the shape of static bias strapping driven from GPIO —
  set once, never touched — and it is consistent with them being the shared
  BIAS_CTRL1/2 lines (cf. `DS03_ES9603Q_CONTROL_FINDINGS.md` §3, and pins report
  §7/§6.2, which record the same set-once behaviour).
- "Consistent with" is not "proven by": the firmware cannot distinguish "shared
  bias lines held LOW" from "two spare outputs tied LOW" or "straps to two
  pull-downs". Only continuity (B1_12/B1_13 → ES9603Q pins 27/28, both chips)
  settles it. But the burden has flipped back: there is now **no firmware evidence
  against** the GPIO2-as-BIAS reading, and no competing bias driver anywhere in
  the image (§4).
- **Consequence if the wiring holds:** bias = **Low Power**, not Best Performance
  (§4) — the withdrawal had the direction of the error backwards: it replaced a
  (possibly right) Low Power reading with a (certainly wrong) Best Performance one.

---

## §6. What 0xC520 actually targets (the 0x2D question)

0xC520 writes **two different things**, and they must not be conflated:

1. **Reg 0x27 — a real config write.** One `BL → 0xD258` per mode branch
   (0xC564 / 0xC612 / 0xC6B4), value = `(readback & 0xFC) | 1` (modes 0/1) or
   `readback | 3` (else-branch). It patches the low two bits of GPIO5's config
   nibble. With the reset default 0x27 = 0x00 this would be config 1 (Output 0,
   drive LOW) or config 3 (CLKEN_1FS clock output). It is a genuine I2C write to
   a R/W register — gated on IO28 HIGH like all D258 writes — and it is the only
   part of 0xC520 with any pin-level effect, on the 9038 only.
2. **Reg 0x2D — a real I2C write to a readback-enable config register, with no
   pin-level effect.** Two identical `BL → 0xD258` calls per mode branch
   (0xC5AE + 0xC5B8; 0xC65C + 0xC666; 0xC6FE + 0xC708 — a duplicated-write quirk;
   the **second** call's return gates the RAM-cache update). The value written is
   `table[0x2D]` with bit 0 forced to 0 (mode 0) or 1 (modes 1/2). Per v0.1.3,
   0x2D bit 0 = GPIO1_READ: "allow readback of GPIO1_I (requires GPIO1_SDB)".
   The write is legal (0x2D is R/W, §1.4) and will ACK on the bus; its only effect
   is to enable/disable GPIO1 input readback. **It does not set a GPIO output, does
   not drive any pin, and is not a bias bit.** The live pin levels are at 0xF0 —
   never read by any code — so even the readback it enables is never consumed.
   The other durable effect is in RAM: `table[0x2D]` (offset 0x2D in the
   0x2000032E cache) is updated to the written value after a successful write.

In short: 0xC520 targets **the RAM cache offsets 0x27/0x2D and, through D258, the
DAC registers of the same numbers** — a GPIO-config patch plus a readback-enable
patch — on a code path the DS03's DAC never takes. It does not target 0x2E/0x2F
(output logic), which no code writes at all.

---

## §7. What the disassembly cannot settle (wiring — bench only)

| # | Question | Why firmware can't answer it | Bench check that settles it |
|---|---|---|---|
| W1 | Is AD_B1_14 (GPIO1_IO30) wired to ES9603Q pin 23 (AMP_PDB) on both chips? | Firmware drives IO30 HIGH only while streaming; wiring is a PCB fact | Continuity, power off: AD_B1_14 → amp pin 23 (both chips). Scope pin 23 while playing: expect HIGH during playback, LOW when idle/stopped. |
| W2 | Are B1_12/B1_13 (GPIO2_IO28/29) wired to ES9603Q pins 27/28 (BIAS_CTRL1/2), shared across both chips? | Firmware holds them LOW forever; that fits bias straps, spares, or pull-downs equally | Continuity, power off: B1_12 → pin 27, B1_13 → pin 28 (both chips). Meter pins 27/28 on a running unit: expect 0 V both if the hypothesis holds (Low Power). |
| W3 | Are the two ES9603Q FSYNC pins (25) tied together? | No firmware line or DAC register touches FSYNC | Continuity pin 25 ↔ pin 25 across chips; scope for ~120 kHz. |
| W4 | Are DAC GPIO1/2 (pins 21/22) wired anywhere (RT1052 input, LED, test point, NC)? | Firmware never configures or reads them; they sit at reset defaults (automute/lock outputs) | Continuity pins 21/22 → B1_03 (GPIO2_IO19, the one RT1052 input read at 0xD6D0), B1_11 (GPIO2_IO27), LEDs, test points, NC. Scope during playback: GPIO2 follows lock, GPIO1 follows automute. |
| W5 | Are DAC GPIO3–8 (pins 23–28) wired anywhere? | Reset HiZ/shutdown, never touched | Continuity pins 23–28 → anywhere / NC. Pin 28: check for an external calibration circuit vs open. |
| W6 | Which pad is DAC CHIP_EN (IO27 vs IO28), and what is IO28's load? | Sequence order ranks IO27 first (pins report §4, H1) but cannot prove it | C3 continuity DAC pin 18 → AD_B1_11 vs AD_B1_12 vs 3.3 V; C1 scope rise order; C2 rail voltages vs IO28 edge. |
| W7 | Reg 0x2A reset default: 0x00 or 0x58? | The v0.1.3 text contradicts itself (§1.3) and the binary carries no defaults | Read back DAC reg 0x2A over I2C on a live unit after reset (stock console `i2c_read_byte`, bus 3, slave 0x48, reg 0x2A) — or read table[0x2A] in RAM after the 128-readback. No firmware consequence either way on the 9039 path. |
| W8 | Nibble order of 0x25–0x28 (low = odd pin)? | **Settled by the datasheet, not the disassembly** (§1.1): v0.1.3 map table + Reg 37–40 listings both put the odd pin in the low nibble. No disassembly cross-check exists (no code touches these regs on the 9039 path). | None needed — datasheet-grounded. Listed here only because the task asked for a disassembly check: the disassembly is silent, the datasheet is explicit. |

---

## §8. Evidence appendix — censuses (all re-run in this job)

- `BL → 0xD258` (DAC write): **60 sites** —
  0xAC08, 0xACD2, 0xAD68, 0xADB8, 0xADF2, 0xAE76, 0xAEBC, 0xAF38, 0xAF9E, 0xB018,
  0xB28C, 0xB2F8, 0xB37E, 0xB388, 0xB392, 0xB39C, 0xB3A6, 0xB3B2, 0xB444, 0xB454,
  0xB4BA, 0xB4F2, 0xB538, 0xB542, 0xB54C, 0xB556, 0xB560, 0xB56A, 0xB598, 0xB680,
  0xB71C, 0xB7B6, 0xB854, 0xB998, 0xB9A6, 0xB9B4, 0xB9C2, 0xBA08, 0xBA16, 0xBA24,
  0xBA32, 0xBA92, 0xBAD8, 0xBB1E, 0xBB60, 0xBBD6, 0xBC66, 0xBCF2, 0xBCFE, 0xBD48,
  0xBDA2, 0xC564, 0xC5AE, 0xC5B8, 0xC612, 0xC65C, 0xC666, 0xC6B4, 0xC6FE, 0xC708.
  Register immediates (closest `movs r0,#imm` in prior 48 B): every site accounted
  for; 0x25–0x2F writes are only 0x27 (0xC564/0xC612/0xC6B4), 0x2D
  (0xC5AE/0xC5B8/0xC65C/0xC666/0xC6FE/0xC708), 0x2A (0xB3B2).
- `BL → 0xD238` (DAC read): **6 sites** — 0xAD9E (reg 0x3A, PRO check in 0xABA0),
  0xB08C (reg 0x40), 0xB1BA (reg 0xE1), 0xB33E (loop regs 0–0x2A, 9018),
  0xB3FC (loop regs 0–0x2D, 9028/9038), 0xB47A (loop regs 0–0x7F, 9039). No 0xF0 read.
- `BL → 0xC520`: **1 site** — 0xB59E. Zero 0xC520/0xC521 literals in the image.
- `BL → 0xAA10` (GPIO2): **2 sites** — 0xF6B6, 0xF6BE (board init only).
- `BL → 0xC4D8` (IO30): **10 sites** — 0xB048, 0xF69E, 0xFCBC, 0xFDD6, 0xFE38,
  0xFE66, 0x10138, 0x101DC, 0x1020E, 0x10236.
- `BL → 0xBF80` (IO27/28): **6 sites** — 0xB04E, 0xB05E, 0xB06A, 0xB076, 0xF6A6, 0xF6AE.
- `BL → 0xF6F8` (write gate): **1 site** — 0xD264, inside 0xD258.
- `BL → 0xE8C8` (raw I2C write): **3 sites** — 0xD27E (inside 0xD258), 0x8D9E
  (bus 1, slave 0x78 = OLED), 0xCEB4 (debug-console generic write, args from UART).
- `BL → 0xE5E0` (raw I2C read): **2 sites** — 0xD24C (inside 0xD238), 0xCE30
  (debug-console generic read).
- `movs r0,#0x27`: 3 hits, all in 0xC520 (0xC562, 0xC610, 0xC6B2).
  `movs r0,#0x2d`: 4 hits — 3 in 0xC520 (0xC5AA, 0xC658, 0xC6FA) + 1 at 0x19604
  (unrelated code, no D258 nearby). `movs r0,#0x2a`: 3 hits — 0xB3B0 (9018 write)
  + 2 unrelated (0xC964, 0x11738, no D258 nearby). No `movs r0,#0x25/0x26/0x28/
  0x29/0x2b/0x2c/0x2e/0x2f` feeds any D258 call.
- Helpers re-disassembled: 0xD238–0xD252 (read: bus 3, slave 0x90, no gate),
  0xD258–0xD28A (write: gate 0xF6F8 first — nonzero returns 0 with zero bus traffic —
  else I2C write; **does not touch the RAM cache** — callers update it),
  0xAA10–0xAA88 (GPIO2: straight polarity; sel 0 → mask 0x10000000 IO28,
  sel ≠ 0 → 0x20000000 IO29; DR_SET 0x401BC084 / DR_CLEAR 0x401BC088; GDIR OR seen
  for sel 0 at 0xAA4C–0xAA5A), board-init A/B (0xF114–0xF116, 0xF13E–0xF140),
  event 11 (0x101FE–0x10236).

## Sources

- `~/workspace/kh-fw/DS03_FIRMWARE.BIN` (stock V9.76E).
- ESS ES9039Q2M Datasheet v0.1.3 (Mouser PDF, read live 2026-11-22):
  Register Overview p. 50 (R/W 0x00–0x8E, RO 0xE0–0xFB); Register Map p. 51;
  Reg 37–47 pp. 60–67; GPIO Configuration Table 8 p. 18; GPIO Pin Descriptions
  Table 9 p. 20; 32-QFN Pin Descriptions p. 8; Reg 240 (0xF0) GPIO READ p. 52.
- `~/workspace/ds03-gain/DS03_MCLK_AMP_VERDICT.md` (audit target),
  `~/workspace/ds03-gain/DS03_ES9603Q_CONTROL_FINDINGS.md` (ES9603Q pins + bias table),
  `~/workspace/ds03-gain/DS03_DAC_DETECT_FINDINGS.md`,
  `~/workspace/ds03-dac-power/DS03_DAC_PINS_AND_BOOT_SEQUENCE.md` (§5 BL→0xD258 census,
  §6.5 per-DAC blocks, §7 IO30 amp-path finding),
  `~/workspace/ds03-dac-power/worker-e-pins.md`.
- Scratch (not deliverables): `/tmp/worker_i_dis.py`, `/tmp/worker_i_census.py`,
  `/tmp/worker_i_census.txt`, `/tmp/worker_i_b3b8.txt`, `/tmp/worker_i_d258.txt`,
  `/tmp/worker_i_aa10.txt`.

**Scope reminder:** read-only audit. No firmware written, modified, built or flashed.
The next step is bench continuity W1–W3, not code.
