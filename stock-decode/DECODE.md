# DS03 stock firmware — full byte-by-byte decode (V9.76E)

- Image: `~/workspace/kh-fw/DS03_FIRMWARE.BIN`, 122,880 bytes (0x1E000),
  SHA256 `824375fa68d275e58e8de637324545f474120bc6802a20e27fabb28a884f07b8`
- Cross-check image: `~/workspace/ds03-v221-ekf/CORE.BIN` (v2.21), 110,612 bytes,
  SHA256 `b618100edf5876a59c8b32d75a04f33337a8a6955ef004364a460433ec27a1e4`
- Date: 2026-11-24. Read-only analysis. Nothing flashed, nothing executed,
  no vendor tool run. `kh_decrypt.py` was never touched.
- **Scope: this is the 120 KiB application image, not a full 512 KiB flash
  dump.** "Every byte" below means every byte of this image.
- **Address convention (proven): file offsets = linked addresses (base 0).**
  Every address in this report is a file offset in DS03_FIRMWARE.BIN and
  simultaneously the linked address the code uses. CORE.BIN file offset N
  maps to DS03 offset N+0x2000 (an unshifted comparison is wrong).

## Sources

Six parallel region passes, merged by the coordinator with direct
re-verification of every point where the regions disagreed:

| Region | File |
|---|---|
| Data tables, strings, V9.76E vs v2.21 diff, byte accounting | `regions/tables-diff-accounting.md` |
| DAC / amp / volume | `regions/dac-amp-volume.md` |
| OLED UI / buttons / menu / settings / power / update | `regions/ui-buttons-power.md` |
| USB / audio / rate change | `regions/usb-audio-ratechange.md` |
| Startup / clocks / board init | `regions/startup-clocks-boardinit.md` |
| Ghidra headless pass (512 functions decompiled) | `ghidra/GHIDRA_NOTES.md`, `ghidra/decompile/` (512 `.c` files), `ghidra/functions_ghidra.txt` |

Full disassembly: `full_disassembly.txt` (48,603 lines, ARM objdump linear
sweep, Thumb-2, base 0 — literal pools and data are mis-decoded as
instructions in places; every claim in this report was checked against raw
bytes, not taken from the sweep alone). Strings: `strings.txt` (623 lines).
Per-1 KiB entropy/zeros: `byte_map.txt`. Function map: `functions.txt`
(full 512-entry Ghidra list; the curated map is §4 below).

## 1. Headline findings

1. **The firmware is a FreeRTOS application for the i.MX RT1052 that
   runs USB Audio Class 2 in, FlexIO2 I2S out, with a software volume /
   gain / filter layer and an SSD1306 OLED UI.** No SAI audio path exists
   anywhere in the image; all audio output is FlexIO2 + eDMA.
2. **MCLK is driven by FlexIO2 timer 2 on pin B0_13 — confirmed.**
   Timer 2 (TIMCTL2 = 0x01C30D01, TIMCMP2 = 0x3F00 constant) divides the
   FlexIO clock by 2, so MCLK = FlexIO_clk/2 = 24.576 MHz at 48 kHz family,
   22.5792 MHz at 44.1 kHz family, 49.152 MHz at 384 kHz, 98.304 MHz at
   768 kHz. This matches the live bench MCLK observations through the
   PLL/divider chain. The prior verdict ("MCLK on B0_13 NOT confirmed, no
   GPR access found") is superseded: GPR accesses do exist (0x30d0 clears
   IOMUXC_GPR1 bit 20 = SAI2_MCLK_DIR, i.e. the SAI MCLK is an *input*,
   never driven), and no SAI MCLK output is configured anywhere.
3. **Gain drives no GPIO.** Gain is a digital volume offset; the gain byte
   is RAM 0x200002d5 (low 2 bits = 0 low / 1 normal / 2 high). Bits 4–5 of
   the same byte are a volume scaler (x4 / x2 / x1) in the V9.76E-only
   function 0x1b7d6 — they are NOT the DAC filter, correcting the prior
   "most likely DAC filter" guess. The DAC filter has its own index byte
   (0x200002e0) and its own bitmask byte (0x200002e8-side 0x20000328);
   the two filter mechanisms are not proven to be linked.
4. **Amp bias is set once, in DAC registers, never by GPIO.** Function
   0xc520 programs DAC regs 0x27/0x2D; its sole caller (DAC detect) passes
   mode 2 = best performance (0x27[1:0]=11, 0x2D[0]=1). IO30 is the only
   GPIO that moves during operation (driven LOW at 9 of 10 call sites);
   GPIO2 IO28/IO29 are set LOW once at boot and never move. What any of
   the five GPIOs physically drives is unproven by the binary — only PCB
   continuity settles it.
5. **DAC detect is exact and settled.** LPI2C3, 100 kHz, slave 0x48;
   IO30 LOW first, IO27/IO28 toggles, 100 ms settle; reg 0x40 then reg
   0xE1. ID 0x9039 for reg 0xE1 = 0x50/0x52, ID 0x90391 for 0x63.
   **The printed names are crossed:** 0x50/0x52 prints `CODEC:ESS9039PRO`
   and 0x63 prints `CODEC:ESS9039Q2M`, while the stored IDs are correct.
   Trust the ID, not the log line. Reg 0x2A = 0x60 is 9018-path-only,
   never written for the 9039.
6. **The V9.76E vs v2.21 diff is small and fully enumerated:** 3,867 of
   110,612 bytes differ (3.50%), 177 raw ranges, 96.504% identical, plus
   4,076 extra tail bytes. The changes cluster into 14 groups (§7). The
   audio/DAC/clock/USB code is byte-identical between versions except for
   the new rate-path wrappers (0x19a0c / 0x1b940 / 0x1cc00) and the new
   volume scalers. **No changed code provably explains the reported
   30–60 minute sound death; the only new-code suspects are the
   thread-timeout-list rewrite (0x16d40–0x17200) and, weakly, the stubbed
   board-init registration (0xe920).** The freeze candidates live mostly
   in code shared by both versions (§8).
7. **Watchdogs are disabled at startup and never serviced.** The only
   `wfi` in the image is the FreeRTOS idle loop. There is no chip sleep
   state; "sleep" means only the OLED off timer, which has no proven
   blanking code. PEQ is a menu label only — no PEQ DSP, no coefficient
   table, no PEQ register write exists in this image.
8. **A vendor DFU ("VDFU") update path exists:** USB vendor control
   requests 0xD9/0xDA/0xDB, plus a UI event-1 trigger ("rx update
   command!" → "now enter usb update" → 0x1de2c). The flash
   erase/write entry reachable from USB was not traced end to end.
9. **Strictly unclassified bytes: 1,814 of 122,880 (1.5%)** after the DAC
   agent identified 67 bytes of DAC init tables inside the tables
   agent's unknown block. Everything else is accounted for (§2).

## 2. Byte accounting — all 122,880 bytes

| Range | Size | Label |
|---|---|---|
| 0x0000–0x01FF | 512 | Header — FCB ("FCFB", config words) + zero padding |
| 0x0200–0x021F | 32 | Unknown — gap before first prefix-code function |
| 0x0220–0x038F | 176 | Prefix code (3 small functions at 0x200, 0x220, 0x366) |
| 0x0390–0x03FF | 112 | 0xFF padding |
| 0x0400–0x0FFF | 3,072 | Data (font/bitmap-like; no branch targets into this range) |
| 0x1000–0x1027 | 40 | Header — IVT + boot data (§3) |
| 0x1028–0x1FFF | 4,056 | Prefix code (live, interlinked Thumb-2 + literal pools) |
| 0x2000–0x19762 | 96,099 | Main code + literal pools (last real instruction `bx lr` at 0x19762) |
| 0x19763 | 1 | Unknown — 1 byte before the DAC tables |
| 0x19764–0x197A6 | 67 | DAC init tables: 9118 (0x19764, 34 B), 9218 (0x19786, 33 B) |
| 0x197A7–0x19867 | 193 | Unknown — high-entropy data |
| 0x19868–0x19BFF | 920 | Unknown — high-entropy data, bitmap/compressed candidate |
| 0x19C00–0x1B5FF | 6,656 | Font/bitmap data (glyph patterns; mapping not decoded) |
| 0x1B600–0x1B63F | 64 | Tables — ones table (0x1B600) + sample-rate table (0x1B610, §6.1) |
| 0x1B640–0x1B6FF | 192 | Tables — option/constants table (layout/consumer unproven, §6.2) |
| 0x1B700–0x1B7D5 | 214 | Font/bitmap data |
| 0x1B7D6–0x1B83B | 102 | Code — new volume-scale function 0x1B7D6 (V9.76E only) |
| 0x1B83C–0x1B93F | 260 | Padding / font data (logo bitmap starts at 0x1B857, §5.6) |
| 0x1B940–0x1B9D0 | 145 | Code — new rate→PLL/DSD function 0x1B940 (V9.76E only) |
| 0x1B9D1–0x1C983 | 4,019 | Strings / rodata |
| 0x1C984–0x1CD77 | 1,012 | Code — new helper block (V9.76E only) |
| 0x1CD78–0x1D013 | 668 | Mixed — code fragments + 0xFF padding + small data (not separated) |
| 0x1D014–0x1D01F | 12 | Padding — 0xFF (erased flash) |
| 0x1D020–0x1DCB5 | 3,222 | Tail code — relocated/added functions (§7.3) |
| 0x1DCB6–0x1DFFF | 842 | Tail strings + embedded small code/data (§7.3) |
| **Total** | **122,880** | |

Strictly unclassified: 32 + 1 + 193 + 920 + 668 = **1,814 B**. (The tables
agent's 1,881 B was 32 + 261 + 920 + 668; the DAC agent identified the
9118/9218 init tables, 67 B, inside the 261 B block, leaving 194 B
unclassified there: 1 B at 0x19763 + 193 B at 0x197A7–0x19867.)
Purpose-unknown but classified: the 0x1B640 option table (192 B,
layout/consumer unproven), the ~150 B of non-ASCII runs between tail
string groups, and the mixed 0x0220–0x0FFF data block (code/data split
inside it not measured).

## 3. Boot: FCB, IVT, vector table, prefix, reset

### 3.1 FCB (0x0000–0x01FF)

First word is the ASCII tag **"FCFB"** (bytes 46 43 46 42, u32
0x42464346) — not "FCGB" as the coordinator's groundwork note first
misread. Second word 0x56010400. Standard NXP FlexSPI configuration
block LUT follows (fast-read 0x0B, status 0x05, write-enable 0x06,
sector-erase 0x20, quad-program 0x32, chip-erase 0x60),
lutCustomSeqEnable=1. No version field identified in the FCB.

### 3.2 IVT — at 0x1000, NOT at the standard 0x400

File offset 0x400–0x41F is zeros, then font-ish data from ~0x420 — there
is no IVT at the usual ROM-expected offset 0x400. The real IVT is at
file offset **0x1000**:

| Offset | Value | Meaning |
|---|---|---|
| 0x1000 | 0x412000D1 | IVT header magic (valid NXP IVT) |
| 0x1004 | 0x00002000 | Entry point = 0x2000 (main image start) |
| 0x1008 | 0x00000000 | Reserved |
| 0x100C | 0x00000000 | DCD pointer = none (no DCD) |
| 0x1010 | 0x00001020 | Boot-data pointer = 0x1020 |
| 0x1014 | 0x00001000 | IVT self-pointer = 0x1000 |
| 0x1018 | 0x00000000 | CSF pointer = none (no signature) |
| 0x101C | 0x00000000 | Reserved |

Boot data at 0x1020 (raw words, verified): `[0x00000000, 0x0001E000,
0x00000000]` = start 0x0, length 0x1E000 (= 122,880 = the file size),
plugin 0. The length field holding the image size fits; the start field
being 0 is unusual for NXP boot data. How this image gets placed for
boot (the update tool relocating it vs a loader) is unknown — the ROM
expects the IVT at 0x400, and this image carries it at 0x1000. Recorded
as an open item, not forced into a verdict. (The tables agent's §7
reading of the boot-data words reversed the word order; the raw words
above are correct.)

### 3.3 Vector table (0x2000)

| idx | Entry | Value |
|---|---|---|
| 0 | Initial SP | 0x20020000 |
| 1 | Reset | 0x00002415 |
| 2 | NMI | 0x00008b71 |
| 3 | HardFault | 0x00006649 |
| 4 | MemManage | 0x00008b59 |
| 5 | BusFault | 0x00002961 |
| 6 | UsageFault | 0x00009e01 |
| 7–10 | Reserved | 0 |
| 11 | SVCall | 0x000184d1 |
| 12 | DebugMonitor | 0x0000243d |
| 13 | Reserved | 0 |
| 14 | PendSV | 0x000184e9 |
| 15 | SysTick | 0x00018571 |

Real handlers (from the table, verified in Ghidra): DMA, LPUART1–8,
LPI2C1–4, GPIO1 (buttons, IRQ 80 — see §5.5), FLEXIO1/2, FLEXSPI,
USB_OTG1/2. SAI1/2/3 and USDHC IRQs point at the hang stub (0x243d).
**MemManage vector (0x8b59 → 0x8b58) points at 0xFF-erased bytes**
(verified: 0x8b58–0x8b5f are all 0xFF) — there is no real MemManage
handler; a MemManage fault would execute 0xFFFF (undefined
instruction) and escalate to UsageFault. Ghidra's "1-instruction
function" at 0x8b58 is a forced creation over erased bytes.

### 3.4 Boot prefix map (corrected)

The prefix 0x0000–0x1FFF is not all header data:

- 0x0000–0x01FF: FCB (512 B).
- 0x0200–0x038F: live Thumb-2 code (3 small functions at 0x200, 0x220,
  0x366).
- 0x0390–0x03FF: 0xFF padding.
- 0x0400–0x0FFF: data (font/bitmap-like; verified: no branch targets
  into this range at all). The tables agent's "functions at 0x220–0xFFF"
  overstates this.
- 0x1000–0x1027: IVT + boot data.
- 0x1028–0x1FFF: live, interlinked Thumb-2 code (verified: coherent code
  at 0x1028 with literal loads and register bit-sets; BLs from 0x1088+
  to 0x16d40/0x109a/0x11fc/0x1230/0x12dc). 46 functions have entries
  below 0x2000 in Ghidra.

The prefix code calls into the 0x2000+ code (e.g. 0x1a48 → 0xaba0) and
into tail helpers (memcpy-like 0x1D7B4, memset-like 0x1D81C, 0x1D2DC,
0x1D438). It is most likely early/bootloader code that runs before or
alongside the app image whose vector table sits at 0x2000. Whether it
executes at boot or is reachable only via tables is not established —
no entry path from Reset (0x2414) into it was traced.

### 3.5 Reset and entry

Reset handler 0x2414 (32 B): `cpsid i`, sets VTOR = 0x2000,
MSP = 0x20020000, calls SystemInit 0x8e00, then returns to whatever LR
the loader left — **no .data copy / .bss zero / direct call to main
exists on this path**. SystemInit 0x8e00 enables the FPU (CPACR
0xE000ED88 |= 0x00F00000, full access CP10/CP11) and **disables both
watchdogs** (clears WDE bit 0 of WDOG1_WCR 0x400B8008 and WDOG2_WCR
0x400D0008; if WDOG1_WCR bit 3 is set, clears bit 2 WDBG). No WDOG
refresh/service (WSR writes) exists anywhere in the image.

Main thread 0xfc28 ("MainTaskApplication", 1830 B including the 0xfc80
entry label) is a FreeRTOS task, not a directly-called function: it is
created by the orchestrator 0xed50 via the xTaskCreateStatic-like helper
0xcc28. The caller of 0xed50 itself is unknown, so the reset →
orchestrator link is the one untraced hop in the entry chain. 0xfc80 is
not a function start — it is a label inside FUN_0000fc28.

FreeRTOS handlers are decoded: SVCall 0x184d0 (88 B), PendSV 0x184e8
(114 B), SysTick 0x18570 (256 B), queue primitive 0x179b8, fault
handler 0xe378 with fault-dump strings (HFSR/DFSR/MMFAR/AFSR/CFSR/BFAR,
register dumps, "***assertion failed : %s, file : %s , line: %d").

## 4. Function map (curated)

Full list: `functions.txt` (512 Ghidra entries). All names below are
addresses; Ghidra assigned no real symbol names. Sizes are Ghidra's.

### 4.1 Startup / clocks / board

| Address | Size | Purpose |
|---|---|---|
| 0x2414 | 32 B | Reset handler (VTOR/MSP/SystemInit) |
| 0x8e00 | — | SystemInit: FPU on, WDOG1/WDOG2 disabled |
| 0xed50 | — | Orchestrator: creates prio-15 task + MainTask 0xfc28 |
| 0xcc78 | — | xTaskCreateStatic-like (validates stack ≥ 500, fills 0xCCCCCCCC, builds initial frame, LR = 0x187f9 prvTaskExitError) |
| 0xf100 | — | Board init (real): 21 pin-mux + 21 pin-config calls; all five control GPIOs LOW |
| 0xf010 | — | USB device-handle initializer (NOT board init — corrects prior work) |
| 0xf0e0 | — | I2C init: LPI2C3 @ 100 kHz (DAC), LPI2C1 @ 400 kHz (OLED) |
| 0xaaa0 | 250 B | Rate → PLL/MCLK value (prints "sample rate %d => PLL %d") |
| 0x30d0 | — | Applies clock config: Audio PLL, FlexIO2 root mux/dividers; clears GPR1 bit 20 (SAI2_MCLK_DIR → input) |
| 0x4c10 | — | Audio PLL programming (spins on PLL lock bit 31, no timeout) |
| 0xd6c0 | 830 B | FlexIO2 init (shifter/timer config structs via 0x5668/0x56f0, TIMCMP from PLL/rate) |
| 0x5668 | — | FlexIO shifter-config writer (base, shifter index, struct*) |
| 0x56f0 | — | FlexIO timer-config writer (base, timer index, struct*) |
| 0x188a0 | — | FreeRTOS millisecond delay |
| 0xd0b0 | — | GPT1 busy-wait in microseconds (GPT1 init 0xebd8 sets prescaler from live IPG clock for a 1 MHz tick) |
| 0x6170 | — | FlexSPI transfer executor (base 0x402A8000) |
| 0xe128 | — | Flash program (settings path) |
| 0xe000 | — | Flash erase primitive |
| 0x10f20 | — | Settings save (append 4-byte record at flash offset 0x20000 + 4*counter) |
| 0xf748 | — | Settings load at boot (scans 4096 records at 0x60020000) |
| 0xd1f0 | — | Sector erase (16 KB at flash offset 0x20000) |
| 0xd040 | — | Sector-full reset (erase + re-save non-default settings) |

### 4.2 USB / audio / DMA

| Address | Size | Purpose |
|---|---|---|
| 0x8f60 | — | USB ADC data-process task (pump selection, pump tick) |
| 0x11f68 | — | Device-descriptor builder (patches template at 0x1b500 in RAM) |
| 0x139c0 | 617 lines | Config-descriptor builder (builds UAC2 config descriptor in RAM at 0x20200680) |
| 0x12618 | — | SET_INTERFACE handler (computes feedback value, primes EP 0x81, disables SOF interrupt) |
| 0x11c90 | — | SET_CUR clock-source handler (stores rate at class-state +0x150) |
| 0x2e58 | — | GET_RANGE rate-mask builder (mask 0x3F6; 0xFF6 for ESS9038/9039) |
| 0x2da0 / 0x2d48 | — | Feedback computation (16.16 value, ÷8000 HS / ÷1000 FS) |
| 0x12c60 | — | Feedback servo (measures DMA drain via TCD1_SADDR, refreshes feedback once per 8000 ticks) |
| 0x14cf0 | — | SOF/frame handler (stores speed into handle+0xD6) |
| 0x9688 | — | USB ISR (incl. SRI branch → servo; SLI/sleep branch with internal spin) |
| 0x9878 | — | Control-transfer setup path (spins on ENDPTCOMPLETE, no timeout) |
| 0xd290 | — | DMA start (PCM: TCD1 only; DSD: TCD0+TCD1; alignment gate, not a state check) |
| 0xd608 | — | Audio DMA stop (early-returns silently if SHIFTSDEN == 0) |
| 0xda00 | — | DMA completion callback (half/full detection, calls registered callback 0x18ca8) |
| 0x5568 | — | DMA1 ISR (→ 0xda00) |
| 0x18ca8 | — | DMA upper-layer callback (entry into 0x18c30 stream-state machine; stores through r3 — see §8 candidate 11) |
| 0x1b940 | 92 B | V9.76E DMA-start wrapper (rate→PLL/DSD struct at 0x2021ff74, "A56V" magic, then 0xd290) |
| 0x19a0c | 32 B | V9.76E rate-state writer (PCM/DSD flag + rate at 0x2021ff80) |
| 0x1cc00 | — | V9.76E state helper (same 0x2021ff80 struct, called after 0x1b940) |
| 0x870c | — | V9.76E USB format-descriptor parser + VU/peak computer (128-sample peak/RMS loop) |
| 0x12100 | — | VDFU vendor-request dispatch (0xD9/0xDA/0xDB) |
| 0x1de2c | — | Update-mode entry (masks GPIO1 interrupts, then tail-calls 0x14328) |
| 0x14328 | — | USB update/refresh routine (324-byte struct; tail unresolved) |

### 4.3 DAC / amp / volume

| Address | Size | Purpose |
|---|---|---|
| 0xb040 | 1398 B | DAC detect + per-DAC init (GPIO sequence, reg 0x40 then 0xE1, 100 ms settle) |
| 0xd238 | 28 B | DAC register read (→ I2C read 0xe5e0, no guard) |
| 0xd258 | 52 B | DAC register write (guard 0xf6f8 first; returns 0 both on success and on guard-block) |
| 0xe5e0 / 0xe8c8 | — | LPI2C transfer (read / write), via FreeRTOS transfer 0x179b8 |
| 0xf6f8 | 74 B | Write guard: reg 0 needs IO27 HIGH, other regs need IO28 HIGH (reads GPIO1 DR) |
| 0xc520 | 524 B | Amp bias via DAC regs 0x27/0x2D (modes 0/1/2; sole caller passes mode 2) |
| 0xaba0 | 1180 B | Per-rate DAC reprogramming (9039: regs 0x39, 0, 1; PRO also 0x3A bit 6) |
| 0xb880 | — | Volume set per channel (gain offset applied; 18 call sites, all in UI loop) |
| 0xb5c8 | — | Filter-bitmask apply (byte 0x20000328 → DAC reg 7 or 0x56) |
| 0xbd10 | — | Menu-filter apply (byte 0x200002e0 → DAC reg 7 or 0x58) |
| 0xbb80 | 396 B | Channel-remap apply (per-DAC; 9039: nothing; PRO: regs 0x40/0x41) |
| 0x1b7d6 | 40 B | V9.76E volume scaler (bits 4–5 of 0x200002d5 → x4/x2/x1) |
| 0x1b7fe | — | V9.76E inverse volume scaler |
| 0xbf80 | 142 B | GPIO1 IO27/IO28 helper (INVERTED polarity) |
| 0xc4d8 | 68 B | GPIO1 IO30 helper (INVERTED polarity) |
| 0xaa10 | 142 B | GPIO2 IO28/IO29 helper (STRAIGHT polarity) |
| 0xa9d8 | — | Volume invert helper (int16 high byte → 0xb880 byte) |

### 4.4 UI / buttons / power

| Address | Size | Purpose |
|---|---|---|
| 0xfc28 | 1830 B | MainTaskApplication (USB ADC main thread; event loop + TBH at 0xfdaa) |
| 0x8d70 | — | OLED byte write (LPI2C1 slave 0x3C; guarded by word 0x200002d0) |
| 0x8c88 | — | OLED clear (pages 1–2 or all 4) |
| 0x10788 | — | OLED init (full SSD1306 sequence; mux 0x1F; contrast = brightness<<5) |
| 0x10388 | — | Page-stream bitmap draw (logo at 0x1b857) |
| 0x10458 / 0x10580 | — | Text renderers (8×16 font table 0x1a4d8; 6×8 font table 0x198d8) |
| 0x106b8 | — | Centering helper |
| 0x10938 / 0x10960 | — | Menu-title / menu-value renderers |
| 0x10ab0 | — | Menu change handler (7 items; no BL caller — reached via pointer/TBB) |
| 0x10c0a | — | Gain cycle handler (byte++ wraps at 3, saves) |
| 0x10bb4 | — | Filter cycle handler (0,1,2,3,4,6,7 — skips "reserved") |
| 0x65c0 | — | GPIO1 IRQ 80 handler (buttons IO01–03; proven via vector table) |
| 0xe540 | — | "hp key ctrl" task (polls GPIO1 DR bits 9/10/17; notifies stub 0x11120 = nowhere) |
| 0x6d40 | — | "volume key ctrl" task (never created; entry 0x6d41 is bogus) |
| 0x8708 → 0x1d020 | — | LCD display thread (trampoline → tail function; 49×20 ms loop, animation unresolved) |
| 0x9c00 | — | Debug UART Thread (LPUART1 console) |
| 0x1d6c0–0x1d800 | — | VU renderer (128-byte OLED page, level 0–7) |
| 0x16d54 | 1118 B | V9.76E thread-timeout-list subsystem (rewritten; entry-struct layout not recovered) |
| 0x16d40 | — | V9.76E tiny timeout-list function (sits at the old 0x16D41 entry address) |
| 0xe920 | 4 B | V9.76E stub (`bx lr`); v2.21 had a real function (board-init registration, "volume key ctrl") |

## 5. Subsystem walkthroughs

### 5.1 Startup, clocks, board init

**Board init is 0xf100** (sole caller main). It performs 21 pin-mux +
21 pin-config calls (decoded against fsl_iomuxc.h) and drives all five
control GPIOs LOW at the end (IO30 via 0xc4d8, IO27/IO28 via 0xbf80,
GPIO2 IO28/IO29 via 0xaa10). **0xf010 is not board init** — it is the USB
device-handle initializer (fills USB_OTG1/2 + USBPHY1/2 bases and IRQ
numbers 113/112, registers them at 0x20000708/0x2000070C). This corrects
the prior findings doc, which labelled 0xf010 as board init.

**I2C init 0xf0e0:** LPI2C3 @ 100 kHz for the DAC, pads AD_B1_06 (SDA) /
AD_B1_07 (SCL); LPI2C1 @ 400 kHz for the OLED, pads SD_B1_04/05. The
AD_B1_06/07 pads come from the board-init mux table — this supersedes
the DAC findings' "SD_B1_09/10 are prime candidates" guess.

**Clock computation 0xaaa0(rate)** returns a PLL target frequency and
prints "sample rate %d => PLL %d". Decoded numerically (Ghidra +
multiply-high idiom): rate < 2,822,400 → PLL = max(rate×128, floor);
2,822,400 ≤ rate < 22,579,200 → PLL = max(rate×4, 22,579,200);
rate ≥ 22,579,200 → PLL = rate×2. The floor is picked by a
multiply-high division test against 48000: **48 kHz-family rates get
the 24.576 MHz floor, everything else (44.1 kHz family) gets the
22.5792 MHz floor.** Spot values: 44,100 → 22,579,200; 48,000 →
24,576,000; 352,800 → 45,158,400; 384,000 → 49,152,000.

**Clock apply 0x30d0** programs the Audio PLL via 0x4c10 (786.432 MHz
for the 48k family, 722.5344 MHz for the 44.1k family), selects
AudioPllClk as the FlexIO2 root clock, and sets pre-divider/post-divider
so FlexIO2 clock = PLL/16 at 48k/44.1k (49.152 / 45.1584 MHz), PLL/8 at
352.8k/384k (90.3168 / 98.304 MHz), PLL/4 at 705.6k/768k (180.6336 /
196.608 MHz). It also clears IOMUXC_GPR1 bit 20 (SAI2_MCLK_DIR → input)
and writes GPR1 fields via 0x6938 and GPR5 bits 28/29. **GPR accesses
exist** — the prior "no IOMUXC_GPR access found" verdict is wrong.
No GPR write configures an SAI MCLK *output*; the SAI MCLK is set to
input, and no SAI driver exists in the image.

**FlexIO2 init 0xd6c0(PLL, rate, flags)** is the clock/rate apply
function (830 B). It prints "flex io init = %d,%d,%d,%d" (the fourth
value is GPIO2 bit 19, read from 0x401BC000), calls 0x30d0 and
0x3f48(0x300), writes FlexIO2 CTRL (0x401B0008) = 0x40000000 (DBGE)
then ORs in FASTACC and, when flags bit 0 is set, FLEXEN. It builds the
shifter/timer config structs and writes them via 0x5668 (shifters) and
0x56f0 (timers), then writes TIMCMP0/1/2 from PLL/rate and preloads
SHIFTBUF0/2 with 0x55555555 (DSD) or SHIFTBUFBIS with 0xFFFFFFFF
(odd-flag case). Base 0x401B0000 is confirmed as FLEXIO2 by the NXP
MIMXRT1052 device header; no SAI base appears anywhere.

**FlexIO2 pin/timer mapping (verified by direct disassembly read of
0xd6c0 — this supersedes the startup agent's verdict and the prior
2026-11-22 MCLK verdict):**

| Element | Pin | Config |
|---|---|---|
| Shifter 0 (PCM DATA out) | B1_01 (PINSEL 17) | SHIFTCTL0 = 0x31102 (SMOD 2 TX, PINCFG 3), SHIFTCFG0 = 1; clocked by timer 0 |
| Shifter 2 (DSD 2nd data out) | B0_12 (PINSEL 12) | SHIFTCTL2 = 0x30C02, SHIFTCFG2 = 1; DSD path only |
| Timer 0 (BCLK) | B1_02 (PINSEL 18) | TIMCTL0 = 0x01C31201, TIMCFG0 = 0x202, TIMCMP0 = ((MCLK/rate)>>6 − 1) \| 0x3F00 (PCM) |
| Timer 1 (LRCLK) | B0_12 (PINSEL 12) | TIMCTL1 = 0x22030C83, TIMCFG1 = 0x100, TIMCMP1 = MCLK/rate − 1; PCM path only |
| Timer 2 (MCLK) | B0_13 (PINSEL 13) | TIMCTL2 = 0x01C30D01, TIMCFG2 = 0x200, TIMCMP2 = 0x3F00 constant → output = FlexIO_clk/2 |

The three 0x56f0 timer-config calls use timer indices **1, 0, 2**
(r1=1 at call 0xd7e2 with struct C; r1=0 at call 0xd88c with struct D;
r1=2 at call 0xd8e6 with struct E — verified from the register values
at each call site; 0x56f0's prologue confirms its signature is
(base, timer index in r1, struct* in r2)). The startup agent's claim
"all three calls use timer index 1" is wrong, and its "timer 0 never
configured" anomaly and "firmware drives no MCLK pin" verdict are both
wrong. The two 0x5668 shifter-config calls use shifter indices **0**
(r1=0 at 0xd75c, struct A) and **2** (r1=2 at 0xd828, struct B) — the
startup agent's "struct B overwrites SHIFTCTL0" is wrong; it writes
SHIFTCTL2. **MCLK on B0_13 via FlexIO timer 2 is confirmed.**

Unresolved FlexIO details (recorded, not verdicts): TRGSEL=34 on timer
1 (the USB agent glosses it as a pin-input trigger from DATA pin B1_01;
the startup agent reads it as an out-of-range internal trigger — the
exact trigger semantics are not settled here); the exact trigger
semantics on timers 0/2 (TRGSRC=1, TRGSEL=1). Both region agents
mis-read one bit each in the TIMCTL values (USB: TRGPOL=0 and
PINPOL=0; startup: PINCFG=1 on timer 0); the values in the table above
are the coordinator's direct decode from the struct builds and are the
ones to use. With the corrected values, timers 0/2 use TRGPOL=1
(active-low trigger), which matches the NXP I2S default — the USB
agent's "trigger polarity difference" observation (§7 candidate 15 in
its report) is withdrawn for timers 0/2.

### 5.2 USB device stack (UAC2)

**Two USB stacks exist in one image:**

- **Audio stack** on USB_OTG1: VID 0x20B1 / PID 0x30E1, class
  0xEF/0x02/0x01 (IAD), bcdDevice 0x06C5, iProduct 3 = "HIFI DSD".
  The device descriptor is a template at 0x1b500 patched in RAM by
  0x11f68. Strings are XMOS-style ("XMOS Clock Selector",
  "Analogue 1/SPDIF 1"). **No static UAC2 config descriptor exists** —
  it is built in code into RAM at 0x20200680 by 0x139c0 on first
  GET_CONFIGURATION (617-line builder; byte-level decode of the final
  descriptor incomplete — see §9).
- **HID/DFU stack** with VID 0x1FC9 / PID 0x0130 (the ROM SDP identity):
  HID-only 34-byte config, strings "NXP Semiconductors Inc." /
  "SE Blank RT Family" (the latter also present as UTF-16LE at
  0x1C800–0x1C838). The descriptor at 0x1b590 (VID 0x1FC9/PID 0x0130)
  belongs to this stack, not the audio device. The HID report
  descriptor starts at 0x1b543. (Corrects the prior "0x1b500 is a HID
  descriptor" reading.)

**Endpoints (from the 0x1c86c table + the runtime-built descriptor):**

| Endpoint | Direction | Role |
|---|---|---|
| EP0 | control | setup/data/status (0x9878, 0x15020) |
| 0x01 | OUT | audio isochronous OUT — probable (only OUT address in the table) |
| 0x81 | IN | **feedback — proven** (primed by 0x13270 with buffer 0x20200a80) |
| 0x82 | IN | second IN endpoint; role not established |
| 0x81 (HID stack) | IN, interrupt, 64 B, interval 4 | HID device only — different device, do not confuse |

**Rate advertisement:** GET_RANGE (0x2e58) advertises mask 0x3F6
(0xFF6 for ESS9038/9039, adding 768 kHz): the advertised set is
48k/64k/96k/176.4k/192k/352.8k/384k/705.6k (+768k). **44,100 and 88,200
are not advertised**, though the clock code handles them. **64,000 IS
advertised but plays ~9% fast** (family-classification mismatch between
0xaaa0 and 0x30d0 — see §5.3).

**Rate-change path (SET_CUR → main thread):** SET_CUR clock-source
0x11c90 (wValue 0x0100, entity 0x29) stores the rate at class-state
+0x150 → USB-task message → main-thread cmd 6 → case 5 (0x1012e):
0xaba0 (DAC regs 0x39/0x00 bit 6) → "sample rate = N" → 0xd608 DMA
stop → 0xd6c0 FlexIO re-init → 0x1b940 wrapper → 0xd290 DMA start on
the 64 KiB ring at 0x20204a80 (callback 0x18ca8). This matches the
observed live sequence exactly ("sample rate N => PLL M" from 0xaaa0,
"sample rate = N", "audio DMA Stop", "flex io init", "audio dma
start"; "audio clk = old => new" only when the PLL family changes).

**Feedback is a closed loop:** EP 0x81 IN, 16.16 format
(rate×2¹⁶/8000 HS via 0x2da0, /1000 FS via 0x2d48; both loops terminate
— the ±1 adjustment converges). The servo 0x12c60 measures actual DMA
drain via TCD1_SADDR, refreshes the feedback value once per 8000
ticks. The re-prime chain after a servo refresh (via 0x149b8 → class
callback) was not fully traced.

**SOF/frame handler 0x14cf0** stores the port speed (PORTSC1 bits
27:26) into handle+0xD6. SET_INTERFACE (0x12618) disables the SOF
interrupt (USBINTR &= ~0x80); the re-enable site was not identified.

### 5.3 Audio pipeline and per-rate table

**Buffers (all OCRAM 0x20200000+):**

| Address | Size | Role |
|---|---|---|
| 0x20200000 | 1 KiB | config struct field [8] (USB class state area) |
| 0x20200400 | 512 B | config struct field [0xC] |
| 0x20200600 | 128 B | EP0 data buffer; also the SET_CUR rate source |
| 0x20200680 | 1 KiB | config descriptor buffer (built UAC2 descriptor) |
| 0x20200a80 | — | feedback buffer (16.16 value) |
| 0x20204a80 | 64 KiB | **audio ring/linear buffer** — DMA source, ends 0x20214a80 |
| 0x20214a80 | 16 KiB | USB isochronous packet buffers (16 × 1 KiB) |
| 0x2021ff74 | ≥ 0x24 B | V9.76E stream-state struct (rate-or-cap, DSD halfword, DSD flag, "A56V" magic) |
| 0x2021ff80 | ≥ 0x18 B | V9.76E stream-state struct (playing flag, PCM/DSD flag, rate) |

Producer/consumer: USB isochronous OUT packets land in the 16 × 1 KiB
packet buffers; data-pump functions copy them into the 64 KiB ring;
eDMA channel 1 (PCM) reads the ring linearly (SADDR 0x20204a80, SOFF 4,
SLAST −65536, CITER=BITER=16384, NBYTES 4) into FlexIO2 SHIFTBUFBIS0;
the DMA half/full callback (0xda00 → 0x18ca8) notifies the upper layer.
The exact producer write-pointer / consumer wrap discipline inside the
ring was not fully traced. The pump selector (USB task case 6, 0x911a)
picks among format pumps (0x1de59/5f/65/6b — tail thunks into a shared
routine at 0x1e4a3) by format byte and rate divisibility; the shared
routine's inner copy loop was not fully decoded.

**DMA start 0xd290(rate, srcBuf, byteCount, cbCtx):** the gate is a
**4-byte alignment check on the argument values** (low byte of r1 and
r2, bit 1 must be 0), not a state check — a misaligned buffer/count
would silently refuse to start audio with no error print. PCM path:
TCD1 only, DADDR = SHIFTBUFBIS0 (0x401B0280), ATTR 0x0202, NBYTES 4,
CSR = 6 (INTMAJOR + INTHALF). DSD path (rate > 2,818,047): TCD1 to
SHIFTBUFBIS0 (SADDR = r1+4, SOFF 8, CSR 6) + TCD0 to SHIFTBUFBIS2
(0x401B0288, SADDR = r1, SOFF 8, CSR 0 — no interrupt; only channel 1
signals completion). SHIFTSDEN = 1 (PCM) or 5 (DSD, shifters 0 and 2).
Two channels split an interleaved 64-bit stream.

**Per-rate model** (emulated from 0xaaa0 + 0x30d0 + 0xd6c0; FlexIO2
clock = PLL / (PreDiv+1) / (Podf+1); PLL = 786,432,000 (48k family) or
722,534,400 (44.1k family); aaa0 = max(rate×128, 24,576,000 |
22,579,200); LRCLK = FlexIO/(2×(TIMCMP1+1)); BCLK =
FlexIO/(2×(TIMCMP0_low+1)); MCLK = FlexIO/2):

| rate | PLL | aaa0 | div | FlexIO clk | TIMCMP1 | TIMCMP0 | BCLK | MCLK |
|---|---|---|---|---|---|---|---|---|
| 44100 | 722,534,400 | 22,579,200 | 16 | 45,158,400 | 511 | 0x3F07 | 2,822,400 | 22,579,200 |
| 48000 | 786,432,000 | 24,576,000 | 16 | 49,152,000 | 511 | 0x3F07 | 3,072,000 | 24,576,000 |
| 64000 | 786,432,000* | 22,579,200 | 17 | 49,152,000 | 351 | 0x3F04 | 4,915,200 ✗ | 24,576,000 |
| 88200 | 722,534,400 | 22,579,200 | 16 | 45,158,400 | 255 | 0x3F03 | 5,644,800 | 22,579,200 |
| 96000 | 786,432,000 | 24,576,000 | 16 | 49,152,000 | 255 | 0x3F03 | 6,144,000 | 24,576,000 |
| 176400 | 722,534,400 | 22,579,200 | 16 | 45,158,400 | 127 | 0x3F01 | 11,289,600 | 22,579,200 |
| 192000 | 786,432,000 | 24,576,000 | 16 | 49,152,000 | 127 | 0x3F01 | 12,288,000 | 24,576,000 |
| 352800 | 722,534,400 | 45,158,400 | 8 | 90,316,800 | 127 | 0x3F01 | 22,579,200 | 45,158,400 |
| 384000 | 786,432,000 | 49,152,000 | 8 | 98,304,000 | 127 | 0x3F01 | 24,576,000 | 49,152,000 |
| 705600 | 722,534,400 | 90,316,800 | 4 | 180,633,600 | 127 | 0x3F01 | 45,158,400 | 90,316,800 |
| 768000 | 786,432,000 | 98,304,000 | 4 | 196,608,000 | 127 | 0x3F01 | 49,152,000 | 98,304,000 |
| DSD64 2,822,400 | 722,534,400 | 11,289,600 | 32 | 22,579,200 | — | 0x3F03 | 2,822,400 | 11,289,600 |
| DSD128 5,644,800 | 722,534,400 | 22,579,200 | 16 | 45,158,400 | — | 0x3F03 | 5,644,800 | 22,579,200 |
| DSD256 11,289,600 | 722,534,400 | 22,579,200 | 16 | 45,158,400 | — | 0x3F01 | 11,289,600 | 22,579,200 |
| DSD512 22,579,200 | 722,534,400 | 45,158,400 | 8 | 90,316,800 | — | 0x3F01 | 22,579,200 | 45,158,400 |

\*64000 anomaly: 0xaaa0 classifies 64000 as 44.1k family (cap
22,579,200) while 0x30d0 keeps the 48k PLL (786.432M); result is LRCLK
≈ 69,818 Hz (not 64,000) and BCLK 4,915,200 (not 4,096,000) — 64000
would play ~9% fast with wrong BCLK. Flagged as an anomaly, not proven
to occur live (depends on a host requesting 64000, which IS in the
advertised mask).

**DSD is real** (DMA/FlexIO layer, not just menu labels): dual-channel
DMA, shifter 2 on B0_12, 0x55555555 pre-fill, DAC reg 0x39 = 0x42,
0x1b940 DSD flag + 64/128/256/512 halfword, USB-task case 11 fills the
ring with 0x55555555 (DSD idle pattern). **DoP: no evidence found**
(no 0x05/0xFA marker detection, no DoP path, no DoP string); how a DSD
rate reaches the rate-change path is open.

### 5.4 DAC, amp, volume, filter

**DAC detect 0xb040** (1398 B): GPIO power/reset sequence (IO30 via
0xc4d8, then IO27/IO28 via 0xbf80, delays 10 / 2 / ~10 / 100 ms), reads
DAC register 0x40, prints "ESS reg 64 = 0x%X", matches reg64 & 0xFC
against 0x40 (9018Q2C), 0x70 (9038Q2M), 0xA8 (9038PRO, print only),
0xC0 (9118EC), 0xD0/0xD4 (9218P), or (reg64 & 0x1C) == 4 (9028Q2M).
If none match it reads register 0xE1: 0x50/0x52 → ID 0x9039, 0x63 →
ID 0x90391; on I2C failure it prints "audio codec i2c read error!"
and returns 0. Returns 1 on success. GPIO levels newly pinned: IO28
HIGH at 0xb04e (mechanism corrected — 0xc4d8 leaves r1=0x401B8088, not
0x401B8004) and IO27 HIGH at 0xb076 (proven via 0xd0b0 returning
r1=10). Levels at 0xb05e/0xb06a remain unproven (r1 comes from the
FreeRTOS delay 0x188a0).

Per-DAC init after detection: 9118/9218 get a register table copied
from flash (0x19764 / 0x19786) into the cache at 0x2000032e and written
one byte per 5 ms — **with a real off-by-one in the 9218 init loop**
(writes reg 0x21 from one byte past the copied table; the value is
whatever that RAM byte held). 9018 gets its registers read back then
patched, including reg 0x2A = 0x60 (9018-path-only — settled). 9028/9038
get their registers read back. The 9039/90391 path writes reg 0 = 0x80,
delays, writes reg 0 = 2, delays 10 ms, reads regs 0–0x7F into the
cache, forces reg 0x3B low nibble to 1, and (PRO only) sets reg 0x3A
bit 0x40. The 9038 path sets reg 0x0E bit 0x80 and calls 0xc520(2).
**There is no flash DAC register-init table** — per-DAC values are
instruction immediates in code, staged through a RAM cache at
0x2000032e (byte array indexed by register number); the 9039 init is
read-back only (no flash table for 9039).

**I2C:** DAC on LPI2C3 @ 100 kHz, slave 0x48; OLED on LPI2C1 @ 400 kHz,
slave 0x3C. Read 0xd238 → 0xe5e0, write 0xd258 → 0xe8c8, both via the
FreeRTOS transfer 0x179b8. **Write guard 0xf6f8 gates writes on IO27/IO28
pin state** (reg 0 needs IO27 HIGH, other regs need IO28 HIGH); the
read path is unguarded. **The guard is invisible to callers:** 0xd258
returns 0 both on success and when the guard blocks the write, so the
RAM cache can claim a value the DAC never received.

**Volume 0xb880:** gain is an additive lift toward 255 (low +32 floor,
normal +16, high 0); the 9039 writes regs 0x4A/4C/4E/50 (L) and 0x4B
(R). No mute function and no "Hdac vol set fail" string exist. The UI
volume is a byte (0–255); no 128-step table was found — the 0x2f6
doubling (vol << 1, capped at 0xFF) is the only ×2 scaling in the
volume path. Volume keys (0xff48–0x1000e) keep L/R bytes in the main
loop frame ([sp+0x59]/[sp+0x5a]); when L == R one 0xb880(0, vol) call,
else separate 0xb880(1, L) / 0xb880(2, R) calls.

**Gain:** byte 0x200002d5, 0/1/2 = low/normal/high; cycle handler
0x10c0a increments and wraps at 3, then persists via 0x10f20. Gain
drives **no GPIO** (verified: no GPIO helper is called from any gain
path; the only GPIO call sites in the image are the three helpers).
Note: the gain cycle clobbers bits 4–5 of the same byte if they were
set (it increments the whole byte and resets to 0 past 2).

**Two filter mechanisms, not one:**

- Menu filter — index byte 0x200002e0, apply fn 0xbd10 (sole caller
  0x10c04, right after the cycle + settings save). 9039: reg 0x58 =
  (cache[8] & 0xF8) + (index & 7). 9038: reg 7 = (cache[7] & 0x1F) |
  (index << 5). Menu cycles 7 filters (0,1,2,3,4,6,7), skipping
  "reserved" (index 5). Option table at 0x1b774; note the pointer at
  index 2 is one byte past the "cm-phase fast roll-off" string, so the
  leading "c" is dropped on screen ("m-phase fast roll-off" shown
  twice, once at index 2 and once at index 3).
- Bitmask filter — byte 0x20000328, apply fn 0xb5c8(bit, set_flag).
  9039: reg 0x56, mask by bit (0 → 0xFF, 1 → 0x0F, else 0xF0);
  9039PRO: reg 0x56, mask (0 → 3, 1 → 1, else 2). Byte 0x328 is
  written only by 0x12fa0, which has no direct BL caller — it is
  reachable only through the function-pointer table at 0x1c8a4, whose
  consumer was not identified (no pointer to the table base occurs
  anywhere in the image). **No link between the menu filter index and
  the bitmask byte is established.** Do not claim one drives the other.

**Amp bias 0xc520(mode):** sole caller is detect (0xb59e), mode 2.
Mode 0 → 0x27[1:0]=01, 0x2D[0]=0; mode 1 → 01, 1; mode 2 → 11, 1
(best performance). Each register is written only if its cached value
differs, cache updated only on I2C success. **Quirk: the reg 0x2D
write is issued twice per call with identical arguments** (9 `bl
0xd258` in the function; first result discarded). The stock firmware
leaves the amps in best-performance bias and never changes it
afterwards — no runtime bias control exists.

**GPIO helpers** (all three set the pin's GDIR bit as a side effect;
GPIO1 base 0x401B8000, GPIO2 base 0x401BC000; DR +0x00, GDIR +0x04,
DR_SET +0x84, DR_CLEAR +0x88):

| fn | Pins | Polarity |
|---|---|---|
| 0xbf80 | GPIO1_IO27 (sel 0) / IO28 (sel ≠ 0) | INVERTED: level bit0=1 → DR_CLEAR → LOW |
| 0xc4d8 | GPIO1_IO30 | INVERTED |
| 0xaa10 | GPIO2_IO28 (sel 0) / IO29 (sel ≠ 0) | STRAIGHT: level bit0=1 → DR_SET → HIGH |

Pads (from prior work, not re-derived here): IO27 = AD_B1_11, IO28 =
AD_B1_12, IO30 = AD_B1_14, GPIO2_IO28 = B1_12, GPIO2_IO29 = B1_13.
**No other code writes GPIO DR_SET/DR_CLEAR anywhere in the image.**
No FSYNC output, no charge-pump control, no 120 kHz signal.

**Every IO30 call site (10, complete BL scan):** IO30 is driven LOW at
9 of 10 sites (detect 0xb048; board init 0xf69e; main startup 0xfcbc;
event-loop cases 0xfdd6, 0xfe38, 0xfe66, 0x10138, 0x101dc, 0x10236)
and HIGH (static reading only) at one (0x1020e — the slot was zeroed
at 0x10206 and nothing between writes it; its role as a possible
stack-passed argument was not fully resolved). IO30 is the only GPIO
that moves during operation. What it physically drives (shared amp PDB
is the standing hypothesis) is **not** proven by the binary.

**GPIO2 IO28/29:** set LOW once at board init, never touched again.
The earlier "amp BIAS lines" inference is withdrawn (bias is via DAC
regs 0x27/0x2D). What they drive is unknown.

**Per-rate DAC reprogramming 0xaba0(clock, rate)** (sole caller
0x10156, main event loop, before the DMA stop, only when the rate
changed; only runs if DAC ID is 0x9039 or 0x90391): for the DS03's
9039, a rate change reprograms **regs 0x39, 0, 1 only** — reg 0x39 =
0xC0 PCM / 0x42 DSD; reg 0 bit 6 set iff rate ≥ 384 kHz (flag = 1 iff
clock == rate×64 or rate > 384,000); reg 1 bit 6 = inverse of that
flag, low nibble = 1 (PCM) / 2 (DSD). PRO additionally: reg 0x3A bit 6
if bit 7 clear. Volume regs, filter regs (0x56/0x58), amp-bias regs
untouched by rate changes. Non-9039 tail: reg 1 = 0x80/0x83, reg 0xA
bit 4 by a clz-based quotient, per-DAC reg 0x0B/0x02 low bits from the
channel-remap byte 0x200002d8.

**Channel remap 0xbb80:** 9039 → nothing; 9039PRO → regs 0x40/0x41 =
0/0x21 or 0x21/0 (unconditional writes); 9018 → nothing (asymmetry
with the rate fn, which does handle 9018); 9028 → reg 0x0B low bits
2/1; 9038/9118/9218 → reg 0x02 low nibble 4/1. (Note: address 0xbb80
is also the decimal constant 48000 — the Ghidra decompile of main
renders the `movw r0,#0xbb80` default-rate load as a call to
FUN_0000bb80; read it as the constant 48000 there.)

### 5.5 OLED UI, buttons, menu, settings, power, update

**OLED driver:** byte write 0x8d70 (LPI2C1 slave 0x3C; control byte
0x00, data byte 0x40; guarded by word 0x200002d0 — if nonzero, returns
without writing; what sets it nonzero is unknown). Clear 0x8c88
(pages 1–2 or all 4). Init 0x10788: 0xAE off, 0x00, 0x10, 0x40, 0x81
contrast = brightness<<5, 0xA1, 0xA6, 0xA8 0x1F (mux 32 → 128×32),
0xD3 0x00, 0xD5 0x80, 0xD9 0xF1, 0xDA 0x02, 0xDB 0x40, 0x8D 0x14
(charge pump on); rotation: brightness byte 0x20000320 == 0 →
0xC8/0xA1, else 0xC0/0xA0; then clear-all, 0xAF on. **No 512-byte RAM
framebuffer was found** — direct I2C writes only. Text: 8×16 font
(0x10458, glyph table 0x1a4d8) and 6×8 font (0x10580, glyph table
0x198d8); centering helper 0x106b8.

**OLED-init call path — unresolved 2-byte discrepancy:** 0x10788 has
no BL caller. The only reference is the literal-pool word 0x00010789
at file offset 0x8b18, inside the veneer at 0x8b08 (`push; ldr
r0,[pc,#12]; blx r0; pop; b.w 0x614`), called from the lcd-task body
0x1d020 at 0x1d026. But the `ldr r0,[pc,#12]` at 0x8b0a computes target
0x8b1a, whose bytes (01 00 F8 B5 = 0xB5F80001) are not a valid pointer,
while the 0x00010789 word sits at 0x8b18 (verified from raw bytes).
Most likely the veneer calls OLED init 0x10788, but this is NOT proven
from the bytes as decoded — flag, do not assume. Same pattern for
0x10388 (bitmap draw): no BL caller, no literal-pool hit.

**Logo bitmap at 0x1b857** (384 B = 3 pages × 128): page-major, pages
1–2 resolve to a clean logo ("DS03"-style glyphs, rows 8–21). **Overlap
warning:** bytes 0x1b940–0x1b9d6 are NOT bitmap in V9.76E — they are
the new 0x1b940 function + "VOL RANGE" string. Only 0x1b857–0x1b93f
are logo data, so if 0x10388 runs, the logo's bottom page draws those
code bytes as pixels in V9.76E (blank in v2.21). Whether 0x10388 runs
at boot is unresolved. The 32-frame animation driver and 1.5 s hold
were **not located**: the lcd-task body at 0x1d020 has a loop with
counter to 0x31 (49) and a 20 ms delay (≈ 1 s, not the manifest's
32 frames / ~5 s); disassembly past 0x1d2c0 is unreliable (Capstone
desync at literal pools/veneers).

**Main UI task / event loop:** MainTaskApplication 0xfc28, stack
0x20003920 size 0x3000, prio 8. Startup (0xfc80): board init 0xf100,
0xaaa0(48000), 0xd6c0, I2C init 0xf0e0, stub 0x10c90 (`bx lr`),
0x55b8 (creates "Debug UART Thread", fn 0x9c00, stack 0x20006920 size
0x2000, prio 10), DAC detect 0xb040, 0xcda8 (USB init), settings load
0xf748, 0xf6c8 (creates lcd + hp-key tasks). Volume init from
0x20000328/0x2000032a via 0xb5c8/0xb880. The loop blocks in 0x17978
(queue receive; timeout 100 if flags nonzero else portMAX_DELAY) and
dispatches on event id − 1 through the TBH jump table at 0xfdaa
(12 events): ev1 USB-update command, ev2 rate reset to 48 kHz, ev3
rate path, ev4/ev5 host-volume flags, ev6 volume down, ev7 volume up,
ev8 volume set/mute-ish, ev9 sample-rate change, ev10/ev11 flag mask
bookkeeping, ev12 no-op. 0x16d20(type, value) posts to the LCD task
handle *(0x200002e4) via 0x179b8 (types seen: 0, 2, 3, 4, 6).

**Menu (7 items, titles table 0x1b4d8):** 0 LCD off timer (byte
0x20000318, 15/30/60 s / always on; table 0x1b7c0), 1 LCD Contrast
(0x2000031c, 0–7; drives OLED contrast cmd 0x81, value = bright<<5),
2 Disp Direction (0x20000320, toggle; re-issues OLED remap cmds), 3
Host adjust vol (0x200002f6, toggle; gates host-volume paths), 4 DAC
Filter (0x200002e0, cycles 0,1,2,3,4,6,7; apply via 0xbd10), 5 AMP
Gain (0x200002d5, 0–2; table 0x1b640), 6 Channel Remap (0x200002d8,
toggle; apply via 0xbb80). Menu change handler 0x10ab0 has no BL
caller (reached via function pointer / TBB).

**Second UI layer — "SYNC AUDIO MENU":** strings at 0x1dc00–0x1df00
("DS03 V9.76 SYNC AUDIO MENU\r\n", "PEQ OFF", "DAC FILTER F",
"KEY TRACK ", "VOL KEY MODE ", "OLED ROTATE ", "OLED SLEEP ",
"GAME MODE OFF/ON", "FACTORY RESET", "RESET PRESS C", "RESET DONE",
"CONFIRM RESET", "GAME ON/OFF", "LOCK/UNLOCK", "NO PCM VU",
"NO SIGNAL", "USB READY", EQ preset names, "DSD512/64/256/128") are
real ASCII, referenced via literal pools, owned by a value-label
formatter (0x1ca00) in code around 0x1c860–0x1cc00. What drives this
screen, when it is shown, and what GAME / LOCK / RESET / DSD do in it
are **unresolved** — no menu-navigation code for it was decoded, no
factory-reset routine was found. Do not present GAME/LOCK/RESET as
working features of this build. **PEQ is a label only** — "PEQ OFF"
is a SYNC-menu label; no biquad / PEQ DSP code, no PEQ coefficient
table, no PEQ DAC-register write exists anywhere in this image. The
only audio-shaping control proven real is the DAC filter (0xbd10).

**Settings persistence:** 8-entry table 0x1b5a4 (key, RAM addr, u16
slot addr = RAM+2, default): 1 volume 0x20000300 def 64; 2 host-vol
0x200002f6 def 1; 3 brightness 0x2000031c def 4; 4 rotate 0x20000320
def 1; 5 filter 0x200002e0 def 0; 6 gain 0x200002d5 def 0; 7 LCD timer
0x20000318 def 0; 8 remap 0x200002d8 def 0. Records are 4 bytes
`{value, ~value, key, ~key}` appended at flash offset 0x20000
(0x60020000, 16 KB sector, 4096 records max); load 0xf748 scans all
4096, save 0x10f20 appends, erase 0xd1f0, reset 0xd040, program 0xe128
(FlexSPI1 0x402A8000). No CRC beyond the key/value complement bytes.
Related RAM: 0x200002f4 = u16 settings-write counter; 0x200002d4 = a
byte written by setter 0x11060, purpose unknown; 0x20000328/0x2000032a
= i16 pair read in the UI loop and USB code (probably L/R volume —
unproven).

**Buttons:** GPIO1_IO01/02/03, interrupt-driven. Handler 0x65c0 reads
GPIO1 ISR (0x401B8018), masks bits 1–3, clears them (W1C), compares
GPIO1 DR with *(0x20000314); if changed, masks those interrupts off
in GPIO1 IMR and posts event type 1 via 0x179b8 to *(0x20000710).
**Caller proven via the vector table:** the IRQ 80 slot at file offset
0x2180 holds 0x65c1. Pin-to-button mapping (which of IO01/02/03 is
up/down/center) is unproven; no long-press/short-press distinction and
no debounce timer were found; where the IMR bits are re-enabled is
unproven. **Routing discrepancy (open):** 0x65c0 posts to
*(0x20000710), which duplicates the LCD task handle, while the UI loop
receives from its own [TCB+0x28] queue — how a button event reaches
the UI loop's TBH table is not fully closed.

**"hp key ctrl" task 0xe540** (polling, prio 10): polls GPIO1 DR
masked 0x20600 (bits IO09, IO10, IO17), XOR 0x200; on a stable change
calls stub 0x11120 — which is empty, so the notifications go nowhere.
"hp" likely = headphone jack-detect/key lines — unproven.

**Power / sleep / watchdog:** no chip sleep found (only `wfi` in the
FreeRTOS idle task at 0x187f0). LCD-off timer has no proven blanking
code (the byte is only read by the menu-value renderer and written by
the menu handler). Watchdogs disabled at startup, never serviced (§3.5).

**Firmware update / DFU — EXISTS:** UI event 1 (0xfdc8) prints "rx
update command!", IO30 LOW, then "now enter usb update" and `bl
0x1de2c(0x20200000)`. 0x1de2c stores 0 to GPIO1_IMR (0x401B8014 —
masks all GPIO1 interrupts), calls NVIC_SetPendingIRQ(80) then
NVIC_ClearPendingIRQ(80), then tail-calls 0x14328 (builds a 324-byte
struct; its tail — jump to ROM bootloader or system reset — was not
resolved). VDFU protocol: USB control dispatch ~0x12100 on command
byte with u16: 0xD9 (+ u16 == 0x0234 → "detect vdfu request ..."),
0xDA, 0xDB (function-pointer calls into the USB handle). The flash
erase/write entry reachable from USB was not traced end to end; the
settings flash primitives (0xe128/0xe000) have no USB caller.

**VU is real:** renderer at ~0x1d6c0–0x1d800 computes a level mask from
a level byte (0–7 → 0xFF << (8−level)), loops 128 bytes and writes
each via 0x8d71 (data-mode OLED write), bit-reversing when rotated.
" NO PCM VU" prints when there is no PCM signal. The VU level source
(PCM amplitude → 0–7) was not traced; 0x16d20 type-3 posts carrying
volume bytes to the LCD task are the likely feed.

### 5.6 FreeRTOS tasks

| Task | fn | Stack | Prio | Created by |
|---|---|---|---|---|
| MainTaskApplication | 0xfc28 | 0x20003920, 0x3000 | 8 | 0xcc28 ← 0xed9c ← orchestrator 0xed50 |
| USB ADC data process | 0x8f60 | 0x20000718 | 5 | helper 0xcdac — no BL caller |
| volume key ctrl | 0x6d40 | 0x20008994, 0x400 | 9 | helper 0xe924 — no BL caller (never created); entry 0x6d41 is bogus (mid-instruction) |
| hp key ctrl | 0xe540 | 0x20001f20, 0x400 | 10 | 0xec50 ← 0xf6e6 (UI task startup 0xf6c8) |
| I2C Driver | 0x6660 | — | 3 | helper 0xed00 — no BL caller |
| prio-15 task | 0x87f0 | 0x200000bc, 0x214 | 15 | orchestrator 0xed50; entry 0x87f1 is mid-instruction inside 0x870c — bogus entry; purpose unknown; name pointer at 0xedac points into code |
| lcd disp thread | 0x8708 → 0x1d020 | 0x20003320, 0x600 | 9 | 0xedb8 ← 0xf6ca |
| Debug UART Thread | 0x9c00 | 0x20006920, 0x2000 | 10 | 0x55b8 ← 0xfca8 |

0xf6c8 (UI task startup): creates the lcd task via 0xedb8 →
*(0x200002e4) = lcd TCB; calls stub 0xe920 (`bx lr`) → *(0x20000710)
= same lcd TCB value; creates the hp-key task via 0xec50 →
*(0x200002fc) = hp-key TCB. So *(0x200002e4) is the LCD task handle
(not a queue — earlier assumption corrected).

**Thread-timeout-list subsystem (V9.76E rewrite, 0x16d40–0x17200):**
new tiny function 0x16d40 (sits at exactly the old 0x16D41 entry
address — whether it replaces that entry point is not proven) and new
big function 0x16d54 (1118 B, decompiles structurally): manipulates a
thread-control struct (~0x30-byte records), reads the tick counter at
*0x20017064, compares stored timestamps against thresholds at
0x17068–0x171e8, decrements a countdown at entry+0x0D (calling a
callback at *0x17070 when it hits zero), returns an action code 0–13.
Entry-struct layout and threshold table not recovered. The subsystem's
strings are identical in both versions ("thread timeout list why repeat
[%s]", "thread [%s] is no found in timeout list! why?", "insert_thread_
to_timeout_list : check %s", "thread %s already in tiimeout list",
"next (%s) == current thread! why?", "next_run_thread is null! why?",
"thread (%s) already in readylist!why?", "prio %d is null list") —
the firmware authors were already diagnosing list inconsistencies.

## 6. Data tables and strings

### 6.1 Supported sample-rate table — 0x1B610–0x1B63F (12 × u32)

32,000 / 44,100 / 48,000 / 64,000 / 88,200 / 96,000 / 176,400 / 192,000 /
352,800 / 384,000 / 705,600 / 768,000. Consumer (verified): the function
at ~0x2E80 loops i = 0..11, compares each rate against a limit and a
bitmask, keeps the largest supported rate, then prints "USB ADC max
sample rate = %d" (0x1C515). Identical in both versions.

### 6.2 Other tables

- **Ones table 0x1B600–0x1B60F (16 B):** u32 count 8 followed by bytes
  0,1,3,7,15,31,63,127,255 ((1<<n)−1 for n = 0..8), then 3 zero pad
  bytes. No consumer identified; most plausibly a bit-mask helper for
  the rate/format code. Purpose unproven.
- **Option/constants table 0x1B640–0x1B6FF (192 B):** first 12 bytes
  look like menu-string pointers (0x1C37C, 0x1C324 "normal", 0x1C31F
  "high", then u32 16 — note 0x1C37C points 4 bytes before "PCM %d Khz"
  at 0x1C380, at 4 zero bytes; the pointer may be stale); then 11 ×
  16-byte records, first u32 always 0, containing 1056 (0x420) and 7680
  (0x1E00) — the same constants the new function 0x870C XORs for DSD
  format detection — plus uninterpreted packed words (0x0818xxxx /
  0x0810xxxx). **No code reference to base 0x1B640 was found**, so the
  record layout and consumer are unproven.
- **DAC register init: no flash table** (see §5.4). **Volume: no table**
  (arithmetic only). **MCLK/PLL: no standalone table** (rate table +
  immediates in 0xaaa0/0x30d0/0x1b940). **EQ: names only, no
  coefficient table** (see §6.3).
- **Font/bitmap data 0x19C00–0x1B5FF (6,656 B) + 0x1B700–0x1B7D5
  (214 B):** repeating small patterns consistent with monochrome OLED
  glyph bitmaps. No glyph-to-character mapping decoded. The 'P' (0x50)
  runs at 0x481/0x4C6 in the boot prefix are the same kind of bitmap
  data.
- **0x19763–0x19BFF high-entropy data:** an earlier reading of 0x19800
  as a table of 0x8000xxxx pointers was tested and **rejected**
  (stripping the bit gives mostly mid-instruction or nonsense
  addresses). The 9118/9218 DAC tables at 0x19764–0x197A6 are
  identified (§2); the rest (0x197A7–0x19BFF) is unclassified,
  bitmap/compressed candidate.

### 6.3 Strings (623 lines in `strings.txt`; ~150 genuine)

Version/product: "FCFB" (0x0000); "DS03 V9.76 SYNC AUDIO MENU" (0x1DCEC,
tail, + CR LF); "MENU V9.76" (0x1DD09, tail). **No "DS03" string exists
anywhere else in the image, and no "V2.21" string exists at all.** The
version is carried only by the two tail strings and by the IVT length
field. The EKF header name "EROS AM1" is in the v2.21 container only,
not in either binary.

USB: "rx update command!" (0x1BFE2), "USB-ADC main thread start!"
(0x1BFF7), "now enter usb update" (0x1C014), "usb process exit/start",
"USB ADC data process", "USB ADC max sample rate = %d", "usb need
resume!", "command stall!", "usb do close", "Setup = 0x%x,..."
(RequestType,bRequest,wValue,wIndex,wLength), "detect vdfu request ..."
(0x1C4E7), "HID Set Idle = %d", "audio DMA Stop", "audio dma start =
%d,0x%x,0x%x,0x%x", "audio clk = %d => %d", "flex io init = %d,%d,%d,%d",
"ADC1/ADC2 config playback no alt found!", "ADC1/ADC2 playback sample
rate error!", "adc buffer too small (%d,%d)!", "USB READY" (tail).

DAC/audio: "audio codec i2c read error!", "CODEC:ESS9018Q2C",
"CODEC:ESS9118EC", "CODEC:ESS9028Q2M", "CODEC:ESS9038Q2M",
"CODEC:ESS9039Q2M" (0x1C15E), "CODEC:ES9038PRO", "CODEC:ESS9039PRO"
(0x1C183), "CODEC:ES9218P", "ESS reg 64 = 0x%X", "set vol = %d",
"sample rate %d => PLL %d", "I2C(%d) Dev[0x%x] Write/Read ...", "Vol %d",
"PCM %d Khz", "PCM %d.%d Khz", "DSD" (tail).

UI/menu: "menu press", "AMP Gain", "DAC Filter", "LCD Contrast",
"Channel Remap", "LCD off timer", "Disp Direction", "DSD512/64/256/128",
"30/60/15 sec", "lcd disp thread", "reserved", "enable", "disable",
DAC-filter option strings, "high"/"normal", "Host adjust vol",
"volume key ctrl", "hp key ctrl", "always on", "rotation",
"brick wall filter", plus all tail menu strings (§5.5).

Errors/debug/RTOS: fault-handler strings ("Bus Fault_Handler",
"NMI_Handler", "Usage Fault_Handler", fault-dump formats), "***assertion
failed : %s, file : %s , line: %d", "System IDLE", "MainTaskApplication",
the timeout-list strings (§5.6), NXP SDK assert strings with source
paths ("../../Device/MIMXRT1052/drivers/fsl_clock.c",
"fsl_lpuart.c", "fsl_flexspi.c", "fsl_lpi2c.c", "fsl_clock.h") and
conditions, debug-UART strings ("readmem32", "writemem32", "0x%-8X:",
"Debug UART Thread", "i2c_read_byte", "i2c_write_byte", "user_key",
"OCOTP is Busy!", "unkonw read buf = %s" [sic]), hex tables
"0123456789abcdef" (0x1942C) and "0123456789ABCDEF" (0x19440).

Uninterpreted identifiers: **"BT$NH60"** (0x199B6, inside the new
function 0x198D8's table — possibly a USB serial/product token or a
magic); **"A56V"** (magic 0x56363541 written into the rate/format
state struct at 0x2021ff74); **"VOL RANGE"** (0x1B9C8, label in the
pool tail of fn 0x1B940 — no consumer found). No string mentions
Wi-Fi, Bluetooth, battery, charging, SD card, or a file system —
consistent with a USB-dongle DAC (USB in, I2S out).

### 6.4 Checksums / integrity

**No stored CRC/checksum/version stamp exists in the image.** The file
ends with the string "GAME MODE ON" (0x1DFF1, NUL-terminated at
0x1DFFD) followed by 0xFFFF at 0x1DFFE–0x1DFFF. Computed for reference
(not stored anywhere): CRC32(whole file) = 0xDFC1EF5F; CRC32(0x2000–end)
= 0x7D864F39; CRC32(0x2000–0x1D014) = 0xA7B4B1A3; sum32(whole) =
0x00C25C76. None of these values appears as a stored u32 anywhere in
the image (byte-pattern search returned no hit). The .KH container
(outside this BIN) presumably carries its own integrity fields.

## 7. V9.76E vs v2.21 diff (verified)

Method: byte-by-byte compare of CORE.BIN offset N against DS03 offset
N+0x2000 over the full 110,612-byte overlap. **3,867 differing bytes /
177 raw ranges / 96.504% identical (106,745 / 110,612) / 4,076 extra
tail bytes at DS03 0x1D014–0x1E000.** The 177 raw ranges cluster into
14 groups (ranges separated by ≤64 identical bytes merged):

| # | Cluster (DS03) | Size | Type |
|---|---|---|---|
| C1 | 0x8708–0x8B60 | 1,112 | CODE — USB-audio format/VU function rewritten; old stream fn moved to tail |
| C2 | 0x8F98–0x8FA0 | 8 | CODE constant — one 32-bit constant in fn 0x8DB8 (0x00DBBA00 → 0xFFFFFFFF; meaning undetermined) |
| C3 | 0x9184–0x920D | 137 | CODE constants — four code-pointer constants retargeted into the tail |
| C4 | 0xE920–0xE924 | 4 | CODE — function stubbed out (`bx lr`) in V9.76E |
| C5 | 0xFE2E–0xFE32 | 4 | CODE — one `bl` retargeted: 0x14328 (v2.21) → 0x1DE2C (tail) |
| C6 | 0x1019A–0x101BE | 36 | CODE — rate-change path rewired to new functions |
| C7 | 0x1308A–0x1309C | 18 | CODE — two `strh` stores NOP'd out (cache write removed) |
| C8 | 0x16D40–0x17200 | 1,216 | CODE — thread-timeout-list subsystem rewritten |
| C9 | 0x198D8–0x19A63 | 395 | CODE — new function 0x198D8 + helpers (all zero in v2.21) |
| C10 | 0x19F74–0x19FA0 | 44 | CODE — new small copy/state function (all zero in v2.21) |
| C11 | 0x1B7D6–0x1B83C | 102 | CODE — new volume-scale function 0x1B7D6 (all zero in v2.21) |
| C12 | 0x1B940–0x1B9D1 | 145 | CODE — new rate→PLL/DSD function 0x1B940 (all zero in v2.21) |
| C13 | 0x1C86E–0x1C870 | 2 | DATA — 2 bytes inside a string-table area (no code impact established) |
| C14 | 0x1C984–0x1CD78 | 1,012 | CODE — new descriptor/string/rate helper block (all zero in v2.21) |

### 7.1 What changed, function by function

- **C1 (0x8708–0x8B60):** 0x8708 is now a trampoline (`b.w 0x1D020`);
  the old 0x8708 function (USB-audio stream configure/start) was
  relocated verbatim-ish into the tail at 0x1D020. 0x870C is a new
  function: USB format-descriptor parser + VU/peak computer (reads
  descriptor bytes at offsets 0x43/0x47/0x55/0x57, XORs with 0x420 and
  0x1E00 for DSD detection, maps DSD rates to 64/128/256/512, runs a
  128-sample peak/RMS loop). Helpers 0x8AE4 (value mapper), 0x8B08
  (blx veneer → 0x614), 0x8B1C (3-channel loop → tail 0x1D57C).
- **C2 (0x8F98):** one constant in fn 0x8DB8: 0x00DBBA00 (14,376,960)
  in v2.21 → 0xFFFFFFFF in V9.76E. Meaning undetermined.
- **C3 (0x9184–0x920D):** four code-pointer constants retargeted from
  main-code addresses (0x0BF21, 0x0C011, 0x0C079, …) to tail thunks
  0x1DE59/5F/65/6B (each sets r3 = 0/1/2/3 then `b.w 0xF2C` — the
  format-selector dispatch moved into the tail).
- **C4 (0xE920):** v2.21 had a real function (builds a 5-field struct:
  buffer 0x20008994, size 1024, byte 9, code pointer 0x16D41, name
  "volume key ctrl", calls 0x18D78 + 0xCC78); V9.76E is a stub (`bx
  lr; nop`) and the old body at 0xE924 is dead code. Sole caller in
  both versions: 0xF6D8, inside board init 0xF100. Net effect: V9.76E
  skips a startup registration that v2.21 performed. Note the
  coincidence: V9.76E's new function at 0x16D40 sits at exactly the
  old entry address 0x16D41 (Thumb +1) — whether it replaces that
  entry point is not proven.
- **C5 (0xFE2E):** UI event-1 call retargeted from 0x14328 (v2.21) to
  tail wrapper 0x1DE2C, which masks GPIO1 interrupts (GPIO1_IMR = 0)
  plus two IRQ-80 helper calls, then tail-calls 0x14328.
- **C6 (0x1019A–0x101BE):** rate-change path rewired: v2.21 called
  0xD290 directly; V9.76E calls 0x19A0C (rate-state helper), 0x1B940
  (rate→PLL/DSD wrapper), 0x1CC00 (state helper). 0xD290 still exists
  and is called from inside 0x1B940 — demoted to a sub-step, not
  deleted.
- **C7 (0x1308A–0x1309C):** two `strh` stores NOP'd out — v2.21 wrote
  a u16 to RAM 0x2000032A and 0x2000032C (immediately before the DAC
  register cache at 0x2000032E); V9.76E writes nothing there. Exact
  meaning unknown (the cache indexing puts 0x2000032A outside the
  cache; it may be a separate state word).
- **C8 (0x16D40–0x17200):** the largest single rewrite — the
  thread-timeout-list subsystem (§5.6). The old implementation mixed
  I2C/delay/printf calls; the new one is a self-contained
  list-manipulation routine with tail helpers.
- **C9 (0x198D8–0x19A63):** new USB descriptor/buffer builder 0x198D8
  (calls 0x1C99D, indexes a 10-byte table at 0x199B4 containing
  "BT$NH60", writes 0x7F/0x41 marker patterns) + helpers 0x199EC
  (0xA5 magic/init guard), 0x19A0C (rate-threshold state helper —
  rate < 196,608 flag at 0x2021FF80+16, rate at +20), 0x19A2C
  (rate/DSD guard, no BL caller).
- **C10 (0x19F74–0x19FA0):** new small state-copy function (copies
  struct fields into the shared state struct at 0x2021FF74). No BL
  caller (reached via pointer or from the tail).
- **C11 (0x1B7D6–0x1B83C):** new volume-scale function 0x1B7D6 (sole
  caller 0x18D4) + inverse scaler 0x1B7FE (sole caller 0x1D2e). One
  function, not two — 0x1B7F4 is an internal label reached by
  fall-through. In v2.21 the range is zeros (not NOP opcodes, though
  objdump renders zeros as `movs r0,r0`).
- **C12 (0x1B940–0x1B9D1):** new rate→PLL/DSD function 0x1B940 (see
  §7.2). Called from the UI task at 0x101B4.
- **C13 (0x1C86E–0x1C870):** 2 changed bytes in a string-table area;
  no code impact established.
- **C14 (0x1C984–0x1CD78):** ~1 KB new helper block: 0x1C984 (23-byte
  copy loop), 0x1C99C (descriptor-builder callee), 0x1CB54 (loops 4
  items → tail 0x1DA90), 0x1CC00 (rate-threshold state helper, called
  from UI task at 0x101B8), 0x1CC5C, 0x1CC9C, 0x1CB7C (tiny leaf:
  returns 0/1 on bit 6). 56-byte 0xFF run at 0x1CBAC–0x1CBFF.

**What did NOT change (verified):** DAC detect 0xB040, DAC write
helper 0xD258, guard 0xF6F8, amp-bias fn 0xC520, volume fn 0xB880,
main 0xFC80, board init 0xF100, all 18 GPIO helper call sites, the
gain byte RAM 0x200002D5 and its six references, the I2C driver,
FlexIO init, DMA start/stop, clock/PLL functions 0xAAA0/0xD6C0, the
USB/audio/rate region (byte-identical except the C6/C12 wrappers and
the case-9 GPIO1-disable), the OLED/UI/menu/settings/button/watchdog
code (byte-identical except the volume scalers + event-9 call sites,
the reworked SYNC-menu formatter at 0x1C860–0x1CD77, and the tail).

### 7.2 The 0x1b940 wrapper — literal pool settled by raw bytes

The three region agents disagreed on this function's constants; the
coordinator verified the literal pool directly from the binary
(0x1b99c–0x1b9b4) and the function disassembly:

| Pool offset | Value | Meaning |
|---|---|---|
| 0x1b99c | 0x2021ff74 | stream-state struct pointer |
| 0x1b9a0 | 0xBB800 = 768,000 | PCM/DSD threshold (compare only) |
| 0x1b9a4 | 0x1588000 = 22,577,152 | value stored to struct+0 on the DSD path |
| 0x1b9a8 | 0x2B1100 = 2,822,400 | DSD64 (exact) |
| 0x1b9ac | 0x562200 = 5,644,800 | DSD128 (exact) |
| 0x1b9b0 | 0xAC4400 = 11,289,600 | DSD256 (exact) |
| 0x1b9b4 | 0x56363541 | ASCII "A56V" magic |

Function behaviour (from the disassembly at 0x1b940–0x1b99a): PCM
(rate ≤ 768,000): struct[0] = rate, struct+4 = 0, struct+6 = 0. DSD
(rate > 768,000): struct[0] = 0x1588000 (22,577,152), struct+6 = 1,
struct+4 = 64 / 128 / 256 if rate equals DSD64/128/256 exactly, else
512. struct+8 = "A56V" in both cases. Then calls 0xd290 with the
original arguments.

Corrections to the region reports: (a) the tables agent's "if rate >
768000 it stores 768000" is wrong — 768,000 is the threshold compare;
the DSD path stores 0x1588000. (b) The tables agent's decimal
"22544384 (0x1588000)" and the Ghidra/USB agents' "22,579,200
(0x1588000)" are both wrong conversions — 0x1588000 = 22,577,152,
which is 2,048 (0.009%) below the true 22.5792 MHz value 0x1588800 =
22,579,200. The 2,048 gap is an uninterpreted near-miss, not a claimed
meaning. (c) The USB agent's claim that the DSD equality constants
are "~0.15% below the true DSD rates" (0x2b1100 = 2,818,048) is a
hex→decimal conversion error — 0x2B1100 = 2,822,400 exactly, so the
DSD halfword mapping works correctly for true DSD rates. The USB
agent's §5.4 "anomaly" and its freeze-candidate 14 are withdrawn.

### 7.3 The 4,076 extra tail bytes (0x1D014–0x1E000)

- 0x1D014–0x1D01F (12 B): 0xFF padding.
- 0x1D020–0x1DCB5 (3,222 B): code — relocated/added functions. The
  tail is **not assets**: it is the relocated USB-stream function
  (0x1D020, the old 0x8708), shared libc-style helpers (memcpy-like
  0x1D7B4, memset-like 0x1D81C, integer-to-decimal 0x1DC4C), the new
  timeout-list helpers (0x1D464, 0x1D484, 0x1D498), the VU helper
  (0x1D4C4), and the update wrapper + four thunks (0x1DE2C,
  0x1DE58/5E/64/6A). The prefix bootloader code calls tail helpers too,
  so the tail is shared infrastructure for both the bootloader and the
  main image — not dead code.
- 0x1DCB6–0x1DFFF (842 B): V9.76E menu strings + embedded small
  code/data — "FACTORY RESET", "DS03 V9.76 SYNC AUDIO MENU",
  "MENU V9.76", "PEQ OFF", "GAME ON/OFF", "GAME MODE ON/OFF", "LOCK/
  UNLOCK", "NO SIGNAL", "NO PCM VU", "USB READY", "TRACK ", "PAGE ",
  "VOL ", the character-set string
  " -.>0123456789ABCDFGHJKLMNPRSTUVWEIOXQYZ", the EQ preset names
  ("EQ FLAT/BASS/LOW+/VOX/POP/ROCK/JAZZ/CLAS/HIGH/SOFT"), "DAC FILTER
  F", "KEY TRACK ", "VOL KEY MODE ", "OLED ROTATE ", "OLED SLEEP ".
  The EQ *names* are here; no EQ *coefficient* table was identified
  (the non-ASCII runs between string groups are undecoded).
- **Correction to the tables agent:** its §7 anomaly ("tail function
  0x1D020 contains `bl 0x1E6C` — a call past the end of the file") is a
  hex-magnitude error. 0x1E6C = 7,788, which is well inside the
  122,880-byte file (file ends at 0x1E000 = 122,880). 0x1E6C is a real
  prefix-code function (`push {r3–r7,lr}` at 0x1e6c, confirmed in the
  disassembly and in Ghidra). The call is valid; the anomaly is
  withdrawn.

## 8. Freeze / dropout assessment (evidence only — NO root cause claimed)

Context (not code): QuasarZone user reports of sound dying after
30–60 minutes on PC, replug restoring it; one user says the seller
firmware did not fix it; another's unit was replaced as a product
defect.

**Plain statement: no changed code in this diff provably explains a
30–60-minute sound death.** The audio-path changes (C1 new format/VU
parser 0x870C, C6 rate-path rewiring, C12 DSD-rate mapping) would be
expected to fail at enumeration or at the first rate change, not after
half an hour of clean playback. Nothing in them is a timer, counter,
accumulator, or watchdog. The timeout-list rewrite (C8) is the **only**
change in a subsystem whose failure mode is a delayed stall — a
corrupted or leaking thread-timeout list can hang a thread long after
boot, and the subsystem's strings show the authors were already
diagnosing list inconsistencies. It is a **candidate, not a
diagnosis** — the rewrite could equally have *fixed* a V2.21 list bug,
and no defect in the new code was demonstrated by this static pass.
The stubbed-out board-init registration (C4, 0xE920) removes some
background object created at boot; if that object was a watchdog /
refresh / keep-alive activity, its absence could produce a delayed
failure — but the object's identity is not established, so this stays a
flag, not a mechanism. The removed cache stores (C7), the constant
change (C2), and the thunk retargets (C3) have no plausible
delayed-failure mechanism.

**The bug may also be in unchanged code.** 96.5% of the image is
identical between versions, including the whole USB, I2C, FlexIO/DMA,
clock and DAC-detect code. That is consistent with the user report that
the seller firmware "did not fix it": if the defect lives in the
shared 96.5%, no version-to-version diff will show it. Candidates in
unchanged code (all evidence only):

1. **Unbounded SHIFTSTAT spin in FlexIO init (0xd6c0).** PCM path
   spins at 0xd9a0 until SHIFTSTAT bit 0 sets; DSD path spins at
   0xd9cc until (SHIFTSTAT & 5) != 0. No timeout/counter; runs in
   thread context after FLEXEN=1. Called on every rate change and at
   boot.
2. **Unbounded Audio PLL lock spin (0x4c10, 0x4d06).** Waits for
   PLL_AUDIO bit 31 (LOCK) with no timeout; called from 0x30d0 during
   rate change when the PLL family changes.
3. **Unbounded CDHIPR spin in clock helpers (0x50b0/0x51d0).** Waits
   for CCM_CDHIPR bit 32 (0x400FC048) to clear after divider/mux
   writes; no timeout. Runs on every rate change.
4. **Unbounded ENDPTCOMPLETE spin in the setup path (0x9878,
   0x98c0).** After the EPPRIME check for a device-to-host control
   transfer, spins until ENDPTCOMPLETE (0x402E01BC) bit 0 sets. No
   timeout. In the control-transfer path (every GET_DESCRIPTOR /
   GET_CUR / GET_RANGE).
5. **Unbounded spin in the ISR's sleep branch (0x9688,
   0x97f2–0x97fe).** On USBSTS bit 8 (SLI/sleep), after writing
   *(handle+0xC) = -1, spins until bit 29 of *(handle+0xC + 0x30)
   sets. This spin runs **inside the ISR** (interrupts at or below USB
   priority are blocked while it runs). If the bit never sets, the ISR
   never returns.
6. **"audio DMA Stop" early-return (0xd608).** If SHIFTSDEN == 0 the
   function returns silently without stopping DMA or printing — a rate
   change that arrives while SHIFTSDEN is 0 skips the DMA teardown
   entirely, and 0xd6c0 then re-inits FlexIO underneath a
   possibly-running DMA.
7. **Odd rates get no clock update (0x30d0 early return).** Rates not
   divisible by 48000/44100/32000 (8000, 11025, 16000, 22050) return 0
   with dividers untouched — BCLK/MCLK stay at the previous rate.
   (These rates are not in the advertised mask, so reachability
   depends on the host.)
8. **64000 rate anomaly** (§5.3): mismatched family classification
   gives wrong LRCLK/BCLK. 64000 IS in the advertised mask.
9. **DSD path CSR asymmetry (0xd290).** TCD1 CSR = 6
   (INTMAJOR+INTHALF) but TCD0 CSR = 0 (no interrupt) — only channel
   1 signals completion; channel 0 runs silent. Not yet judged a bug.
10. **DMA-start gate (0xd290) is an alignment check, not a state
    check.** The only caller passes aligned values, so this is benign
    in practice — but a misaligned buffer/count would silently refuse
    to start audio with no error print.
11. **DMA callback 0x18ca8 stores through an unset register — the
    strongest new latent lead.** The callback registered by the DMA
    start (r3 = 0x18ca9) enters at 0x18ca8, whose first instruction is
    `str r2, [r3, #0x1c]`. On the ISR → 0xda00 → callback path, r2 =
    TCD1_BITER (0x4000, left by 0xda00's half computation at 0xda42)
    and **r3 is never set** — it holds whatever the interrupted thread
    left in r3 (0xda00 and the DMA1 ISR 0x5568 do not touch r3). The
    store therefore writes 0x4000 to [interrupted-r3 + 0x1c]. In the
    containing function (0x18c30) that store is the epilogue of the
    "compute r2" paths, where r3 is loaded from *(0x2000066c) at
    0x18c9e — but the callback entry at 0x18ca8 lands *after* that
    load. Live effect unproven (audio demonstrably plays, so r3 is
    evidently usually benign or the write lands harmlessly), but this
    is a latent wild write on **every DMA half/full interrupt** (every
    ~85 ms at 48 kHz, more often at high rates) — and a candidate
    mechanism for the slow (30–60 min) failure mode if the corrupted
    word eventually matters. Needs a bench/live check, not a verdict.
12. **Feedback servo is one-shot-per-second and only re-primes via
    the transfer path.** The servo (0x12c60) refreshes the feedback
    value in the buffer at 0x20200a80 once per 8000 ticks, but the EP
    0x81 IN transfer is only re-primed when a transfer completes
    (0x149b8 → class callback). If a feedback transfer is never primed
    (e.g. after a stall or a missed completion), the host keeps
    polling an unprimed endpoint and the feedback collapses. The
    re-prime chain was not fully traced.
13. **SOF interrupt is disabled during SET_INTERFACE (0x12618,
    0x12912: USBINTR &= ~0x80)** and there is no re-enable in 0x12618
    itself. If the re-enable (wherever it happens) is missed, the
    SOF/frame handler 0x14cf0 stops running — the speed field
    [handle+0xD6] stops updating and the SRI-branch servo gate stops
    advancing. (The re-enable site was not identified.)
14. ~~DSD halfword mislabel in the 0x1b940 wrapper~~ — **WITHDRAWN.**
    The USB agent's claim rested on a hex→decimal conversion error;
    the constants are the true DSD rates (§7.2). The halfword mapping
    works correctly.
15. ~~Trigger polarity difference~~ — **WITHDRAWN for timers 0/2.**
    With the corrected TIMCTL values (TRGPOL=1, active-low), the
    BCLK/MCLK timers match the NXP I2S default. Timer 1's TRGSEL=34
    trigger source remains uninterpreted (§5.1).

## 9. Corrections to prior work (established by this decode)

1. **FCB tag is "FCFB"** (bytes 46 43 46 42) — the coordinator's
   groundwork note reading "FCGB" was a misread of its own hex dump.
2. **IVT is at file offset 0x1000, not 0x400** (0x400–0x41F are zeros).
   The "no IVT" reading is wrong; the IVT is valid but at a
   non-standard location. Boot data words at 0x1020 are
   [0, 0x1E000, 0] (start, length = file size, plugin).
3. **Boot prefix is not all header data:** 0x0200–0x038F and
   0x1028–0x1FFF are live Thumb-2 code; 0x0400–0x0FFF is data with no
   branch targets into it. "Code starts at 0x2000" is refined — code
   also exists in the prefix.
4. **MCLK on B0_13 is confirmed** via FlexIO2 timer 2 (TIMCMP2 =
   0x3F00 → FlexIO_clk/2). The prior "NOT confirmed" verdict and the
   startup agent's "firmware drives no MCLK pin" verdict are both
   wrong. The three 0x56f0 timer-config calls use timer indices 1, 0,
   2 (not all 1); the two 0x5668 shifter-config calls use shifter
   indices 0 and 2 (struct B writes SHIFTCTL2, not SHIFTCTL0).
5. **"No IOMUXC_GPR access found" is wrong.** GPR accesses exist:
   0x30d0 clears GPR1 bit 20 (SAI2_MCLK_DIR → input), plus GPR1-field
   writes via 0x6938 and GPR5 bits 28/29. No GPR write configures an
   SAI MCLK output.
6. **Board init is 0xf100, not 0xf010.** 0xf010 is the USB
   device-handle initializer.
7. **DAC I2C pads are AD_B1_06 (SDA) / AD_B1_07 (SCL)** per the
   board-init mux table — supersedes the "SD_B1_09/10 are prime
   candidates" guess.
8. **Bits 4–5 of the gain byte (0x200002d5) are a volume scale
   (×4/×2/×1)** in 0x1b7d6 — supersedes the "most likely DAC filter"
   guess. The DAC filter lives in bytes 0x200002e0 (menu index) and
   0x20000328 (bitmask).
9. **0x1b7d6 and 0x1b7f4 are one function**, not two — 0x1b7f4 is an
   internal label.
10. **The 0xd290 gate is a 4-byte alignment check on the argument
    values**, not a check of flag bytes in memory.
11. **0x1b500 is the audio device-descriptor template;** the HID
    report descriptor starts at 0x1b543. The 0x1b590 descriptor (VID
    0x1FC9/PID 0x0130) belongs to the separate HID/DFU stack.
12. **E1 print strings are swapped vs
    DS03_DAC_DETECT_FINDINGS.md:** reg 0xE1 = 0x50/0x52 stores ID
    0x9039 but prints `CODEC:ESS9039PRO`; 0x63 stores ID 0x90391 but
    prints `CODEC:ESS9039Q2M`. The ID mapping is confirmed; only the
    logged names are crossed.
13. **Reg 0x2A = 0x60 is 9018-path-only** (immediate at 0xb374) —
    never written for the 9039. The prior "not confirmed" is now a
    firm "not the DS03/9039 value".
14. **0x1b940's DSD constants are the true DSD rates** (0x2B1100 =
    2,822,400, etc.) — the USB agent's "~0.15% below" anomaly was a
    hex conversion error. The DSD struct+0 value is 0x1588000 =
    22,577,152 (2,048 below 22,579,200) — the tables agent's "stores
    768000" and both agents' decimal conversions of 0x1588000 were
    wrong.
15. **0x1D020's `bl 0x1E6C` is a valid in-file call** (0x1E6C = 7,788
    < 122,880) — the tables agent's "past end of file" anomaly was a
    hex-magnitude error.
16. **Boot-data word order:** the tables agent's §7 reading reversed
    the words; the raw words are [0, 0x1E000, 0].
17. **The 0x1b940 "stores 768000" claim (tables C12) is wrong** —
    768,000 is the threshold compare; the DSD path stores 0x1588000.
18. **TIMCTL values:** the correct values are TIMCTL0 = 0x01C31201,
    TIMCTL1 = 0x22030C83, TIMCTL2 = 0x01C30D01 (coordinator's direct
    decode from the struct builds). Both region agents had single-bit
    errors (USB: TRGPOL/PINPOL; startup: PINCFG on timer 0).
19. **"GPIO2 IO28/29 = amp BIAS lines" is withdrawn** (already
    withdrawn in the 2026-11-22 verdict; confirmed from the code:
    0xC520 is the only bias control and GPIO2 never moves).
20. **0x1b7d6's "filter" reading, the 0x2A uncertainty, the 0xd290
    gate reading, and the "0x1b500 is HID" reading** are all corrected
    above (items 8, 10, 11, 13).

## 10. Unknowns (explicit — do not present as fact)

1. How the image gets placed for boot (IVT at 0x1000 vs ROM expecting
   0x400; update-tool relocation vs loader) — open.
2. Entry chain: the caller of orchestrator 0xed50 (reset →
   orchestrator hop untraced); whether the sub-0x2000 prefix code
   executes at boot or is reachable only via tables.
3. Exact FlexIO trigger semantics: TRGSEL=34 on timer 1, and
   TRGSRC=1/TRGSEL=1 on timers 0/2 (raw values in §5.1; glosses
   unproven).
4. Physical loads of all five GPIOs (DAC reset? mute? amp PDB? OLED
   reset?) — levels and timing proven, loads unproven; only PCB
   continuity settles it. Purpose of IO30 LOW in the UI event
   branches unproven. What GPIO2 IO28/29 drive — unknown.
5. IO27/IO28 levels at detect steps 0xb05e/0xb06a (depend on the
   FreeRTOS delay return) — statically indeterminable.
6. Purpose of settings-byte 0x200002d5 bits 4–5 — read by three
   volume scalers, no writer found; "DAC filter" label doubtful.
7. Link between menu filter index (0x2e0/0xbd10) and filter bitmask
   (0x328/0xb5c8); consumer of the function-pointer table at 0x1c8a4
   unidentified.
8. LPI2C3 SCL/SDA pads — AD_B1_06/07 from the board-init mux table;
   confirm by continuity/scope (the mux table was not verified
   against the RT1052 datasheet pinout here).
9. Exact ESS register bit meanings (reg 0 bit 6, reg 1 low nibble,
   reg 0x39 values 0xC0/0x42, reg 0x56/0x58 filter fields) — decoded
   as raw values only; no ESS datasheet consulted.
10. The 0x1020e IO30 HIGH reading — static only (slot zeroed at
    0x10206, not rewritten before the call).
11. The 9218 reg-0x21 write value — reads one byte past the copied
    table; value is whatever that RAM byte held.
12. 0x200002f6 (host-adjust flag) and the int16 volume format at
    0x32a/0x32c — who sets the int16 volumes (USB host?) was not
    traced.
13. UAC2 configuration descriptor byte-level decode (built by 0x139c0
    into RAM at 0x20200680): exact interface/alt-setting list,
    endpoint max-packet sizes and intervals, CS_INTERFACE contents,
    total length, whether DSD alt settings exist.
14. Endpoint 0x82 (IN) role; isoc OUT endpoint confirmation (0x01 is
    probable, not proven by a prime call); feedback transfer length
    ([state+0x13F] setter not found); SOF-interrupt re-enable site
    after SET_INTERFACE disables it; feedback EP 0x81 re-prime chain
    after a servo refresh.
15. Audio ring-buffer producer/consumer discipline (who advances the
    write pointer; underrun/overrun handling; USB-task case 9
    buffer-level thresholds); the shared pump routine at 0x1e4a3
    (inner copy loop); exact meaning of the format/mode bytes; pump
    functions 0xC0F8/0xC281.
16. The 0x18c30 stream-state function (full semantics), the consumer
    of the 0x2021ff74 halfword and of the 0x2021ff80 fields, and what
    *(0x2000066c) points to. The meaning of the 0x1588000 constant
    (22,577,152) and of the "A56V" / "BT$NH60" identifiers.
17. How a host selects 44.1k/88.2k (not in the GET_RANGE mask) and how
    a DSD rate reaches the rate-change path (no DoP path found).
18. The 0x1c86c table fields +0x08 (0x00230000) and +0x0C (112208) —
    no decoded reader. DMAMUX word RMW values — verify against the
    DMAMUX source table. 0xd6c0 arg3 flag bits beyond bit 0 (FLEXEN)
    and bit 1 (timer-1 vs shifter-2 block).
19. Buttons: which of GPIO1_IO01/02/03 is which physical button;
    debounce and long/short-press behaviour; where the GPIO1 IMR bits
    are re-enabled after 0x65c0 masks them off; how button event type
    1 reaches the UI loop (posts to the LCD task handle, UI loop
    receives on its own queue). Queue-creation site for the UI task's
    own receive queue.
20. Callers of 0x10ab0 (menu handler), 0x10388 (bitmap draw), 0x10788
    (OLED init — veneer 0x8b08 has a 2-byte literal discrepancy),
    0x8e00 (FPU/WDOG init), task-create helpers 0xcdac (USB ADC),
    0xed00 (I2C Driver), 0xe924 (volume key — never created); caller
    of orchestrator 0xed50.
21. Purpose of the prio-15 task (fn 0x87f0, bogus mid-instruction
    entry, name pointer into code). Purpose of byte 0x200002d4; of
    the 0x20000328/0x2000032a i16 pair.
22. Boot animation: the 32-frame sequence, its ~5 s timing, and the
    1.5 s logo hold were not located; the 0x1d020 task's 49×20 ms loop
    does not match. The two-pixel V9.76D→V9.76E logo change cannot be
    checked without a V9.76D image.
23. LCD-off-timer countdown: no blanking code found. Update path:
    the 0x14328 tail (jump to ROM bootloader / reset) and the VDFU
    data-write handler were not traced end to end; no USB caller of
    the flash program/erase primitives (0xe128/0xe000) was found.
24. VU level source (PCM amplitude → 0–7 level) not traced; 0xb880/
    0xb5c8 not disassembled; 0x19a0c/0x1cc00 not fully disassembled;
    0x6518/0xedf8 (flash-init helpers) identities unresolved; 0x1d020
    task content past 0x1d2c0 unreliable (Capstone desync).
25. SYNC AUDIO MENU: what shows it, how GAME / LOCK / RESET / DSD
    behave, whether a factory-reset routine exists — unresolved.
26. The OLED-write guard word 0x200002d0: only 0x8d70 writes it; what
    sets it nonzero (blocking the OLED) is unknown. Whether a RAM
    framebuffer exists: evidence says none (direct I2C writes) —
    unproven, not disproven.
27. Unclassified bytes (§2): 0x0200–0x021F (32 B), 0x19763 (1 B),
    0x197A7–0x19867 (193 B), 0x19868–0x19BFF (920 B), 0x1CD78–0x1D013
    (668 B), plus ~150 B of non-ASCII runs between tail string groups
    and the unproven 0x1B640 table layout. The 0x1CD78–0x1D013 mixed
    area and the 0x197A7–0x19BFF high-entropy data are the largest
    unclassified blocks; a follow-up pass with a recursive
    disassembler may resolve them.
28. IRQ numbering: the vector-table slot for IRQ 80 holds the GPIO1
    handler (0x65c1); the RT1052 IRQ number for the GPIO1 combined
    interrupt was not confirmed against a datasheet in this session.
29. `0x179b8` inner semantics (queue vs semaphore; 0x17810 driver
    entry) and `0x7290` callback tables — driver-layer, partially
    decoded. The EHCI handle vs audio-class-state linkage (0x15440,
    0xf010) — the two structs' exact relationship was not fully
    traced.
30. Whether 64000 is ever requested by a real host, and whether odd
    rates (8k/11.025k/16k/22.05k) are reachable via USB at all.

## 11. Deliverables index

- `DECODE.md` — this report.
- `full_disassembly.txt` — complete Thumb-2 disassembly (objdump
  linear sweep; see the caveat in Sources).
- `core_disassembly.txt` — v2.21 disassembly (base 0x2000, so
  addresses align with DS03 offsets).
- `functions.txt` — function address map (512 Ghidra entries).
- `strings.txt` — extracted strings with offsets (623 lines).
- `byte_map.txt` — per-1 KiB entropy/zeros.
- `regions/` — the six region reports this merge is built from.
- `ghidra/` — Ghidra project (`DS03.gpr` + `DS03.rep/`), 512
  decompiled functions (`decompile/`), `functions_ghidra.txt`,
  `GHIDRA_NOTES.md`, headless scripts (`scripts/`) and run logs.
- `capdis2.py` — Capstone Thumb disassembler used by the UI region.
