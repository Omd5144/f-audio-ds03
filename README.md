# F.audio DS03 — reverse engineering

Read-only static analysis of the F.audio DS03 dongle DAC/amp. Nothing
flashed. The DS03 is the little brother of the FA6/M20 line: same NXP
i.MX RT1052 platform, same RFPG firmware family (see
[f-audio-pkf](https://github.com/Omd5144/f-audio-pkf) and
[f-audio-t3d-firmware](https://github.com/Omd5144/f-audio-t3d-firmware)).

## The hardware, as verified

- **DAC: genuine ESS ES9039Q2M** — one DAC, I2C-configured at boot (the
  DAC holds no firmware/config of its own; a harvested chip is a clean
  standard part).
- **Amps: dual ESS ES9603Q** (one per channel).
- **MCU:** NXP i.MX RT1052 (Cortex-M7). **Flash:** P25D40SH, 512 KiB
  (NeoProgrammer detection is ground truth — not the W25Q32JV 4 MB some
  tools guess).
- **I/O:** 0.91" 128×32 I2C OLED, 3 buttons, USB-C, 3.5 mm single-ended +
  4.4 mm balanced, CNC aluminium, 3 gain levels, 128 volume steps.
- **DAC wiring (verified):** LPI2C3 at `0x48`, SDA/SCL on AD_B1_06/07.
  DAC enabled by GPIO1_IO27 + GPIO1_IO28 HIGH before the I2C read.
  FlexIO2 I2S: LRCLK B0_12, MCLK B0_13 (24.576 MHz @ 48 kHz), DATA B1_01,
  BCLK B1_02.
- **Amp control (verified by audit, corrected 2026-11-22):** NO DAC GPIO
  drives any amp, and the firmware writes NOTHING to DAC registers
  `0x25–0x2F`. The only amp drivers are RT1052 lines: IO30 HIGH only
  while a channel is active (best-fit shared PDB) and GPIO2_IO28/29 LOW
  once at boot (best-fit shared BIAS). "Bias via DAC regs 0x27/0x2D,
  mode 2" is WRONG.
- **SWD:** the two back pins near the USB data pins do NOT answer SWD
  (five OpenOCD attempts, target voltage steady 3.28 V) — they are USB
  D+/D- test points. The BGA map puts SWDIO at G14, SWDCLK at E14.

## The firmware story

- **v2.16 DAC-init fix:** the stock ID map was crossed (reg `0xE1`
  `0x50`/`0x52` stores ID `0x9039` but prints 'ESS9039PRO' — trust the
  ID, not the log). The fix restores the map and runs DAC init for both
  codes. Bench result: OLED shows DAC FOUND (fix works), but the 64 KiB
  ring fills with no sound and no UART.
- **v2.28:** works only at 48 kHz; rate change freezes. Rank-1 cause:
  an unbounded EPFLUSH/EPSR spin in NXP's EHCI driver inside the USB
  ISR. The v2.16 fix was also REVERTED in v2.28.
- **Stock rate change (verified from a live capture):** stock leaves
  FlexIO running through the PLL switch, then SWRSTs and fully
  reprograms it — per-rate DAC writes BEFORE the DMA stop. MCLK:
  24.576 MHz @ 48 kHz, 22.5792 MHz @ 44.1 kHz, 49.152 MHz @ 384 kHz,
  98.304 MHz @ 768 kHz.

## Files in this repo

- [`brief/ds03-dac-amp-control-brief.pdf`](brief/ds03-dac-amp-control-brief.pdf)
  — the 8-page DAC/amp control brief, plus
  [`brief/DS03_CORRECTION_ADDENDUM.md`](brief/DS03_CORRECTION_ADDENDUM.md)
- `dac-power/` — DAC power, pins, boot sequence, and the GPIO amp audit
  (3 main reports + 9 worker reports)
- `stock-decode/` — full stock-firmware decode: `DECODE.md`, byte map,
  function list, strings, full + core disassembly, Ghidra notes,
  decompiled functions, and export scripts
- `v2.28-analysis/` — the v2.28 rate-change-freeze analysis
- `stock-rate-change/` — stock vs v2.28 rate-change comparison
- `gain/` — DAC detect, gain GPIO, ES9603Q control, and MCLK/amp
  verdict findings, plus the GPIO scan script
- `ds03-ch341a-prep.md` — CH341A + NeoProgrammer flash-read prep
- `DS03_V221_GAIN_GPIO_FINDINGS.md` — v2.21 gain/GPIO findings

## What is NOT in this repo

- The recovery firmware v2.2 (binary, `.KH`, and source) and the
  DAC-init fix binary — patched builds from a private tree, build-
  validated only, not bench-proven. The vendor KH key tool
  (`encode_kh.py`) is closed-source and is never shared.
- Stock `.KH` firmware images.
- The DS03's own stock backup — never confirmed saved; always take a
  full-chip 512 KB backup (read twice) before touching flash.

## License

The reports, notes, and scripts in this repo are GPLv3 (see `LICENSE`).
Any F.audio firmware referenced here remains F.audio's property.
