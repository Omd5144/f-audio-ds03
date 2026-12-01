# Worker B — LPI2C2 in stock DS03 firmware V9.76E

**Question (Q2):** What is on LPI2C2 in stock firmware? Which device(s), at what addresses,
and when? Could the stuck-low SDA on SD_B1_10 be a symptom of something the DAC power path
depends on (e.g. a PMIC on LPI2C2 enabling the DAC rails)? Or is LPI2C2 provably unused by stock?

## Verdict

**LPI2C2 is provably unused by stock firmware. There is no device on it, no PMIC, no DAC
power path through it.**

- Stock never initialises LPI2C2 (no create call, and the create function has an explicit
  no-op branch for index 2).
- Stock never obtains a handle for it (the handle getter returns NULL for index 2 by an
  explicit jump-table entry; no handle slot for index 2 exists anywhere).
- No autonomous code path ever transfers on bus index 2. The only code in the image that
  can address bus 2 is the two debug-UART console commands `i2c_read_byte` /
  `i2c_write_byte`, which take the bus index from a human typing on the debug UART — they
  have no callers and are never invoked by firmware itself.
- No LPI2C2-capable pad is ever muxed (SD_B1_10 / SD_B1_11 / B0_04 / B0_05 are all absent
  from board init; the LPI2C2 daisy-select registers `0x401F84D4` / `0x401F84D8` are never
  referenced by any instruction in the image).
- No string in the firmware names a PMIC, charger, fuel gauge, touch controller, EEPROM,
  RTC, sensor, or any other I2C device besides the ESS DAC (bus 3) and the OLED (bus 1).
- The stuck-low SDA on SD_B1_10 therefore **cannot** be a symptom of a stock-driven PMIC
  enable. Under stock, SD_B1_10 is an unmuxed GPIO at reset default — stock never drives
  it, never reads it, and nothing on the stock I2C side can hold it low. If SD_B1_10 is
  low on the bench, the cause is board-level (something wired to that net) or the **new
  build** muxing/driving it differently from stock — not stock firmware behaviour.

## Scope and method

- Read-only audit. No firmware or code was written or modified.
- Source: `~/workspace/kh-fw/DS03_FIRMWARE.BIN` (stock V9.76E, 122,880 bytes; file offset
  = address, base 0). Disassembly with Capstone 5.0.7 (Thumb-2). Reference:
  i.MX RT1050 Processor Reference Manual, Rev. 5, 09/2021 (IMXRT1050RM).
- Every claim below carries a file offset / address. Anything I could not prove from the
  binary is marked **UNVERIFIED** with what would settle it (§8).

---

## 0. Corrections to the prior audit (important — read first)

The prior audit's pin-mux list was derived from wrong mux-register offsets and is
**wrong on nearly every pad**. The corrected table is in §5. The errors that matter for
this question:

| Prior audit said | Actually (verified against RM §11.6 + extractor) |
|---|---|
| SD_B1_09 mode 2, daisy `0x401F84CC`; SD_B1_10 mode 2, daisy `0x401F84D0` | Those mux regs (`0x401F81E4` / `0x401F81E8`) are **SD_B1_04 / SD_B1_05**, mode 2, daisy `0x401F84CC`/`0x401F84D0` = 0 → **LPI2C1 SCL/SDA**, not LPI2C2. SD_B1_09/10 are never touched by stock at all. |
| AD_B1_11 (IO27) mode 1, AD_B1_12 (IO28) mode 1 | AD_B1_11 (`0x401F8128`) and AD_B1_12 (`0x401F812C`) are **mode 5 (GPIO)**, no daisy. The mode-1 pins with daisy `0x401F84E0`/`0x401F84DC` = 2 are **AD_B1_06 / AD_B1_07**. |
| AD_B1_06 mode 5 | AD_B1_06 is **mode 1, LPI2C3 SDA** (daisy 2). This reconciles the bench pin scan: the DAC I2C **is** on AD_B1_06 (SDA) / AD_B1_07 (SCL), and those pads are **LPI2C3**, not LPI2C1. |
| B1_06, B1_07 mode 4 | The mode-4 pins are **B0_12, B0_13, B1_01, B1_02**. B1_06/07 are not in board init at all. |
| "AD_B0_06/07/08/14/15, AD_B1_06, SD_B0_00/01/02, B0_00/01/03, B1_08 mode 5" | The actual mode-5 pins are: B1_03, AD_B0_01, AD_B0_02, AD_B0_03, AD_B0_09, AD_B0_10, AD_B1_01, B1_11, B1_12, B1_13, AD_B1_11, AD_B1_12, AD_B1_14 (full table §5). |

Net effect for Q2: **nothing the prior audit attributed to LPI2C2 was LPI2C2 at all** — the
"SD_B1_09/10 mode 2" rows were LPI2C1 on SD_B1_04/05. LPI2C2 has no pins in stock.

---

## 1. (a) I2C init `0xf0e0` — only indexes 1 and 3 are created

`0xf0e0` (I2C init):

```
0xf0ec: r0 = 3, r1 = 0x186A0 (100,000) -> bl 0xec90
0xf0fa: r0 = 1, r1 = 0x61A80 (400,000) -> bl 0xec90
        return
```

- There are exactly **2 BL callers of `0xec90`** (the create function) in the whole image,
  both inside `0xf0e0`. No `r0 = 2` call exists anywhere.
- `0xf0e0` itself has exactly **1 BL caller: `0xfca0`**.

Create function `0xec90` (per-index dispatch):

- `cmp r0, #1` → config struct `0x20002320`, size `0x800`, handle-slot pointer
  `0x20000304`.
- `cmp r0, #2` → at `0xecc2–0xecc4`: **`b 0xed4a` — immediate return, no-op.** Index 2 is
  explicitly unsupported in the create function, not merely uncalled.
- `cmp r0, #3` → config struct `0x20002b20`, size `0x800`, handle-slot pointer
  `0x20000308`.
- `cmp r0, #4/5/6` → all `b 0xed4a` (return).
- For the supported indexes it packs `r1 = baud | (index << 28)` and calls the generic
  object allocator/helper `0xcc78` at `0xed34`. `0xcc78` checks SCB CCR `0xE000ED04`,
  zeroes a buffer, and calls `0xe368`. Its other BL callers (`0x55ec, 0xcc5c, 0xcde0,
  0xe958, 0xed90, 0xedf0`) are other drivers' create functions; none go through `0xec90`.

Second LPI2C setup function `0x6660` (takes packed arg `index<<28 | baud`):

- At `0x6688–0x6698` it computes `index - 1` and does a TBB with the table at `0x66a0`,
  bytes `[03, 16, 17, 2b, 2c, 2d]` (TBB base `0x66a0`):
  - idx 1 → `0x66a6`: base `0x403F0000` (LPI2C1), transfer-handle slot
    `*(0x2000030c) = sp+0x170`, `r0 = 0x1c` (IRQ 28) → `bl 0xa350` (NVIC SetPriority,
    prio 10) / `bl 0xa218` (NVIC EnableIRQ).
  - idx 2 → `0x66cc`: bare **`b 0x66fc` (skip — no base, no IRQ enable, no handle slot)**.
  - idx 3 → `0x66ce`: base `0x403F8000` (LPI2C3), slot `*(0x20000310) = sp+0x170`,
    `r0 = 0x1e` (IRQ 30) → `bl 0xa350` / `bl 0xa218`.
  - idx 4/5/6 → `0x66f6` / `0x66f8` / `0x66fa`: bare `b 0x66fc` (skip).
- `0x6660` calls `0x7958` (LPI2C_MasterInit — inferred; its body calls clock-divider calc
  `0x73c0` and reads a table at `0x1b7a8`) at `0x6736`, the only BL caller of `0x7958`.
- **Reachability: NO BL, NO B.W, and NO data-word reference to `0x6660` / `0x6661`
  anywhere in the image.** `0x6660` is unreachable by static analysis (dead code /
  linker-kept SDK object). The same negative result holds for `0xce60` / `0xce61` and
  `0xcde9` as data words. (A runtime-computed indirect call cannot be excluded by static
  analysis alone — see UNVERIFIED U1 — but no mechanism for one was found.)

So even in the SDK's own second init path, index 2 is an explicit skip — and that path
is dead code anyway.

## 2. (b) Handle getter `0xe318` — index 2 returns NULL by explicit jump-table entry

`0xe318(index)`:

```
0xe318: subs r0, #1; cmp r0, #5; bhi 0xe358 (NULL)
0xe32a: TBB [pc, r0], table bytes at 0x32e: [3, 10, 11, 18, 19, 20]
        target = 0xe32e + 2*entry
  idx 1 -> 0xe334: return *(0x20000304)
  idx 2 -> 0xe342: b 0xe358 (NULL)          <-- explicit NULL, not a missing slot
  idx 3 -> 0xe344: return *(0x20000308)
  idx 4 -> 0xe352: b 0xe358 (NULL)
  idx 5 -> 0xe354: b 0xe358 (NULL)
  idx 6 -> 0xe356: b 0xe358 (NULL)
```

- `0x20000304` is referenced **only** at `0xe334` (getter) and `0xecb0` (create);
  `0x20000308` only at `0xe344` and `0xecde`. No code ever writes a handle slot for
  index 2, and no data-word (literal-pool) references to `0x20000304` / `0x20000308`
  exist. There is no "different slot" for index 2 — there is no slot at all.
- Transfer-handle slots `0x2000030c` (idx 1) / `0x20000310` (idx 3) are referenced at
  `0x66ae` / `0x71da` and `0x66d8` / `0x7222` respectively. No index-2 counterpart slot
  exists.
- Only 2 BL callers of `0xe318`: `0xe5ee` (inside read builder `0xe5e0`) and `0xe8d8`
  (inside write builder `0xe8c8`). Any transfer on bus 2 would obtain a NULL handle
  here and die before touching hardware — see §3.

## 3. (c) Callers — no autonomous transfer ever uses bus index 2

### LPI2C IRQ wrappers

| Address | Instance | BL callers |
|---|---|---|
| `0x71c8` | LPI2C1 / idx 1 | 0 |
| `0x71f0` | LPI2C2 / idx 2 | **0** |
| `0x7208` | LPI2C3 / idx 3 | 0 |
| `0x7240` | LPI2C4 / idx 4 | 0 |

Zero BL callers is expected for all four (they are IRQ handlers, reached via the vector
table, not BL) and proves nothing by itself — see the vector-table analysis below.

### Transfer builders — every call site

Read builder `0xe5e0` — 2 BL callers:

- `0xd24c` (inside `0xd238`, the DAC read-reg path; hardcodes `r0 = 3, r1 = 0x90` —
  bus 3, 8-bit address `0x90` = 7-bit `0x48`).
- `0xce30` (inside generic console read command `0xcde8`; bus index parsed from argv
  — see §4).

Write builder `0xe8c8` — 3 BL callers:

- `0xd27e` (inside `0xd258`, the DAC write-table path; hardcodes `r0 = 3, r1 = 0x90`).
- `0xceb4` (inside generic console write command `0xce60`; bus index from argv).
- `0x8d9e` (OLED write: `r0 = 1, r1 = 0x78` = 7-bit `0x3C` << 1 — confirms bus 1 =
  OLED at `0x3C`).

DAC paths (bus hardcoded 3 inside `0xd238` / `0xd258`):

- Read-reg `0xd238` — 6 BL callers: `0xad9e, 0xb08c, 0xb1ba, 0xb33e, 0xb3fc, 0xb47a`
  (all DAC detect/config paths).
- Write-table `0xd258` — 60 call sites (DAC register writes).

FreeRTOS transfer `0x179b8` — 26 BL call sites; only `0xe612` (in `0xe5e0`) and
`0xe8fe` (in `0xe8c8`) are I2C paths. The rest are other FreeRTOS/semaphore users
(e.g. `0x662c` inside GPIO poll fn `0x65c0`). `0x179b8` takes a semaphore via `0x18918`,
checks SCB CCR `0xE000ED04`, and dereferences `[handle + 0x28]` — with a NULL handle
from `0xe318` an index-2 call would fault/die here, before any bus traffic. Its full
tail (after `0x179ee`) was not fully disassembled — its precise SDK identity is
UNVERIFIED (U6), but that does not affect the index-2 conclusion.

**No call site anywhere passes bus index 2 to a transfer, except the two console
commands, which take the index from user input (§4).**

### IRQ / vector table — the handler exists, but it is the SDK stub, not evidence of use

- File offset `0x2000` is the real vector table (reset handler `0x2414` writes VTOR
  `0xE000ED08` (literal at `0x242c`) = `0x00002000` (literal at `0x2430`)). File offset 0
  is NOT a vector table (head bytes `46 43 46 42` = "FCFB" container magic).
- IRQ numbers confirmed from IMXRT1050RM Rev. 5, Table 4-2: IRQ 28 = LPI2C1,
  29 = LPI2C2, 30 = LPI2C3, 31 = LPI2C4.
- `vec[44]` (off `0x20b0`, IRQ 28) = `0x71d9` → fn `0x71d8`, calls state machine `0x7420`
  with (LPI2C1 base `0x403F0000`, `*(0x2000030c)`).
- `vec[45]` (off `0x20b4`, IRQ 29) = `0x24bd` → NXP startup stub at `0x24bc`
  (`ldr r0, [pc, #0xcc]; bx r0`), loads literal-table entry at `0x258c` = `0x71f1` →
  fn `0x71f0`, calls callback dispatch `0x7290` with (`0x403F4000`, idx 2).
- `vec[46]` (off `0x20b8`, IRQ 30) = `0x7221` → fn `0x7220`, calls `0x7420` with
  (LPI2C3 base `0x403F8000`, `*(0x20000310)`).
- `vec[47]` (off `0x20bc`, IRQ 31) = `0x24c5` → stub at `0x24c4`, literal at `0x2594` =
  `0x7241` → fn `0x7240`, calls `0x7290` with (`0x403FC000`, idx 4).
- Literal table at `0x2588–0x2594`: `0x71c9, 0x71f1, 0x7209, 0x7241` (the `0x7290`-calling
  handlers for all four instances). The `0x71c9` / `0x7209` entries are loaded by stubs
  `0x24b8` / `0x24c0`, which **no vector references** — those handlers are orphaned in
  the table.
- `0x7420` is the LPI2C master transfer state machine (calls `0x7948`, which returns
  `[base + 0x14]` = LPI2C MSR; checks MSR ALF/SDF bits; calls `0xe6a0`, `0x17430`).
  `0x7290` dispatches via global callback tables `0x20008940` / `0x20008954` (master)
  and `0x20008958` / `0x2000896c` (slave), indexed by bus. A movw/movt scan finds those
  addresses referenced **only inside `0x7290` itself (reads)** — nothing in the image
  constructs them for writing (UNVERIFIED U3 whether some other addressing mode writes
  them; no evidence found).

Interpretation: LPI2C2's IRQ handler IS installed in the vector table, but only via the
standard NXP weak-handler stub that the linker emits for every peripheral whose SDK
driver object is linked (LPI2C1/3 use the same driver object). The same stub pattern
exists for unused peripherals (e.g. LPSPI stubs load the default handler `0x243d` from
the literal table). The handler dispatches to callback tables that are never populated
for index 2, and the IRQ is never enabled (see below). Handler presence is not use.

### IRQ 29 is never enabled

- `0xa218` is NVIC_EnableIRQ — verified by disassembly: writes `1 << (irq & 31)` to
  NVIC ISER0 at `0xE000E100 + (irq >> 5) * 4` (movw/movt at `0xa236`). Its only BL
  callers are `0x66c6` and `0x66f0`, both inside dead `0x6660` (IRQs 28 and 30).
- `0xa350` is NVIC_SetPriority — verified by disassembly: writes `prio << 4` to the
  IPR byte at `0xE000E400 + irq` (movw/movt at `0xa36a`). Its only BL callers are
  `0x66c0` and `0x66ea`, both inside dead `0x6660`.
- **There is no `movs r0, #29` instruction anywhere in the 122,880-byte image**
  (contrast: `movs r0, #28` at `0x1d59, 0x353e, 0x361e, 0x66ba, 0xca46`;
  `movs r0, #30` at `0x66e4, 0xf10c`). No code ever even loads LPI2C2's IRQ number.
  (Scope note: this scan covers the 16-bit `movs` form only; a `movw` load of 29 was
  not separately scanned — but combined with the zero EnableIRQ callers, zero handle,
  and zero init, the conclusion does not rest on this one scan.)
- The live create path (`0xec90` → `0xcc78` → `0xe368`) may enable IRQs for indexes 1
  and 3 internally (NXP's transfer-create-handle does so in the SDK); it has no index-2
  branch, so it cannot enable IRQ 29. Whether it touches the CCM clock gate for LPI2C2
  (CCGR2 CG4) was not traced — UNVERIFIED U5 — but a clock gate alone, with no driver,
  no handle and no transfer, cannot produce bus traffic.

Even if IRQ 29 somehow fired, `0x71f0` → `0x7290` would dispatch through callback
tables never populated for index 2 — there is no registered callback to run.

## 4. (d) Strings / device search — no PMIC, no other bus-2 device

Full strings extraction (623 lines). The only I2C-related strings in the image:

| Offset | String |
|---|---|
| `0x1be24` | `instance < ARRAY_SIZE(kLpi2cBases)` |
| `0x1be5b` | `../../Device/MIMXRT1052/drivers/fsl_lpi2c.c` |
| `0x1c0f5` | `audio codec i2c read error!` |
| `0x1c113–0x1c196` | `CODEC:ESS9018Q2C/9118EC/9028Q2M/9038Q2M/9039Q2M/ES9038PRO/ESS9039PRO/ES9218P` |
| `0x1c430` | `I2C Driver` |
| `0x1c5b8` | `I2C(%d) Dev[0x%x] Write 0x%x to Reg[0x%x] Byte = (%d)` |
| `0x1c5f0` | `I2C(%d) Dev[0x%x] Read Reg[0x%x] Byte = 0x%x(%d)` |
| `0x1c66f` | `i2c_read_byte` |
| `0x1c67d` | `i2c_write_byte` |
| `0x1c640` | `readmem32` |
| `0x1c64a` | `writem32` |
| `0x1c655` | `0x%-8X:` |
| `0x1c65d` | `Debug UART Thread` |
| `0x1c68c` | `user_key` |
| `0x1dfca` / `0x1dfd7` | `OLED ROTATE` / `OLED SLEEP` |

Zero hits (case-insensitive) for: pmic / charger / fuel / touch / battery / BQ / AXP /
SY / EEPROM / AT24 / RTC / PCF / DS32 / ES8311 / sensor / temp. The only I2C devices
named anywhere are the ESS DAC (bus 3) and the OLED (bus 1).

### The only bus-2-capable code: debug-UART console commands

Command table at file offset `0x1c941`, 5 entries of 7 bytes each
`{u32 name_ptr, u16 fn_ptr_thumb, u8 flag}` (table walk backward from `0x1c941` breaks
immediately on garbage, so `0x1c941` is the table start):

| Offset | Name (ptr) | Function | Flag |
|---|---|---|---|
| `0x1c941` | `readmem32` (`0x1c640`) | `0xcee9` | `0x37` |
| `0x1c948` | `writem32` (`0x1c64a`) | `0xcfc1` | `0x37` |
| `0x1c94f` | `i2c_read_byte` (`0x1c66f`) | `0xcde9` (fn `0xcde8`) | `0x37` |
| `0x1c956` | `i2c_write_byte` (`0x1c67d`) | `0xce61` (fn `0xce60`) | `0xb7` |
| `0x1c95d` | `user_key` (`0x1c68c`) | `0xcfb1` | `0x33` |

- Generic console read `0xcde8`: requires `argc > 3` (`cmp r0, #3; bgt 0xcdfa` at
  `0xcdf0–0xcdf4`); parses bus/dev/reg from argv strings via `0xc730` (3 calls at
  `0xce00` / `0xce0e` / `0xce1c`); calls `0xe5e0` at `0xce30` with the **user-supplied**
  bus index; prints via `0x18e44` with format at `0x1c5f0`.
- Generic console write `0xce60` (push confirmed at `0xce60`, bytes `80 b5 8a b0`):
  calls `0xe8c8` at `0xceb4`, prints format at `0x1c5b8`.
- Neither has any BL caller. Sibling `0xcee8` (fn `0xcee9`, "readmem32") requires
  `r1 == 3` and prints `0x%-8X:` (`0x1c655`) — a memory-dump command, not I2C.

So stock CAN talk on bus 2 only if a human types `i2c_read_byte` / `i2c_write_byte`
on the debug UART. No autonomous code path ever does. How the Debug UART thread
locates the table is UNVERIFIED (U4): no movw/movt, ADR, or data-word reference to the
table base `0x1c941` was found, and no movw/movt reference to the command-name strings
`0x1c640` / `0x1c66f` / `0x1c67d` / `0x1c68c` exists either. The "Debug UART Thread"
string (`0x1c65d`) is referenced from code at `0x55dc`. The table itself is real (5
valid entries: valid string pointers + valid Thumb function pointers), and the thread
string is real — only the dispatcher's addressing mechanism was not traced.

## 5. (e) Pin mux — LPI2C2 has no pads in stock

Helpers: `0x6900` = IOMUXC_SetPinMux (identical duplicate `0x68c8` has 0 callers).
Body: `*muxReg = (mode & 7) | (SION << 4)` where SION = 6th arg & 1; if `inputReg != 0`:
`*inputReg = inputDaisy`. `0x68a0` = config-only writer: `*(5th arg) = 6th arg`.
Board init `0xf100` makes 42 calls = 21 pins × (SetPinMux + SetPinConfig), extracted by
symbolic emulation.

RM references (IMXRT1050RM Rev. 5): LPI2C base addresses §2 (memory map):
LPI2C1 `0x403F0000`, LPI2C2 `0x403F4000`, LPI2C3 `0x403F8000`, LPI2C4 `0x403FC000`.
LPI2C2 pad options (Ch. 10 pin table): SCL = GPIO_B0_04 ALT2 / GPIO_SD_B1_11 ALT3;
SDA = GPIO_B0_05 ALT2 / GPIO_SD_B1_10 ALT3. Daisy registers §11.6.305/306:
`LPI2C2_SCL_SELECT_INPUT 0x401F84D4`, `LPI2C2_SDA_SELECT_INPUT 0x401F84D8`.
LPI2C1 daisy §11.6.303/304: `0x401F84CC` (0 = SD_B1_04 ALT2, 1 = AD_B1_00 ALT3),
`0x401F84D0` (0 = SD_B1_05 ALT2, 1 = AD_B1_01 ALT3). LPI2C3 daisy §11.6.307/308:
`0x401F84DC` (00 = EMC_22 ALT2, 01 = SD_B0_00 ALT2, 10 = AD_B1_07 ALT1),
`0x401F84E0` (00 = EMC_21 ALT2, 01 = SD_B0_01 ALT2, 10 = AD_B1_06 ALT1).
Clock gates §14.7.23: LPI2C1 = CCGR2[CG3], LPI2C2 = CCGR2[CG4], LPI2C3 = CCGR2[CG5],
LPI2C4 = CCGR6[CG12]; CCM_CCGR2 = `0x400FC070`.

### The four I2C pins (all SION = 1, padcfg `0x8B8`)

| BL site | Mux reg | Pad | Mode | Daisy reg = value | Function |
|---|---|---|---|---|---|
| `0xf142` | `0x401F81E4` | SD_B1_04 | 2 | `0x401F84CC` = 0 | **LPI2C1 SCL** (RM §11.6.117: SD_B1_04 ALT2 = LPI2C1_SCL) |
| `0xf170` | `0x401F81E8` | SD_B1_05 | 2 | `0x401F84D0` = 0 | **LPI2C1 SDA** (RM §11.6.118: SD_B1_05 ALT2 = LPI2C1_SDA) |
| `0xf1d4` | `0x401F8114` | AD_B1_06 | **1** | `0x401F84E0` = 2 | **LPI2C3 SDA** (daisy 2 = AD_B1_06 ALT1) — DAC SDA, matches bench pin scan |
| `0xf200` | `0x401F8118` | AD_B1_07 | **1** | `0x401F84DC` = 2 | **LPI2C3 SCL** (daisy 2 = AD_B1_07 ALT1) — DAC SCL, matches bench pin scan |

Padcfg `0x8B8` on all four (bit 11 set = open-drain enable in the RT1050 pad-control
layout, RM §11.6 — consistent with I2C open-drain). SION = 1 on all four, 0 on every
GPIO pin.

### The other 17 pins (all SION = 0, daisy reg `0x0` — no I2C daisy)

| Mux reg | Pad | Mode | Padcfg |
|---|---|---|---|
| `0x401F8170` | B0_13 | 4 | `0x110B9` |
| `0x401F816C` | B0_12 | 4 | `0x110B9` |
| `0x401F8180` | B1_01 | 4 | `0x11049` |
| `0x401F8184` | B1_02 | 4 | `0x110B9` |
| `0x401F8188` | B1_03 | 5 | `0x0` |
| `0x401F80C0` | AD_B0_01 | 5 | `0x1A008` |
| `0x401F80C4` | AD_B0_02 | 5 | `0x1A008` |
| `0x401F80C8` | AD_B0_03 | 5 | `0x1A008` |
| `0x401F80E0` | AD_B0_09 | 5 | `0x1A008` |
| `0x401F80E4` | AD_B0_10 | 5 | `0x1A008` |
| `0x401F8100` | AD_B1_01 | 5 | `0x1A008` |
| `0x401F81A8` | B1_11 | 5 | `0x1B008` |
| `0x401F81AC` | B1_12 (GPIO2_IO28) | 5 | `0x8` |
| `0x401F81B0` | B1_13 (GPIO2_IO29) | 5 | `0x8` |
| `0x401F8128` | AD_B1_11 (GPIO1_IO27) | 5 | `0x8` |
| `0x401F812C` | AD_B1_12 (GPIO1_IO28) | 5 | `0x8` |
| `0x401F8134` | AD_B1_14 (GPIO1_IO30) | 5 | `0x8` |

The mode-4 functions (B0_12/13, B1_01/02) were not identified in this audit — not LPI2C
in any case, and irrelevant to Q2.

### Absent — the whole LPI2C2 pad set

**SD_B1_09** (mux `0x401F81F8`), **SD_B1_10** (mux `0x401F81FC`), **SD_B1_11** (mux
`0x401F8200`), **B0_04** (mux `0x401F814C`), **B0_05** (mux `0x401F8150`) are absent
from all 21 board-init pins. No SetPinMux call in stock touches any LPI2C2-capable pad
(SD_B1_10/11 ALT3 or B0_04/05 ALT2), and **no movw/movt reference to `0x401F84D4`
(LPI2C2_SCL_SELECT_INPUT) or `0x401F84D8` (LPI2C2_SDA_SELECT_INPUT) exists anywhere in
the image** — no code ever writes the LPI2C2 daisy selects.

Consequence: under stock, SD_B1_10 is left at its reset mux value `0x00000005`
(mode 5 = GPIO, per RM §11.6 reset values) with no pad configuration written — a
high-impedance GPIO input with no pull-up configured by firmware. (The RM reset value
itself was taken from the §11.6 memory map; the decisive fact — stock never writes the
mux or pad-ctl for these pads — does not depend on the exact reset byte.)

---

## 6. The stuck-low SDA on SD_B1_10 — what it can and cannot mean

Bench fact: under the new build, LPI2C2 SDA is stuck low (SDA 0, SCL 1, every read
STUCK not NAK) on SD_B1_10.

| Candidate mechanism | Consistent with stock evidence? |
|---|---|
| **(i) A configured-but-unused LPI2C2 bus with no pull-up** | **No.** Stock never configures the bus at all: no mux, no daisy, no clock-enable evidence, no init, no handle. A "configured but unused" bus would still show the mux/daisy/clock writes — none exist. |
| **(ii) A slave device on the board holding SDA down (clock-stretching / stuck slave)** | **Possible only as a board-level fact.** Stock firmware cannot cause it (it never drives the pad) and never talks to any such device (no init, no callers, no strings). If something physical is wired to SD_B1_10 and pulls it low, that is PCB reality, not stock-firmware behaviour — and it is not something stock depends on for DAC power. UNVERIFIED what (if anything) is wired to SD_B1_10 on the DS03 PCB (bench check B6). |
| **(iii) The new build muxes/drives SD_B1_10 differently from stock** | **Most likely explanation for a bench observation made under the new build.** E.g. the new build's pin init sets SD_B1_10 to LPI2C2 ALT3 (mode 3) with no pull-up and no slave, or to GPIO output-low. This is outside this audit (stock only) — UNVERIFIED until the new build's mux registers are read (bench check B2/B5). |

SCL = 1 while SDA = 0 is exactly what an un-driven SDA line with no pull-up and a
low-driving load looks like — and also what a GPIO-output-low looks like. It is **not**
evidence of I2C traffic, clock stretching by a stock-driven slave, or a PMIC. Note also
that a slave holding SDA low is a *stuck bus*, not a power-enable: even if a PMIC were
on that net (there is none in stock), a stuck-low SDA would mean the PMIC is
*unreachable*, not that it is enabling rails.

**Bottom line for the DAC-power hunt: stop looking at LPI2C2.** The DAC power/enable
answer is in the GPIO power sequence and the rails (worker A's territory: CHIP_EN,
AVCC_DAC1/2, AVDD, VCCA) — not on any I2C bus, and specifically not on bus 2.

---

## 7. Bench checks (stock vs build)

Do these in order. B1–B4 need only stock firmware + a meter/scope + the debug UART.
B5 needs the new build's debug output (or a register read via SWD — note SWD status is
separately unresolved; do not assume it works).

- **B1 — SD_B1_10 electrical state under stock.** Power on, stock running. DMM:
  SD_B1_10 to GND (expect ~0 V if something holds it low, or floating/high-Z reading);
  SD_B1_10 to 3V3. Power off, ohms: SD_B1_10 to GND and to 3V3 (a pull-up to 3V3
  shows as a fixed resistance, typically 4.7 kΩ–10 kΩ; a hard low shows near 0 Ω to
  GND). **Kills:** (ii) if a pull-up exists and the line is high under stock, the
  stuck-low is a new-build-only phenomenon; **confirms** (ii) if the line is hard-low
  even under stock with no firmware involvement.
- **B2 — Mux registers under stock vs build (the decisive check).** Via the stock
  debug console (`readmem32`, fn `0xcee9`, table entry `0x1c941`):
  `readmem32 0x401F81FC` (SD_B1_10 mux — expect `0x5` = GPIO, stock),
  `readmem32 0x401F83EC` (SD_B1_10 pad-ctl — expect reset value),
  `readmem32 0x401F84D8` (LPI2C2_SDA daisy — expect `0x0`),
  `readmem32 0x401F84D4` (LPI2C2_SCL daisy — expect `0x0`),
  `readmem32 0x400FC070` (CCM_CCGR2 — LPI2C2 gate is CG4, bits 9:8; LPI2C1 CG3 bits 7:6,
  LPI2C3 CG5 bits 11:10 — compare which gates are on).
  Repeat the same reads under the new build (its own debug output or register dump).
  **Any difference in `0x401F81FC` / `0x401F83EC` / `0x401F84D8` between stock and build
  proves (iii): the new build changed the mux.** No difference proves the stuck-low is
  board-level (ii).
- **B3 — Scope SD_B1_09 / 10 / 11 and B0_04 / 05 under stock**, at boot and during
  playback. Expect flat lines (no edges at all). Any traffic would contradict this
  audit — report it, do not explain it away.
- **B4 — Console I2C test under stock.** On the debug UART:
  `i2c_read_byte 2 0x48 0xE1` (bus 2, DAC address, ID register) — expect failure /
  timeout / error print (NULL handle path). Controls: `i2c_read_byte 3 0x48 0xE1`
  should return `0x50`/`0x52`; `i2c_read_byte 1 0x3C 0x00` (OLED) should answer.
  **Kills:** if bus 2 *answers* under stock, this audit is wrong somewhere — capture
  the exact console output. (Safe: these are stock firmware's own console commands.)
- **B5 — Same mux-register reads under the new build** (B2's list). If SD_B1_10 reads
  mode 3 (LPI2C2 ALT3) with padcfg lacking a pull-up, that is the stuck-low mechanism:
  a configured bus with no slave and no pull-up. If it reads mode 5 with the GPIO data
  register low, the new build drives it as GPIO.
- **B6 — PCB inspection of the SD_B1_10 net.** Continuity/resistance from SD_B1_10 to
  nearby IC pins, pull-up resistors to 3V3, and any other net it shares. Settles (ii):
  what, if anything, is physically on that net.
- **B7 — Do not spend further bench time on bus 2 for DAC power.** The rails and
  CHIP_EN (worker A) are where the enable lives. If the DAC still does not ACK on
  LPI2C3 under the new build with the stock GPIO sequence, the fault is power/enable,
  not bus 2.

---

## 8. UNVERIFIED register

- **U1.** `0x6660`'s exact SDK identity (RTOS LPI2C init?) and whether any
  runtime-computed pointer could reach it. *Settles:* a full call-graph including
  indirect calls, or the linker map if available. Does not affect the verdict: the
  live path (`0xf0e0` → `0xec90`) independently has no index-2 branch.
- **U2.** Whether anything writes the `0x7290` callback tables
  (`0x20008940` / `0x20008954` / `0x20008958` / `0x2000896c`) via non-movw/movt
  addressing. *Settles:* full disassembly of `0x7290` + a scan for stores to those
  addresses in all addressing modes, or a runtime watchpoint.
- **U3.** How the Debug UART thread locates the command table at `0x1c941` (no movw /
  ADR / data-word reference to the table base was found). *Settles:* disassemble the
  thread function that references the "Debug UART Thread" string (`0x1c65d`,
  referenced from code at `0x55dc`) and trace the dispatch loop.
- **U4.** Whether the live create path (`0xec90` → `0xcc78` → `0xe368`) enables the
  LPI2C2 clock gate (CCM_CCGR2 CG4, bits 9:8 of `0x400FC070`). *Settles:* disassemble
  `0xcc78` / `0xe368`; bench check B2 (`readmem32 0x400FC070` under stock). Irrelevant
  to the verdict — a clock gate alone cannot produce traffic without driver/handle.
- **U5.** The full tail of `0x179b8` (after `0x179ee`) — precise SDK symbol/role.
  *Settles:* full disassembly. Irrelevant to index 2 (NULL handle kills the path first).
- **U6.** Exact meaning of command-table flag bytes `0x37` / `0xb7` / `0x33`.
  *Settles:* disassemble the dispatcher (U3).
- **U7.** Board-level: what (if anything) is wired to SD_B1_10 / SD_B1_11 / B0_04 /
  B0_05 on the DS03 PCB, and what holds SD_B1_10 low under the new build.
  *Settles:* bench checks B1, B2, B5, B6.
- **U8.** Whether the new build muxes SD_B1_10 differently from stock. *Settles:*
  bench check B2/B5 (mux-register comparison stock vs build).
- **U9.** RM §11.6.307/308 daisy-value mapping for LPI2C3 (value 2 = AD_B1_06/07 ALT1)
  is cited from the earlier session's RM read; the LPI2C1/LPI2C2 mappings were
  verified directly from RM text this session. Corroborated independently by the bench
  (DAC answers on AD_B1_06/07 at 100 kHz on LPI2C3). *Settles:* re-read RM §11.6.307–308
  field descriptions.
- **U10.** The `movs r0, #29` absence scan covers the 16-bit `movs` form only; a `movw`
  load of the constant 29 was not separately scanned. *Settles:* scan for `movw`
  immediates equal to 29. Does not affect the verdict (zero EnableIRQ callers for IRQ 29
  is independently established).

## 9. Evidence index (addresses)

| Claim | Address(es) |
|---|---|
| I2C init creates only idx 1 + 3 | `0xf0e0` (`0xf0ec`, `0xf0fa`); only BL callers of `0xec90` |
| Create fn idx-2 no-op | `0xec90`, branch `0xecc2–0xecc4` → `0xed4a` |
| Handle getter idx-2 → NULL | `0xe318`, TBB table `0x32e`, idx-2 target `0xe342` → `0xe358` |
| Handle slots (idx 1 / 3 only) | `0x20000304` (`0xe334`, `0xecb0`), `0x20000308` (`0xe344`, `0xecde`) |
| Dead second init, idx-2 skip | `0x6660`, TBB table `0x66a0`, idx-2 target `0x66cc` → `0x66fc` |
| NVIC EnableIRQ / SetPriority, callers only in dead code | `0xa218` (ISER `0xE000E100`), `0xa350` (IPR `0xE000E400`); callers `0x66c6`/`0x66f0`, `0x66c0`/`0x66ea` |
| No `movs r0, #29` in image | whole-file scan; cf. `#28` at `0x1d59, 0x353e, 0x361e, 0x66ba, 0xca46` |
| Vector table, IRQ 29 → LPI2C2 stub | VTOR set `0x2414` (literals `0x242c`, `0x2430`); `vec[45]` off `0x20b4` → stub `0x24bd` → literal `0x258c` = `0x71f1` → `0x71f0` |
| IRQ numbers 28–31 = LPI2C1–4 | IMXRT1050RM Table 4-2 |
| LPI2C bases | `0x403F0000` / `0x403F4000` / `0x403F8000` / `0x403FC000` (RM §2) |
| No bus-2 transfer from autonomous code | `0xe5e0` callers `0xd24c`, `0xce30`; `0xe8c8` callers `0xd27e`, `0xceb4`, `0x8d9e`; `0xd238` callers `0xad9e, 0xb08c, 0xb1ba, 0xb33e, 0xb3fc, 0xb47a`; `0xd258` 60 sites |
| Console commands (only bus-2 path) | table `0x1c941`; read `0xcde8` (BL `0xe5e0` at `0xce30`); write `0xce60` (BL `0xe8c8` at `0xceb4`) |
| No PMIC/device strings | strings scan, 623 lines; I2C strings at `0x1be24, 0x1be5b, 0x1c0f5, 0x1c113, 0x1c430, 0x1c5b8, 0x1c5f0, 0x1c66f, 0x1c67d` |
| LPI2C1 pins SD_B1_04/05 | board init `0xf100`; BL `0xf142`, `0xf170`; mux `0x401F81E4`/`0x401F81E8`, daisy `0x401F84CC`/`0x401F84D0` = 0 |
| LPI2C3 pins AD_B1_06/07 (DAC) | BL `0xf1d4`, `0xf200`; mux `0x401F8114`/`0x401F8118` mode 1, daisy `0x401F84E0`/`0x401F84DC` = 2 |
| LPI2C2 pads absent from board init | SD_B1_09 `0x401F81F8`, SD_B1_10 `0x401F81FC`, SD_B1_11 `0x401F8200`, B0_04 `0x401F814C`, B0_05 `0x401F8150` — no SetPinMux call |
| LPI2C2 daisy regs never referenced | `0x401F84D4`, `0x401F84D8` — zero movw/movt sites in image |
| LPI2C2 clock gate | CCM_CCGR2 `0x400FC070`, CG4 bits 9:8 (RM §14.7.23) |
| SetPinMux / SetPinConfig helpers | `0x6900` / `0x68a0`; board init `0xf100`, 42 calls / 21 pins |
