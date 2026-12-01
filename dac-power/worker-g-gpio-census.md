# Worker G — Census of stock writes to DAC GPIO registers 0x25–0x2F (ES9039Q2M map v0.1.3)

**Source image:** `~/workspace/kh-fw/DS03_FIRMWARE.BIN` (stock V9.76E, 122,880 B; file offset = address, base 0).
**Scope:** read-only disassembly audit. No DAC register written, nothing flashed, no firmware or code changed.
**DAC write helper:** `0xD258` (bus 3, slave 0x90 = 7-bit 0x48, via low-level `0xE8C8`, gated by `0xF6F8`).
**DAC read helper:** `0xD238` (bus 3, slave 0x90, via low-level `0xE5E0`, never gated).
**RAM register cache/table:** base `0x2000032E` (128 bytes, regs 0–127). DAC ID at `0x200002DC`.
**Register map authority:** ES9039Q2M datasheet v0.1.3 as given in the task brief
(0x25 GPIO1/2 cfg, 0x26 GPIO3/4 cfg, 0x27 GPIO5/6 cfg, 0x28 GPIO7/8 cfg,
0x29 GPIO output enable, 0x2A GPIO input enable, 0x2B GPIO wake enable,
0x2C invert GPIO, 0x2D GPIO read READ ONLY, 0x2E/0x2F GPIO output logic;
per-pin config 0 = analog shutdown, 1 = output 0, 2 = output 1, 3 = clock output,
4 = interrupt, 5 = mute all input, 6 = system mode input, 7 = lock status,
9–11 = PWM1–3, 12 = minimum volume, 13 = automute status, 14 = soft ramp done).

## Verdict (one paragraph)

**Ten write sites to registers 0x25–0x2F exist in the whole image — 3× reg 0x27,
6× reg 0x2D, 1× reg 0x2A — and not one of them can execute on the DS03's
ES9039Q2M path.** The nine 0x27/0x2D sites all live in helper `0xC520`, which has
exactly one caller (`0xB59E`, inside the ID == `0x9038` detect block, arg = 2);
the single 0x2A site (`0xB3B2`) lives in the ID == `0x9018` detect block. Of the
nine `0xC520` sites only three are even reachable (the arg == 2 block:
`0xC6B4`, `0xC6FE`, `0xC708`) — the other six sit in arg == 0 / arg == 1 blocks
with no caller. **On the 9039 path, all eleven registers 0x25–0x2F are NEVER
written** — at boot, at detect, at volume init, at stream start, or at any
runtime sample-rate change. Registers 0x25, 0x26, 0x28, 0x29, 0x2B, 0x2C, 0x2E,
0x2F are never written on ANY DAC path in the image. DAC GPIO1–8 therefore sit
at their reset defaults for the whole life of the firmware on this board
(GPIO1 = automute output, GPIO2 = lock output, both driven; GPIO3–7 HiZ;
GPIO8 calibration resistor enabled) — confirming the prior §5 conclusion, with
three counting corrections (§6).

## Method and tools (read this first — one prior file was unusable)

- `~/workspace/ds03-gain/dis_ds03.txt` is **not** a disassembly: it contains one
  line, a shell error (`arm-none-eabi-objdump: No such file or directory`). No
  usable prior disassembly existed, so this census re-disassembled from scratch.
- Primary tool: **Capstone 5.0.7 Thumb-2** (venv
  `~/workspace/f-audio-pkf/analysis/venv`), linear sweep of the whole image,
  base 0. Full disassembly saved at `/tmp/ds03_full_dis.txt` (scratch, not a
  deliverable); BL census at `/tmp/bl_census.txt`.
- Cross-check tool: **arm-none-eabi-objdump 13.2**
  (`~/workspace/toolchain/arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin/arm-none-eabi-objdump`,
  `-D -b binary -m arm -M force-thumb`), saved at `/tmp/ds03_objdump.txt`.
  Both tools agree exactly on every count and site listed below.
- For each `BL → 0xD258` site I read the preceding instructions to recover r0
  (register) and r1 (value), identified the enclosing function (nearest
  preceding `push {…, lr}`), and traced the DAC-ID gate guarding the block.
- Function-pointer check: whole-image scan for 32-bit little-endian words equal
  to the Thumb entry values `0xD259` (DAC writer), `0xC521` (filter helper),
  `0xD239` (DAC reader), `0xCDE9`/`0xCE61` (console I2C fns) — **zero hits for
  all five**. No indirect call to any DAC-write path was found by this scan
  (a computed `blx` to an address held only in a register cannot be excluded by
  any static scan; see §5).
- One Capstone desync was found and worked around: the linear sweep loses sync
  in the `0xADC2–0xAD70` region (inside fn `0xABA0`); objdump decodes real code
  there (the non-9039/90391 entry of the rate-config function, merging back at
  `0xADEC`). The BL censuses from both tools agree, so no `BL → 0xD258` site
  hides in that region.

## §1. Every write to DAC registers 0x25–0x2F (10 sites)

All ten go through `0xD258` (reg in r0, value in r1). All values except the
0x2A one are **readback-patched**: the value is computed from the RAM cache
byte `table[reg]` (populated by the per-DAC readback loop just before), so the
exact byte on the wire depends on what that DAC silicon returned at detect
time. The formulas below are VERIFIED from the disassembly; the resulting byte
is INFERRED (conditional on the readback) wherever a constant cannot be stated.

| # | Reg | Exact value (as written) | Call site (`BL → 0xD258`) | Enclosing fn | DAC-ID block | When it runs | Reachable? / Status |
|---|---|---|---|---|---|---|---|
| 1 | 0x27 | `(table[0x27] & 0xFC) \| 1` — low 2 bits forced to 01, bits 7:2 preserved. On reset-default readback (0x00) = **0x01** | `0xC564` | `0xC520` | 9038-only | Detect, per-DAC phase — only if ID == 0x9038, via `0xC520(2)` — **but this site is in the arg == 0 block, see below** | NO — block A (arg == 0); no caller passes 0. VERIFIED formula |
| 2 | 0x2D | `table[0x2D] & 0xFE` — bit 0 cleared, bits 7:1 preserved. Written only if bit 0 of readback == 1 | `0xC5AE` | `0xC520` | 9038-only | Same as #1 (block A) | NO — block A. VERIFIED formula |
| 3 | 0x2D | **Identical second write of #2** — same value, same register, immediately after #2 (`0xC5B2` reloads r0 = 0x2D from `[sp,#0xC]`, r1 from `[sp,#0x15]`; no intervening instruction changes either) | `0xC5B8` | `0xC520` | 9038-only | Same as #1 (block A) | NO — block A. VERIFIED duplicate |
| 4 | 0x27 | `(table[0x27] & 0xFC) \| 1` — same formula as #1. Written only if `(table[0x27] & 3) != 1` | `0xC612` | `0xC520` | 9038-only | Detect, per-DAC phase — only if ID == 0x9038 — **but this site is in the arg == 1 block** | NO — block B (arg == 1); no caller passes 1. VERIFIED formula |
| 5 | 0x2D | `table[0x2D] \| 1` — bit 0 set, bits 7:1 preserved. Written only if bit 0 of readback == 0 | `0xC65C` | `0xC520` | 9038-only | Same as #4 (block B) | NO — block B. VERIFIED formula |
| 6 | 0x2D | **Identical second write of #5** (`0xC660` reloads r0 = 0x2D from `[sp,#8]`, r1 from `[sp,#0x13]`) | `0xC666` | `0xC520` | 9038-only | Same as #4 (block B) | NO — block B. VERIFIED duplicate |
| 7 | 0x27 | `table[0x27] \| 3` — low 2 bits forced to 11, bits 7:2 preserved. Written only if `(table[0x27] & 3) != 3`. On reset-default readback (0x00) = **0x03** | `0xC6B4` | `0xC520` | 9038-only | Detect, per-DAC phase, ID == 0x9038, via `0xC520(2)` at `0xB59E`, after the 9028/9038 readback loop (regs 0–0x2D) and after the reg-0x0E write at `0xB598`. No delay around it | **YES — the only reachable 0x27 site** (block C, arg == 2). VERIFIED formula |
| 8 | 0x2D | `table[0x2D] \| 1` — bit 0 set. Written only if bit 0 of readback == 0 | `0xC6FE` | `0xC520` | 9038-only | Same as #7 (block C) | **YES — reachable**. VERIFIED formula |
| 9 | 0x2D | **Identical second write of #8** (`0xC702` reloads r0 = 0x2D from `[sp,#4]`, r1 from `[sp,#0x11]`) | `0xC708` | `0xC520` | 9038-only | Same as #7 (block C) | **YES — reachable**. VERIFIED duplicate |
| 10 | 0x2A | **0x60 exactly** — constant. Patch site `0xB376`: `movs r1, #0x60; strb r1, [r0, #0x2A]` into the RAM table (base `0x2000032E`); write site loads it back (`0xB3AC: ldrb r1, [r0, #0x2A]`) | `0xB3B2` | `0xB040` (detect, inline) | 9018-only | Detect, per-DAC phase, only if ID == 0x9018, after the 9018 readback loop (regs 0–0x2A) and patches; last of six 9018 writes (0x07, 0x01, 0x05, 0x0D, 0x0E, 0x2A). No delays | **YES — reachable (on a 9018, never on the DS03's 9039)**. VERIFIED constant |

### How `0xC520` dispatches (fully decoded here; prior U-F10 is now resolved)

`0xC520` (filter-select helper, `0xC520–0xC72A`) takes one argument in r0 and
has three blocks, each writing reg 0x27 once and reg 0x2D twice (same value):

- **arg == 0 → block A** (`0xC532`): 0x27 low-2 → 1 (if not already 1);
  0x2D bit 0 → 0 (only if bit 0 == 1; sites #1–#3 above). Returns via `0xC5D4`.
- **arg == 1 → block B** (`0xC5E0`): 0x27 low-2 → 1 (if not already 1);
  0x2D bit 0 → 1 (only if bit 0 == 0; sites #4–#6). Returns via `0xC682`.
- **arg != 0 and != 1 → block C** (`0xC684`): 0x27 low-2 → 3 (if not already 3);
  0x2D bit 0 → 1 (only if bit 0 == 0; sites #7–#9). Returns via `0xC724`.
- **Sole caller: `0xB59E`, with `movs r0, #2` at `0xB59C`** — i.e. only block C
  ever executes, and only inside the ID == 0x9038 detect block (gate at
  `0xB570–0xB580`: `ID == 0x9038`, else skip to `0xB5A4`). `BL → 0xC520` count
  in the whole image: **1** (both tools agree). No function-pointer word for
  `0xC521` exists anywhere in the image.
- After a successful `0xD258` call (return 0) each block writes the new value
  back into the RAM cache (`table[0x27]` / `table[0x2D]`). Caveat: `0xD258`
  returns 0 both on success **and** when the `0xF6F8` gate drops the write, so
  a gate-dropped write would still update the cache. Moot for these sites: at
  detect time IO28 is HIGH, so the gate (non-zero regs → IO28) passes.
- **Net effect on a real 9038:** reg 0x27 low 2 bits → 3, reg 0x2D bit 0 → 1
  (each conditional on the readback, each 0x2D value sent twice). Blocks A and
  B are dead code in this image.

### Reading the 0x27 values against the v0.1.3 map

- The firmware touches **only bits 1:0** of reg 0x27 in all three blocks
  (`and #3` / `and #0xFC` / `orr #3`; bits 7:2 are always preserved, never
  written). Under the task map (0x27 = GPIO5/6 config, low nibble = GPIO5),
  bits 1:0 are the low two bits of GPIO5's 4-bit field, so on a reset-default
  readback (0x00) the writes set GPIO5 config to **1 = output 0** (blocks A/B)
  or **3 = clock output** (block C, the only one that runs). That reading is
  INFERRED: it assumes the reset-default readback is 0x00 and the task's
  nibble assignment. Value 8 never appears anywhere in these writes.
- See §3 for what the disassembly can and cannot prove about nibble order.

## §2. Never written on the 9039 path — all eleven registers

| Reg | Name (v0.1.3) | Written anywhere in image? | Written on 9039 path? |
|---|---|---|---|
| 0x25 | GPIO1/2 config | **No** — zero `BL → 0xD258` sites with r0 = 0x25 | **No** |
| 0x26 | GPIO3/4 config | **No** | **No** |
| 0x27 | GPIO5/6 config | Yes — 3 sites, all in `0xC520`, 9038-only (§1 #1, #4, #7) | **No** |
| 0x28 | GPIO7/8 config | **No** | **No** |
| 0x29 | GPIO output enable | **No** | **No** |
| 0x2A | GPIO input enable | Yes — 1 site (`0xB3B2`), 9018-only (§1 #10) | **No** |
| 0x2B | GPIO wake enable | **No** | **No** |
| 0x2C | Invert GPIO | **No** | **No** |
| 0x2D | GPIO read (READ ONLY) | Yes — 6 sites, all in `0xC520`, 9038-only (§1 #2, #3, #5, #6, #8, #9) | **No** |
| 0x2E | GPIO output logic | **No** | **No** |
| 0x2F | GPIO output logic | **No** | **No** |

How "never on the 9039 path" was established (not just asserted):

- **Whole-image `BL → 0xD258` census = 60 sites** (Capstone and objdump agree
  exactly). The r0 register at every one of the 60 was recovered (Appendix A).
  Only the ten sites in §1 have r0 in 0x25–0x2F, and all ten sit in blocks
  gated on ID == 0x9038 (`0xC520`, called only from the 9038 block) or
  ID == 0x9018 (`0xB3B2`).
- **The two bulk/table loops cannot reach 0x25+:** the 9118 loop (`0xB28C`)
  and 9218 loop (`0xB2F8`) both run `i = 1..0x21` (`cmp r0, #0x21; bgt exit`),
  writing flash-table bytes `0x19764` / `0x19786` — maximum register 0x21,
  below 0x25. No other loop writes DAC registers.
- **Every function that runs on the 9039 path was checked for its register
  set:** detect 9039/90391 block (`0xB412–0xB4F8`: regs 0x00, 0x3B, 0x3A-PRO
  only); rate-config `0xABA0` (9039/90391 entry-gated at `0xABB2`/`0xABC6`:
  regs 0x39, 0x00, 0x01, 0x3A, 0x0A, 0x0B, 0x02); mute helper `0xB5C8`
  (ID == 0x9039 → reg 0x56 at `0xB7B6`; ID == 0x90391 → reg 0x56 at `0xB854`);
  volume helper `0xB880` (ID == 0x9039 → regs 0x4A/0x4C/0x4E/0x50 and
  0x4B/0x4D/0x4F/0x51; ID == 0x90391 → regs 0x4A/0x4B only); slot helper
  `0xBB80` (ID == 0x90391 → regs 0x40/0x41 at `0xBCF2`/`0xBCFE`; ID == 0x9039
  returns without writing); filter helper `0xBD10` (ID == 0x9038 → reg 0x07;
  ID == 0x9039/0x90391 → reg 0x58 at `0xBDA2`). None writes 0x25–0x2F.
- **Timing coverage:** the 9039 path's writes happen at detect (per-DAC phase),
  volume init (via `0xB5C8`/`0xB880`), UI volume/mute events (same helpers),
  and sample-rate change (`0xABA0`, called once from `0x10156`). All were
  enumerated; no 0x25–0x2F write occurs at any of these times.

## §3. Nibble order (0x25–0x28): what the disassembly can and cannot verify

The task asked to verify the nibble order (low nibble = odd pin, high nibble =
even pin) from disassembly usage if possible. **It cannot be verified from this
image, and the limit is specific:**

- The only register in 0x25–0x28 ever written is 0x27, and the only bits ever
  touched are **bits 1:0** — the low two bits of the low nibble, under either
  nibble assignment. No write ever touches bits 7:4 (the high nibble) of any
  of 0x25–0x28, and regs 0x25/0x26/0x28 are never written at all, so there is
  no second data point to cross-check against.
- What the disassembly *does* prove: the firmware treats bits 1:0 of reg 0x27
  as the field it wants to set (to 01 or 11), preserving bits 7:2. That is
  consistent with the task's map (bits 1:0 = low half of GPIO5's 4-bit field,
  low nibble = GPIO5), and equally consistent with any map that puts the
  target pin's field in the low nibble. It does **not** distinguish
  "low nibble = GPIO5" from "low nibble = GPIO6".
- No other evidence in the image bears on it: reg 0x2D bit 0 (GPIO1 read, per
  the task's bit numbering bit 7 = GPIO8 … bit 0 = GPIO1) is the only other
  GPIO bit the firmware touches, and bit numbering for 0x2D does not constrain
  the nibble order of 0x25–0x28.
- **Bottom line:** use the task's nibble map as given (low = odd pin); the
  disassembly neither confirms nor contradicts it. Do not cite this census as
  proof of the nibble order.

## §4. The 0x2D anomaly — firmware writes a register the v0.1.3 map says is READ ONLY

- Per the task's v0.1.3 map, reg 0x2D is GPIO READ, READ ONLY. Stock writes it
  **six times** on the 9038 path (three (value, condition) pairs, each value
  sent twice in a row: §1 #2/#3, #5/#6, #8/#9).
- Possible readings, **undecidable from static disassembly**: (a) on the
  ES9038Q2M, 0x2D is writable (the v0.1.3 9039 map does not govern the 9038);
  (b) the write is ignored by silicon and only the RAM cache is updated (the
  cache write-back after the second write would then leave the shadow
  disagreeing with silicon); (c) the v0.1.3 "read only" label is wrong.
- **Moot for the DS03:** the writes only execute when ID == 0x9038, and the
  DS03's DAC identifies as 0x9039 — so no 0x2D write ever reaches the bus on
  this board. Do not "fix" anything on the strength of this anomaly.
- Read side, for completeness: reg 0x2D is never read as a standalone GPIO
  status. It *is* read into the cache as part of readback loops — regs 0–0x2D
  on the 9028/9038 path (`0xB3FC`), regs 0–127 on the 9039 path (`0xB47A`) —
  but on the 9039 path the cached `table[0x2D]` (like `table[0x27]`) is never
  consumed by any code.

## §5. Non-`0xD258` DAC-write paths — none found for fixed registers

**No second DAC-write function exists.** Checks performed:

1. **`BL → 0xD258` census: 60 sites** (both tools, identical list). This is the
   only function that writes DAC registers with a fixed (reg, value) pair.
2. **`0xD272` and `0xD244` are NOT functions** (correction of loose wording in
   prior reports, which listed `0xD258`/`0xD272` as "writes" and `0xD238`/
   `0xD244` as "reads"). Disassembly of `0xD238–0xD28A` shows: `0xD238` is the
   read helper (`push {r7,lr}` at `0xD238`, `pop {r7,pc}` at `0xD252`);
   `0xD258` is the write helper (`push` at `0xD258`, `pop` at `0xD28A`).
   `0xD244` is an interior instruction of the read helper
   (`ldr r3, [sp]`); `0xD272` is an interior branch target of the write helper
   (the gate-passed path: loads reg/value, `bl 0xE8C8`). `BL → 0xD272`: 0 sites;
   `BL → 0xD244`: 0 sites.
3. **Direct callers of the low-level write `0xE8C8`: exactly 3 sites**
   (both tools agree) — and only one of them is the DAC path:
   - `0xD27E` — inside `0xD258` itself (bus 3, slave 0x90 = DAC). The DAC path.
   - `0x8D9E` — inside fn `0x8D70`, with r0 = 1 (bus 1), r1 = 0x78 (slave
     0x3C = OLED, LPI2C1). **OLED, not DAC.**
   - `0xCEB4` — inside fn `0xCE60`, the debug-UART generic I2C write command:
     parses 4 arguments (bus, slave, reg, value) from UART input via `0xC730`
     and calls `0xE8C8` with them. The register is a **runtime argument, not a
     fixed value in the image** — it can only write 0x25–0x2F if a human types
     such a command at the console. Reachability: **UNVERIFIED** — `BL →
     0xCE60`: 0 sites, and no function-pointer word `0xCE61` exists anywhere in
     the image (same status as prior U7; the command table at `0x1C941` was not
     traced in this job). This is a console backdoor, not a firmware write
     path, and it writes nothing on its own.
   - The matching generic read `0xCDE8` (`BL → 0xE5E0` at `0xCE30`) is in the
     same position: no `BL → 0xCDE8` caller, no `0xCDE9` pointer word.
4. **Function-pointer scan:** whole-image u32 scan for Thumb entries `0xD259`,
   `0xC521`, `0xD239`, `0xCDE9`, `0xCE61` — **zero hits for all five**. No
   table-driven call to any DAC-write path exists in the image as far as a
   static word scan can see.
5. **Residual limit (stated, not hidden):** a computed `blx` to an address held
   only in a register at runtime cannot be excluded by static analysis. The
   census rests on the BL census + the pointer scan + the `0xE8C8` caller
   census, which together cover every statically discoverable DAC-write path.

## §6. Disagreements with the prior §5 census (DS03_DAC_PINS_AND_BOOT_SEQUENCE.md §5; same numbers in worker-e-pins.md §4)

The prior total (**60 `BL → 0xD258` sites**) is confirmed exactly. But its
per-register breakdown is short by 5 sites — it sums to 53 (+ 2 loop sites =
55), not 60. Three corrections:

1. **Reg 0x2D has 6 sites, not 3.** Prior: "0x27/0x2D (3+3)". Actual: 0x27 ×3,
   0x2D ×6. The three missing sites are the **second** write of each 0x2D value
   (`0xC5B8`, `0xC666`, `0xC708`) — each 0x2D value is written twice in a row
   with identical r0/r1 (verified in both Capstone and objdump: r0 reloaded
   from the stack slot holding 0x2D, r1 reloaded from the stack slot holding
   the value). The 0x27 writes are *not* doubled — only the 0x2D ones are.
   Consequence for the GPIO conclusion: none (all six are still 9038-only),
   but any future per-register count that says "0x2D ×3" is wrong.
2. **Reg 0x00 has 3 sites, not 2.** Prior: "0x00 (2 sites: `0xACD2`, `0xB444`
   = `0x80` then `0x02`)". Actual: `0xACD2` (reg 0 = `table[0]` with bit 6
   set/cleared, in rate-config fn `0xABA0`), `0xB444` (reg 0 = 0x80),
   **`0xB454` (reg 0 = 0x02)** — the second half of the reset pair. The prior
   text conflated `0xB444`/`0xB454` (the 0x80-then-0x02 pair, both in detect)
   with `0xACD2` (a different write in a different function). Both tools list
   a `BL → 0xD258` at `0xB454`, with r0 reloaded from `[sp,#0xC]` (= 0, stored
   at `0xB43E–0xB440`) and r1 = 2. (Outside the 0x25–0x2F scope, but it is a
   real miss in the census this report corrects.)
3. **Reg 0x51 has 1 site (`0xBA32`), omitted from the prior grouping.**
   Prior: "0x4C–0x50 (1 each)". Actual: 0x4C, 0x4D, 0x4E, 0x4F, 0x50 **and
   0x51** (1 each) — the 0x51 write at `0xBA32` (`movs r0, #0x51`, volume
   helper `0xB880`, ch-2 group) was dropped from the prior table.
   1 (reg 0) + 3 (reg 0x2D) + 1 (reg 0x51) = the 5 missing sites. My recount
   (Appendix A) sums to 60.

Also refined (not a disagreement, a completion): prior U-F10 ("`0xC520` arg-1
branch not traced") is **resolved** — the full arg dispatch is decoded in §1
(arg 0 → block A, arg 1 → block B, other → block C; sole caller passes 2, so
only block C runs: 0x27 low-2 → 3, 0x2D bit 0 → 1). The prior shorthand
"filter-select: reg 0x27 bits 1:0 → 3, reg 0x2D bit 0 → 1" describes block C
only, which is the only block that executes — it remains correct as a
description of what runs.

No other disagreement: the prior claims that matter for GPIO — "never written:
0x25, 0x26, 0x28, 0x29, 0x2B, 0x2C, 0x2E/0x2F, 0x22", "0x27/0x2D 9038-only",
"0x2A 9018-only", "no DAC GPIO ever configured on the 9039 path" — are all
confirmed.

## §7. When it runs, on the 9039 path (summary)

| Phase | 0x25–0x2F writes on 9039 path |
|---|---|
| Boot / board init | None (no DAC I2C traffic at all before detect) |
| Detect (`0xB040`), per-DAC phase | None — 9039 block writes only regs 0x00 (×2), 0x3B (conditional); PRO-only 0x3A. The 0x27/0x2D/0x2A writes are in the 9038/9018 blocks, skipped by the ID gates |
| Volume init (`0xFCC0–0xFD44`) | None — regs 0x56, 0x4A/0x4C/0x4E/0x50, 0x4B/0x4D/0x4F/0x51 only |
| Stream start / sample-rate change (`0xABA0`) | None — regs 0x39, 0x00, 0x01, 0x3A, 0x0A, 0x0B, 0x02 only |
| UI volume/mute events | None — same `0xB5C8`/`0xB880` helpers as volume init |
| Any other runtime path | None — no other function writes DAC registers (Appendix A covers all 60 sites) |

## Appendix A — Full 60-site `BL → 0xD258` classification

Reg (r0) recovered at every site; enclosing fn = nearest preceding
`push {…, lr}`; DAC block = the ID gate guarding the site (or "shared" where
noted). Values are given where directly verified in the disassembly window;
otherwise "table-derived" (value computed from the RAM cache — see prior §6.5
for the full per-function value derivations, which this census did not
re-derive except for the GPIO rows in §1).

| Site | Reg | Enclosing fn | DAC-ID block | When |
|---|---|---|---|---|
| `0xAC08` | 0x39 | `0xABA0` (rate config) | 9039/90391 | Runtime sample-rate change; value 0xC0 PCM / 0x42 DSD |
| `0xACD2` | 0x00 | `0xABA0` | 9039/90391 | Runtime; `table[0]` with bit 6 set/cleared |
| `0xAD68` | 0x01 | `0xABA0` | 9039/90391 | Runtime; table-derived |
| `0xADB8` | 0x3A | `0xABA0` | 9039/90391 | Runtime; table-derived (fresh reg-0x3A read at `0xAD9E`, bit 6 set) |
| `0xADF2` | 0x01 | `0xABA0` | Shared — also reachable from the non-9039 entry at `0xADC2` | Runtime; value 0x80 / 0x83 by rate |
| `0xAE76` | 0x0A | `0xABA0` | Shared (see above) | Runtime; table-derived |
| `0xAEBC` | 0x0A | `0xABA0` | Shared | Runtime; table-derived |
| `0xAF38` | 0x0B | `0xABA0` | Shared | Runtime; table-derived |
| `0xAF9E` | 0x02 | `0xABA0` | Shared | Runtime; table-derived |
| `0xB018` | 0x02 | `0xABA0` | Shared | Runtime; table-derived |
| `0xB28C` | loop 1–0x21 | `0xB040` (detect) | 9118 | Detect; flash table `0x19764`, 5 ms/write |
| `0xB2F8` | loop 1–0x21 | `0xB040` (detect) | 9218 | Detect; flash table `0x19786`, 5 ms/write |
| `0xB37E` | 0x07 | `0xB040` (detect) | 9018 | Detect; table-derived (`table[7]` = 0xA0 patched) |
| `0xB388` | 0x01 | `0xB040` (detect) | 9018 | Detect; `table[1]` = 0x84 patched |
| `0xB392` | 0x05 | `0xB040` (detect) | 9018 | Detect; `table[5]` \| 0x80 |
| `0xB39C` | 0x0D | `0xB040` (detect) | 9018 | Detect; `table[0xD]` = 0 patched |
| `0xB3A6` | 0x0E | `0xB040` (detect) | 9018 | Detect; `table[0xE]` = 0x6A patched |
| `0xB3B2` | **0x2A** | `0xB040` (detect) | 9018 | Detect; **0x60** — §1 #10 |
| `0xB444` | 0x00 | `0xB040` (detect) | 9039/90391 | Detect; **0x80** |
| `0xB454` | 0x00 | `0xB040` (detect) | 9039/90391 | Detect; **0x02** (10 ms after #0xB444) — §6 correction 2 |
| `0xB4BA` | 0x3B | `0xB040` (detect) | 9039/90391 | Detect; `(table[0x3B] & 0xF0) + 1`, only if low nibble != 1 |
| `0xB4F2` | 0x3A | `0xB040` (detect) | 90391 (PRO) only | Detect; `table[0x3A] \| 0x40` |
| `0xB538` | 0x07 | `0xB040` (detect) | 9028 | Detect; `table[7]` = 0x80 patched |
| `0xB542` | 0x01 | `0xB040` (detect) | 9028 | Detect; `table[1]` = 0x84 patched |
| `0xB54C` | 0x08 | `0xB040` (detect) | 9028 | Detect; `table[8]` = 0x8F patched |
| `0xB556` | 0x05 | `0xB040` (detect) | 9028 | Detect; `table[5]` \| 0x80 |
| `0xB560` | 0x0D | `0xB040` (detect) | 9028 | Detect; `table[0xD]` = 0 patched |
| `0xB56A` | 0x0E | `0xB040` (detect) | 9028 | Detect; `table[0xE]` = 0x6A patched |
| `0xB598` | 0x0E | `0xB040` (detect) | 9038 | Detect; `table[0xE] \| 0x80` |
| `0xB680` | 0x07 | `0xB5C8` (mute helper) | 9028 / 9018 | Runtime mute/unmute; table-derived |
| `0xB71C` | 0x07 | `0xB5C8` (mute helper) | 9038 / 9118 / 9218 | Runtime mute/unmute; table-derived |
| `0xB7B6` | 0x56 | `0xB5C8` (mute helper) | 9039 | Volume init + runtime mute/unmute; table-derived |
| `0xB854` | 0x56 | `0xB5C8` (mute helper) | 90391 (PRO) | Runtime mute/unmute; table-derived |
| `0xB998` | 0x4A | `0xB880` (volume helper) | 9039 | Volume init + runtime volume; table-derived |
| `0xB9A6` | 0x4C | `0xB880` | 9039 | As above |
| `0xB9B4` | 0x4E | `0xB880` | 9039 | As above |
| `0xB9C2` | 0x50 | `0xB880` | 9039 | As above |
| `0xBA08` | 0x4B | `0xB880` | 9039 | As above |
| `0xBA16` | 0x4D | `0xB880` | 9039 | As above |
| `0xBA24` | 0x4F | `0xB880` | 9039 | As above |
| `0xBA32` | 0x51 | `0xB880` | 9039 | As above — §6 correction 3 |
| `0xBA92` | 0x4A | `0xB880` | 90391 (PRO) | Volume; table-derived (PRO writes base regs only) |
| `0xBAD8` | 0x4B | `0xB880` | 90391 (PRO) | Volume; table-derived |
| `0xBB1E` | 0x0F | `0xB880` | Non-9039/90391 IDs | Volume; table-derived |
| `0xBB60` | 0x10 | `0xB880` | Non-9039/90391 IDs | Volume; table-derived |
| `0xBBD6` | 0x0B | `0xBB80` (slot helper) | 9028 | Runtime; table-derived |
| `0xBC66` | 0x02 | `0xBB80` | 9038 / 9218 / 9118 | Runtime; table-derived |
| `0xBCF2` | 0x40 | `0xBB80` | 90391 (PRO) | Runtime; 0x21 or 0x00 by arg |
| `0xBCFE` | 0x41 | `0xBB80` | 90391 (PRO) | Runtime; 0x00 or 0x21 by arg |
| `0xBD48` | 0x07 | `0xBD10` (filter helper) | 9038 | Runtime; table-derived |
| `0xBDA2` | 0x58 | `0xBD10` | 9039 / 90391 | Runtime; table-derived |
| `0xC564` | **0x27** | `0xC520` | 9038 | Detect; §1 #1 — block A, unreachable |
| `0xC5AE` | **0x2D** | `0xC520` | 9038 | Detect; §1 #2 — block A, unreachable |
| `0xC5B8` | **0x2D** | `0xC520` | 9038 | Detect; §1 #3 — block A, unreachable (duplicate write) |
| `0xC612` | **0x27** | `0xC520` | 9038 | Detect; §1 #4 — block B, unreachable |
| `0xC65C` | **0x2D** | `0xC520` | 9038 | Detect; §1 #5 — block B, unreachable |
| `0xC666` | **0x2D** | `0xC520` | 9038 | Detect; §1 #6 — block B, unreachable (duplicate write) |
| `0xC6B4` | **0x27** | `0xC520` | 9038 | Detect; §1 #7 — block C, reachable (arg = 2) |
| `0xC6FE` | **0x2D** | `0xC520` | 9038 | Detect; §1 #8 — block C, reachable |
| `0xC708` | **0x2D** | `0xC520` | 9038 | Detect; §1 #9 — block C, reachable (duplicate write) |

Recount by register (sums to 60): 0x00 ×3, 0x01 ×4, 0x02 ×3, 0x05 ×2,
0x07 ×5, 0x08 ×1, 0x0A ×2, 0x0B ×2, 0x0D ×2, 0x0E ×3, 0x0F ×1, 0x10 ×1,
0x27 ×3, 0x2A ×1, 0x2D ×6, 0x39 ×1, 0x3A ×2, 0x3B ×1, 0x40 ×1, 0x41 ×1,
0x4A ×2, 0x4B ×2, 0x4C ×1, 0x4D ×1, 0x4E ×1, 0x4F ×1, 0x50 ×1, 0x51 ×1,
0x56 ×2, 0x58 ×1, loops ×2 = **60**. No r0 in 0x25–0x2F appears anywhere else.

## Appendix B — Read side (`BL → 0xD238`: 6 sites, both tools agree)

| Site | Reg read | Enclosing fn | Purpose |
|---|---|---|---|
| `0xAD9E` | 0x3A | `0xABA0` | Fresh read before patching bit 6 (rate config) |
| `0xB08C` | 0x40 | `0xB040` (detect) | First DAC read — chip ID byte |
| `0xB1BA` | 0xE1 | `0xB040` (detect) | Second ID read (0x50/0x52 → 9039; 0x63 → 90391) |
| `0xB33E` | loop 0–0x2A | `0xB040` (detect) | 9018 readback into cache |
| `0xB3FC` | loop 0–0x2D | `0xB040` (detect) | 9028/9038 readback into cache (includes 0x2D) |
| `0xB47A` | loop 0–0x7F | `0xB040` (detect) | 9039/90391 readback into cache (includes 0x27 and 0x2D, never consumed) |

Reg 0x2D is never read as a standalone GPIO status on any path. Reg 0x2D is
never read at all on the 9039 path except as one byte of the 128-reg readback.

## Sources

- `~/workspace/kh-fw/DS03_FIRMWARE.BIN` (stock V9.76E).
- `~/workspace/ds03-dac-power/DS03_DAC_PINS_AND_BOOT_SEQUENCE.md` §5, §6.5
  (prior 60-site census — verified against, corrected in §6).
- `~/workspace/ds03-dac-power/worker-e-pins.md` §4 (same census numbers).
- `~/workspace/ds03-gain/scan_gpio.py` (read first; it scans GPIO DR_SET/CLEAR
  addresses on the RT1052 side, not DAC registers — no overlap with this
  census; nothing in it was reused except the Capstone venv path).
- Tools: Capstone 5.0.7 (`~/workspace/f-audio-pkf/analysis/venv`) +
  arm-none-eabi-objdump 13.2 (cross-check); scratch disassemblies in `/tmp`
  (`ds03_full_dis.txt`, `ds03_objdump.txt`, `bl_census.txt`).
