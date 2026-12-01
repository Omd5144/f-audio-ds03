# DS03 "AMP Gain" — GPIO findings (from stock DS03 V9.76E firmware)

Source: `~/workspace/kh-fw/DS03_FIRMWARE.BIN` (122,880 B, decrypted from
HSP_DS03_V9.76E_RT1062_TECH_FONT_CLEAN_ZERO_FINAL_HOLD_32F_5S_LR_SAFE_VID20B1_PID30E1.KH).
Image base 0 (file offset = address). Disassembly via Capstone (ARM Thumb-2).

## Verdict

**The DS03 "AMP Gain" menu (low / normal / high) drives NO GPIO.**
There is no GPIO pair whose level changes with the gain setting.
Gain is a **digital volume offset** in the DAC/volume path only.

## The gain setting

- Gain value = byte at RAM **0x200002d5**. Values: **0 = low, 1 = normal, 2 = high**.
- Menu strings: "AMP Gain" at 0x1c1f1; options table at 0x1b640 = [low 0x1c37c,
  normal 0x1c324, high 0x1c31f] (index 0/1/2).
- Gain-cycle handler at 0x10c0a: increments the byte, wraps at 3 (0->1->2->0),
  then calls 0x10f20 (settings save to flash).
- The byte is packed: low bits = gain; **bits 4-5 = a second 2-bit field**
  (read by `ubfx r0, r0, #4, #2` at 0x128c, 0x1b7d6, 0x1b814) — most likely
  the DAC filter setting, not gain.

## Where the gain byte is actually used

- 0x10a2a — display: index into the low/normal/high option table.
- 0xb8ce / 0xb90a — volume code: different offset/threshold per gain
  (gain 0 -> 0x1f threshold, gain 1 -> 0xf, gain 2 -> else branch).
- 0x128a-0x12a4, 0x1b7d6, 0x1b814 — volume scaling using bits 4-5.
- 0x10c36 -> 0x10f20 — persist the changed setting to flash.
- **No GPIO helper is called from any of these paths.**

## The five GPIO control outputs (from the stock binary)

Helpers (all in DS03_FIRMWARE.BIN):
- 0xbf80 — GPIO1_IO27 / IO28 selector. INVERTED: level 1 -> pin LOW, 0 -> HIGH.
  r0 = selector (0 -> IO27, nonzero -> IO28), r1 = level.
- 0xc4d8 — GPIO1_IO30 only. INVERTED: level 1 -> pin LOW, 0 -> HIGH.
- 0xaa10 — GPIO2_IO28 / IO29 selector. STRAIGHTFORWARD: 1 -> HIGH, 0 -> LOW.
  r0 = selector (0 -> IO28, nonzero -> IO29), r1 = level.

Pads: GPIO1_IO27 = AD_B1_11, GPIO1_IO28 = AD_B1_12, GPIO1_IO30 = AD_B1_14,
GPIO2_IO28 = B1_12, GPIO2_IO29 = B1_13.

Call sites (verified by corrected BL-encoding scan + Capstone):
- Boot power sequence 0xb040: IO30 LOW (0xb048), IO27/IO28 LOW (0xb04e/0xb05e/
  0xb06a/0xb076), delay, IO27 LOW again, 100 ms, codec detect.
- Board init 0xf010 (called from 0x131ba and 0x143b0, r1=1): configures all
  pin muxes (IOMUXC 0x401F8xxx) and sets all five outputs from a config
  struct (A=[sp+0xd8], B=[sp+0xdc]) at 0xf69e/0xf6a6/0xf6ae/0xf6b6/0xf6be.
  Called at init only — NOT gain-driven.
- Main UI/event loop 0xfc80-0x1024c (jump table at 0xfdaa): IO30 LOW at
  0xfcbc, 0xfdd6, 0x10138, 0x101dc, 0x1020e, 0x10236 — button-event branches,
  not gain.
- 0xf6c8 (called from 0xfcb6) — small helper, no gain link.

## Why this matches the hardware

The ES9603Q amp has NO gain pin (datasheet v0.4.1). Its gain is fixed at
0 dB by external resistors. Its only logic pins are AMP_PDB (power-down)
and BIAS_CTRL1/2 (three quiescent-current/performance levels: Low/Normal/
Best). The DS03 "AMP Gain" is therefore a digital volume offset, not a
hardware gain switch — and the binary shows BIAS_CTRL is NOT driven by
the gain setting either (fixed boot values).

## What is NOT proven

Which physical line each of the five outputs drives (DAC reset / DAC mute /
amp enable / OLED reset) is NOT proven from the dump alone. Coding meow's
recovery header (`ds03_gpio.h`) warns the same: do not assign a function
to an output until PCB continuity proves it.

## Bench check for Omar

Cycle AMP Gain low -> normal -> high in the menu while watching
GPIO1_IO27, GPIO1_IO28, GPIO1_IO30, GPIO2_IO28, GPIO2_IO29: none of them
should move. Only the volume/DAC output level changes.
