# CORRECTION ADDENDUM — DS03 DAC + amp control brief
## For coding meow — read this before building from `ds03-dac-amp-control-brief.pdf`

**STATUS 2026-11-22: FOLDED INTO v2.** Everything below is now inside `ds03-dac-amp-control-brief.pdf` v2 (8 pages, 2026-11-22). Build from the PDF. This file stays as the change record.

**Date:** 2026-11-22. **Status of the 7-page PDF (delivered 2026-11-21 23:23): two things in it are wrong, and they are the likely cause of the 57-cycle no-ACK result. Do not build from the PDF alone — apply the three corrections below. Everything else in the PDF (gain = digital offset, ES9603Q has no bus/gain pin, amp PDB/BIAS pins, DAC ID tables) still stands.**

Source reports: `~/workspace/ds03-dac-power/DS03_DAC_POWER_FINDINGS.md` and `~/workspace/ds03-dac-power/DS03_DAC_PINS_AND_BOOT_SEQUENCE.md` (stock V9.76E disassembly, 3 workers agreeing). No firmware was written or flashed to produce this.

---

## Correction 1 — Enable levels are HIGH, not LOW (fatal if wrong)

At the first I2C read, the physical pin levels are:

| Pin | Physical level at first read |
|---|---|
| GPIO1_IO30 (AD_B1_14) | LOW |
| GPIO1_IO28 (AD_B1_12) | **HIGH** |
| GPIO1_IO27 (AD_B1_11) | **HIGH** |
| GPIO2_IO28 / IO29 | LOW |

Exact detect order (function `0xb040`): IO30 LOW → IO28 HIGH → delay 10 ms → IO27 HIGH → delay 2 ms → IO28 HIGH again → wait ~10 µs → IO27 HIGH again → delay **100 ms** settle → read reg `0x40` on LPI2C3, slave `0x48`.

**Trap — the GPIO1 helpers are inverted.** Level 1 → pin LOW, level 0 → pin HIGH for IO27/IO28/IO30 (helpers `0xbf80`/`0xc4d8`); GPIO2_IO28/29 are straight (level 1 → HIGH). So to drive IO27/IO28 physically HIGH, pass level **0**, not 1. Passing 1 holds the DAC off and it can never ACK — that is what the old PDF's levels did.

Why it matters beyond the read: the write gate (`0xF6F8`) silently drops **every** DAC register write while IO27/IO28 is LOW — zero bus traffic, no error. Fix the pads but keep the levels LOW and the DAC ACKs the reg-0x40 read yet no register write ever lands (reg 0 = 0x80/0x02, 0x3B, volume regs all lost).

## Correction 2 — DAC I2C pads are AD_B1_06/07, not SD_B1_09/10 (fatal if wrong)

- **SDA = AD_B1_06, SCL = AD_B1_07, LPI2C3, 100 kHz, slave 0x48** (scan 0x49 too). Mux mode 1, SION 1, daisy 2, pad `0x8B8` (open-drain).
- **SD_B1_09/10 are NOT I2C.** Under stock they are FlexSPI flash data lines (DATA1/DATA2, mux `0x01`, pad `0xB9`). The stuck-low SD_B1_10 is a live flash DATA2 line, not an I2C fact. **LPI2C2 is provably unused by stock — stop looking at it.** Do not create LPI2C2.

## Correction 3 — FlexIO2 is configured BEFORE any I2C traffic

Boot order: board init (all five GPIOs LOW) → **FlexIO2 fully configured + FLEXEN set** → I2C init → detect (Correction 1) → per-DAC phase → volume init → event loop. Copying the re-init call shape (mode 0, no FLEXEN) for the boot call leaves the module never enabled: no BCLK/LRCLK ever.

### The 7 RT1052 → DAC signal pins (6 proven + 1 inferred enable)

| RT1052 pad | Function | DAC pin |
|---|---|---|
| AD_B1_06 | LPI2C3 SDA | 16 SDA |
| AD_B1_07 | LPI2C3 SCL | 15 SCL |
| B0_12 (FlexIO2 D12) | LRCLK / WS (PCM) · DSD CH1 | 13 DATA1 |
| B0_13 (FlexIO2 D13) | MCLK — 24.576 MHz @48 kHz, 22.5792 MHz @44.1 kHz, Audio PLL | 32 MCLK |
| B1_01 (FlexIO2 D17) | DATA / SD out (PCM) · DSD CH2 | 14 DATA2 |
| B1_02 (FlexIO2 D18) | BCLK (PCM) · DSD bit clock | 12 DATA_CLK |
| IO27 (rank 1) or IO28 | → CHIP_EN (active-HIGH) — **one continuity check settles which** | 18 CHIP_EN |

**IO30 is NOT a DAC pin.** It is the amp-path enable: LOW at boot/detect, HIGH only while an audio channel is actually streaming, LOW again when the last channel stops. Left HIGH from boot = amp on during transients; never HIGH = silence despite DAC output.

### Per-DAC phase after identification (9039Q2M: reg 0xE1 = 0x50/0x52)

Write reg 0 = `0x80`, 10 ms, reg 0 = `0x02`, 10 ms → 128-register readback (regs 0–127, no delays, keep the table — later volume/mute/filter writes patch it) → if `(table[0x3B] & 0xF) != 1`, write reg `0x3B = (table[0x3B] & 0xF0) + 1`. Do not skip the readback or the reg-0 pair.

---

## Bench checks that settle what firmware cannot (in order)

1. **C1 — scope** IO27, IO28, IO30 on a stock boot, then under the build. IO27/IO28 staying LOW under the build is the answer.
2. **C2 — multimeter** the four rails (DAC pins 1, 8, 10, 31 — all 3.3 V) + CHIP_EN pin 18, stock vs build. Bonus: DVDD pin 9 ≈ 1.2 V when the DAC is up.
3. **C3 — continuity** DAC pin 18 → IO27 (AD_B1_11) vs IO28 (AD_B1_12) vs a 3.3 V rail. This names the enable.

**Next build:** IO27/IO28 HIGH + LPI2C3 on AD_B1_06/07. If the DAC ACKs at 0x48/0x49, that is the whole story.
