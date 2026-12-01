# Ghidra headless pass — stock F.Audio DS03 firmware (V9.76E)

Date: 2026-11-24. Analyst: subagent (Ghidra 12.2 headless).
Binary: `~/workspace/kh-fw/DS03_FIRMWARE.BIN`, 122,880 bytes, md5
`fb016b152d7b602f6a96be65f243e427`, mtime unchanged (2026-11-12).
Read-only analysis. Nothing was flashed, executed, or modified; `kh_decrypt.py`
was never touched; the BIN was only read.

## 1. Import settings (exact command lines)

Project: `~/workspace/ds03-stock-decode/ghidra/DS03` (project name `DS03`).

Import + full auto-analysis (default analyzers, no `-noanalysis`):

```
JAVA_HOME=/usr/lib/jvm/java-25-openjdk-amd64 \
~/tools/ghidra_12.2_PUBLIC/support/analyzeHeadless \
  ~/workspace/ds03-stock-decode/ghidra DS03 \
  -import ~/workspace/kh-fw/DS03_FIRMWARE.BIN \
  -processor ARM:LE:32:Cortex \
  -loader BinaryLoader -loader-baseAddr 0x00000000
```

- Language: `ARM:LE:32:Cortex`, compiler `default`, base address `0x00000000`
  (addresses = file offsets, as established by vector-table analysis).
- Analysis took 25 s. Analyzers run included Disassemble, Disassemble Entry
  Points, Function Start Search, Create Function, Stack, Decompiler Switch
  Analysis, Reference, Subroutine References, Function ID, Demangler GNU.
- Result: 502 functions from auto-analysis, then 10 more created by hand
  (section 3) = **512 functions total**.

Verification / fix-up / export runs (same `JAVA_HOME`, same project):

```
analyzeHeadless .../ghidra DS03 -process DS03_FIRMWARE.BIN -noanalysis \
  -scriptPath ~/workspace/ds03-stock-decode/ghidra/scripts \
  -postScript "VerifyImport.java"
analyzeHeadless ... -postScript "FixFunctions.java"
analyzeHeadless ... -postScript "InspectPrefix.java"
analyzeHeadless ... -postScript "ExportDecompile.java"
```

Scripts kept in `~/workspace/ds03-stock-decode/ghidra/scripts/`:
`VerifyImport.java`, `FixFunctions.java`, `InspectPrefix.java`,
`ExportDecompile.java`. Note: Ghidra 12.2 ships **no** `Decompile.java`
postScript, so `ExportDecompile.java` was written for this task (iterates the
FunctionManager, decompiles each function with a 60 s timeout via
`DecompInterface`, one `fun_<addr>.c` per function + a function list).
Two first-attempt script bugs were fixed in place: `Instruction.getNext()`
returns an `Instruction` (not an `Address`), and `DecompileResults` exposes
the output as `getDecompiledFunction().getC()`, not `getDecompile()`.
A `-postScript` value containing script arguments was rejected by the runner
("Script not found"); the export script's built-in default paths were used
instead (they are exactly the deliverable paths).

## 2. Verification results

### Vector table at 0x2000 — decodes exactly as established

| idx | entry | value |
|-----|-------|-------|
| 0 | SP | 0x20020000 |
| 1 | Reset | 0x00002415 |
| 2 | NMI | 0x00008b71 |
| 3 | HardFault | 0x00006649 |
| 4 | MemManage | 0x00008b59 |
| 5 | BusFault | 0x00002961 |
| 6 | UsageFault | 0x00009e01 |
| 11 | SVCall | 0x000184d1 |
| 12 | Debug | 0x0000243d |
| 14 | PendSV | 0x000184e9 |
| 15 | SysTick | 0x00018571 |

Single memory block `ram`: 0x00000000–0x0001dfff, 122,880 bytes, r/w/x.

### Thumb handling — correct, no fix needed

- `TMode` context = 1 (Thumb) at every checked address. Disassembly is
  sensible Thumb-2 throughout, e.g. 0x2414: `cpsid i; ldr r0,[0x242c]; …`;
  0xb040: `push {r7,lr}; sub sp,#0x98; movs r0,#1; …`;
  0xd258: `push {r7,lr}; sub sp,#0x8; strb.w r0,[sp,#0x3]; …`.
- Auto-analysis did **not** treat Thumb as ARM and did not need a TMode fix.

### Functions at the known addresses — all found (even entry, Thumb bit cleared)

| address | Ghidra function | size |
|---------|-----------------|------|
| 0x2415 (Reset) | created by hand, `Reset_Handler` | 32 B |
| 0xb040 (DAC detect) | `FUN_0000b040` | 1398 B |
| 0xfc80 (main/event loop) | inside `FUN_0000fc28` (entry 0xfc28, size 1830 B) — see §3 | — |
| 0xd258 (DAC write) | `FUN_0000d258` | 52 B |
| 0xc520 (amp bias) | `FUN_0000c520` | 524 B |
| 0xaaa0 (clock fn) | `FUN_0000aaa0` | 250 B |
| 0xaba0 (rate reprogram) | `FUN_0000aba0` | 1180 B |
| 0xd6c0 (clock/rate apply) | `FUN_0000d6c0` | 830 B |
| 0x1b7d6 (volume scaler) | `FUN_0001b7d6` | 40 B |
| 0x16d54 (timeout-list rewrite) | `FUN_00016d54` | 1118 B |
| 0x1b940 (rate→PLL/DSD) | `FUN_0001b940` | 92 B |
| 0x19a0c (rate state) | `FUN_00019a0c` | 32 B |
| 0xd238 (DAC read) | `FUN_0000d238` | 28 B |
| 0xf6f8 (write guard) | `FUN_0000f6f8` | 74 B |
| 0xbf80 / 0xc4d8 / 0xaa10 (GPIO helpers) | `FUN_0000bf80` / `FUN_0000c4d8` / `FUN_0000aa10` | 142 / 68 / 142 B |

## 3. Fixes applied after auto-analysis

### (a) Vector-table handlers had no functions — created 10 by hand

Auto-analysis missed all ten handlers (they are reached only via the vector
table, and several start without a `push` prologue, so Function Start Search
did not find them). `FixFunctions.java` disassembled + created a function at
each even entry (vector value with the Thumb bit cleared):

- 0x2414 `Reset_Handler` (32 B), 0x243c `DebugMon_Handler` (4 B),
  0x8b70 `NMI_Handler` (10 B), 0x6648 `HardFault_Handler` (24 B),
  0x8b58 `MemManage_Handler` (1 B — a single instruction; see §6),
  0x2960 `BusFault_Handler` (10 B), 0x9e00 `UsageFault_Handler` (10 B),
  0x184d0 `SVCall_Handler` (88 B), 0x184e8 `PendSV_Handler` (114 B),
  0x18570 `SysTick_Handler` (256 B).

### (b) 0xfc80 is not a function start — no fix, and that is correct

0xfc80 (`b 0xfc82; bl 0xf100; movw r0,#0xbb80; …`) lies **inside**
`FUN_0000fc28` (entry 0xfc28, 1830 B), the USB ADC main thread. The
0xfc80 address is a label/branch target inside that function, not its entry.
No second function was created there.

### (c) The "boot prefix" 0x0000–0x1FFF is NOT all header data — correction to the brief

The task brief described bytes 0x0000–0x1FFF as "a boot prefix, FCB/IVT area".
That is only true for the first ~0x200 bytes: word 0 is `FCGB`
(0x42464346), and 0x0400 is all zeros (no IVT at the usual 0x400 offset).
From **0x0200 onward the region is live, interlinked Thumb-2 code**:
`InspectPrefix.java` showed coherent functions with proper prologues,
cross-calls and literal pools, e.g. 0x0200, 0x0366 (branches to 0x0384),
0x0604 (branches to 0x1dedc), 0x08e8 (314 B), 0x18cc (calls 0x1b7d6),
0x1a48 (1668 B, calls 0x07fc and the rate path), 0x1d08, 0x1e6c, 0x1eb0.
46 functions have entries below 0x2000. They were **kept as-is** — wiping
them would have deleted real code. The region 0x0200–0x1FFF is part of the
same program (it calls into the 0x2000+ code, e.g. 0x1a48 → 0xaba0), most
likely early/bootloader code that runs before or alongside the app image
whose vector table sits at 0x2000.

## 4. Deliverables

- `~/workspace/ds03-stock-decode/ghidra/decompile/` — **512 `.c` files**
  (2.2 MB), one per function, plus `_DECOMPILE_FAILURES.txt` (empty apart
  from its header line). **Decompilation: 512 ok, 0 failed, 0 timeouts.**
- `~/workspace/ds03-stock-decode/ghidra/functions_ghidra.txt` — 512 entries
  (`0x0000…  FUN_…  <size>  <signature>`). All names are `FUN_<addr>`
  (plus the 10 hand-named handlers); Ghidra assigned no real symbol names
  and all signatures are the default `undefined FUN_…(void)` guess — treat
  parameter counts/types as decompiler inference, not source truth.
- This file. Logs: `import.log`, `verify.log`, `fix.log`, `inspect.log`,
  `export.log` (+ `.stdout.log` each) in `~/workspace/ds03-stock-decode/ghidra/`.
- Ghidra project: `~/workspace/ds03-stock-decode/ghidra/DS03.gpr` +
  `DS03.rep/` (reopen with Ghidra 12.2 to browse).

## 5. Decompiler artefacts you must know about before reading the output

1. **`&LAB_00009038_1` means the constant 0x9039.** Ghidra displays the DAC
   ID constant 0x9039 as `&LAB_00009038_1` everywhere (0xb040, 0xaba0,
   0xbb80). Proven from the raw disassembly: at 0xb1e8 the code does
   `movw r0, #36921 ; 0x9039` then stores it to 0x200002dc. So translate:
   `&LAB_00009038` = 0x9038 (ESS9038Q2M), `&LAB_00009038_1` = **0x9039**
   (ESS9039Q2M), `(undefined *)0x90391` = 0x90391 (ESS9039PRO),
   `&DAT_00009018` = 0x9018, `&DAT_00009028` = 0x9028,
   `&LAB_00009118` = 0x9118, `&LAB_00009218` = 0x9218. The decompiler
   treats the small ID integers as pointers, hence the odd rendering (and
   the "Globals starting with '_' overlap smaller symbols" warning).
2. **`FUN_0000bb80` in main's decompile is the constant 48000, not a call.**
   Address 0xbb80 is both the decimal constant 48000 (0xBB80) and the entry
   of a real function (0xbb80, 396 B, a per-DAC DSD/filter setter — §7).
   In `FUN_0000fc28` the disassembly is `movw r0,#0xbb80; str r0,[sp,#0x50]`
   (load the constant 48000 = default sample rate), but the decompiler
   renders it as the function symbol `FUN_0000bb80`. Every `FUN_0000bb80`
   in `fun_0000fc28.c` reads as 48000. The real 0xbb80 function has one
   direct caller, at 0x10c64 (`bl 0xbb80` in the objdump disassembly).
3. **`FUN_0000d238` is shown as `void` but returns a status.** The detect
   function 0xb040 tests its return (`cbz r0` = success); Ghidra just did
   not propagate the return type through the wrapper.
4. **`Reset_Handler` (0x2414) ends in indirect jumps** the decompiler models
   as calls (literal-pool targets at 0x2434/0x2438); the decompile is
   approximate past the `setMainStackPointer` step.

## 6. Per-function decompilation summaries

### 0xb040 — DAC detect (1398 B, `fun_0000b040.c`) — decompiles cleanly

Runs the GPIO power/reset sequence (IO30 via 0xc4d8, then IO27/IO28 via
0xbf80 with delays 10 / 2 / ~10 / 100 ms), reads DAC register 0x40, prints
`ESS reg 64 = 0x%X`, and matches reg64 & 0xFC against 0x40 (9018Q2C),
0x70 (9038Q2M), 0xA8 (9038PRO, print only), 0xC0 (9118EC), 0xD0/0xD4
(9218P), or (reg64 & 0x1C) == 4 (9028Q2M), storing the ID at 0x200002dc.
If none match it reads register 0xE1: 0x50/0x52 → ID 0x9039, 0x63 → ID
0x90391; on I2C failure it prints `audio codec i2c read error!` and returns
0. It then runs per-DAC init: 9118/9218 get a register table copied from
flash (0x19764 / 0x19786) into the cache at 0x2000032e and written one byte
per 5 ms; 9018 gets its registers read back then patched (including reg
0x2A = 0x60 — see §7); 9028/9038 get their registers read back; the
9039/90391 path writes reg 0 = 0x80, delays, writes reg 0 = 2, delays 10 ms,
reads regs 0–0x7F into the cache, forces reg 0x3B low nibble to 1, and (PRO
only) sets reg 0x3A bit 0x40; the 9038 path sets reg 0x0E bit 0x80 and calls
0xc520(2). Returns 1 on success, 0 on failure. The decompiler confirms the
whole flow including the 100 ms settle and the return convention.

### 0xaba0 — per-rate DAC reprogramming (1180 B, `fun_0000aba0.c`) — decompiles cleanly

Takes (PLL frequency, sample rate). For the 9039 family (ID 0x9039 or
0x90391) it writes reg 0x39 = 0xC0 when rate ≤ 2,822,399 and 0x42 above
that; sets/clears reg 0 bit 0x40 when (rate < 2,822,400 and (PLL == rate×64
or rate > 384,000)); sets reg 1 low nibble to 1 (rate < 2,822,400) or 2 and
bit 0x40 to the inverse of that same condition; and for the PRO only, if
reg 0x3A bit 7 is clear it sets reg 0x3A bit 0x40. For all other DACs it
writes reg 1 = 0x80 (rate ≤ 2,822,399) or 0x83, toggles reg 10 bit 0x10
when the PLL is (or is not) an exact multiple of the rate (rate×128 below
the threshold, rate×2 above), and sets the low bits of reg 0x0B (9028/9018)
or reg 2 (9038/9118/9218) to 2 or 4 — or 1 when the flag byte at
0x200002d8 is nonzero. Every write is cache-gated (only written, and only
cached, when the value changed and the I2C write returned 0). The threshold
0x2B1100 = 2,822,400 Hz is the DSD64 rate, i.e. the PCM/DSD boundary.

### 0xc520 — amp bias (524 B, `fun_0000c520.c`) — decompiles cleanly

Takes a mode byte (0/1/2) and programs DAC registers 0x27 and 0x2D through
the cached write helper 0xd258, reading/writing the RAM cache at
0x2000032e: mode 0 → reg 0x27[1:0] = 01, reg 0x2D[0] = 0; mode 1 → reg
0x27[1:0] = 01, reg 0x2D[0] = 1; mode 2 → reg 0x27[1:0] = 11, reg
0x2D[0] = 1. A register is only written when its cached value differs, and
the cache is only updated when the write returns 0. New detail from the
decompiler, confirmed in the raw disassembly (9 `bl 0xd258` in 0xc520):
**the reg 0x2D write is issued twice in every mode** (first result ignored,
second result gates the cache update), while reg 0x27 is written once.
Whether the double-write is deliberate or a source quirk is not
determinable from the binary.

### 0xd258 — DAC write + guard (52 B, `fun_0000d258.c`) — decompiles cleanly

Takes (register, value). It first calls the guard 0xf6f8(register); if the
guard returns nonzero the write is silently skipped and the function
returns 0; otherwise it calls the I2C write 0xe8c8(bus 3, slave 0x90,
register, value) and returns that result. The decompiler makes the
consequence obvious: **the guard-blocked path returns 0, the same value as
a successful write**, so callers (0xc520, 0xaba0, 0xb040) cannot tell a
skipped write from a successful one and update their RAM cache as if the
write had happened. The read helper 0xd238 has no guard (it calls the I2C
read 0xe5e0 directly), which the decompiler also confirms.

### 0xaaa0 + 0xd6c0 — clock/rate (250 B + 830 B) — both decompile cleanly

0xaaa0 takes a sample rate and returns a PLL target frequency, printing
`sample rate %d => PLL %d`. The rate band is: rate < 2,822,400 →
PLL = max(rate×128, floor); 2,822,400 ≤ rate < 22,579,200 →
PLL = max(rate×4, 22,579,200); rate ≥ 22,579,200 → PLL = rate×2. The floor
is picked by a multiply-high division idiom (`rate × 0xB7A32847`, rotate
right 7, compared against 0x15D87 = 89,479 ≈ 2³²/48000): evaluated
numerically, it yields exactly rate/48000 when the rate is a multiple of
48,000 and a large value otherwise, so **48 kHz-family rates get the
24.576 MHz floor and everything else (44.1 kHz family) gets the
22.5792 MHz floor**. Spot values: 44,100 → 22,579,200; 48,000 → 24,576,000;
352,800 → 45,158,400; 384,000 → 49,152,000 (the 45.1584/49.152 MHz pair).
0xd6c0 takes (PLL, rate, mode-flag) and is the FlexIO2 initialiser: it
prints `flex io init = %d,%d,%d,%d` (the fourth value is GPIO2 bit 19,
read from 0x401BC000), calls helpers 0x30d0 and 0x3f48(0x300), writes
FlexIO2 CTRL (0x401B0008) = 0x40000000 (DBGE) then ORs in FASTACC and,
when the mode flag is odd, FLEXEN, builds timer/shifter config structs via
0x5668/0x56f0, writes the timer compare registers TIMCMP0/1/2
(0x401B0500/0504/0508) from PLL/rate, and preloads SHIFTBUF0/2 with
0x55555555 (or SHIFTBUFBIS with 0xFFFFFFFF in the odd-flag case). The base
0x401B0000 is confirmed as **FLEXIO2** by the NXP MIMXRT1052 device header
(`FLEXIO2_BASE (0x401B0000u)`), and CTRL bit 30 = DBGE per the same header
— so the decompiler's register writes line up with the FlexIO map, not
with SAI (no SAI base appears).

### 0xfc80 — main / event loop (inside `FUN_0000fc28`, 1830 B, `fun_0000fc28.c`) — decompiles cleanly

This is the USB ADC main thread (`USB ADC main thread start` print).
Init order, exactly as the decompiler recovers it: 0xf748() → 0xf100()
(board init) → PLL = 0xaaa0(48000) → 0xd6c0(PLL, 48000) → 0xf0e0() (I2C
init) → 0x10c90() (stub) → 0x55b8() → 0xb040() (DAC detect) → 0xcda8() →
0xf6c8() → IO30 via 0xc4d8(1), then volume/balance setup through 0xb5c8 /
0xb880 / 0xa9d8 depending on the flag at 0x200002f6. The main loop blocks
on a queue receive (0x17978, timeout 500 ms / infinite / 100 ms depending
on state) and switches on the message id: 1/2 = volume down/up (level in
`local_137`, capped at 0x80 = 128, applied via 0xb880, announced via
0x16d20); 3 = re-apply volume; 4/5 = stop/start paths around 0xd608 /
0xd6c0; 6 = sample-rate change (new rate in the message: if unchanged,
re-apply; else PLL = 0xaaa0(new), 0xaba0(PLL, new), 0xd6c0, then
0x19a0c() and 0x1b940(new, …) and 0x1cc00()); 7/8 = flag bookkeeping
(`local_13c` bits, 0xb5c8 calls); 10 = USB firmware update (`rx update
command`, waits for a transfer to finish, prints `now enter usb update`,
then calls 0x1de2c(0x20200000) — a jump to a RAM updater); 0xb/0xc =
mute-bit bookkeeping in `local_130`. Whenever the volume changes it is
persisted with 0x10f20(). The decompiler recovers the whole switch cleanly;
note the 48000-vs-`FUN_0000bb80` rendering artefact (§5.2) when reading it.

### 0x1b7d6 — volume scaler (40 B, `fun_0001b7d6.c`) — decompiles cleanly

Takes (ignored, value) and returns the value scaled by bits 4–5 of the
settings byte at 0x200002d5: bits == 0 → value ×4 (`<< 2`); bits == 1 →
value ×2 (`<< 1`); bits == 2 or 3 → unchanged. (The scaled value is
returned in the high half of a 64-bit return, a calling-convention quirk
of the original code, not a second computation.) This is a volume scaler,
not a filter selector — see §7.

### 0x16d54 — timeout-list rewrite (1118 B, `fun_00016d54.c`) — decompiles structurally, hard to read

Takes (entry pointer, a 1-byte field value, a flag) and updates one entry
of a list whose records are ~0x30 bytes: it reads the tick counter at
*0x20017064 (via literal `DAT_00017064`), compares stored timestamps
against thresholds held in words at 0x17068–0x171e8, decrements a countdown
at entry+0x0D (calling a callback at *0x17070 when it hits zero), rewrites
the entry's state bytes/bits and timestamps, and returns an action code
0–13 in the low word (with the second argument in the high word). The
control flow decompiles, but with many magic globals and `goto` labels it
is not human-readable without first recovering the entry-struct layout and
the threshold table, so no finer purpose is claimed for it here beyond
"per-entry timeout/state update returning an action code". Its caller is
the dispatcher 0x16d20 (called from main with commands 0–6).

### 0x1b940 — rate→PLL/DSD (92 B, `fun_0001b940.c`) — decompiles, needs its literal pool to read

Builds a config struct at 0x2021ff74 (pointer from literal 0x1b99c) and
then calls 0xd290(rate, …). If rate > 768,000 (literal 0x1b9a0 = 0xBB800)
it is the DSD path: struct+0 = 22,579,200 (0x1588000), struct+6 = 1, and
the u16 at struct+4 is 0x40 for rate == 2,822,400 (DSD64), 0x80 for
5,644,800 (DSD128), 0x100 for 11,289,600 (DSD256), else 0x200 (DSD512) —
the values are exactly the DSD ratios 64/128/256/512. Otherwise (PCM):
struct+0 = rate, struct+4 = 0, struct+6 = 0. In both cases struct+8 is set
to 0x56363541 (ASCII `A56V`, a validity magic). The decompiler shows the
comparisons against literal-pool words, so the thresholds above were read
from the binary's literal pool at 0x1b99c–0x1b9b8, not guessed.

### 0x19a0c — rate state (32 B, `fun_00019a0c.c`) — decompiles correctly, terse

Takes the sample rate as a stack-passed argument ([sp+0x50] in the
caller's frame) and writes a two-field state struct at 0x2021ff80: byte at
+0x10 (address 0x2021ff90) = 1 if rate < 196,608 (0x30000), else 0; u32 at
+0x14 (address 0x2021ff94) = the rate itself. The threshold 196,608 sits
just above the highest PCM rate (192,000) and far below DSD64
(2,822,400), so the byte is effectively a PCM-vs-DSD flag. (It also zeroes
a word at [sp+0x60] in the caller's frame.) Ghidra's decompile matches the
raw disassembly instruction for instruction; it only looks odd because the
input arrives on the stack and the struct lives in OCRAM.

## 7. Against the prior ground truth (objdump + the three findings docs)

### Agrees with the prior work

- DAC detect sequence, delays, reg 0x40 then reg 0xE1, LPI2C3 / 100 kHz /
  slave 0x48, I2C read via 0xd238 → 0xe5e0(bus 3, 0x90, reg, buf), I2C init
  100 kHz (DAC) vs 400 kHz (OLED), read path has no guard.
- Write guard 0xf6f8 semantics exactly: reg 0 needs IO27 HIGH, any other
  reg needs IO28 HIGH (decompiler: reads GPIO1 DR 0x401B8000, top byte,
  bit 27 vs bit 28, inverted). One caller (0xd258).
- Amp bias via DAC regs 0x27/0x2D, modes 0/1/2, sole caller 0xb59e passing
  mode 2 (best performance). No GPIO drives the amp bias.
- Clock/rate setup (0xaaa0 → 0xd6c0) runs before the DAC probe in main.
  Audio is FlexIO2 + DMA; no SAI.
- Gain byte at 0x200002d5, low bits = gain 0/1/2; no GPIO moves with gain.
- MCLK-before-probe remains the best hypothesis: 0xd6c0 configures FlexIO2
  before any I2C traffic, but no ALT3 mux for B0_13 and no IOMUXC_GPR
  access were found — the decompiler adds nothing new there.
- The five GPIO helpers and their inverted/straight polarities are
  consistent with the decompiled call sites.

### Contradicts / corrects the prior work

1. **Reg 0xE1 print strings are swapped vs `DS03_DAC_DETECT_FINDINGS.md`.**
   The doc's table says 0x50/0x52 → "ESS9039Q2M" and 0x63 → "ESS9039PRO".
   The disassembly (0xb1e0–0xb216) and Ghidra agree with each other and
   against the doc: 0x50/0x52 stores ID **0x9039** but prints the string at
   0x1c183 = `CODEC:ESS9039PRO`; 0x63 stores ID **0x90391** but prints the
   string at 0x1c15e = `CODEC:ESS9039Q2M`. The **ID mapping is confirmed**
   (0x9039 / 0x90391) — only the printed names are crossed, i.e. the
   firmware logs the wrong name for the detected chip (or the doc misread
   the branches). Behaviour is unaffected: both IDs take the same 9039 init
   path, with the PRO-only reg 0x3A bit-0x40 extra. Anyone reading the
   serial log should trust the ID, not the printed name.
2. **Bits 4–5 of the gain byte are a volume scale, not (only) a DAC filter
   setting.** `DS03_GAIN_GPIO_FINDINGS.md` guessed bits 4–5 were "most
   likely the DAC filter setting". 0x1b7d6 shows them directly selecting a
   ×4 / ×2 / ×1 multiplier on a volume/sample value. The field's setter is
   still unidentified, and the low 2 bits remain the menu gain — but the
   "filter" guess is not supported at this call site.
3. **The "boot prefix" is live code, not just FCB/IVT** (§3c). The 46
   sub-0x2000 functions are real; the image's first ~0x200 bytes are the
   FCB, and 0x0400 holds no IVT.

### Clarified beyond the objdump disassembly

- **Reg 0x2A = 0x60 is now directly confirmed — for the 9018 path only.**
  `DS03_MCLK_AMP_VERDICT.md` §A left it unconfirmed because the value came
  from the RAM cache. The decompiler shows the 9018 branch of 0xb040
  explicitly setting cache+0x2A (`DAT_20000358`) = 0x60 and then writing
  reg 0x2A with it. The 9039 path instead fills the cache by *reading*
  regs 0–0x7F from the chip, so no 0x2A = 0x60 write exists on the 9039
  path; the 0x2A write at 0xb3b0 belongs to the 9018 branch.
- **The reg 0x2D double-write in 0xc520 is real** (9 `bl 0xd258` in the
  function), not a decompiler duplication.
- **The guard's silent-skip is invisible to callers** (§6, 0xd258): it
  returns 0 on block, so the RAM cache can claim a value the DAC never
  received. The I2C write 0xe8c8 returns the transfer status word on
  success and 0xFFFFFFFF on failure, and 0 is the success value on both
  the read and write paths.
- **0xbb80 is a real function** (per-DAC DSD/filter setter: 9028 → reg
  0x0B low bits 2/1; 9038/9118/9218 → reg 2 low nibble 4/1; PRO-only →
  regs 0x40/0x41 = 0/0x21 or 0x21/0), called from 0x10c64 — and its
  address collides with the constant 48000, which corrupts main's
  decompile rendering (§5.2).
- **0x1b940's DSD table and the `A56V` magic** (§6), **0xaaa0's
  48 kHz-family test and the 45.1584/49.152 MHz PLL outputs** (§6), and
  **0xd6c0 writing FlexIO2 CTRL = DBGE|FASTACC|FLEXEN with TIMCMP values
  derived from PLL/rate** (§6) are all visible only in decompiled form;
  the objdump listing shows the same instructions but not the structure.
- **0x19a0c is a PCM/DSD flag + rate store** at 0x2021ff80 (§6), which the
  objdump listing alone does not make obvious.
- Main's event loop (cases 1–12, volume cap 0x80, rate-change path,
  USB-update jump to 0x20200000) is recovered as a readable switch by the
  decompiler; the objdump listing shows the same branches but scattered
  across the jump table at 0xfdaa.

### Not resolved by this pass

- `MemManage_Handler` at 0x8b58 decompiled to a 1-instruction function; its
  real body (likely an infinite loop) was not recovered — the function
  boundary there is unreliable.
- 0x16d54's entry-struct layout and threshold table are not recovered; its
  decompile is structural only.
- Whether the sub-0x2000 code (0x0200–0x1FFF) executes at boot or is dead
  code reachable only via tables is not established — it is live code with
  cross-references, but no entry path from Reset (0x2414) into it was
  traced.
- No new evidence on the MCLK B0_13 ALT3 + IOMUXC_GPR mechanism, the
  LPI2C3 SCL/SDA pads, or which physical line each GPIO drives — those
  remain bench/continuity questions, as before.
