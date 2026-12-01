# How the dual ES9603Q amps are controlled by the DS03 firmware (V9.76E)

Source: `~/workspace/kh-fw/DS03_FIRMWARE.BIN` (stock V9.76E) + ES9603Q
datasheet v0.4.1 (Aug 2022, Mouser PDF
https://www.mouser.ie/datasheet/3/3763/1/ES9603Q_Datasheet_v0.4.1_1.pdf).

## 1. What the ES9603Q actually exposes for control

The ES9603Q is a STEREO headphone amp (OUTL pin 17, OUTR pin 4,
differential inputs INL/INR pins 22/29, INBL/INBR pins 18/3).
It has NO I2C, NO SPI, NO gain pin. The firmware can only control it
through three logic inputs per chip:

| pin | name | function |
|---|---|---|
| 23 | AMP_PDB | Active-low power-down. HIGH = normal operation, LOW = powered down |
| 27 | BIAS_CTRL1 | Bias mode bit 1 |
| 28 | BIAS_CTRL2 | Bias mode bit 2 |
| 25 | FSYNC | Charge-pump sync (120 kHz) — ties multiple chips' charge pumps together so they do not beat against each other |

**Gain is fixed by external resistors** (recommended 0 dB unity, R1/R2
806 ohm, 0.1% thin-film). There is no firmware gain control on the amp.

**Bias modes** (BIAS_CTRL1 / BIAS_CTRL2):

| mode | CTRL1 | CTRL2 | THD+N (32 ohm) | quiescent current |
|---|---|---|---|---|
| Low Power | Low | Low | -98 dB | 63 uA |
| Normal Power | Low | High | -106 dB | 1.25 mA |
| Best Performance | High | High | -112 dB | 3 mA |

So the ONLY things the firmware can change on the amp are: on/off
(PDB) and which of the three bias modes (BIAS_CTRL1/2).

## 2. What the firmware actually does — the GPIO evidence

The firmware has five control GPIOs. Their behaviour, verified by
disassembly:

- **GPIO1_IO30** — the ONLY GPIO that changes during operation.
  Driven to level 1 (pin LOW, helper 0xc4d8 is inverted) in 9 of 10
  call sites: power sequence (0xb048), board init (0xf69e), startup
  (0xfcbc, level from [sp+0x28] = 1), and seven UI-event paths
  (0xfdd6, 0xfe38, 0xfe66, 0x10138, 0x101dc, 0x10236).
  The 10th site (0x1020e) takes its level from [sp+4], which is set
  to 0 just before the call — plausibly the amp-ON path (level 0 ->
  pin HIGH -> normal operation).
- **GPIO2_IO28 / GPIO2_IO29** — set ONCE at board init (0xf6b6/0xf6be),
  both LOW (B = 0), and NEVER changed again. Static configuration.
- **GPIO1_IO27 / IO28** — set at boot (power sequence 0xb040 +
  board init 0xf100) and never changed in the UI loop. DAC-related
  (IO27 most likely DAC reset).

**The gain setting (low/normal/high) NEVER touches any GPIO.** The
volume function (0xb880) reads the gain byte at RAM 0x200002d5 and
computes a digital volume offset only. The DAC config writes
(0xd258) go to the DAC over I2C (0x48) only. So changing AMP Gain
does NOT change the amp's bias mode or power state — it is purely a
digital volume offset in the DAC path.

## 3. The most likely wiring (inference — needs PCB continuity to confirm)

Two ES9603Q chips = 6 logic inputs (2x PDB, 2x BIAS_CTRL1, 2x BIAS_CTRL2),
but only 5 GPIOs exist and IO27 is the DAC reset. So the amp inputs
must be shared or strapped. The firmware behaviour points to:

- **IO30 = shared AMP_PDB for BOTH chips** (one GPIO, both chips'
  PDB pins tied together). Dynamic on/off + mute during UI operations.
- **GPIO2_IO28 = shared BIAS_CTRL1, GPIO2_IO29 = shared BIAS_CTRL2**
  (both chips' bias pins tied together). Both LOW at boot = **Low Power
  mode (-98 dB)** — the lowest of the three modes.
- **FSYNC (pin 25) tied between the two chips** (hardware, not
  firmware) so their charge pumps run at the same 120 kHz.

**NOT proven by firmware alone** (only continuity on the board settles
it): whether IO30 is truly the PDB (the amp-off-in-most-UI-paths
pattern is odd — it may be that the amp is muted during UI operations
and only on during playback, via the 0x1020e path), and whether
GPIO2_IO28/29 are truly the BIAS lines (if they are, the DS03 runs
its amps in Low Power mode; if they are not, the bias is fixed by
PCB strapping and the firmware never touches it).

## 4. The two chips and the two outputs

Each ES9603Q is stereo (2 channels). Two chips = 4 amplifier channels.
The 4.4 mm balanced output needs 4 channels (L+, L-, R+, R-), so both
chips feed it. The 3.5 mm single-ended output needs 2 channels (L, R).
FSYNC (pin 25) is the pin that exists precisely for this dual-chip
case — synchronising the two charge pumps.

## 5. Bench test to settle it

Measure (multimeter / scope) on each ES9603Q while the DS03 plays:
- pin 23 (AMP_PDB): should be HIGH while audio plays, LOW when muted/idle.
- pin 27 (BIAS_CTRL1) and pin 28 (BIAS_CTRL2): read the pair and
  match against the bias table above. If both LOW, it is Low Power mode.
- pin 25 (FSYNC): expect a ~120 kHz square wave, same on both chips.
- Then cycle AMP Gain (low/normal/high) in the menu and watch all
  three pins: per the firmware, NONE of them should move — gain is
  digital only. If a BIAS pin moves with gain, the wiring is different
  from the mapping above.
