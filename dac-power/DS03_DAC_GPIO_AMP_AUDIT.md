# DS03 DAC GPIO → Amp Audit — stock V9.76E, ES9039Q2M map v0.1.3

**Scope:** read-only disassembly audit. No DAC register written, nothing flashed, no firmware or code changed.
**Binary:** `~/workspace/kh-fw/DS03_FIRMWARE.BIN` (stock V9.76E, 122,880 B, load base 0; file offset = address).
**Datasheet authority:** ESS ES9039Q2M v0.1.3 (read live from Mouser during this audit). No C2M, ES9028 or ES9038 map used.
**Workers:** A census (`worker-g-gpio-census.md`), B 0xC520 (`worker-h-c520.md`), C mapping + corrections (`worker-i-gpio-amp-map.md`).
**Method note:** `~/workspace/ds03-gain/dis_ds03.txt` is **not** a disassembly — it is a 139-byte failed-objdump error line. All three workers re-disassembled from the binary (Capstone 5.0.7; Worker A cross-checked with arm-none-eabi-objdump 13.2 — both tools agree on every count and site below).

## 1. Headline verdicts

1. **What drives the amps: no DAC GPIO drives anything.** On the 9039 path the firmware writes nothing to DAC regs 0x25–0x2F, so all eight DAC GPIOs sit at reset defaults (GPIO1 automute-out, GPIO2 lock-out, both driven; GPIO3–7 HiZ; GPIO8 calibration resistor). The only amp drivers in firmware are RT1052 lines: **GPIO1_IO30** (HIGH only while a channel is active — best-fit shared AMP_PDB) and **GPIO2_IO28/29** (LOW once at boot, never changed — best-fit shared BIAS_CTRL1/2). Wiring is bench-only (continuity W1–W3).
2. **Bias mode: Low Power (−98 dB)** at init if the GPIO2 lines are the bias lines — and it never changes. There is no mode-change path anywhere; "Best Performance" has no driver on the 9039 path.
3. **0xC520's real target:** a 9038-only filter-select helper. It patches DAC reg **0x27** (GPIO5/6 config, low 2 bits only) and DAC reg **0x2D** (GPIO1 readback-enable, bit 0 only) via the real I2C write helper 0xD258 — the 0x2D write issued twice per call. It never runs on the DS03: sole caller `0xB59E` sits inside the ID == 0x9038 block, and the DS03 identifies as 0x9039.
4. **0x2A = 0x60 meaning:** confirmed as a real hardcoded patch (`0xB376`) and write (`0xB3B2`) — but **9018-only**, and under v0.1.3 it only enables the **GPIO7 and GPIO6 input buffers**. It is not an amp enable on any DAC.
5. **0x2D is NOT read-only** (correction to the task brief's shorthand — see §6 and the disagreement note in §9): per v0.1.3 Register Overview p. 50, regs 0x00–0x8E are read/write; only 0xE0–0xFB are read-only. 0x2D is a writable readback-enable config. The genuinely read-only live-level register is **0xF0**, which firmware never reads.

## 2. Census — every stock write to DAC regs 0x25–0x2F (10 sites, all via 0xD258)

Whole-image `BL → 0xD258` census = **60 sites** (both tools agree). Only ten have r0 in 0x25–0x2F. All values except 0x2A are **readback-patched** (computed from the RAM cache byte `table[reg]`, populated by the per-DAC readback loop just before), so the exact byte on the wire depends on what the live chip returned at detect time; the formulas are VERIFIED, the resulting byte is INFERRED conditional on the readback.

| # | Reg | Exact value (as written) | Call site | Enclosing fn | DAC block | When | Reachable? |
|---|---|---|---|---|---|---|---|
| 1 | 0x27 | `(table[0x27] & 0xFC) \| 1` — low 2 bits → 01; on reset-default readback (0x00) = **0x01** | `0xC564` | `0xC520` (arg-0 block) | 9038-only | Detect, per-DAC phase | NO — no caller passes 0 |
| 2 | 0x2D | `table[0x2D] & 0xFE` — bit 0 → 0; only if bit 0 of readback == 1 | `0xC5AE` | `0xC520` (arg-0 block) | 9038-only | Detect | NO — arg-0 block |
| 3 | 0x2D | Identical second write of #2 (r0/r1 reloaded from stack; no intervening change) | `0xC5B8` | `0xC520` (arg-0 block) | 9038-only | Detect | NO — arg-0 block |
| 4 | 0x27 | `(table[0x27] & 0xFC) \| 1` — same formula as #1; only if `(table[0x27] & 3) != 1` | `0xC612` | `0xC520` (arg-1 block) | 9038-only | Detect | NO — no caller passes 1 |
| 5 | 0x2D | `table[0x2D] \| 1` — bit 0 → 1; only if bit 0 of readback == 0 | `0xC65C` | `0xC520` (arg-1 block) | 9038-only | Detect | NO — arg-1 block |
| 6 | 0x2D | Identical second write of #5 | `0xC666` | `0xC520` (arg-1 block) | 9038-only | Detect | NO — arg-1 block |
| 7 | 0x27 | `table[0x27] \| 3` — low 2 bits → 11; only if `(table[0x27] & 3) != 3`; on reset-default readback = **0x03** | `0xC6B4` | `0xC520` (else block, arg == 2) | 9038-only | Detect, after reg-0x0E write at `0xB598` | **YES — the only reachable 0x27 site** |
| 8 | 0x2D | `table[0x2D] \| 1` — bit 0 → 1; only if bit 0 of readback == 0 | `0xC6FE` | `0xC520` (else block) | 9038-only | Detect | **YES — reachable** |
| 9 | 0x2D | Identical second write of #8 | `0xC708` | `0xC520` (else block) | 9038-only | Detect | **YES — reachable** |
| 10 | 0x2A | **0x60 exactly** — constant; patch `movs r1, #0x60; strb [r0, #0x2A]` at `0xB376`, loaded back at `0xB3AC` | `0xB3B2` | `0xB040` detect, inline | 9018-only | Detect, last of six 9018 writes (0x07, 0x01, 0x05, 0x0D, 0x0E, 0x2A) | **YES — reachable on a 9018, never on the DS03's 9039** |

**Never written on the 9039 path — all eleven registers 0x25–0x2F.** Regs 0x25, 0x26, 0x28, 0x29, 0x2B, 0x2C, 0x2E, 0x2F are never written on **any** DAC path in the image. How this was established: every one of the 60 `BL → 0xD258` sites had its r0 recovered; the only other loops (9118 at `0xB28C`, 9218 at `0xB2F8`) iterate regs 1–0x21 and cannot reach 0x25+; every function that runs on the 9039 path was checked for its register set (detect 9039 block `0xB412–0xB4F8`: regs 0x00 ×2, 0x3B, PRO-only 0x3A; rate-config `0xABA0`: 0x39, 0x00, 0x01, 0x3A, 0x0A, 0x0B, 0x02; mute `0xB5C8`: 0x56; volume `0xB880`: 0x4A/0x4B groups + 0x51; filter `0xBD10`: 0x58 on 9039). No non-`0xD258` DAC-write path exists for fixed registers: the only other raw-write callers are the OLED writer (`0x8D9E`, bus 1/slave 0x3C) and the debug-console generic write (`0xCEB4`, register from UART input, reachability UNVERIFIED — no caller, no pointer word).

## 3. Function 0xC520 — disassembly summary

**Span:** `0xC520–0xC72A` (`push {r7, lr}` … `pop {r7, pc}` at `0xC728`). One argument in r0, saved as a byte at `[sp, #0x17]`.

**Dispatch (VERIFIED, fully decoded — resolves prior U-F10):** not a 3-way switch. `arg == 0` → block A (`0xC532`); `arg == 1` → block B (`0xC5E0`); **any other value** → else block (`0xC684`). The real call passes 2, so only the else block ever executes.

**What each block does** (each reads the RAM cache at `0x2000032E` as its source, writes via `0xD258`, and updates the cache only if the write returns 0):

| Block | Reg 0x27 (GPIO5/6 cfg) | Reg 0x2D (GPIO readback-en) |
|---|---|---|
| A (arg 0) | low 2 bits → `01`, once (`0xC564`); skipped if already `01` | bit 0 → 0, **twice** (`0xC5AE` + `0xC5B8`); skipped if bit 0 already 0 |
| B (arg 1) | low 2 bits → `01`, once (`0xC612`); skipped if already `01` | bit 0 → 1, **twice** (`0xC65C` + `0xC666`); skipped if bit 0 already 1 |
| C (else; real call) | low 2 bits → `11`, once (`0xC6B4`); skipped if already `11` | bit 0 → 1, **twice** (`0xC6FE` + `0xC708`); skipped if bit 0 already 1 |

**Key facts:**
- **No DAC register is ever READ by 0xC520** (zero `BL → 0xD238`). The only "reads" are RAM-cache loads (`cache[0x27]` at `0x20000355`, `cache[0x2D]` at `0x2000035B`).
- **No write to 0x2E/0x2F** anywhere in 0xC520 or anywhere else in the image.
- **No cache/register addressing confusion:** cache offsets and DAC registers are used distinctly (`ldrb [r0, #0x27]` with r0 = cache base reads RAM; `movs r0, #0x27; bl 0xD258` writes the DAC register). The old claim's register numbers are the real r0 immediates.
- **0x2D is written twice per call** (first call's return discarded; only the second call's return gates the cache update). Why it is doubled is not visible in the disassembly (UNVERIFIED — looks like a duplicated statement in the original source).
- **Latent gate flaw (VERIFIED logic, latent at the real call site):** `0xD258` returns 0 with zero bus traffic when the `0xF6F8` gate blocks the write (reg 0 gated on IO27, all other regs on IO28), so 0xC520 would update the cache as if a blocked write had landed. At the real call site IO28 is HIGH, so it does not bite there.

**Helpers:** `0xD258` (write: gate `0xF6F8` first, then I2C write via `0xE8C8`, bus 3/slave 0x90; sole `BL → 0xF6F8` site is `0xD264`); `0xD238` (read: bus 3/slave 0x90, no gate — not called by 0xC520).

## 4. GPIO → amp mapping, with levels

### 4.1 The v0.1.3 mechanism — there is no GPIO output-data register

On this chip the **only** way firmware can drive a DAC GPIO pin to a level is its 4-bit config nibble: **1 = drive LOW, 2 = drive HIGH**. Reg 0x29 only enables/tristates the driver; 0x2A only enables the input buffer; 0x2D only enables readback; 0x2E/0x2F only choose AND/OR/per-channel combination for status-flag outputs — they carry no pin levels. Any "firmware sets amp bias by writing register X" claim must show a write to a **config nibble** (0x25–0x28) with value 1 or 2. On the 9039 path no such write exists.

### 4.2 Per-pin state on the 9039 path (all = v0.1.3 reset defaults; firmware never changes them)

Reset values (v0.1.3 Reg 37–47): 0x25 = **0x7D**, 0x26 = **0x00**, 0x27 = **0x00**, 0x28 = **0x00**, 0x29 = **0x03**, 0x2A = **0x00 or 0x58 (ambiguous — §8, W7)**, 0x2B = **0x00**, 0x2C = **0x00**, 0x2D = **0x00**, 0x2E/0x2F = **0x0007**. Nibble order (low nibble = odd pin) is VERIFIED from the v0.1.3 map table itself (`GPIO2_CFG GPIO1_CFG`, etc.) — the disassembly alone cannot verify it (no code touches these regs on the 9039 path), but the datasheet settles it.

| DAC pin | GPIO | Config (reset) | OE (0x29) | Final level / function — VERIFIED |
|---|---|---|---|---|
| 21 | GPIO1 | 13 = automute status | bit 0 = 1 (driven) | **Automute-status output, driven.** Level = live automute flag. Firmware never reads it. |
| 22 | GPIO2 | 7 = lock status | bit 1 = 1 (driven) | **Lock-status (SRC lock) output, driven.** Level = src_locked flag (0 in synchronous mode). Firmware never reads it. |
| 23 | GPIO3 | 0 = shutdown | bit 2 = 0 | **HiZ / analog shutdown.** |
| 24 | GPIO4 | 0 = shutdown | bit 3 = 0 | **HiZ / analog shutdown.** (S/PDIF input only in HW modes 16–18; stock is SW/I2C mode.) |
| 25 | GPIO5 | 0 = shutdown | bit 4 = 0 | **HiZ / analog shutdown.** (DoP-enable only in HW mode; never enabled.) |
| 26 | GPIO6 | 0 = shutdown | bit 5 = 0 | **HiZ / analog shutdown.** (FIR-filter-select is a HW-mode function; stock selects filter by reg 0x58.) |
| 27 | GPIO7 | 0 = shutdown | bit 6 = 0 | **HiZ / analog shutdown.** ("Connect to Ground" applies in HW mode only.) |
| 28 | GPIO8 | 0 = shutdown | bit 7 = 0 | **Calibration resistor** (reg 0x22 bit 6 CAL_RES_ENB default 0 = resistor enabled; reg 0x22 never written). |

The 9039 path does read regs 0x25–0x2F once each as part of the 128-register readback loop (`0xB45E–0xB486`, `BL → 0xD238` at `0xB47A`), so the chip's live reset values land in the RAM cache — but no code on the 9039 path ever consults `table[0x25]`–`table[0x2F]` (the only readers of `table[0x27]`/`table[0x2D]` are inside 0xC520 itself).

### 4.3 Which DAC GPIO drives the ES9603Q pins?

| ES9603Q pin | Function | DAC GPIO driver? | Verdict |
|---|---|---|---|
| 23 (×2 chips) | AMP_PDB, active-low power-down (HIGH = amp on) | None — no DAC GPIO is ever configured as Output 0/1 on the 9039 path | **No DAC GPIO drives PDB.** Best-fit driver: RT1052 **GPIO1_IO30** (below). |
| 27 (×2) | BIAS_CTRL1 | None — same | **No DAC GPIO drives BIAS_CTRL1.** Best-fit driver: RT1052 **GPIO2_IO28** (below). |
| 28 (×2) | BIAS_CTRL2 | None — same | **No DAC GPIO drives BIAS_CTRL2.** Best-fit driver: RT1052 **GPIO2_IO29** (below). |
| 25 (×2) | FSYNC (~120 kHz charge-pump sync) | None — and no DAC register is FSYNC at all | **No firmware driver.** The two chips' FSYNC pins must be tied together on the PCB (hardware), or one/both free-run. Disassembly cannot speak to it. |

### 4.4 What DOES drive the amps (RT1052 GPIOs — complete output census, re-verified)

| RT1052 line | Helper / polarity | Behaviour — VERIFIED |
|---|---|---|
| GPIO1_IO30 (AD_B1_14) | `0xC4D8`, inverted (level 1 → LOW, 0 → HIGH); 10 call sites | LOW at board init (`0xF69E`), detect (`0xB048`), after detect (`0xFCBC`), re-init/rate-change/update; **HIGH only in main event 11** (`0x1020E`, level 0), LOW again when the last channel stops (`0x10236`). **Dynamic, HIGH only while ≥1 audio channel is active.** INFERRED: shared AMP_PDB for both chips — the only line with the shape of an amp on/off control, and PDB is the only amp input that needs dynamic control. |
| GPIO2_IO28 (B1_12) | `0xAA10` sel 0, straight; mask 0x10000000 | LOW at board init (`0xF6B6`, level 0). **Set once, never changed** — `BL → 0xAA10` = exactly 2 sites (`0xF6B6`, `0xF6BE`), both board init. |
| GPIO2_IO29 (B1_13) | `0xAA10` sel 1, straight; mask 0x20000000 | LOW at board init (`0xF6BE`, level 0). **Set once, never changed.** |
| GPIO1_IO27 / IO28 | `0xBF80`, inverted | DAC enable sequence only (detect `0xB04E–0xB076`), never after. DAC-side (CHIP_EN / rail candidate), not amp. |

**Wiring disclaimer (stated plainly):** disassembly shows what each line is *driven to*; it **cannot** prove a DAC GPIO pin or an RT1052 pad is physically wired to an ES9603Q pin. Only continuity on the board settles wiring — DAC GPIO1–8 → anywhere/NC, AD_B1_14 → amp pin 23, B1_12/B1_13 → amp pins 27/28. The firmware facts constrain the possibilities (a DAC GPIO cannot drive an amp pin it was never configured to drive), but the positive wiring claims remain inference until the meter says so.

## 5. Bias mode

**At init:** GPIO2_IO28 = LOW, GPIO2_IO29 = LOW (board init, `0xF6B6`/`0xF6BE`, straight polarity, level 0). **If** these are the shared BIAS_CTRL1 / BIAS_CTRL2 lines, then per the ES9603Q table (CTRL1 Low / CTRL2 Low) the bias is **Low Power (−98 dB)**, 63 µA quiescent per chip.

**Later — does stock ever change the bias? No.** Three independent checks:
1. **GPIO2 lines:** `BL → 0xAA10` = exactly 2 sites, both board init. No other writer to GPIO2 DR_SET/DR_CLEAR/GDIR exists anywhere in the image.
2. **DAC-GPIO path:** the 9039 path never writes 0x25–0x2F (§2), and 0xC520 — the only function touching 0x27/0x2D — is unreachable on the 9039 path (§3, §7). No mode-change, stream-start, or UI path touches any bias candidate. (The UI "gain" setting only changes DAC digital volume via `0xB880` → regs 0x4A/0x4B; it never touches a GPIO.)
3. **"Best Performance" has no driver anywhere on the 9039 path.** It would require BIAS_CTRL1 = HIGH **and** BIAS_CTRL2 = HIGH. No candidate line ever goes HIGH: GPIO2_IO28/29 are LOW for the entire run; the DAC GPIOs are unconfigured (GPIO5/6 HiZ); IO30 is the PDB candidate, not a bias line.

**So: bias is static from boot, whatever it is.** If the GPIO2 lines are the bias lines it is Low Power forever; if they are not, the bias is fixed by PCB strapping (pull-up/down on the ES9603Q pins) and the firmware never touches it at all. Either way, stock firmware does not — and cannot — select "best performance" on the DS03.

## 6. Corrections to the old claims (DS03_MCLK_AMP_VERDICT.md)

### (a) "Amp bias is set through DAC regs 0x27 and 0x2D via function 0xC520" + mode table + "sole caller at 0xB59E passing mode 2 (best performance)"

**OLD CLAIM → CORRECTED READING: the code facts are right; the interpretation is wrong on three independent grounds.**

Confirmed (re-disassembled by all three workers): 0xC520(r0) has three branches — mode 0: `table[0x27] = (table[0x27] & 0xFC) | 1`, write DAC reg 0x27 once (`0xC564`); `table[0x2D] &= ~1`, write reg 0x2D twice (`0xC5AE`, `0xC5B8`). Mode 1: same 0x27 patch (`| 1`, `0xC612`); `table[0x2D] |= 1`, write reg 0x2D twice (`0xC65C`, `0xC666`). Else-branch (any r0 ∉ {0,1}): `table[0x27] |= 3` (`ORR #3` at `0xC6A6`), write reg 0x27 once (`0xC6B4`); `table[0x2D] |= 1`, write reg 0x2D twice (`0xC6FE`, `0xC708`). Sole caller: `0xB59C: movs r0, #2; 0xB59E: bl 0xC520` — `BL → 0xC520` census = **1 site**, zero `0xC520`/`0xC521` literals in the image. The "sole caller, mode 2" facts are **CORRECT**.

Wrong — three independent failures, any one of which kills the claim:
1. **Wrong DAC.** The caller at `0xB59E` sits inside the **9038-gated block** (`0xB570–0xB5A4`; gate `0xB57A–0xB580`: ID == 0x9038). The DS03's DAC identifies as **0x9039** (reg 0xE1 == 0x50/0x52), and the 9039 path never executes `0xB59E`. 0xC520 is dead code on the DS03.
2. **Wrong register semantics.** Under v0.1.3, **0x27 is GPIO5/6 config** — its low two bits are the low two bits of **GPIO5's 4-bit config field**, not a bias field. With the reset default 0x27 = 0x00, mode 0/1 would set GPIO5 config to **1 = Output 0 (drive LOW)** and mode 2 to **3 = CLKEN_1FS clock output** — conditional on the readback's upper bits (the code preserves bits 2–7 from the live chip). There is no bias encoding in 0x27[1:0]. And **0x2D is the GPIO-readback-enable config** (bit 0 = allow readback of GPIO1_I) — writing bit 0 = 1 enables a readback nobody ever performs (0xF0 is never read); it sets no level, drives no pin, and has nothing to do with bias.
3. **Wrong function.** 0xC520 is the per-DAC **filter-select** helper for the 9038 family, not an amp-bias function — consistent with what it touches: a GPIO config nibble (GPIO5, whose HW-mode neighbour GPIO6 is the FIR filter-select pin) and a readback-enable bit. The "low / normal / best performance" table was matched to it from outside the disassembly; nothing in the function, its caller, or the registers it touches encodes an ES9603Q bias mode.

Two further corrections to the old claim's details: the dispatch is `==0 / ==1 / else`, not a 3-case switch (arg 2 takes the else branch; any arg ≠ 0, ≠ 1 would do the same); and reg 0x2D is written **twice** per call, not once (6 `BL → 0xD258` sites for 0x2D, not 3).

**Corrected statement:** 0xC520(mode) patches DAC regs 0x27[1:0] and 0x2D[0] as coded, is called exactly once with mode 2, and only for ID 0x9038. On the DS03 (ID 0x9039) it never runs, and even where it runs it configures DAC GPIO5 + GPIO1 readback — not amp bias. The DS03's amp bias is **not** set through DAC registers at all.

### (b) "Reg 0x2A = 0x60 (amp enable)" — flagged NOT confirmed in that file

**OLD CLAIM → CORRECTED READING: the write is real and the value is now confirmed — but it is 9018-only, and it is not an amp enable.**

- **Verified, with better provenance than the file had:** the 9018 block (gate ID == 0x9018) reads regs 0–0x2A into the table (loop `0xB328–0xB34A`), then patches the table with immediates — `[1]=0x84, [7]=0xA0, [0xF]=0x40, [0x10]=0x40, [5]|=0x80, [0xD]=0, [0xE]=0x6A, [0x2A]=0x60` (`movs r1, #0x60; strb [r0, #0x2A]` at **`0xB374–0xB376`**) — then writes regs 7, 1, 5, 0xD, 0xE, **0x2A** (`movs r0, #0x2a` `0xB3B0`, `bl 0xD258` **`0xB3B2`**). So 0x60 does **not** come from an untraced cache init — it is a hardcoded patch immediate. The file's "NOT confirmed" is resolved: **the value 0x60 is confirmed for the 9018 path.**
- **But it never executes on the DS03:** the 9039 path skips the 9018 block entirely. The 9039 path never writes 0x2A (§2).
- **And under v0.1.3 it is not an amp enable:** 0x2A = GPIO INPUT enable, bit n−1 ↔ GPIO n. **0x60 = bits 6 + 5 = GPIO7_SDB + GPIO6_SDB = enable the GPIO7 and GPIO6 input buffers.** It enables two DAC GPIO inputs on a 9018; it touches no amp, no PDB, no bias line, on any DAC.

### (c) "Reg 0x2A bit 6 = HPSDb, regs 0x27/0x28 = FSYNC" — flagged as C2M, unconfirmed

**OLD CLAIM → CORRECTED READING: all three mappings are wrong under v0.1.3; the C2M import is discarded.**

- **0x2A bit 6 = GPIO7_SDB** (enable GPIO7 input buffer), not HPSDb. There is no HPSDb bit anywhere in the v0.1.3 GPIO registers.
- **0x27 = GPIO5/6 CONFIG** (low nibble GPIO5, high nibble GPIO6), not FSYNC. Its low two bits are GPIO5's config field (§6a).
- **0x28 = GPIO7/8 CONFIG**, not FSYNC.
- **FSYNC is an ES9603Q amp pin (pin 25), not a DAC register.** No DAC register drives it, no firmware line drives it, and the dual-chip charge-pump sync must be a PCB tie between the two amps' pin 25 (or free-running). The nearest clock-output concept in the DAC map is config value 3 (GPIO5: CLKEN_1FS, a 1×FS pulse) — not a 120 kHz charge-pump sync, and never selected on the 9039 path in any case.

### (d) The "GPIO2 IO28/29 withdrawn" note — does the withdrawal still stand?

**OLD CLAIM (MCLK verdict) → CORRECTED READING: the withdrawal does NOT stand. Its premise is gone, and the GPIO2-as-BIAS inference is reinstated to its prior status: plausible, consistent with the firmware, but unproven — continuity decides.**

- The withdrawal rested entirely on (a): "the amp bias is set via DAC regs 0x27/0x2D." §6a shows that premise fails three ways (9038-only, wrong register semantics, filter-select not bias). A withdrawal built on a false premise does not stand as a disproof.
- What the disassembly **does** show about GPIO2_IO28/29 (re-verified by all three workers): set **LOW once at board init** (`0xF6B6`/`0xF6BE`, level 0, straight polarity via `0xAA10`) and **never changed again** (`BL → 0xAA10` = exactly 2 sites, both board init). That is *exactly* the shape of static bias strapping driven from GPIO — set once, never touched — and it is consistent with them being the shared BIAS_CTRL1/2 lines.
- "Consistent with" is not "proven by": the firmware cannot distinguish "shared bias lines held LOW" from "two spare outputs tied LOW" or "straps to two pull-downs". Only continuity (B1_12/B1_13 → ES9603Q pins 27/28, both chips) settles it. But the burden has flipped back: there is now **no firmware evidence against** the GPIO2-as-BIAS reading, and no competing bias driver anywhere in the image (§5).
- **Consequence if the wiring holds:** bias = **Low Power**, not Best Performance (§5) — the withdrawal had the direction of the error backwards: it replaced a (possibly right) Low Power reading with a (certainly wrong) Best Performance one.

### (e) What 0xC520's 0x2D write actually targets (task item 4)

0xC520 genuinely attempts I2C writes to DAC reg **0x2D** via the real write helper (`movs r0, #0x2D; bl 0xD258`, twice per call). There is no cache/register addressing confusion: the RAM cache at `0x2000032E + 0x2D` and DAC register 0x2D are used distinctly and correctly. It does **not** write 0x2E/0x2F (the output-logic registers), which no code writes anywhere. Under v0.1.3, 0x2D is a **writable readback-enable config** (bit 0 = allow readback of GPIO1_I, observed at the genuinely read-only live-level register **0xF0** bit 0) — so the write is legal and will ACK, but its only effect is enabling a readback that no code ever performs. It sets no level, drives no pin, and is not a bias bit. And it only ever executes on a 9038 board, never on the DS03.

## 7. Functions, callers, and timing

| Function | What it writes (0x25–0x2F) | Callers (call-site addresses) | When it runs |
|---|---|---|---|
| `0xC520` (filter-select, 9038-only) | 0x27 ×3 sites, 0x2D ×6 sites (see §2, §3) | **Sole caller: `0xB59E`** (arg 2, `movs r0, #2` at `0xB59C`), inside the ID == 0x9038 detect block (`0xB570–0xB5A4`, gate `0xB57A–0xB580`). No other `BL → 0xC520` in the image; zero `0xC520`/`0xC521` literals (no indirect call). | **Boot, detect, once** — and only on a 9038 board. **Never on the DS03 (9039).** No stream-start, volume, gain, or UI path calls it. |
| `0xB040` (DAC detect/init) | 0x2A = 0x60 once (`0xB3B2`), 9018 block only | Sole caller: `0xFCAC` (MainTask `0xFC80`, after board init `0xF100`, FlexIO2 init `0xD6C0`, I2C init `0xF0E0`) | Boot, once. 9018 block skipped on the DS03. |
| `0xB040` 9039 block (`0xB412–0xB4F8`) | **None in 0x25–0x2F** (regs 0x00 ×2, 0x3B, PRO-only 0x3A) | Same as above | Boot, per-DAC phase, on the DS03. |
| `0xABA0` (rate config) | **None in 0x25–0x2F** (0x39, 0x00, 0x01, 0x3A, 0x0A, 0x0B, 0x02) | Called once from `0x10156` (sample-rate change path) | Stream start / sample-rate change. |
| `0xB5C8` (mute) | **None** (reg 0x56 on 9039) | Volume init + runtime mute events | Volume init, UI mute events. |
| `0xB880` (volume) | **None** (regs 0x4A/0x4B groups + 0x51 on 9039) | Volume init + runtime volume events | Volume init, UI volume events. |
| `0xBD10` (filter) | **None** (reg 0x58 on 9039; reg 0x07 on 9038) | Filter-change path | Runtime filter change. |
| `0xBB80` (slot/input-select) | **None** (regs 0x40/0x41 PRO-only) | Input-select path | Runtime. |

**Boot chain (the only chain that reaches 0xC520):** Reset `0x2414` → main `0x2400` → app `0xF9E0` → MainTask `0xFC80` (`bl 0xF100` board init → `bl 0xD6C0` FlexIO2 → `bl 0xF0E0` I2C init → `bl 0xB040` detect at `0xFCAC`) → detect GPIO sequence → reg 0x40 read (`0xB08C`) → identification → per-DAC blocks, each ID-gated → 9038 gate `0xB570` → `bl 0xC520(2)` at `0xB59E`. **On the DS03 (ID 0x9039) the 9039 block runs and the 9038 gate is skipped (`bne 0xB5A4`).** The event-11 stream-start path only toggles IO30 via `0xC4D8` and posts to the USB queue; it performs no DAC register writes at all.

**Corrections to prior census numbers (all three workers agree):** the prior §5 "0x27/0x2D (3+3)" is **3 + 6** (the double-write of 0x2D was not counted); reg 0x00 has **3** sites, not 2 (`0xACD2`, `0xB444` = 0x80, **`0xB454` = 0x02** — the second half of the reset pair, previously conflated); reg 0x51 has **1** site (`0xBA32`), previously dropped from the 0x4C–0x50 grouping. Prior per-reg table summed to 53 (+ 2 loops = 55), not 60; the recount sums to 60. Prior U-F10 (0xC520 arg dispatch) is resolved (§3). Also corrected: `0xD272`/`0xD244` are **interior addresses** of the write/read helpers, not second helpers (`BL → 0xD272`: 0 sites; `BL → 0xD244`: 0 sites).

## 8. Open unknowns — what would settle each

| # | Question | Why it is still open | What settles it |
|---|---|---|---|
| W1 | Is AD_B1_14 (GPIO1_IO30) wired to ES9603Q pin 23 (AMP_PDB) on both chips? | Firmware drives IO30 HIGH only while streaming; wiring is a PCB fact | Continuity, power off: AD_B1_14 → amp pin 23 (both chips). Scope pin 23 while playing: expect HIGH during playback, LOW when idle/stopped. |
| W2 | Are B1_12/B1_13 (GPIO2_IO28/29) wired to ES9603Q pins 27/28 (BIAS_CTRL1/2), shared across both chips? | Firmware holds them LOW forever; that fits bias straps, spares, or pull-downs equally | Continuity, power off: B1_12 → pin 27, B1_13 → pin 28 (both chips). Meter pins 27/28 on a running unit: expect 0 V both if the hypothesis holds (Low Power). |
| W3 | Are the two ES9603Q FSYNC pins (25) tied together? | No firmware line or DAC register touches FSYNC | Continuity pin 25 ↔ pin 25 across chips; scope for ~120 kHz. |
| W4 | Are DAC GPIO1/2 (pins 21/22) wired anywhere (RT1052 input, LED, test point, NC)? | Firmware never configures or reads them; they sit at reset defaults (automute/lock outputs) | Continuity pins 21/22 → B1_03 (GPIO2_IO19, the one RT1052 input read at `0xD6D0`), B1_11 (GPIO2_IO27), LEDs, test points, NC. Scope during playback: GPIO2 follows lock, GPIO1 follows automute. |
| W5 | Are DAC GPIO3–8 (pins 23–28) wired anywhere? | Reset HiZ/shutdown, never touched | Continuity pins 23–28 → anywhere / NC. Pin 28: check for an external calibration circuit vs open. |
| W6 | Which pad is DAC CHIP_EN (IO27 vs IO28), and what is IO28's load? | Sequence order ranks IO27 first (pins report §4, H1) but cannot prove it | C3 continuity DAC pin 18 → AD_B1_11 vs AD_B1_12 vs 3.3 V; C1 scope rise order; C2 rail voltages vs IO28 edge. |
| W7 | Reg 0x2A reset default: 0x00 or 0x58? | The v0.1.3 text contradicts itself: the Reg 42 Default row reads all 0, but the per-bit descriptions mark the 1'b1 (enable) value as "(default)" for GPIO7_SDB, GPIO5_SDB, GPIO4_SDB (implying 0x58). Changes no verdict: the 9039 path never writes 0x2A and no code reads 0xF0. | Read back DAC reg 0x2A over I2C on a live unit after reset (stock console `i2c_read_byte`, bus 3, slave 0x48, reg 0x2A) — or read `table[0x2A]` in RAM after the 128-readback. |
| W8 | Why is 0x2D written twice per call in 0xC520? | Observed in all three blocks (first return ignored); no second purpose visible in the disassembly | Source-level question only — the original vendor source would say. No firmware consequence on the DS03 (the function never runs). |
| W9 | Does a 9038 ACK-and-ignore or NAK a write to reg 0x2D? | Static analysis cannot settle bus behaviour; moot for the DS03 | Live 9038 board only (the DS03 is not one). No action. |
| W10 | Could a computed `blx` to an undiscovered caller reach 0xC520 or the debug-console generic write (`0xCEB4`)? | Static scans (BL census, literal-word scan, `0xE8C8` caller census) found no second caller and no pointer word; a register-held computed call cannot be excluded by static analysis alone | None needed for the verdict: no evidence for one exists, and the debug-console path writes nothing on its own (register comes from UART input). |

## 9. Worker disagreement — resolved, not smoothed over

**The one disagreement: is DAC reg 0x2D read-only?**

- **Worker B** followed the task brief's shorthand ("0x2D: GPIO read, READ ONLY") and concluded the 0x2D write "has no defined effect."
- **Worker C** read the v0.1.3 datasheet live (Register Overview p. 50; Reg 37–47 pp. 60–67) and found the brief's shorthand wrong: **regs 0x00–0x8E are read/write; only 0xE0–0xFB are read-only.** 0x2D (45) is inside the R/W range. The genuinely read-only live-level register is **0xF0** (Reg 240, p. 52), which firmware never reads.

**Resolution: Worker C's reading is adopted.** It is grounded in the datasheet text itself (page-cited), while Worker B's rested on the brief's shorthand. The consequence is narrow but real: 0xC520's 0x2D write is a **legal** I2C write to a writable readback-enable config register (it will ACK), not a write to a read-only register. What does **not** change: the write sets no level, drives no pin, and has nothing to do with amp bias — all three workers agree on that, and it is what kills the old claim. The task's item 4 presupposition ("0x2D is read only here") is itself corrected by this finding.

**No other worker disagreement.** All three independently agree on: the 60-site `BL → 0xD258` census and its recount; the 10 sites in 0x25–0x2F and their DAC blocks; 0xC520's sole caller, arg dispatch, and 9038-only reachability; the 0x2A = 0x60 value, patch site, and 9018-only scope; the reset-default per-pin states; and the RT1052 GPIO census (IO30 dynamic, GPIO2 set-once-LOW).

## Sources

- `~/workspace/kh-fw/DS03_FIRMWARE.BIN` (stock V9.76E).
- ESS ES9039Q2M Datasheet v0.1.3 (Mouser PDF, read live 2026-11-22): Register Overview p. 50; Register Map p. 51; Reg 37–47 pp. 60–67; GPIO Configuration Table 8 p. 18; GPIO Pin Descriptions Table 9 p. 20; 32-QFN Pin Descriptions p. 8; Reg 240 (0xF0) GPIO READ p. 52.
- Worker reports: `~/workspace/ds03-dac-power/worker-g-gpio-census.md`, `worker-h-c520.md`, `worker-i-gpio-amp-map.md`.
- Prior findings corrected here: `~/workspace/ds03-gain/DS03_MCLK_AMP_VERDICT.md` (audit target), `~/workspace/ds03-dac-power/DS03_DAC_PINS_AND_BOOT_SEQUENCE.md` §5–§7, `~/workspace/ds03-dac-power/worker-e-pins.md`, `~/workspace/ds03-gain/DS03_ES9603Q_CONTROL_FINDINGS.md`, `~/workspace/ds03-gain/DS03_DAC_DETECT_FINDINGS.md`.
