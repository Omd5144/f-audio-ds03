# Worker A — PMIC / CHIP_EN audit of stock DS03 V9.76E

Source: `~/workspace/kh-fw/DS03_FIRMWARE.BIN` (stock V9.76E, 122,880 B; file offset = address, base 0).
Method: read-only disassembly (Capstone Thumb-2, byte-pattern scans for `movw`/`movt` register
constants and for 32-bit Thumb `BL` targets). No firmware written or modified.
Reference headers (read-only, for pad/peripheral names, NOT for behaviour):
`~/workspace/zephyrproject/modules/hal/nxp/mcux/mcux-sdk/devices/MIMXRT1052/MIMXRT1052.h`,
`.../MIMXRT1052/drivers/fsl_iomuxc.h`, `.../drivers/fsl_clock.h`.

## 0. Corrections to the prior findings (read first — three of them change the bench picture)

These supersede the corresponding statements in `DS03_DAC_DETECT_FINDINGS.md` /
`DS03_GAIN_GPIO_FINDINGS.md`. The mux *addresses* in the prior findings were right; the
*pad names and modes* derived from them were shifted, because the IOMUXC mux array starts
at offset `0x14`, not `0x00` (`MIMXRT1052.h`: `SW_MUX_CTL_PAD` array offset `0x14`,
step `0x4`; pad index N → mux reg `0x401F8014 + 4N`; pad reg = mux reg `+ 0x1F0`;
daisy reg `0x401F8000 + 0x3F4 + 4M`).

1. **The DAC I2C lines are AD_B1_06 (SDA) / AD_B1_07 (SCL), NOT SD_B1_09/10.**
   Board init sets mux `0x401F8114` mode 1, daisy `0x401F84E0` val 2, pad `0x401F8304`
   (call at `0xf1d4`) and mux `0x401F8118` mode 1, daisy `0x401F84DC` val 2, pad
   `0x401F8308` (call at `0xf200`). The SDK header confirms byte-for-byte:
   `IOMUXC_GPIO_AD_B1_06_LPI2C3_SDA 0x401F8114U, 0x1U, 0x401F84E0U, 0x2U, 0x401F8304U`
   and `IOMUXC_GPIO_AD_B1_07_LPI2C3_SCL 0x401F8118U, 0x1U, 0x401F84DCU, 0x2U, 0x401F8308U`.
   Daisy indices 58/59 are `LPI2C3_SCL/SDA_SELECT_INPUT` (`MIMXRT1052.h`).
   The prior "SD_B1_09/10 are the prime candidates" guess is **wrong** — see bench check B4.
2. **GPIO1_IO27/28/30 are mode-5 GPIO at mux `0x401F8128` / `0x401F812C` / `0x401F8134`,
   NOT mode-1 at `0x401F8114` / `0x401F8118`.** SDK:
   `IOMUXC_GPIO_AD_B1_11_GPIO1_IO27 0x401F8128U, 0x5U, …`,
   `IOMUXC_GPIO_AD_B1_12_GPIO1_IO28 0x401F812CU, 0x5U, …`,
   `IOMUXC_GPIO_AD_B1_14_GPIO1_IO30 0x401F8134U, 0x5U, …`.
   The mode-1 pins at `0x401F8114`/`0x401F8118` are the LPI2C3 lines (correction 1).
3. **The detect-sequence GPIO levels ARE statically determinable — the prior
   "r1-dependent, do not guess" caveat is resolved.** The delay function `0x188a0`
   returns with `r1 = 0` on every path (`0x18912: movs r1, #0`, then `pop {r4,r5,r6,pc}`;
   its ISR early-return path leaves `r1 = ICSR << 23`, whose bit 0 is also 0), and the
   wait function `0xd0b0` returns with `r1 = 10` (`0xd0d0: ldr r1, [sp, #4]`, the saved
   argument). The helpers test only bit 0 of the level byte (`0xbf80` at `0xbf92` /
   `0xbfce`: `lsls r0, r0, #0x1f` then `cbz`/`cbnz`). Net result before the I2C read
   (full derivation in §Q4.1): **IO30 LOW, IO28 HIGH, IO27 HIGH**. The prior audit's
   "only the IO28 level at `0xb04e` is pinned" understates this: all four GPIO writes
   in `0xb040` are pinned.
4. **The OLED I2C lines are SD_B1_04 (SCL) / SD_B1_05 (SDA), NOT SD_B1_09/10.**
   Board init: mux `0x401F81E4` mode 2, daisy `0x401F84CC` (index 54 =
   `LPI2C1_SCL_SELECT_INPUT`) val 0, pad `0x401F83D4` (`0xf142`); mux `0x401F81E8`
   mode 2, daisy `0x401F84D0` (index 55 = `LPI2C1_SDA_SELECT_INPUT`) val 0, pad
   `0x401F83D8` (`0xf170`). SDK confirms:
   `IOMUXC_GPIO_SD_B1_04_LPI2C1_SCL 0x401F81E4U, 0x2U, 0x401F84CCU, 0x0U, 0x401F83D4U`,
   `IOMUXC_GPIO_SD_B1_05_LPI2C1_SDA 0x401F81E8U, 0x2U, 0x401F84D0U, 0x0U, 0x401F83D8U`.
5. **`ds03_gpio.h` ("GPIO2 boot HIGH") is still contradicted by the disassembly.**
   Board init sets A = `[sp+0xd8]` = 1 (`0xf116`) and B = `[sp+0xdc]` = 0 (`0xf140`),
   then drives GPIO2_IO28/IO29 with level B = 0 through the STRAIGHT helper `0xaa10`
   (`0xf6b6`, `0xf6be`) → both pins LOW. The header's claim is not reproduced; the
   disassembly is the authority. (Already flagged in prior findings; unchanged.)
6. **There is a sixth configured GPIO: GPIO2_IO27 (pad B1_11) as INPUT.**
   Board init at `0xf54c-0xf55a` clears bit 27 of GPIO2_GDIR (`0x401BC004`):
   `ldr r0, [r2]` / `bic r0, r0, #0x8000000` / `str r0, [r2]`, where `r2 = 0x401BC004`.
   Its pad (mux `0x401F81A8`, mode 5, pad `0x401F8398`, cfg `0xB008`) is set at
   `0xf528`/`0xf544`, immediately before the GDIR clear. SDK:
   `IOMUXC_GPIO_B1_11_GPIO2_IO27 0x401F81A8U, 0x5U, 0, 0, 0x401F8398U`.
   It is never driven (no DR_SET/CLEAR site for bit 27 of GPIO2 exists anywhere).

---

## Q1. REGULATOR / PMIC CONTROL: is there any power-management control beyond the five known GPIOs?

### Verdict

**No. There is no PMIC, regulator, DCDC, load-switch, or power-rail control anywhere in
the stock firmware.** No PMIC string, no PMIC I2C slave, no DCDC/PMU register access,
no GPIO beyond the five known outputs (+ one input) is ever written. The only
power-adjacent firmware actions are (a) the five GPIO outputs themselves, (b) clock
gating for GPIO1/GPIO2, and (c) clock-tree init (PLL + SAI MCLK mux selects). The DAC
rails are therefore either always-on from USB power or enabled by hardware, not by
firmware — see §Q4.3.

### Q1.1 String search (whole 122,880 B image, case-insensitive, min length 4)

| term | hits |
|---|---|
| `PF1550`, `PCA`, `TPS`, `LDO`, `regulat`, `PMIC`, `power`, `DCDC`, `load switch`, `PF15`, `BD718`, `DA906`, `AXP`, `SY800`, `MP216`, `RT5`, `EN_`, `CHIP_EN`, `chip_en`, `PDB` | **0 each** |
| `enable` | 1 — at `0x1c2a1`, a UI menu string in the sequence `… "reserved" / "enable" / "disable" / "l-phase fast roll-off" …` (`0x1c240-0x1c340`). A display option, not a regulator. |
| `reset` / `RESET` | 4 — all UI strings: `0x1dcb4 "pGFACTORY RESET"`, `0x1dcdd "RESET PRESS C"`, `0x1dd5e "RESET DONE"`, `0x1dd88 "CONFIRM RESET"`. Factory-reset menu only. |

No PMIC part number, no regulator vocabulary, no enable-line name exists in the image.

### Q1.2 Register-address scan (movw/movt pairs, whole image)

Byte-pattern scan for `movw`/`movt` pairs building each address (same method as
`scan_gpio.py`, extended to all GPIO blocks and power peripherals):

| address | result |
|---|---|
| GPIO1 DR `0x401B8000` | 7 sites, **all reads**: `0x65ea`, `0xe54a`, `0xe576`, `0xe5a4`, `0xeb6c`, `0xf706`, `0xf720` — each followed by `ldr rX, [r0]` (see §Q1.5). No DR write. |
| GPIO1 GDIR `0x401B8004` | 3 sites, all inside the helpers: `0xbfbc`, `0xbff8` (helper `0xbf80`, OR bit 27 / bit 28 → output), `0xc508` (helper `0xc4d8`, OR bit 30 → output). |
| GPIO1 DR_SET `0x401B8084` | 3 sites, helpers only: `0xbfac` (IO27), `0xbfe8` (IO28), `0xc4e8` (IO30). |
| GPIO1 DR_CLEAR `0x401B8088` | 3 sites, helpers only: `0xbf9c` (IO27), `0xbfd8` (IO28), `0xc4f8` (IO30). |
| GPIO1 DR_TOGGLE `0x401B808C` | none. |
| GPIO2 DR `0x401BC000` | 1 site: `0xd6d0` — a **read** (`ldr r0, [r0]`; `ubfx r0, r0, #0x13, #1` = GPIO2_IO19). |
| GPIO2 GDIR `0x401BC004` | 3 sites: `0xaa4c`, `0xaa88` (helper `0xaa10`, OR bit 28 / bit 29 → output), `0xf54c` (board init, BIC bit 27 → GPIO2_IO27 **input**). |
| GPIO2 DR_SET `0x401BC084` | 2 sites, helper only: `0xaa2c` (IO28), `0xaa68` (IO29). |
| GPIO2 DR_CLEAR `0x401BC088` | 2 sites, helper only: `0xaa3c` (IO28), `0xaa78` (IO29). |
| GPIO2 DR_TOGGLE `0x401BC08C` | none. |
| GPIO3/4/5 DR / GDIR / DR_SET / DR_CLEAR / DR_TOGGLE (`0x401C0000` / `0x401C4000` / `0x401C8000`) | **none for any register of any block**. |
| DCDC `0x40080000`, `0x40080004` | none. |
| PMU `0x400A4000`, SNVS `0x400A0000`, SRC `0x400F8000` | none. |
| IOMUXC base `0x401F8000`, IOMUXC_GPR `0x401F8014` | none as a bare constant (pads are addressed individually; see §Q1.4). |
| CCM_ANALOG `0x400D8000` | 8 sites: `0x37be`, `0x3870`, `0x4578`, `0x4590`, `0x462a`, `0x4bac`, `0x4be4`, `0x4bf6` — all inside the clock-init function family around `0x3800-0x4c00` (PLL_ARM / PLL_SYS / PLL_USB programming: `0x400D80A0`, `0x400D80B0`, `0x400D80C0`, `0x400D80E0`, `0x400D8020`). PLL/clock init, not power-rail control. No DCDC register is touched by that code (verified: no `0x4008xxxx` constant anywhere). |
| LPI2C3 base `0x403F8000` | 3 sites: `0x66ce`, `0x720a`, `0x722c` (LPI2C driver internals / wrapper `0x7208`). |
| Literal-pool word search (any 32-bit LE word in the file) | No word equal to any GPIO3/4/5, DCDC, PMU, SNVS, SRC, or IOMUXC_GPR address. Only LPI2C base words appear, in the driver table at `0x1b798` (`0x403F0000`, `0x403F4000`, `0x403F8000`, `0x403FC000` = LPI2C1–4). All GPIO/IOMUXC addresses are built by `movw`/`movt`, so the pattern scan above is complete for them. |

### Q1.3 All callers of the three GPIO helpers (32-bit Thumb `BL` scan, whole image)

| helper | call sites (complete) |
|---|---|
| `0xbf80` GPIO1_IO27/28 | 6: `0xb04e`, `0xb05e`, `0xb06a`, `0xb076` (detect `0xb040`), `0xf6a6`, `0xf6ae` (board init). |
| `0xc4d8` GPIO1_IO30 | 10: `0xb048` (detect), `0xf69e` (board init), `0xfcbc`, `0xfdd6`, `0xfe38`, `0xfe66`, `0x10138`, `0x101dc`, `0x1020e`, `0x10236` (UI loop `0xfc80-0x1024c`). |
| `0xaa10` GPIO2_IO28/29 | 2: `0xf6b6`, `0xf6be` (board init only). |

No other function writes any of the five outputs. There is no fourth helper and no
direct DR_SET/DR_CLEAR write outside the three helpers (§Q1.2).

Helper semantics re-verified by full disassembly (`0xbf80-0xc00c`, `0xc4d8-0xc51a`,
`0xaa10-0xaa9c`): each helper takes (selector, level), writes DR_SET or DR_CLEAR for
exactly one mask, then ORs the same mask into GDIR (direction → output) on every call.

| helper | pin | mask | polarity |
|---|---|---|---|
| `0xbf80` sel=0 | GPIO1_IO27, AD_B1_11 | `0x08000000` | inverted: level 1 → LOW (`0xbf9c` DR_CLEAR), level 0 → HIGH (`0xbfac` DR_SET) |
| `0xbf80` sel≠0 | GPIO1_IO28, AD_B1_12 | `0x10000000` | inverted: level 1 → LOW (`0xbfd8`), level 0 → HIGH (`0xbfe8`) |
| `0xc4d8` | GPIO1_IO30, AD_B1_14 | `0x40000000` | inverted: level 1 → LOW (`0xc4f8`), level 0 → HIGH (`0xc4e8`) |
| `0xaa10` sel=0 | GPIO2_IO28, B1_12 | `0x10000000` | straight: level 1 → HIGH (`0xaa2c`), level 0 → LOW (`0xaa3c`) |
| `0xaa10` sel≠0 | GPIO2_IO29, B1_13 | `0x20000000` | straight: level 1 → HIGH (`0xaa68`), level 0 → LOW (`0xaa78`) |

### Q1.4 Board init `0xf100` end-to-end: all 21 SetPinMux calls verified

`0x6900` = `IOMUXC_SetPinMux(mux_reg, mode, daisy_reg, daisy_val, …, SION)`:
writes `*mux_reg = (mode & 7) | ((SION & 1) << 4)` (`0x6912-0x6924`) and, if the daisy
reg is nonzero, `*daisy_reg = daisy_val` (`0x6926-0x6930`). `0x68a0` =
`IOMUXC_SetPinConfig`: writes the pad-config value into the pad register
(`0x68b2-0x68bc`). `BL` scan: `0x6900` has exactly 21 call sites, `0x68a0` exactly 21,
**all inside board init `0xf100-0xf698`** — pin muxing happens nowhere else.
Pad names/modes below are cross-checked against `fsl_iomuxc.h` macros (mux reg, mode,
daisy reg/val, pad reg all match the SDK macro for that pad+function).

| # | pad | mux reg | mode (ALT) | function | daisy reg / val | pad reg / cfg | direction |
|---|---|---|---|---|---|---|---|
| 1 | SD_B1_04 | `0x401F81E4` | 2 | LPI2C1_SCL (OLED) | `0x401F84CC` / 0 | `0x401F83D4` / `0x8B8` | peripheral |
| 2 | SD_B1_05 | `0x401F81E8` | 2 | LPI2C1_SDA (OLED) | `0x401F84D0` / 0 | `0x401F83D8` / `0x8B8` | peripheral |
| 3 | AD_B1_06 | `0x401F8114` | 1 | **LPI2C3_SDA (DAC)** | `0x401F84E0` / 2 | `0x401F8304` / `0x8B8` | peripheral |
| 4 | AD_B1_07 | `0x401F8118` | 1 | **LPI2C3_SCL (DAC)** | `0x401F84DC` / 2 | `0x401F8308` / `0x8B8` | peripheral |
| 5 | B0_12 | `0x401F816C` | 4 | FLEXIO2_D12 (audio) | — | `0x401F835C` / `0x110B9` | peripheral |
| 6 | B0_13 | `0x401F8170` | 4 | FLEXIO2_D13 (audio) | — | `0x401F8360` / `0x110B9` | peripheral |
| 7 | B1_01 | `0x401F8180` | 4 | FLEXIO2_D17 (audio) | — | `0x401F8370` / `0x11049` | peripheral |
| 8 | B1_02 | `0x401F8184` | 4 | FLEXIO2_D18 (audio) | — | `0x401F8374` / `0x11049` | peripheral |
| 9 | B1_03 | `0x401F8188` | 4 | FLEXIO2_D19 (audio) | — | `0x401F8378` / `0x11049` | peripheral |
| 10 | AD_B0_01 | `0x401F80C0` | 5 | GPIO1_IO01 (button) | — | `0x401F82B0` / `0xA008` | input (reset-default GDIR=0; no GDIR write for this bit anywhere) |
| 11 | AD_B0_02 | `0x401F80C4` | 5 | GPIO1_IO02 (button) | — | `0x401F82B4` / `0xA008` | input |
| 12 | AD_B0_03 | `0x401F80C8` | 5 | GPIO1_IO03 (button) | — | `0x401F82B8` / `0xA008` | input |
| 13 | AD_B0_09 | `0x401F80E0` | 5 | GPIO1_IO09 (button) | — | `0x401F82D0` / `0xA008` | input |
| 14 | AD_B0_10 | `0x401F80E4` | 5 | GPIO1_IO10 (button) | — | `0x401F82D4` / `0xA008` | input |
| 15 | AD_B1_01 | `0x401F8100` | 5 | GPIO1_IO17 (button) | — | `0x401F82F0` / `0xA008` | input |
| 16 | B1_11 | `0x401F81A8` | 5 | **GPIO2_IO27 (unidentified input)** | — | `0x401F8398` / `0xB008` | **input — GDIR bit 27 cleared at `0xf54c`** |
| 17 | B1_12 | `0x401F81AC` | 5 | GPIO2_IO28 (output) | — | `0x401F839C` / `0x8` | output, LOW |
| 18 | B1_13 | `0x401F81B0` | 5 | GPIO2_IO29 (output) | — | `0x401F83A0` / `0x8` | output, LOW |
| 19 | AD_B1_11 | `0x401F8128` | 5 | GPIO1_IO27 (output) | — | `0x401F8318` / `0x8` | output, LOW at init → HIGH in detect |
| 20 | AD_B1_12 | `0x401F812C` | 5 | GPIO1_IO28 (output) | — | `0x401F831C` / `0x8` | output, LOW at init → HIGH in detect |
| 21 | AD_B1_14 | `0x401F8134` | 5 | GPIO1_IO30 (output) | — | `0x401F8324` / `0x8` | output, LOW |

Notes:
- SION: the mode-1/mode-2 calls pass SION = 1 (A = 1, `[sp+4]`), so the mux values
  written are `0x11` (LPI2C3) and `0x12` (LPI2C1) — mode + input-path-on. The mode-4
  and mode-5 calls pass SION = 0 (B = 0), so mux values are `0x04` / `0x05`.
- Pad cfg `0x8B8` on both I2C pairs has ODE (open-drain) set (bit 11) — consistent
  with I2C. PKE/PUE are 0, so the I2C pull-ups are external resistors, not the pad's.
- The six buttons (rows 10–15) are inputs: no GDIR bit is ever set for GPIO1 bits
  1/2/3/9/10/17. This matches the stock button code: interrupt path reads GPIO1_DR
  bits 1–3 (`0x65d2-0x65f8`, ISR clear at `0x401B8018`) and the poll function `0xe540`
  reads GPIO1_DR bits 9/10/17 (`(DR & 0x20600) ^ 0x200`, 100 ms debounce) — the same
  six buttons `ds03_gpio.h` lists (IO01/02/03/09/10/17). GPIO2_IO19 (B1_03) is read
  at `0xd6d0` (`ubfx #0x13`) but its pad (B1_03, mux `0x401F8188`) is set to mode 4
  FLEXIO2_D19 (row 9) — so the bit-19 read observes the FlexIO pin state, not a
  dedicated button mux. **UNVERIFIED** what drives GPIO2_IO19 / GPIO2_IO27 in the
  product (button? jack detect? charger?); what would settle it: PCB continuity from
  B1_03 / B1_11.
- No pin in this table is a regulator/load-switch enable, a PMIC interrupt, or a
  power-good input. The only outputs are rows 17–21 (the five known GPIOs).

Other board-init actions (all inside `0xf100`, none power-rail related):
- `0xf108` / `0xf10e`: `bl 0x3f30` with `0x11A` and `0x1E` → `0x3f30` → `0x3de0`
  (clock-gate enable, arg `r1` = 3). `0x11A` = `(1<<8)|26` = `kCLOCK_Gpio1`
  (CCGR1 CG13, `fsl_clock.h`); `0x1E` = `(0<<8)|30` = `kCLOCK_Gpio2` (CCGR0 CG15).
  **Board init enables the GPIO1 and GPIO2 peripheral clocks.** GPIO3/4/5 clocks are
  never enabled — consistent with no GPIO3/4/5 use. This is a clock gate, not a
  regulator; listed because a build that omits it would find its GPIO writes dead.
- `0xf69c-0xf6be`: drives all five outputs LOW (verified in §Q4.1).

### Q1.5 GPIO reads (completeness — no hidden output hides among them)

- `0xf6f8` (called once, from DAC-write `0xd258` at `0xd264`): reads GPIO1_DR
  (`0x401B8000`), returns `1 ^ bit27` (sel 0) or `1 ^ bit28` (sel ≠ 0). Read-only.
- `0xe540` (no direct `BL` caller in the image; likely reached via the callback
  dispatcher at `0x55f8`, which `blx`es table entries at `0x20008920/28/30`):
  polls GPIO1_DR bits 9/10/17 with 100 ms delays (`0x188a0`). Read-only.
- `0x65d2-0x65f8` (button ISR region): writes `0x401B8018` (GPIO1_ISR, write-1-to-clear
  for bits 1–3) and reads GPIO1_DR masked with `~0xE`. Interrupt ack + read only.
- `0xeb6c`: reads GPIO1_DR, `BIC`s with `[sp+4]`, stores to `0x20000314`. Read-only.
- `0xd6c0` (called once from startup `0xfc9c`, before I2C init): reads GPIO2_DR bit 19
  (`0xd6d0-0xd6da`), then configures **FlexIO2** (`0x401B0000` = `FLEXIO2_BASE`,
  `MIMXRT1052.h`): writes `0x401B0008` (CTRL), `0x401B0020` (SHIFTSIEN),
  `0x401B0030` (SHIFTSDEN), and via `0x5668`/`0x56f0` the per-channel SHIFTCTL
  (`+0x80`), SHIFTCFG (`+0x100`), TIMCFG (`+0x480`) registers. This is the FlexIO2
  audio (I2S) engine setup for sample rate 48000 (`0xfc86: r0 = 0xBB80`), not power.
  Its `0x401B0000`-base writes are FlexIO2, not GPIO — do not confuse with GPIO1
  (`0x401B8000`).

### Q1.6 I2C slaves: is there a PMIC on any bus?

- I2C init `0xf0e0` (called once, `0xfca0`) creates exactly two instances via `0xec90`
  (only two `BL → 0xec90` sites in the image, both inside `0xf0e0`):
  index 3 at 100,000 Hz (`0xf0e2-0xf0ec`: `r0` = 3, `r1` = `0x186A0`) and index 1 at
  400,000 Hz (`0xf0f0-0xf0fa`: `r0` = 1, `r1` = `0x61A80`). Index 2/4 are never created;
  the handle getter `0xe318` returns NULL for indices 2/4/5/6.
- The only live I2C transfer builders are `0xe5e0` (read) and `0xe8c8` (write), both
  routing through the FreeRTOS transfer `0x179b8` with a handle from `0xe318`.
  - Read `0xe5e0` has 2 callers: `0xd24c` (inside `0xd238`, hardcoded bus 3,
    slave `0x90` = 7-bit `0x48`, the DAC) and `0xce30` (inside the dynamic function
    `0xcde8`, bus/slave/register taken from a caller-supplied struct).
  - Write `0xe8c8` has 3 callers: `0xd27e` (inside `0xd258`, hardcoded bus 3,
    slave `0x90` = DAC — so all 60 `BL → 0xd258` sites are DAC register writes),
    `0xceb4` (inside the dynamic write function `0xce60`), and `0x8d9e` (inside
    `0x8d70`: bus 1, slave `0x78` = 7-bit `0x3C`, the OLED — register = arg 0,
    value = `(arg1 != 0) << 6`, gated on `0x200002D0 == 0`).
  - **Live slaves proven: `0x48` (DAC, LPI2C3) and `0x3C` (OLED, LPI2C1). No other
    slave address appears as a constant anywhere in the I2C paths.**
  - The dynamic functions `0xcde8` (read) / `0xce60` (write) / `0xcee8` (…)
    parse bus/slave/reg from a struct via `0xc730` and could in principle address
    any slave — but they have **no direct `BL` caller anywhere in the image and no
    function-pointer word referencing them** (searched for `0xcde8`/`0xcde9`/`0xce60`/
    `0xce61`/`0xcee8`/`0xcee9` as 32-bit words: zero hits). They are unreachable by any
    direct call in this image. **UNVERIFIED** whether they are reachable via an
    indirect/computed call; what would settle it: a runtime trace or a search for
    computed `BLX` targets. They cannot be the stock PMIC path as shipped, since
    nothing calls them.
- The LPI2C wrapper functions `0x71c8`/`0x71f0`/`0x7208`/`0x7240` likewise have no
  direct `BL` callers (reached via the driver handle table at `0x1b798`, which holds
  the four LPI2C base addresses). Not power-related.

### Q1.7 Clock init (the `0x38xx-0x4c00` region) — PLL and GPR, not PMIC

The function containing `0x397c-0x39a4` writes CCM_ANALOG PLL registers
(`0x400D80A0` ARM PLL, `0x400D80B0`, `0x400D80C0`, `0x400D80E0`, `0x400D8020`) and
SRC `0x400FC060`, i.e. standard `BOARD_BootClockRUN` clock init. Its IOMUXC_GPR
writes are:
- `0x6938` (5 calls, `0x397c-0x39a4`): bitfield setter on `[0x400AC000 + 4]`
  (IOMUXC_GPR1) — fields at shifts 6, 8, 10 (and two variable): `SAI1_MCLK3_SEL`
  (bits 6–7), `SAI2_MCLK3_SEL` (bits 8–9), `SAI3_MCLK3_SEL` (bits 10–11) per
  `MIMXRT1052.h` masks. SAI master-clock source selects — audio clocking, not power.
- `0x67f8` (called at `0x39ba` with `r1` = `0x2000`): sets GPR1 bit 13
  (`ENET_TX_CLK_SEL`). Clock muxing, not power.
- `0x6838` (called at `0x39ae`): writes `[0x400AC000 + 8]` (IOMUXC_GPR2), clearing
  bits 16–25 and bit 26, then setting bit 26 = arg2&1 and bits 16–23 = arg3.
  Exact field meaning **UNVERIFIED** (GPR2 peripheral-stop/clock bits); what would
  settle it: the RT1052 RM GPR2 field table. No evidence of a power function — GPR2
  holds peripheral mux/stop-acknowledge bits, and the DCDC/PMIC registers
  (`0x40080000`, `0x400D8000` PMU fields) are untouched by this code.
- No call in this region touches `0x40080000` (DCDC), `0x400A4000` (PMU), or any
  GPIO. The RT1052's internal DCDC runs on its reset defaults under stock firmware.

---

## Q4. CHIP_EN / DAC-RAIL ENABLE: which GPIO drives DAC CHIP_EN (pin 18), and at what level?

### Verdict

**No GPIO in the stock firmware is labelled or provably wired as CHIP_EN — but the
level/timing evidence narrows it to exactly two candidates, GPIO1_IO27 and GPIO1_IO28,
and excludes everything else.** Stock ends the detect sequence with **IO27 HIGH and
IO28 HIGH (IO30 LOW, GPIO2_IO28/29 LOW)** before the 100 ms settle and the I2C read
at `0x48`. Since the DAC answers I2C under stock, CHIP_EN (active-HIGH, pin 18) is
HIGH at read time — so either IO27 or IO28 drives it (or it is tied to a rail and
both are something else). Ranked: **IO27 first, IO28 second, always-on rail third**
(see §Q4.3). The single most likely wiring, given the sequence shape, is
**IO28 = DAC-rail enable (up first) and IO27 = CHIP_EN (up second)** — but that
assignment of *which is which* is **UNVERIFIED**; only the levels and order are proven.

### Q4.1 The levels, pinned (detect `0xb040`, re-disassembled with callee return values)

Helpers test only bit 0 of the level byte; level 0 → HIGH for the inverted GPIO1
helpers (`0xbf80`, `0xc4d8`), level 0 → LOW for the straight GPIO2 helper (`0xaa10`).

Board init `0xf100` tail (`0xf69c-0xf6be`), with A = `[sp+0xd8]` = 1 (`0xf116`),
B = `[sp+0xdc]` = 0 (`0xf140`):
- `0xf69e`: `bl 0xc4d8` with `r0` = A = 1 → **IO30 LOW**.
- `0xf6a6`: `bl 0xbf80` with `r0` = B = 0 (sel IO27), `r1` = A = 1 → **IO27 LOW**.
- `0xf6ae`: `bl 0xbf80` with `r0` = A = 1 (sel IO28), `r1` = A = 1 → **IO28 LOW**.
- `0xf6b6`: `bl 0xaa10` with `r0` = B = 0 (sel GPIO2_IO28), `r1` = B = 0 → **GPIO2_IO28 LOW**.
- `0xf6be`: `bl 0xaa10` with `r0` = A = 1 (sel GPIO2_IO29), `r1` = B = 0 → **GPIO2_IO29 LOW**.

Detect `0xb040` (`0xb040-0xb08c`), with `[sp+0x2c]` = 1 (`0xb044-0xb046`),
`[sp+0x30]` = 10 (`0xb052-0xb054`), `[sp+0x34]` = 0 (`0xb05a-0xb05c`):
- `0xb048`: `bl 0xc4d8`, `r0` = 1 → **IO30 LOW** (unchanged).
- `0xb04c`: `r0` = `[sp+0x2c]` = 1; `0xb04e`: `bl 0xbf80` (sel IO28).
  `r1` = `0x401B8004` (left by `0xc4d8` at `0xc508-0xc50c`; `r1` untouched by the
  intervening `ldr r0, …` at `0xb04c`). Bit 0 = 0 → **IO28 HIGH**. This is the
  first HIGH in the whole boot.
- `0xb056`: `bl 0x188a0` delay(10). Returns `r1 = 0` (`0x18912: movs r1, #0`;
  ISR early-return path leaves `r1 = ICSR << 23`, bit 0 = 0 as well).
- `0xb05e`: `bl 0xbf80` (sel IO27), `r1` = 0 → **IO27 HIGH**.
- `0xb064`: `bl 0x188a0` delay(2). Returns `r1 = 0` again.
- `0xb06a`: `bl 0xbf80` (sel IO28), `r1` = 0 → **IO28 HIGH** (again).
- `0xb06e`: `r0` = `[sp+0x30]` = 10; `0xb070`: `bl 0xd0b0` wait(10). Returns
  `r1` = 10 (`0xd0d0: ldr r1, [sp, #4]`, the saved argument; bit 0 = 0).
- `0xb076`: `bl 0xbf80` (sel IO27), `r1` = 10 → **IO27 HIGH** (again).
- `0xb07a-0xb07c`: delay(100). No GPIO writes after this point before the read.
- `0xb08c`: `bl 0xd238` — I2C read of DAC register `0x40` at slave `0x48` on LPI2C3.

**State at the I2C read: IO30 LOW, IO27 HIGH, IO28 HIGH, GPIO2_IO28 LOW,
GPIO2_IO29 LOW, GPIO2_IO27 input (undriven).** No other GPIO is driven HIGH anywhere
between reset and the DAC detect read: the startup path `0xfc80` runs, in order,
board init (`0xfc82`), `0xaaa0` (rate check, no register writes), FlexIO2 audio init
`0xd6c0` (`0xfc9c`, no GPIO writes), I2C init `0xf0e0` (`0xfca0`), empty stub `0x10c90`
(`0xfca4`, a bare `bx lr`), `0x55b8` (`0xfca8`, RAM struct + `0xcc78` task/queue
create, no register writes), then detect `0xb040` (`0xfcac`). Post-detect,
`0xcda8` (`0xfcb0`, queue create) and `0xf6c8` (`0xfcb6`, settings reads into
`0x200002E4`/`0x20000710`/`0x200002FC`) run, then `0xfcbc` drives IO30 LOW again
(`r0` = `[sp+0x28]` = 1, set at `0xfc9a`).

### Q4.2 Exclusions (what CHIP_EN is NOT)

- **IO30 (AD_B1_14) is NOT CHIP_EN.** It is LOW at the moment of the I2C read, and
  CHIP_EN is active-HIGH (ES9039Q2M datasheet v0.2.3, pin 18). If IO30 drove CHIP_EN,
  the DAC would be powered down during the read — yet stock reads it successfully.
  IO30's behaviour (LOW at boot and in 9 of 10 UI-loop sites; HIGH only at `0x1020e`,
  level 0 from `[sp+4]` = 0 set at `0x10206`, in a branch that first issues a FreeRTOS
  transfer at `0x10208`) fits the prior amp-PDB hypothesis (LOW = amp powered down /
  muted, HIGH = amp on). The `0x1020e` HIGH is **probable, not fully proven** (it
  depends on `0x179b8` leaving `[sp+4]` = 0); it does not affect the pre-detect
  conclusion either way.
- **GPIO2_IO28 / GPIO2_IO29 (B1_12/13) are NOT CHIP_EN.** Both are LOW from board init
  and are never written again (only two `BL → 0xaa10` sites in the image, both in
  board init; no other DR_SET/CLEAR/GDIR write touches GPIO2 bits 28/29). A
  CHIP_EN driven by either would be LOW at read time — contradiction, as above.
- **GPIO2_IO27 (B1_11) is NOT CHIP_EN.** It is configured as an **input**
  (GDIR bit 27 cleared at `0xf54c`) and never driven. Whatever it senses, it cannot
  enable the DAC.
- **IO27 / IO28 are NOT the DAC MODE pin (pin 29).** MODE must be GND for I2C mode;
  both pins end HIGH before the read, and the DAC does answer in I2C mode — so
  neither drives MODE (MODE is presumably strapped to GND on the PCB).
  **UNVERIFIED** without continuity; what would settle it: continuity from DAC pin 29.
- **IO27 / IO28 vs ADDR0/ADDR1 (pins 20/19):** if either drove an ADDR pin HIGH, the
  I2C address could differ from `0x48` — but stock reads `0x48` successfully with
  both pins HIGH, so any ADDR wiring is consistent with address `0x48` at those
  levels. **UNVERIFIED** which (if any) GPIO touches ADDR0/1; what would settle it:
  the ES9039Q2M ADDR truth table + continuity from pins 19/20.
- **No GPIO drives a DAC-rail regulator enable directly provable from code:** the
  only pins that change level before the read are IO27/IO28 (LOW→HIGH). If a rail
  regulator/load-switch enable exists, it is one of those two pins (or the rails are
  always-on — §Q4.3).

### Q4.3 The three candidates, ranked

**Candidate 1 — GPIO1_IO27 (AD_B1_11) = CHIP_EN (strongest).**
Evidence: LOW at board init, then driven HIGH twice in detect (`0xb05e` after the
10 ms delay, `0xb076` after the ~10 ms wait) with the final HIGH immediately before
the 100 ms settle and the read — the shape of a power-cycle/enable pulse followed by
a settle delay, which is exactly what an active-HIGH enable needs. It is also the pin
the DAC-write gate polls: `0xd258` calls `0xf6f8` with the register number as
selector, and for register 0 reads IO27 (`0xf706-0xf71a`: `1 ^ bit27`); a write
proceeds only if the read returns 0, i.e. only if the selected pin is HIGH
(`0xd268: cbz`). That gate shows stock treats IO27/IO28 HIGH as "DAC alive" —
consistent with (not proof of) an enable role.
**UNVERIFIED** as CHIP_EN: the pin's function is not named anywhere in the image;
what would settle it: continuity from ES9039Q2M pin 18 to AD_B1_11, or scoping pin 18
against AD_B1_11 during a stock boot (they must rise together, pin 18 following
AD_B1_11 with no other delay).

**Candidate 2 — GPIO1_IO28 (AD_B1_12) = CHIP_EN (second).**
Evidence: the FIRST pin driven HIGH in the detect sequence (`0xb04e`, immediately
after IO30 LOW, before any delay) and re-driven HIGH at `0xb06a`; HIGH at read time.
If IO28 is CHIP_EN, then IO27 must be something else that also has to be HIGH
(unknown function — e.g. a second enable, an un-mute, or a rail enable for the analog
section). The "first HIGH" timing fits an enable that comes up before the 10 ms
delay; the "second HIGH" (IO27) then fits a downstream enable.
**UNVERIFIED** as CHIP_EN, same settler as Candidate 1: continuity pin 18 → AD_B1_12,
or scope correlation. Candidates 1 and 2 are mutually exclusive as *the* CHIP_EN
only if pin 18 has a single driver; if pin 18 is tied to a rail, both are something
else (Candidate 3).

**Candidate 3 — CHIP_EN tied HIGH to a rail / always-on; IO27/IO28 are other functions.**
Evidence for: no firmware string, comment, or register names CHIP_EN; the stock
firmware contains no regulator control at all (§Q1), so the DAC rails
(AVCC_DAC1 pin 1, AVCC_DAC2 pin 8, AVDD pin 10, VCCA pin 31 — all 3.3 V) must be
always-on from USB power or enabled by hardware the firmware never touches. If the
rails are always-on, CHIP_EN may equally be strapped HIGH on the PCB, and IO27/IO28
would then be e.g. DAC mute / amp controls / second-chip enables.
Evidence against as the *whole* story: the new build replicates the GPIO sequence
and still gets no ACK on any bus — if CHIP_EN were purely strapped and the rails
always-on, the GPIO sequence would be irrelevant to ACK, and the failure would have
to be elsewhere (wrong I2C pads — see bench check B4 — or the build's LPI2C3/GPIO
clocking). The stock sequence's deliberate LOW→HIGH on IO27/IO28 with a 100 ms
settle strongly suggests at least one of them gates something the DAC needs.
**UNVERIFIED**; what would settle it: (a) continuity pin 18 → rail vs pin 18 → a
GPIO pad; (b) voltmeter on pin 18 with USB plugged but the MCU held in reset / in
ROM SDP mode (VID `1FC9` PID `0x0130`, entered by holding Volume Down = GPIO1_IO02,
AD_B0_02, at boot): if pin 18 is HIGH with no firmware running, it is strapped /
always-on; if it is LOW until the firmware drives IO27/IO28 HIGH, it is
GPIO-driven; (c) the four rail pins under stock vs build (bench check B1).

### Q4.4 One more gate worth knowing (DAC *writes*, post-detect)

`0xd258` (DAC register write, bus 3, slave `0x90`) first calls `0xf6f8` with the
register number as selector (`0xd264`) and returns 0 without writing unless the
selected pin reads HIGH: register 0 is gated on IO27 HIGH, all other registers on
IO28 HIGH (`0xd268-0xd27e`). So even after a successful detect, DAC configuration
writes silently do nothing unless IO27 (for reg 0) / IO28 (for the rest) is HIGH.
This does not affect the detect read (`0xd238` has no such gate), but a build that
leaves IO27/IO28 LOW would fail to configure the DAC even if the read somehow
passed. All 60 `BL → 0xd258` sites pass through this gate.

---

## Ranked bench checks (stock vs new build, exact pins)

Pads use the corrected map (§0). "Stock" = V9.76E running; "build" = the new build.
All multimeter checks are DC volts to GND; scope/logic-analyzer where noted.

- **B1 — DAC rails + CHIP_EN, stock vs build (kills or confirms the power hypothesis).**
  ES9039Q2M: AVCC_DAC1 pin 1, AVCC_DAC2 pin 8, AVDD pin 10, VCCA pin 31 (expect
  3.3 V), CHIP_EN pin 18 (expect HIGH under stock at/after the detect read).
  Measure all five under stock, then under the build, at the same point (just before
  the first I2C start). If a rail is 3.3 V under stock but 0 V under the build, the
  rail is gated by something the build omits — and since stock firmware has no
  regulator control, the gate must be one of the five GPIOs (or a clock/init
  difference, B5). If all rails are 3.3 V under both and CHIP_EN is HIGH under both,
  power is exonerated and the fault is signalling (B4/B6).
- **B2 — Continuity, power off (settles Q4 outright).**
  ES9039Q2M pin 18 → ? If it lands on AD_B1_11, Candidate 1 is proven; on AD_B1_12,
  Candidate 2 is proven; on a 3.3 V rail, Candidate 3 is proven. Same session:
  pins 15/16 (SCL/SDA) → expect AD_B1_07/AD_B1_06; pins 19/20 (ADDR1/ADDR0) →
  strap or GPIO; pin 29 (MODE) → expect GND. Also ES9603Q pin 23 (AMP_PDB) →
  expect AD_B1_14 (IO30); pins 27/28 (BIAS_CTRL1/2) → expect B1_12/13.
- **B3 — Scope the three GPIO1 pins on a stock boot (confirms §Q4.1 empirically).**
  AD_B1_14 (IO30), AD_B1_12 (IO28), AD_B1_11 (IO27) from power-on through the first
  I2C start on AD_B1_06/07. Expect: all three LOW at board init; IO30 stays LOW;
  IO28 rises HIGH first; IO27 rises HIGH after ~10 ms and again after ~10 ms; both
  HIGH through the 100 ms settle to the first START. Any deviation (e.g. IO27 never
  rising) falsifies the static level derivation. Repeat under the build: if IO27/IO28
  do not reach HIGH before its first I2C start, the build's GPIO sequence — not the
  DAC or the rails — is the fault.
- **B4 — Verify which pads the NEW BUILD muxes for LPI2C3 (cheap, high value).**
  Stock puts LPI2C3 SDA/SCL on AD_B1_06/AD_B1_07 (mode 1, daisy 2, pad `0x8B8`).
  The prior (wrong) guess was SD_B1_09/10. If the build muxes SD_B1_09/10, it is
  talking on pads the DAC is not wired to — that alone explains no-ACK on every bus
  with a perfect GPIO sequence. Check the build's pin-mux table (or scope both pad
  pairs at boot: the pair carrying 100 kHz traffic addressed to `0x48` is the live one).
- **B5 — GPIO peripheral clocks in the new build.**
  Stock enables GPIO1 clock (CCGR1 CG13, `0x3f30(0x11A)`) and GPIO2 clock (CCGR0
  CG15, `0x3f30(0x1E)`) at the top of board init (`0xf108`, `0xf10e`). If the build
  omits these gates, its GPIO DR/GDIR writes are dead and IO27/IO28 never move —
  check the build's CCM CCGR1/CCGR0 values (or simply confirm B3 under the build).
- **B6 — Scope the stock I2C traffic to confirm the pad map.**
  100 kHz START to `0x48` + register `0x40` read should appear on AD_B1_06 (SDA) /
  AD_B1_07 (SCL) ~100 ms after IO27's final rise; 400 kHz traffic to `0x3C` should
  appear on SD_B1_04 (SCL) / SD_B1_05 (SDA). If the `0x48` traffic is on a different
  pair, the pad map in §Q1.4 is wrong and B2's continuity result governs.
- **B7 — CHIP_EN with no firmware running (separates strap from GPIO drive).**
  Hold Volume Down (GPIO1_IO02, AD_B0_02) at boot to enter ROM SDP mode, then measure
  ES9039Q2M pin 18 and the four rails. HIGH rails + HIGH pin 18 with no firmware
  running ⇒ always-on/strapped (Candidate 3). LOW pin 18 until the firmware runs ⇒
  GPIO-driven (Candidates 1/2).
- **B8 — The two unidentified inputs (completeness, low priority for the DAC).**
  GPIO2_IO27 (B1_11) and GPIO2_IO19 (B1_03, read at `0xd6d0`): log their levels
  under stock during boot and playback. If either moves with USB plug / jack insert /
  button press, note what drives it; if either is a rail-enable feedback (power-good),
  it belongs in the power story. Continuity from B1_11 / B1_03 settles it.
- **B9 — DAC-write gate sanity (post-detect, if the build ever gets an ACK).**
  Confirm IO27 and IO28 are HIGH while the build writes DAC registers; per `0xd258`
  + `0xf6f8`, a LOW IO28 silently drops every DAC config write except register 0
  (which needs IO27 HIGH). Scope IO27/IO28 during the build's DAC-init writes.

## Method notes / limits

- `BL`/`B` scans cover direct branches only. Indirect calls (`BLX` through a
  register, function-pointer tables) cannot be enumerated statically; the two
  dynamic-I2C functions (`0xcde8`/`0xce60`) and the poll function `0xe540` have no
  direct caller, and the callback dispatcher at `0x55f8` (`blx r2` through tables at
  `0x20008920/28/30`) is the only indirect-call site examined. If a PMIC path hid
  behind a computed call, this audit would miss it — but no string, constant, slave
  address, or register access supports one.
- The reset entry is the vector table at file offset `0x2000` (SP `0x20020000`,
  Reset_Handler `0x2415` → `0x2414`); the path from reset to the `0xfc80` startup
  flow was not fully traced (no direct `BL`/`B` to `0xfc80` exists; it is likely
  reached via a task-creation table). The *order inside* `0xfc80` is established
  (`0xfc82` board init → `0xfc9c` FlexIO2 init → `0xfca0` I2C init → `0xfcac`
  detect), which is what Q1/Q4 depend on.
- Pad-config values are quoted raw (`0x8B8`, `0x110B9`, `0x11049`, `0xA008`,
  `0xB008`, `0x8`); only the ODE bit of `0x8B8` was decoded (bit 11 = 1, open-drain,
  consistent with I2C). Full pad-electrical decode was not needed for either question.
- The V2.21 image was not re-audited (prior finding: 96.5% identical, GPIO call
  sites byte-identical); these conclusions are for V9.76E only.
