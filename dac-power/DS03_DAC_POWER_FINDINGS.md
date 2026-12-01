# How the DS03 DAC gets powered and enabled in real life (stock V9.76E)

**Source:** `~/workspace/kh-fw/DS03_FIRMWARE.BIN` (stock V9.76E, 122,880 B; file offset = address, base 0).
**Method:** read-only disassembly (Capstone Thumb-2 + GNU objdump cross-checks, `movw`/`movt` pattern scans, `BL` scans). No firmware written, modified, built or flashed.
**Worker reports:** [worker-a-pmic-chipen.md](sandbox://workspace/ds03-dac-power/worker-a-pmic-chipen.md) (Q1 + Q4),
[worker-b-lpi2c2.md](sandbox://workspace/ds03-dac-power/worker-b-lpi2c2.md) (Q2),
[worker-c-sequence-straps.md](sandbox://workspace/ds03-dac-power/worker-c-sequence-straps.md) (Q3 + Q5).
Three independent workers, all three agree on every headline finding below.

## Verdict (one paragraph)

In real life under stock, the DAC is **not powered by any firmware-controlled regulator — the stock
firmware contains no PMIC, LDO, DCDC, load-switch or rail-enable control of any kind** — so its four
3.3 V rails (AVCC_DAC1 pin 1, AVCC_DAC2 pin 8, AVDD pin 10, VCCA pin 31) are always-on from USB
power or enabled by hardware the firmware never touches. What the firmware *does* do is **enable
the DAC with two GPIO lines, GPIO1_IO27 (AD_B1_11) and GPIO1_IO28 (AD_B1_12)**: board init drives
all five control GPIOs LOW, then the detect function releases IO28 HIGH first and IO27 HIGH
second (delays 10 ms, 2 ms, ~10 µs, then a 100 ms settle) before the first I2C read — so CHIP_EN
(pin 18, active-HIGH) is HIGH at read time, driven by IO27 (strongest candidate) or IO28, or
strapped to a rail. The DAC only answers I2C when those two lines are HIGH **and** the I2C traffic
is on the correct pads, **AD_B1_06 (SDA) / AD_B1_07 (SCL), LPI2C3**. The build's no-ACK on every
bus is therefore explained by one or both of two causes, both traceable to the old audit's errors:
**(a) driving IO27/IO28 LOW** (the old docs said the detect sequence drives them LOW — it drives
them HIGH), which holds the DAC off, or **(b) muxing LPI2C3 onto SD_B1_09/10** (the old docs'
wrong pad guess), which talks on pads the DAC is not wired to. LPI2C2 and any PMIC path are
provably uninvolved.

## Corrections to the prior audit (read first — these change the bench picture)

All three workers independently derived these; they supersede the corresponding statements in
`DS03_DAC_DETECT_FINDINGS.md` / `DS03_GAIN_GPIO_FINDINGS.md`. The mux *addresses* in the prior
findings were right; the *pad names and modes* derived from them were shifted, because the IOMUXC
mux array starts at offset `0x14`, not `0x00` (pad index N → mux reg `0x401F8014 + 4N`).

1. **DAC I2C is AD_B1_06 (SDA) / AD_B1_07 (SCL), NOT SD_B1_09/10.** Board init sets mux
   `0x401F8114` mode 1, daisy `0x401F84E0` val 2, pad `0x401F8304` (call `0xf1d4`) and mux
   `0x401F8118` mode 1, daisy `0x401F84DC` val 2, pad `0x401F8308` (call `0xf200`). SDK header
   confirms byte-for-byte (`IOMUXC_GPIO_AD_B1_06_LPI2C3_SDA`, `IOMUXC_GPIO_AD_B1_07_LPI2C3_SCL`).
   Daisy indices 58/59 are `LPI2C3_SCL/SDA_SELECT_INPUT`. The prior "SD_B1_09/10 are the prime
   candidates" guess is **wrong**. The bench facts agree (LPI2C3 "mux 0x11, daisy 2, pad 0x08B8").
2. **OLED I2C is SD_B1_04 (SCL) / SD_B1_05 (SDA), NOT SD_B1_09/10.** Mux `0x401F81E4`/`0x401F81E8`
   mode 2, daisy `0x401F84CC`/`0x401F84D0` val 0, pad `0x401F83D4`/`0x401F83D8` (calls `0xf142`/`0xf170`).
3. **GPIO1_IO27/28/30 are mode-5 GPIO at mux `0x401F8128`/`0x401F812C`/`0x401F8134`, NOT mode-1.**
   The mode-1 pins at `0x401F8114`/`0x401F8118` are the LPI2C3 lines (correction 1).
4. **The detect-sequence GPIO levels ARE statically determinable — the prior "r1-dependent, do not
   guess" caveat is resolved.** Delay `0x188a0` returns `r1 = 0` on every path (`0x18912: movs r1, #0`;
   ISR early-return leaves `r1 = ICSR << 23`, bit 0 also 0); wait `0xd0b0` returns `r1 = 10`
   (`0xd0d0: ldr r1, [sp, #4]`); helper `0xc4d8` leaves `r1 = 0x401B8004`. The helpers test only
   bit 0. Net result before the I2C read: **IO30 LOW, IO28 HIGH, IO27 HIGH**. All four GPIO writes
   in `0xb040` are pinned — independently derived by workers A and C (C with GNU-objdump verification
   of the callee tails).
5. **The third delay is ~10 µs, not ~10 ms.** `0xd0b0(10)` polls GPT1 CNT (`0x401EC024`); GPT1 is set
   up at clock init with prescaler = (IPG_Hz / 1,000,000 − 1), so CNT ticks at ~1 MHz.
6. **`ds03_gpio.h` ("GPIO2 boot HIGH") is still contradicted by the disassembly.** Board init drives
   GPIO2_IO28/IO29 LOW (level B = 0 through the straight helper `0xaa10`, `0xf6b6`/`0xf6be`).
7. **There is a sixth configured GPIO: GPIO2_IO27 (pad B1_11) as INPUT.** Board init clears bit 27
   of GPIO2_GDIR (`0x401BC004`) at `0xf54c`; its pad (mux `0x401F81A8`, mode 5, pad `0x401F8398`,
   cfg `0xB008`) is set at `0xf528`/`0xf544`. It is never driven. Function unknown.
8. **CCM_CCGR2 is `0x400FC070`** (RM §14.7.23; LPI2C2 gate = CG4, bits 9:8) — the earlier
   `0x400FC06C` was CCGR1. (Worker B correction.)

Minor worker disagreement, disclosed: worker A lists pad B1_03 as mode 4 (FLEXIO2_D19, pad
`0x11049`); workers B and C list it as mode 5 (GPIO2_IO19, pad `0x0`). Reconciled as **mode 5,
GPIO2_IO19** per B+C (and the firmware reads GPIO2_DR bit 19 at `0xd6d0`); settle by reading mux
register `0x401F8188`. Button pad-config values are quoted `0xA008` by workers A/C and `0x1A008`
by worker B — immaterial.

---

## Q1. REGULATOR / PMIC CONTROL: is there any power-management control beyond the five known GPIOs?

### Verdict

**No. There is no PMIC, regulator, DCDC, load-switch, or power-rail control anywhere in the stock
firmware.** No PMIC string, no PMIC I2C slave, no DCDC/PMU register access, no GPIO beyond the five
known outputs (+ one input) is ever written. The only power-adjacent firmware actions are (a) the
five GPIO outputs themselves, (b) clock gating for GPIO1/GPIO2, and (c) clock-tree init (PLL + SAI
MCLK mux selects). The DAC rails are therefore either always-on from USB power or enabled by
hardware, not by firmware.

### Q1.1 String search (whole 122,880 B image, case-insensitive, min length 4)

| term | hits |
|---|---|
| `PF1550`, `PCA`, `TPS`, `LDO`, `regulat`, `PMIC`, `power`, `DCDC`, `load switch`, `PF15`, `BD718`, `DA906`, `AXP`, `SY800`, `MP216`, `RT5`, `EN_`, `CHIP_EN`, `chip_en`, `PDB` | **0 each** |
| `enable` | 1 — at `0x1c2a1`, a UI menu string (`… "reserved" / "enable" / "disable" / "l-phase fast roll-off" …`, `0x1c240–0x1c340`). A display option, not a regulator. |
| `reset` / `RESET` | 4 — all UI strings: `0x1dcb4 "pGFACTORY RESET"`, `0x1dcdd "RESET PRESS C"`, `0x1dd5e "RESET DONE"`, `0x1dd88 "CONFIRM RESET"`. Factory-reset menu only. |

No PMIC part number, no regulator vocabulary, no enable-line name exists in the image. Worker B's
independent strings scan (623 lines) also found zero hits for pmic / charger / fuel / touch /
battery / BQ / AXP / SY / EEPROM / AT24 / RTC / PCF / DS32 / ES8311 / sensor / temp — the only I2C
devices named anywhere are the ESS DAC (bus 3) and the OLED (bus 1).

### Q1.2 Register-address scan (`movw`/`movt` pairs, whole image)

| address | result |
|---|---|
| GPIO1 DR `0x401B8000` | 7 sites, **all reads**: `0x65ea`, `0xe54a`, `0xe576`, `0xe5a4`, `0xeb6c`, `0xf706`, `0xf720`. No DR write. |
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
| CCM_ANALOG `0x400D8000` | 8 sites: `0x37be`, `0x3870`, `0x4578`, `0x4590`, `0x462a`, `0x4bac`, `0x4be4`, `0x4bf6` — all inside clock init (PLL_ARM / PLL_SYS / PLL_USB: `0x400D80A0`, `0x400D80B0`, `0x400D80C0`, `0x400D80E0`, `0x400D8020`). PLL/clock init, not power-rail control. No `0x4008xxxx` constant anywhere. |
| LPI2C3 base `0x403F8000` | 3 sites: `0x66ce`, `0x720a`, `0x722c` (LPI2C driver internals / wrapper `0x7208`). |
| Literal-pool word search | No word equal to any GPIO3/4/5, DCDC, PMU, SNVS, SRC, or IOMUXC_GPR address. Only LPI2C base words appear, in the driver table at `0x1b798` (`0x403F0000`, `0x403F4000`, `0x403F8000`, `0x403FC000` = LPI2C1–4). |

### Q1.3 All callers of the three GPIO helpers (32-bit Thumb `BL` scan, whole image)

| helper | call sites (complete) |
|---|---|
| `0xbf80` GPIO1_IO27/28 | 6: `0xb04e`, `0xb05e`, `0xb06a`, `0xb076` (detect `0xb040`), `0xf6a6`, `0xf6ae` (board init). |
| `0xc4d8` GPIO1_IO30 | 10: `0xb048` (detect), `0xf69e` (board init), `0xfcbc`, `0xfdd6`, `0xfe38`, `0xfe66`, `0x10138`, `0x101dc`, `0x1020e`, `0x10236` (UI loop `0xfc80–0x1024c`). |
| `0xaa10` GPIO2_IO28/29 | 2: `0xf6b6`, `0xf6be` (board init only). |

No other function writes any of the five outputs. There is no fourth helper and no direct
DR_SET/DR_CLEAR write outside the three helpers. Helper semantics re-verified by full disassembly
(`0xbf80–0xc00c`, `0xc4d8–0xc51a`, `0xaa10–0xaa9c`): each takes (selector, level), writes DR_SET or
DR_CLEAR for exactly one mask, then ORs the same mask into GDIR (direction → output) on every call.

| helper | pin | mask | polarity |
|---|---|---|---|
| `0xbf80` sel=0 | GPIO1_IO27, AD_B1_11 | `0x08000000` | inverted: level 1 → LOW (`0xbf9c` DR_CLEAR), level 0 → HIGH (`0xbfac` DR_SET) |
| `0xbf80` sel≠0 | GPIO1_IO28, AD_B1_12 | `0x10000000` | inverted: level 1 → LOW (`0xbfd8`), level 0 → HIGH (`0xbfe8`) |
| `0xc4d8` | GPIO1_IO30, AD_B1_14 | `0x40000000` | inverted: level 1 → LOW (`0xc4f8`), level 0 → HIGH (`0xc4e8`) |
| `0xaa10` sel=0 | GPIO2_IO28, B1_12 | `0x10000000` | straight: level 1 → HIGH (`0xaa2c`), level 0 → LOW (`0xaa3c`) |
| `0xaa10` sel≠0 | GPIO2_IO29, B1_13 | `0x20000000` | straight: level 1 → HIGH (`0xaa68`), level 0 → LOW (`0xaa78`) |

### Q1.4 Board init `0xf100` end-to-end: all 21 SetPinMux calls verified

`0x6900` = `IOMUXC_SetPinMux(mux_reg, mode, daisy_reg, daisy_val, …, SION)`: writes
`*mux_reg = (mode & 7) | ((SION & 1) << 4)` (`0x6912–0x6924`) and, if the daisy reg is nonzero,
`*daisy_reg = daisy_val` (`0x6926–0x6930`). `0x68a0` = `IOMUXC_SetPinConfig`: writes the
pad-config value into the pad register (`0x68b2–0x68bc`). `BL` scan: `0x6900` has exactly 21 call
sites, `0x68a0` exactly 21, **all inside board init `0xf100–0xf698`** — pin muxing happens nowhere
else. Pad names/modes cross-checked against `fsl_iomuxc.h` macros (mux reg, mode, daisy reg/val,
pad reg all match the SDK macro for that pad+function).

| # | pad | mux reg | mode (ALT) | function | daisy reg / val | pad reg / cfg | direction |
|---|---|---|---|---|---|---|---|
| 1 | SD_B1_04 | `0x401F81E4` | 2 | LPI2C1_SCL (OLED) | `0x401F84CC` / 0 | `0x401F83D4` / `0x8B8` | peripheral |
| 2 | SD_B1_05 | `0x401F81E8` | 2 | LPI2C1_SDA (OLED) | `0x401F84D0` / 0 | `0x401F83D8` / `0x8B8` | peripheral |
| 3 | AD_B1_06 | `0x401F8114` | 1 | **LPI2C3_SDA (DAC)** | `0x401F84E0` / 2 | `0x401F8304` / `0x8B8` | peripheral |
| 4 | AD_B1_07 | `0x401F8118` | 1 | **LPI2C3_SCL (DAC)** | `0x401F84DC` / 2 | `0x401F8308` / `0x8B8` | peripheral |
| 5 | B0_12 | `0x401F816C` | 4 | FLEXIO2_D12 (audio) | — | `0x401F835C` / `0x110B9` | peripheral |
| 6 | B0_13 | `0x401F8170` | 4 | FLEXIO2_D13 (audio) | — | `0x401F8360` / `0x110B9` | peripheral |
| 7 | B1_01 | `0x401F8180` | 4 | FLEXIO2_D17 (audio) | — | `0x401F8370` / `0x11049` | peripheral |
| 8 | B1_02 | `0x401F8184` | 4 | FLEXIO2_D18 (audio) | — | `0x401F8374` / `0x110B9` | peripheral |
| 9 | B1_03 | `0x401F8188` | 5 | GPIO2_IO19 (input, read at `0xd6d0`) | — | `0x401F8378` / `0x0` | input |
| 10 | AD_B0_01 | `0x401F80C0` | 5 | GPIO1_IO01 (button) | — | `0x401F82B0` / `0xA008` | input |
| 11 | AD_B0_02 | `0x401F80C4` | 5 | GPIO1_IO02 (button, Vol Down → SDP) | — | `0x401F82B4` / `0xA008` | input |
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

Notes: SION is 1 for the four I2C pins only, so the mux values written are `0x11` (LPI2C3) and
`0x12` (LPI2C1); mode-4/mode-5 calls pass SION = 0, so mux values are `0x04` / `0x05`. Pad cfg
`0x8B8` on both I2C pairs has ODE (open-drain) set (bit 11) — consistent with I2C; PKE/PUE are 0,
so the I2C pull-ups are external resistors, not the pad's. The six buttons (rows 10–15) are
inputs: no GDIR bit is ever set for GPIO1 bits 1/2/3/9/10/17 — matching the stock button code
(interrupt path reads GPIO1_DR bits 1–3 at `0x65d2–0x65f8`; poll function `0xe540` reads GPIO1_DR
bits 9/10/17 with 100 ms debounce). No pin in this table is a regulator/load-switch enable, a
PMIC interrupt, or a power-good input. The only outputs are rows 17–21 (the five known GPIOs).

Other board-init actions (all inside `0xf100`, none power-rail related):
- `0xf108` / `0xf10e`: `bl 0x3f30` with `0x11A` and `0x1E` → `0x3f30` → `0x3de0` (clock-gate
  enable, arg `r1` = 3). Decoded as `kCLOCK_Gpio1` (CCGR1 CG13) and `kCLOCK_Gpio2` (CCGR0 CG15)
  per the `fsl_clock.h` enum (worker A). **UNVERIFIED** per worker C (exact gate IDs not fully
  traced) — settle by checking the enum in `fsl_clock.h`. Either way this is a clock gate, not
  a regulator; listed because a build that omits it would find its GPIO writes dead. GPIO3/4/5
  clocks are never enabled — consistent with no GPIO3/4/5 use.
- `0xf69c–0xf6be`: drives all five outputs LOW (see §Q4.1).

### Q1.5 I2C slaves: is there a PMIC on any bus?

- I2C init `0xf0e0` (called once, `0xfca0`) creates exactly two instances via `0xec90` (only two
  `BL → 0xec90` sites in the image, both inside `0xf0e0`): index 3 at 100,000 Hz (`0xf0e2–0xf0ec`:
  `r0` = 3, `r1` = `0x186A0`) and index 1 at 400,000 Hz (`0xf0f0–0xf0fa`: `r0` = 1,
  `r1` = `0x61A80`). Index 2/4 are never created; the handle getter `0xe318` returns NULL for
  indices 2/4/5/6.
- The only live I2C transfer builders are `0xe5e0` (read) and `0xe8c8` (write), both routing
  through the FreeRTOS transfer `0x179b8` with a handle from `0xe318`.
  - Read `0xe5e0` has 2 callers: `0xd24c` (inside `0xd238`, hardcoded bus 3, slave `0x90` =
    7-bit `0x48`, the DAC) and `0xce30` (inside the dynamic function `0xcde8`, bus/slave/register
    taken from a caller-supplied struct).
  - Write `0xe8c8` has 3 callers: `0xd27e` (inside `0xd258`, hardcoded bus 3, slave `0x90` = DAC
    — so all 60 `BL → 0xd258` sites are DAC register writes), `0xceb4` (inside the dynamic
    write function `0xce60`), and `0x8d9e` (inside `0x8d70`: bus 1, slave `0x78` = 7-bit
    `0x3C`, the OLED — register = arg 0, value = `(arg1 != 0) << 6`, gated on `0x200002D0 == 0`).
  - **Live slaves proven: `0x48` (DAC, LPI2C3) and `0x3C` (OLED, LPI2C1). No other slave address
    appears as a constant anywhere in the I2C paths.**
  - The dynamic functions `0xcde8` (read) / `0xce60` (write) / `0xcee8` (…) parse bus/slave/reg
    from a struct via `0xc730` and could in principle address any slave — but they have **no
    direct `BL` caller anywhere in the image and no function-pointer word referencing them**
    (searched for `0xcde8`/`0xcde9`/`0xce60`/`0xce61`/`0xcee8`/`0xcee9` as 32-bit words: zero
    hits). They are unreachable by any direct call in this image. **UNVERIFIED** whether they are
    reachable via an indirect/computed call; what would settle it: a runtime trace or a search
    for computed `BLX` targets. They cannot be the stock PMIC path as shipped, since nothing
    calls them. (These are the debug-UART console commands `i2c_read_byte` / `i2c_write_byte`,
    command table at `0x1c941` — see §Q2.)
- The LPI2C wrapper functions `0x71c8`/`0x71f0`/`0x7208`/`0x7240` likewise have no direct `BL`
  callers (reached via the driver handle table at `0x1b798`, which holds the four LPI2C base
  addresses). Not power-related.

### Q1.6 Clock init (the `0x38xx–0x4c00` region) — PLL and GPR, not PMIC

The function containing `0x397c–0x39a4` writes CCM_ANALOG PLL registers (`0x400D80A0` ARM PLL,
`0x400D80B0`, `0x400D80C0`, `0x400D80E0`, `0x400D8020`) and SRC `0x400FC060`, i.e. standard
`BOARD_BootClockRUN` clock init. Its IOMUXC_GPR writes are:
- `0x6938` (5 calls, `0x397c–0x39a4`): bitfield setter on `[0x400AC000 + 4]` (IOMUXC_GPR1) —
  fields at shifts 6, 8, 10: `SAI1_MCLK3_SEL` (bits 6–7), `SAI2_MCLK3_SEL` (bits 8–9),
  `SAI3_MCLK3_SEL` (bits 10–11) per `MIMXRT1052.h`. SAI master-clock source selects — audio
  clocking, not power.
- `0x67f8` (called at `0x39ba` with `r1` = `0x2000`): sets GPR1 bit 13 (`ENET_TX_CLK_SEL`).
  Clock muxing, not power.
- `0x6838` (called at `0x39ae`): writes `[0x400AC000 + 8]` (IOMUXC_GPR2), clearing bits 16–25
  and bit 26, then setting bit 26 = arg2&1 and bits 16–23 = arg3. Exact field meaning
  **UNVERIFIED** (GPR2 peripheral-stop/clock bits); what would settle it: the RT1052 RM GPR2
  field table. No evidence of a power function — GPR2 holds peripheral mux/stop-acknowledge
  bits, and the DCDC/PMIC registers (`0x40080000`, `0x400D8000` PMU fields) are untouched.
- No call in this region touches `0x40080000` (DCDC), `0x400A4000` (PMU), or any GPIO. The
  RT1052's internal DCDC runs on its reset defaults under stock firmware.

---

## Q2. LPI2C2: what is on it in stock firmware?

### Verdict

**LPI2C2 is provably unused by stock firmware. There is no device on it, no PMIC, no DAC power
path through it.** The stuck-low SDA on SD_B1_10 cannot be a symptom of a stock-driven PMIC
enable. Under stock, SD_B1_10 is an unmuxed GPIO at reset default — stock never drives it, never
reads it, and nothing on the stock I2C side can hold it low. If SD_B1_10 is low on the bench, the
cause is board-level (something wired to that net) or the **new build** muxing/driving it
differently from stock — not stock firmware behaviour.

### Evidence

- **No init:** `0xf0e0` creates only idx1 (OLED, 400 kHz) and idx3 (DAC, 100 kHz); create fn
  `0xec90` has an explicit no-op branch for idx2 (`0xecc2–0xecc4` → `0xed4a`). Second init fn
  `0x6660` also explicitly skips idx2 (`0x66cc` → `0x66fc`) and is itself unreachable dead code
  (zero BL/B.W/data-word references).
- **No handle:** getter `0xe318` returns NULL for idx2 by explicit jump-table entry (`0xe342` →
  `0xe358`); no idx2 handle slot exists anywhere (`0x20000304`/`0x20000308` are idx1/idx3 only).
- **No callers:** zero autonomous transfers with bus index 2. Only the debug-UART console
  commands `i2c_read_byte` (`0xcde8`) / `i2c_write_byte` (`0xce60`, table at `0x1c941`) accept an
  arbitrary bus index — they have no callers and run only when a human types on the debug UART.
- **No pins:** no LPI2C2-capable pad (SD_B1_10/11, B0_04/05) is ever muxed; the LPI2C2 daisy
  registers `0x401F84D4`/`0x401F84D8` are never referenced by any instruction in the image. IRQ 29
  is never enabled (NVIC_EnableIRQ `0xa218` / SetPriority `0xa350` called only inside dead
  `0x6660`; no `movs r0,#29` anywhere in the image). The vector-table handler (`vec[45]` →
  stub `0x24bd` → `0x71f0`) is the standard NXP weak-handler stub, not evidence of use.
- **No device strings:** zero hits for PMIC/charger/fuel-gauge/touch/EEPROM/RTC/sensor in 623
  strings; only the ESS DAC (bus 3) and OLED (bus 1) are named.
- **Vector table note:** the real vector table is at file offset `0x2000` (reset handler `0x2414`
  writes VTOR `0xE000ED08` = `0x2000`); file offset 0 is NOT a vector table (head bytes
  `46 43 46 42` = "FCFB" container magic). IRQ numbers from IMXRT1050RM Table 4-2: IRQ 28 =
  LPI2C1, 29 = LPI2C2, 30 = LPI2C3, 31 = LPI2C4. `vec[45]` (off `0x20b4`, IRQ 29) points at
  the NXP startup stub `0x24bc`, which loads literal `0x258c` = `0x71f1` → fn `0x71f0`, which
  dispatches via callback tables `0x20008940`/`0x20008954`/`0x20008958`/`0x2000896c` — referenced
  only inside `0x7290` itself (reads), never populated for index 2.

### The stuck-low SDA on SD_B1_10 — what it can and cannot mean

| Candidate mechanism | Consistent with stock evidence? |
|---|---|
| (i) A configured-but-unused LPI2C2 bus with no pull-up | **No.** Stock never configures the bus at all: no mux, no daisy, no clock-enable evidence, no init, no handle. A "configured but unused" bus would still show the mux/daisy/clock writes — none exist. |
| (ii) A slave device on the board holding SDA down (clock-stretching / stuck slave) | **Possible only as a board-level fact.** Stock firmware cannot cause it and never talks to any such device. If something physical is wired to SD_B1_10 and pulls it low, that is PCB reality, not stock-firmware behaviour — and it is not something stock depends on for DAC power. **UNVERIFIED** what (if anything) is wired to SD_B1_10 (bench check B6). |
| (iii) The new build muxes/drives SD_B1_10 differently from stock | **Most likely explanation for a bench observation made under the new build.** E.g. the new build's pin init sets SD_B1_10 to LPI2C2 ALT3 (mode 3) with no pull-up and no slave, or to GPIO output-low. **UNVERIFIED** until the new build's mux registers are read (bench checks B2/B5). |

SCL = 1 while SDA = 0 is exactly what an un-driven SDA line with no pull-up and a low-driving
load looks like — and also what a GPIO-output-low looks like. It is **not** evidence of I2C
traffic, clock stretching by a stock-driven slave, or a PMIC. Note also that a slave holding SDA
low is a *stuck bus*, not a power-enable: even if a PMIC were on that net (there is none in
stock), a stuck-low SDA would mean the PMIC is *unreachable*, not that it is enabling rails.

**Bottom line for the DAC-power hunt: stop looking at LPI2C2.** The DAC power/enable answer is in
the GPIO power sequence and the rails — not on any I2C bus, and specifically not on bus 2.

---

## Q3. FULL POWER-UP SEQUENCE (reset → DAC detect)

### 0. Reset / entry chain (verified by disassembly)

| Step | Address | What happens |
|---|---|---|
| 0.1 | file `0x2000` | Cortex-M vector table: `[0x2000] = 0x20020000` (initial SP), `[0x2004] = 0x2415` (Reset = `0x2414`), NMI `0x8B71`, HardFault `0x6649`, SVCall `0x184D1`, PendSV `0x184E9`, SysTick `0x18571`. Boot header (NXP IVT) at file `0x1000`: header `0x412000D1`, entry `0x2000`. FCFB magic `FCFB` at file `0x0`. |
| 0.2 | `0x2414` | `Reset_Handler`: `cpsid i`; VTOR (`0xE000ED08`, literal at `0x242C`) = `0x2000` (literal at `0x2430`); SP = `0x20020000`; `msr MSP,r2` (GNU-objdump-verified); `blx 0x8E01` → **SystemInit `0x8E00`**; `cpsie i`; `bx 0x2401` → **C main `0x2400`**. |
| 0.3 | `0x8E00` | `SystemInit`: clock tree setup; watchdog — WDOG1 base `0x400BC000` (reads `[0x400BC000]`, tests bit 13, writes unlock `0xD928C520` to `[0x400BC004]`, timeout `0xFFFF` to `[0x400BC008]`, CTRL \|= `0x20`, &= ~`0x80` at `0x8EBE–0x8ED0`); disables SysTick if running. Full clock-tree decode not done — see U4. |
| 0.4 | `0x2400` | C `main`: SP = `0x20020000`; `bl 0x29E4` — `.init_array` runner (walks a table calling each init entry); `bx 0xF9E1` → app entry `0xF9E0`. |
| 0.5 | `0xF9E0` | App entry ("MIMXRT1052 cpu start"): `bl 0x10368` (clock init); prints `MIMXRT1052 cpu start\r\n` (string `0x1C070`) via `0x18E44`; computes CPU freq, prints `cpu freq = %d MHz`; `bl 0x10D50`; `bl 0x10DC8` (SysTick setup — LOAD = CPU_Hz/1000, i.e. **1 ms tick**). |
| 0.6 | `0x10368` | Clock init; at `0x1037E` calls **`0xEBD8` = GPT1 setup** (see 0.7). |
| 0.7 | `0xEBD8` | GPT1 setup (before any main-task code): `r0 = 3; bl 0x4218` (CLOCK_GetFreq(kCLOCK_IpgClk)); `r0 = (IPG_Hz * 0x431BDE83) >> 50` (divide-by-1,000,000 → IPG_Hz in MHz); `bl 0x3F18(0x114)` (clock gate for GPT1); `[0x401EC000] = 0` then `= 0x8000` (GPT1_CR software reset); poll until bit 15 (SWR) clears; prescaler = `([sp+4] − 1) & 0xFFF` → `[0x401EC004]` (GPT1_PR); `[0x401EC000] = 0x24E` then `\|= 1` (GPT1_CR = `0x24F`: EN, free-running, peripheral clock). **Net: GPT1 CNT (`0x401EC024`) ticks at IPG_Hz / (prescaler+1) ≈ 1 MHz → 1 µs per count, by construction.** |
| 0.8 | `0x10D50` | Zeroes RAM `0x2000005C–0x20000074`, then `bl 0xED50`. |
| 0.9 | `0xED50` | Creates the delay-timer object (config: buffer `0x200000BC`, `0x214`, callback `0x187F1`, `0x0F`; stored to `[0x2000006C]`) via `0xCC78`; then `bl 0xCC28`. |
| 0.10 | `0xCC28` | Creates **"MainTaskApplication"** task: stack `0x20003920`, size `0x3000`, priority 8, entry **`0xFC29`**, name `MainTaskApplication` (string `0x1C02B`), via `0xCC78`; handle stored at `0x20000324`. |
| 0.11 | — | **Scheduler starts** (exact call site **UNVERIFIED** — U3; it is after `0xF9E0`/`0x10DC8`, and the main task is what runs next). The main task is a FreeRTOS task, so it runs in thread mode (VECTACTIVE = 0) — this is what makes the delay-return residues in §4.1 determinate. |

### 1. Main task `0xFC28` (`MainTaskApplication`) — ordered calls up to and past detect

| # | Address | Call | What it does |
|---|---|---|---|
| 1.1 | `0xFC2C–0xFC50` | memcpy + print | `0xEEB0(sp+0x64, sp+0x84, 0x10)`; print string `0x1BFF7`; `[sp+0x5B] = [sp+0x2C]`. |
| 1.2 | `0xFC52` | `bl 0xF748` | External-flash scan: walks `0x1000` u32 entries at **`0x60020000`** (past the 122,880 B image), counts erased/zero entries with a byte-pair XOR check, stores a count to `0x200002F4`; also initialises an 8-entry table at `0x1B5A4`. No I2C, no GPIO. Exact purpose **UNVERIFIED** (U5). |
| 1.3 | `0xFC56–0xFC7E` | settings-RAM init | If byte `[0x200002F6] != 0`: write `0xC000` to `[0x2000032A]` and `[0x2000032C]`, `0` to `[0x20000328]` (volume/table defaults immediately below the DAC table at `0x2000032E`). Otherwise skip. (Who sets `0x200002F6` is **UNVERIFIED** — U5.) |
| 1.4 | `0xFC82` | `bl 0xF100` | **BOARD INIT** — 21 pin muxes + all five GPIOs LOW. See §2. |
| 1.5 | `0xFC86–0xFC9C` | alloc + FlexIO init | `r0 = 0xBB80` (48,000); `bl 0xAAA0` (heap alloc); `bl 0xD6C0(buf, 48000, 1)` — **FlexIO2/audio init**: reads GPIO2_DR bit 19 (`0x401BC000`, ubfx `#0x13` — the B1_03 input pin), prints `flex io init = %d,%d,%d,%d` (string `0x1C582`), enables FlexIO2 clock (`0x3F48(0x300)`), writes FLEXIO2 regs (base **`0x401B0000`** — `FLEXIO2_BASE`: CTRL at +`0x08` = 2 (SWRST) then `0x40000000`, +`0x30`/+`0x20` = 0), builds shifter config via `0x5668`. **No I2C traffic, no DAC-GPIO writes.** The audio engine is up before DAC detect. |
| 1.6 | `0xFCA0` | `bl 0xF0E0` | **I2C INIT**. See §3. |
| 1.7 | `0xFCA4` | `bl 0x10C90` | Empty stub (`bx lr` at `0x10C90`). Does nothing. |
| 1.8 | `0xFCA8` | `bl 0x55B8` | Creates **"Debug UART Thread"** (stack `0x20006920`, size `0x2000`, name `Debug UART Thread` string `0x1C65D`) via `0xCC78`. Creation only — the thread blocks on UART RX; its only I2C paths are the generic UART-command handlers `0xCE30` (read) / `0xCEB4` (write), which take bus/slave from the command struct. No I2C traffic at boot unless a UART command arrives (U7). |
| 1.9 | `0xFCAC` | `bl 0xB040` | **DAC DETECT**. See §4. |
| 1.10 | `0xFCB0` | `bl 0xCDA8` | Creates **"USB ADC data process"** thread (entry `0x8F61`, stack `0x20000718`, size `0x1800`, priority 5, name `USB ADC data process` string `0x1C0E0`). |
| 1.11 | `0xFCB6` | `bl 0xF6C8` | Creates **"lcd disp thread"** (`bl 0xEDB8` → handle stored at `0x200002E4`; name `lcd disp thread` string `0x1C288`) + `bl 0xE920` (empty stub → `0x20000710`) + `bl 0xEC50` (timer-like object → `0x200002FC`). All after detect. |
| 1.12 | `0xFCBA–0xFCBC` | IO30 LOW | `r0 = [sp+0x28]` (= 1); `bl 0xC4D8` → **IO30 LOW** (amp off/mute after detect). |
| 1.13 | `0xFCC0–0xFD44` | volume init | If `[0x200002F6] != 0`: `0xB5C8(0, [0x20000328])`, volume bytes from `0x2000032A`/`0x2000032C` via `0xA9D8`, `0xB880(1, vol)` / `0xB880(2, vol)`; else `0xB5C8(0, 0)` + `0xB880`. Then `0x16D20(6, vol)`. |
| 1.14 | `0xFD4A →` | UI/event loop | SD/USB state via `0x17978`, then the event jump table at `0xFDAA` (12 event types; IO30 toggles in several branches, e.g. `0xFDD6`/`0xFE38`/`0xFE66`/`0x10138`/`0x101DC`/`0x10236` drive IO30 LOW, `0x1020e` drives it HIGH from `[sp+4] = 0`). Post-detect; I2C use there is only DAC volume/filter writes (`0xD238`/`0xD258`) and OLED writes (`0x8D70`). |

**Order that matters: board init (1.4) runs BEFORE I2C init (1.6); I2C init runs BEFORE detect
(1.9); FlexIO init (1.5) sits between board init and I2C init; the Debug UART Thread is created
(1.8) between I2C init and detect but issues no I2C traffic.**

### 2. Board init `0xF100` — pin muxes, then all five GPIOs LOW

Entry: `push {r4,lr}; sub sp,#0xE0` (`0xF100–0xF102`). `bl 0x3F30(0x11A)` (`0xF104`) and
`bl 0x3F30(0x1E)` (`0xF10C`) — clock enables (see §Q1.4). `A = [sp+0xD8] = 1`, `B = [sp+0xDC] = 0`
(`0xF114–0xF140`). Full 21-pin table is in §Q1.4 above. The five GPIO writes at board init
(`0xF69C–0xF6BE`), all LOW:
- `0xF69E`: `bl 0xC4D8` with `r0` = A = 1 → **IO30 LOW**.
- `0xF6A6`: `bl 0xBF80` with `r0` = B = 0 (sel IO27), `r1` = A = 1 → **IO27 LOW**.
- `0xF6AE`: `bl 0xBF80` with `r0` = A = 1 (sel IO28), `r1` = A = 1 → **IO28 LOW**.
- `0xF6B6`: `bl 0xAA10` with `r0` = B = 0 (sel GPIO2_IO28), `r1` = B = 0 → **GPIO2_IO28 LOW**.
- `0xF6BE`: `bl 0xAA10` with `r0` = A = 1 (sel GPIO2_IO29), `r1` = B = 0 → **GPIO2_IO29 LOW**.
- `0xF6C2`: board init returns.

### 3. I2C init `0xF0E0` (called from `0xFCA0`, after board init)

```
0xF0E0: push {r7,lr}
0xF0E2: r0 = 3; r1 = 0x186A0 (100,000); bl 0xEC90   ; idx3 = DAC, 100 kHz
0xF0F0: r0 = 1; r1 = 0x61A80 (400,000); bl 0xEC90   ; idx1 = OLED, 400 kHz
0xF0FE: pop {r7,pc}
```

`0xEC90` (I2C create, r0 = idx, r1 = rate): idx 1 → state struct `0x20002320`, 0x800-byte buffer,
handle cell **0x20000304**; idx 3 → state struct `0x20002B20`, 0x800-byte buffer, handle cell
**0x20000308**; idx 2/4/5/6 → no-op return (`0xECBC–0xED08` branches to `0xED4A`). Then builds a
config struct (`[sp+4]` = state ptr, `[sp+8]` = `0x800`, `[sp+0xC]` = `0x6661`, `[sp+0x10]` = 3,
`[sp+0x14]` = `0x1C430` (name string `I2C Driver`); `bl 0xCC78(config, rate | (idx << 28), 0)`;
stores the returned handle to the handle cell; `bl 0x17358(handle, 1000)`. **No bus traffic is
generated here** — this only writes peripheral/driver registers; the only START generator is the
transfer fn `0x179B8` (see §4.5). Only idx1 and idx3 exist. There is no LPI2C2 or LPI2C4 instance.

LPI2C init wrappers (called via function pointers from the driver objects — no `BL` callers
found, which is expected for driver vtables): `0x71C8` = LPI2C1/idx1, `0x71F0` = LPI2C2/idx2,
**`0x7208` = LPI2C3/idx3** (`movw r0,#0x8000; movt r0,#0x403F` → base **`0x403F8000`**, `r1 = 3`,
`bl 0x7290`), `0x7240` = LPI2C4/idx4 (base `0x403FC000`, idx 4).

Handle getter `0xE318(idx)`: idx 1 → `*(0x20000304)`; idx 3 → `*(0x20000308)`; anything else → NULL
(TBB jump table at `0xE32A`; verified).

### 4. DAC detect `0xB040` (called from `0xFCAC`, after I2C init) — full trace

Entry: `push {r7,lr}; sub sp,#0x98` (`0xB040–0xB042`). Return value: `[sp+0x97]` (1 = DAC found,
0 = not found), returned in r0 at `0xB5AE`.

#### 4.1 GPIO sequence + delays (the part the build must reproduce exactly)

| # | Address | Instruction | Net effect (verified — see residue proofs below) |
|---|---|---|---|
| S1 | `0xB044–0xB048` | `[sp+0x2C] = 1`; `bl 0xC4D8` (r0 = 1) | **IO30 LOW** (inverted helper, explicit level 1). |
| S2 | `0xB04C–0xB04E` | `r0 = [sp+0x2C]` (= 1); `bl 0xBF80` (r1 = residue) | sel 1 = **IO28, level = r1 bit0 = 0 → HIGH**. |
| S3 | `0xB052–0xB056` | `[sp+0x30] = 10`; `bl 0x188A0` | **delay(10 ms)**. |
| S4 | `0xB05A–0xB05E` | `r0 = 0`; `[sp+0x34] = 0`; `bl 0xBF80` (r1 = residue) | sel 0 = **IO27, level = r1 bit0 = 0 → HIGH**. |
| S5 | `0xB062–0xB064` | `r0 = 2`; `bl 0x188A0` | **delay(2 ms)**. |
| S6 | `0xB068–0xB06A` | `r0 = [sp+0x2C]` (= 1); `bl 0xBF80` (r1 = residue) | sel 1 = **IO28, level = r1 bit0 = 0 → HIGH**. |
| S7 | `0xB06E–0xB070` | `r0 = [sp+0x30]` (= 10); `bl 0xD0B0` | **GPT1 wait, 10 counts ≈ 10 µs** (not ms — see §4.2). |
| S8 | `0xB074–0xB076` | `r0 = [sp+0x34]` (= 0); `bl 0xBF80` (r1 = residue) | sel 0 = **IO27, level = r1 bit0 = 0 → HIGH**. |
| S9 | `0xB07A–0xB07C` | `r0 = 0x64` (100); `bl 0x188A0` | **delay(100 ms)** — the settle before the first I2C read. |
| S10 | `0xB080–0xB08C` | clear read buffer; `r0 = 0x40`, `r1 = &buf`; `bl 0xD238` | **First I2C transaction on any bus: read DAC register 0x40.** |

At the moment of the first I2C read the pin state is: **IO30 LOW, IO28 HIGH, IO27 HIGH,
GPIO2_IO28 LOW, GPIO2_IO29 LOW** (untouched since board init).

**Residue proofs (why the levels are HIGH — this is the correction to the prior audit):**
- S2: the call before it is `0xC4D8` (S1). `0xC4D8`'s tail (`0xC508–0xC516`) sets `r1 = 0x401B8004`
  and never changes it before `bx lr`; between the return (`0xB04C`) and the call (`0xB04E`) only
  `ldr r0,[sp+0x2C]` executes, which does not touch r1. r1 = `0x401B8004` → low byte `0x04` →
  bit0 = 0 → level 0 → HIGH (inverted helper). GNU-objdump-verified tail.
- S4/S6: the call before each is `0x188A0` (delay). `0x188A0`'s thread-mode exits all converge on
  `0x18912: movs r1,#0` (GNU-objdump-verified: `0x188F6–0x18916`; the only other exit is the
  `itt ne / popne` ISR early-return at `0x188AE–0x188B4`, not taken — detect runs in the main
  task, thread mode, VECTACTIVE = 0, checked at `0x188AA–0x188AC` via SCB ICSR `0xE000ED04`).
  Between the delay return and the `0xBF80` call only `movs r0,#imm` / `str` / `ldr r0` execute
  (r1 untouched). r1 = 0 → bit0 = 0 → HIGH. The `mrs r6,PRIMASK` (`0x188C0`) / `msr PRIMASK,r6`
  (`0x188E2`) inside the delay do not touch r1.
- S8: the call before it is `0xD0B0` (S7). `0xD0B0`'s exit (`0xD0D0–0xD0DA`, GNU-objdump-verified)
  reloads `r1 = [sp+4]` (= the argument, 10) immediately before the `bhs` exit branch.
  Between the return (`0xB074`) and the call (`0xB076`) only `ldr r0,[sp+0x34]` executes.
  r1 = 10 → bit0 = 0 → HIGH.
- Net: the stock sequence releases IO28 then IO27 (both to HIGH) after pulling IO30 LOW;
  board init had driven all five LOW, so detect is a LOW → HIGH release of the two DAC lines,
  not a toggle to LOW. The repeated writes (IO28 twice, IO27 twice, all HIGH) are redundant
  in effect but are what the compiled code does.

#### 4.2 The two delay functions (units matter — the third delay is µs)

- **`0x188A0(delay_ms)`**: PRIMASK-guarded OS delay. Entry checks SCB ICSR (`0xE000ED04`):
  `lsls r1,r1,#23` + `itt ne` → if in handler mode (VECTACTIVE != 0), return −1 immediately
  (`0x188A2–0x188B4`). Otherwise saves count in r5, arms the timer object at `[0x2000006C]`
  (`[r4+0x18] = count`, `[r4+0x14] = 2`, via `0x17D28`/`0x17DB8`/`0x18438`), then polls
  `[r4+0x14]` until 0 or bit 3 set (`0x188E8–0x188F4`), and returns r1 = 0 (`0x18912`).
  Units: **ms** — the OS tick is 1 ms (SysTick LOAD = CPU_Hz/1000, set in `0x10DC8`), the call
  values across the firmware are ms-scale (2, 5, 10, 100, 200), and the bench facts agree.
  (The link from the 1 ms SysTick to this timer object via `0x17DB8`/`0x18438` was not fully
  traced — see U2 — but the ms reading is consistent on all three legs.)
- **`0xD0B0(wait_counts)`**: polls GPT1 CNT at **`0x401EC024`**: `start = CNT; loop: elapsed = CNT − start;
  exit when elapsed >= arg` (`0xD0B0–0xD0DA`). GPT1 was configured at clock init (§0.7) with
  prescaler = (IPG_Hz/1,000,000 − 1), so CNT ticks at ~1 MHz → **`0xD0B0(10) ≈ 10 µs`**.
  Returns with r1 = the argument (10). Called only from `0xB070` (verified: sole `BL` caller).

#### 4.3 Identification (`0xB08C` onwards)

- `0xB090`: `cbz r0 → 0xB0A8` (read OK). On failure: print `audio codec i2c read error!`
  (string `0x1C0F5`, via `0x18E44` at `0xB094–0xB09C`); `[sp+0x97] = 0`; `b 0xB5AE` (return 0) —
  **the DAC is skipped entirely; nothing else in detect runs**.
- `0xB0A8–0xB0B4`: print `ESS reg 64 = 0x%X` (string `0x1C1A6`) with the reg-0x40 value.
  `reg64 & 0xFC` (`0xB0B8–0xB0CA`) compared at `0xB0CC–0xB0F8`:
  `0x40 → ESS9018Q2C, ID 0x9018` (`0xB132`); `0x70 → ESS9038Q2M, ID 0x9038` (`0xB0FA`);
  `0xA8 → ES9038PRO, print only, no ID stored` (`0xB16A`); `0xC0 → ESS9118EC, ID 0x9118`
  (`0xB116`); `0xD0/0xD4 → ES9218P, ID 0x9218` (`0xB14E`); else if `(reg64 & 0x1C) == 4 →
  ESS9028Q2M, ID 0x9028` (`0xB178–0xB1A0`). DAC ID lives at RAM `0x200002DC`.
- `0xB1A4–0xB1B0`: if ID still 0, read **register 0xE1** (`0xB1B4: r0 = 0xE1`; `0xB1BA: bl 0xD238`):
  `0x50` or `0x52` → **ES9039Q2M, ID 0x9039** (`0xB1E0`); `0x63` → ES9039PRO, ID `0x90391`
  (`0xB1FC`). (`0xB1BE`: if the 0xE1 read itself fails, skip to `0xB21E`.)
- `0xB21E–0xB232`: if ID still 0 → `[sp+0x97] = 0`, return 0. Otherwise fall into the per-DAC
  register phase (§4.4).

#### 4.4 Per-DAC register phase (runs only after a successful ID)

The RAM table is at **`0x2000032E`**. The register write fn is **`0xD258(reg, value)`** (see §4.5).

- **ID 0x9118** (`0xB236–0xB2A0`): `memcpy` `0x22` bytes from flash **`0x19764`** → `[sp+0x73]` →
  `memcpy` → table `0x2000032E`; loop `i = 1..0x21` (33): `0xD258(i, table[i])`, `delay(5)` after each.
- **ID 0x9218** (`0xB2A2–0xB30C`): same with flash **`0x19786`**, `0x21` bytes; loop `i = 1..0x21`
  (33 writes + 5 ms each).
- **ID 0x9018** (`0xB30E–0xB3B6`): read regs `0..0x2A` (43 reads via `0xD238` into the table);
  patch table: `[1] = 0x84`, `[7] = 0xA0`, `[0xF] = 0x40`, `[0x10] = 0x40`, `[5] |= 0x80`,
  `[0xD] = 0`, `[0xE] = 0x6A`, `[0x2A] = 0x60`; write regs 7, 1, 5, 0xD, 0xE, 0x2A
  (**no delays between them**).
- **ID 0x9028 / 0x9038** (`0xB3B8–0xB40C`): read regs `0..0x2D` (46 reads into the table); no writes
  in this block.
- **ID 0x9039 / 0x90391 — the DS03 case** (`0xB412–0xB4F8`):
  `0xD258(0, 0x80)`; `delay(10)`; `0xD258(0, 0x02)`; `delay(10)`;
  read regs `0..0x7F` (128 reads via `0xD238` into the table);
  if `table[0x3B] & 0xF != 1`: `table[0x3B] = (table[0x3B] & 0xF0) + 1`, `0xD258(0x3B, table[0x3B])`;
  if DAC == `0x90391` (PRO): `table[0x3A] |= 0x40`, `0xD258(0x3A, table[0x3A])`.
- **ID 0x9028** (`0xB4FA–0xB56E`): patch table `[1] = 0x84`, `[5] |= 0x80`, `[7] = 0x80`,
  `[8] = 0x8F`, `[0xD] = 0`, `[0xE] = 0x6A`; write regs 7, 1, 8, 5, 0xD, 0xE (no delays).
- **ID 0x9038** (`0xB570–0xB5A4`): `table[0xE] |= 0x80`; `0xD258(0xE, table[0xE])`;
  `bl 0xC520(2)` (filter-select helper — reads `table[0x27] & 3`; not fully traced, U8).
- `0xB5A6`: `[sp+0x97] = 1`; `0xB5AE`: return `r0 = [sp+0x97]`.

#### 4.5 The I2C read/write path (exact addresses)

- **`0xD238(reg, buf)`** — DAC register read (`0xD238–0xD252`): `r0 = 3` (bus idx), `r1 = 0x90`
  (slave, 8-bit write = 7-bit **0x48**), `r2 = reg`, `r3 = buf`; `bl 0xE5E0` (`0xD248–0xD24C`).
  **No gate — reads always attempt the bus.**
- **`0xD258(reg, value)`** — DAC register write (`0xD258–0xD28A`): first `bl 0xF6F8(reg)` (`0xD264`);
  if `0xF6F8` returns **0**, the write proceeds (`0xE8C8(3, 0x90, reg, value)`, `0xD272–0xD27E`);
  if nonzero, returns 0 **without any I2C traffic** (`0xD26C–0xD270`).
- **`0xF6F8(reg)`** — the write gate (`0xF6F8–0xF740`, sole caller `0xD264`): reads GPIO1_DR
  (`0x401B8000`); reg == 0 → tests bit 27 (IO27), returns `1 ^ bit27`; reg != 0 → tests bit 28
  (IO28), returns `1 ^ bit28`. I.e. **the write proceeds only if the corresponding GPIO is
  HIGH**: reg 0 gated on IO27 HIGH, all other regs gated on IO28 HIGH. Since detect leaves
  both HIGH (§4.1), all stock writes proceed. (If a build leaves them LOW, its DAC writes are
  silently dropped — see Gap 5.)
- **`0xE5E0(bus, slave, reg, buf)`** — generic I2C read (`0xE5E0–0xE62C`): handle = `0xE318(bus)`;
  transfer struct at `[sp+4]`: `[sp+4] = 0xCC`, `[sp+8] = slave`, `[sp+0xC] = reg`,
  `[sp+0x10] = buf`, `[sp+0x14] = 1` (length); `bl 0x179B8(handle, dir = 0, struct, timeout = −1)`;
  returns the transfer status, or −1 on failure.
- **`0xE8C8(bus, slave, reg, value)`** — generic I2C write (`0xE8C8–0xE918`): same shape, but
  `dir = 2` and `[sp+0x10] = &value_byte`; `bl 0x179B8`.
- **`0x179B8`** — the FreeRTOS LPI2C master transfer (the only function that generates a START
  condition). Its `BL` callers are: `0xE612` (inside `0xE5E0`), `0xE8FE` (inside `0xE8C8`), and
  USB/SD/UI code (`0x662C`, `0x8DF4`, `0x90FA`, `0x922C`, `0x92BE`, `0x92EE`, `0x9330`, `0x9358`,
  `0xBE04`, `0xBEBA`, `0xC172`, `0xC312`, `0xFDEE`, `0xFE8C`, `0x10208`, `0x10242`, `0x108C6`,
  `0x10C42`, `0x12DB6`, `0x12F58`, `0x12F92`, `0x130DC`, `0x130EA`, `0x16D38`) — **none of them is
  reachable before the DAC read at `0xB08C`**.

#### 4.6 Other I2C traffic before the DAC read: NONE

- The only `BL` callers of `0xE5E0` are `0xD24C` (inside `0xD238`, the DAC read) and **`0xCE30`**
  (debug-UART generic I2C read). The only `BL` callers of `0xE8C8` are `0xD27E` (inside `0xD258`),
  **`0xCEB4`** (debug-UART generic I2C write) and `0x8D9E` (inside the OLED write `0x8D70`).
- `0xCE30`/`0xCEB4` live in the debug-UART command handlers (functions at ~`0xCDE8`/`0xCE60`): they
  fetch bus/slave/reg/value from the UART command struct via `0xC730` and print the result
  (strings `0x1C5F0`/`0x1C5B8`). They run only when a UART command arrives; the Debug UART Thread
  is created at `0xFCA8` but blocks on UART RX.
- **OLED write `0x8D70`** (`0x8D70–0x8DB0`): `r0 = 1` (bus idx1), `r1 = 0x78` (slave, 8-bit = 7-bit
  **0x3C**), `r2 = (value ? 1 : 0) << 6` (control byte), `r3 = reg`; `bl 0xE8C8` (`0x8D9A–0x8D9E`);
  gated on RAM flag `0x200002D0 == 0`. It has ~70 `BL` callers, all in display code
  (`0x8CB2–0x10B88`) that runs **after** detect (LCD thread / UI loop). No OLED I2C happens
  before the DAC read.
- The other `0xD238` callers are `0xAD9E` (volume-path read), `0xB08C`/`0xB1BA` (detect), and
  `0xB33E`/`0xB3FC`/`0xB47A` (detect's per-DAC readback loops) — all at or after detect.
- I2C init itself (§3) writes only peripheral/driver registers — no START, no bus traffic.

### 5. FLAGGED GAPS — what the build's sequence (per the bench facts) does NOT reproduce

Bench facts for the build: board init all five LOW, then IO30, IO28, IO27, IO28, IO27 with
delays 10, 2, ~10, 100 ms, then I2C read at 0x48/0x49. The order matches stock; the gaps are:

1. **GAP 1 — the detect levels (most likely the cause of the no-ACK).** Stock: IO30 LOW,
   IO28 **HIGH**, IO27 **HIGH**, IO28 **HIGH**, IO27 **HIGH** (§4.1, residue-proved). The
   prior docs said "IO27/IO28 LOW" in this sequence. If the build drives IO27/IO28 LOW (or
   leaves them LOW from board init, following the old shorthand), the DAC's enable/reset
   lines are asserted and the DAC answers nothing — at 0x48, at 0x49, on any bus. This
   matches the bench symptom exactly. **Fix: reproduce the HIGH levels, not just the order.**
   (Which DAC pin each GPIO drives is UNVERIFIED at the PCB level — U1 — but the firmware
   semantics are unambiguous: LOW = DAC off, HIGH = DAC on, via the `0xF6F8` write gate.)
2. **GAP 2 — ordering: board init BEFORE I2C init.** Stock: mux (`0xFC82`) → FlexIO (`0xFC86`) →
   I2C create (`0xFCA0`) → detect (`0xFCAC`). If the build creates the I2C driver before muxing
   the pins, the LPI2C3 pads are not in I2C mode (mode 1, SION, pad `0x8B8` with open-drain)
   when the driver starts. Verify the build's order matches.
3. **GAP 3 — the third delay is ~10 µs, not ~10 ms.** Stock's `0xD0B0(10)` is 10 GPT1 counts at
   ~1 MHz (§4.2). If the build waits 10 ms there, that is 1000× longer — harmless to the DAC
   (more settle time), NOT a cause of no-ACK, but a sequence difference. Conversely, if the
   build has no running GPT1/µs timer at that point, its wait would hang or be meaningless —
   check the build configures GPT1 (or an equivalent) before detect.
4. **GAP 4 — pre-detect steps the build may have skipped.** (a) Flash scan `0xF748` + settings-RAM
   init (`0xFC52–0xFC7E`, volume defaults `0xC000` at `0x2000032A`/`0x2000032C`) before board init;
   (b) FlexIO2 init `0xD6C0` (48 KB buffer + FlexIO2 clock/CTRL/SHIFT config) between board
   init and I2C init — the audio engine is up before detect; (c) Debug UART Thread creation
   between I2C init and detect (no traffic, but the thread exists); (d) the empty stub `0x10C90`
   (nothing). None of these generates I2C traffic, so none explains the no-ACK by itself —
   but (b) matters if the build's DAC power/enable depends on FlexIO state (UNVERIFIED, U9),
   and (a) matters for the volume defaults the DAC table later uses.
5. **GAP 5 — the DAC-write gate (`0xF6F8`).** Stock's `0xD258` writes proceed only while IO27
   (for reg 0) / IO28 (for other regs) is HIGH. Reads have no gate, so this does not explain
   the no-ACK — but the moment the DAC does ACK, a build that kept IO27/IO28 LOW will have
   all its register writes silently dropped (return 0, zero bus traffic). The build must
   reproduce the HIGH levels (Gap 1) or drop the gate knowingly.
6. **GAP 6 — I2C init scope.** Stock creates ONLY idx1 (400 kHz, OLED) and idx3 (100 kHz, DAC).
   No idx2/idx4. If the build initialised LPI2C2 (whose SDA is stuck low on SD_B1_10 per the
   bench facts) or the wrong bus/rate for the DAC, the bus is misconfigured before detect.
7. **GAP 7 — wrong pads (follows from the §2 correction).** If the build muxed the DAC I2C
   lines as SD_B1_09/10 per the old doc instead of AD_B1_06/07, it is driving/listening on
   pads that are not connected to the DAC's SCL/SDA (pins 15/16). Verify the build's mux
   against §2 (MUX regs `0x401F8114`/`0x401F8118`, mode 1, daisy 2, pad `0x8B8`).
8. **GAP 8 — post-detect register phase (for after the ACK is fixed).** For the 9039, stock
   writes reg 0 = `0x80`, delay 10 ms, reg 0 = `0x02`, delay 10 ms, reads 128 regs, then
   conditionally writes `0x3B` (and `0x3A` for PRO) (§4.4). A build that only does the detect read
   and skips this phase leaves the DAC in reset defaults. The 33/43/46/128-register readback
   loops also populate the RAM table at `0x2000032E` that later volume/filter writes patch —
   skipping them breaks later volume control.

**Reconciliation note on the bench's 16-combination probe:** the probe's null result does NOT by
itself rule out the level hypothesis. It rules it out only if the probe ran on the **correct pads
(AD_B1_06/07)** with the correct mux (mode 1, daisy 2, pad `0x8B8`) and GPIO clock gates. If the
build muxed LPI2C3 onto SD_B1_09/10 (Gap 7), no GPIO combination could ever produce an ACK,
whatever the levels — the probe would be null for the wrong reason. Whether the probe ran on the
correct pads is **UNVERIFIED**; settle by checking the build's mux table or scoping both pad pairs
during the build's detect attempt (bench check C4).

### 6. Cross-check against V2.21

Per `DS03_V221_GAIN_GPIO_FINDINGS.md`: the GPIO helper call sites are byte-identical between V2.21
and V9.76E (detect `0xB04E`/`0xB05E`/`0xB06A`/`0xB076`, board init `0xF69E`/`0xF6A6`/`0xF6AE`/
`0xF6B6`/`0xF6BE`), and the delay functions `0x188A0`/`0xD0B0` lie outside the listed diff ranges
— so the sequence, including the HIGH levels in §4.1, is stable across both versions. (The V2.21
image was not re-disassembled here; this rests on that doc's byte-identity claim.)

---

## Q4. CHIP_EN / DAC-RAIL ENABLE: which GPIO drives DAC CHIP_EN (pin 18) or a DAC-rail enable?

### Verdict

**No GPIO is labelled CHIP_EN anywhere in the firmware (zero string hits), and the DAC rails are
not enabled by firmware at all (§Q1). Of the five outputs, exactly two can be the DAC enable —
GPIO1_IO27 and GPIO1_IO28 — because they are the only ones stock drives HIGH before the I2C
read.** IO30 is excluded (LOW at read, and CHIP_EN is active-HIGH per ESS datasheet v0.2.3);
GPIO2_IO28/IO29 are excluded (LOW at read, never rewritten after board init, and at least IO28
is an amp-path line per the ES9603Q analysis — it is driven LOW in every UI path and IO28 is the
only dynamic GPIO there); GPIO2_IO27 is excluded (input, never driven). Between IO27 and IO28:

| candidate | for | against | rank |
|---|---|---|---|
| **GPIO1_IO27 (AD_B1_11)** | LOW at init, HIGH twice (S4, S8), final HIGH immediately before the 100 ms settle; the **DAC-write gate `0xF6F8` polls IO27 specifically for register 0** (the reset/setup register) — consistent with IO27 being the enable line the DAC's state depends on. | Indirect: the gate is the only evidence tying IO27 to the DAC specifically; no PCB continuity yet. | **1st — most likely CHIP_EN** |
| **GPIO1_IO28 (AD_B1_12)** | First HIGH in the sequence (S2); also HIGH at read; the write gate polls IO28 for all other DAC registers. | First HIGH could equally mean "rail enable up first, CHIP_EN second" — see the wiring-shape note below. | **2nd — could be CHIP_EN, or the DAC-rail enable** |
| **Strappped-to-rail / always-on CHIP_EN** | Always possible: CHIP_EN could be tied to a 3.3 V rail on the PCB, with IO27/IO28 driving something else (e.g. a load-switch enable + a reset). | If CHIP_EN were strapped HIGH and always-on, the DAC would answer I2C whenever its rails are up and SDA/SCL are right — but the build, with rails presumably up, gets no ACK at any address. That pushes the failure back to the pads/levels rather than to CHIP_EN being off. | 3rd — fallback if continuity rules out both GPIOs |

**Most likely wiring shape (UNVERIFIED — U1):** IO28 = DAC-rail (or load-switch) enable, up first
(S2), IO27 = CHIP_EN, up second (S4, S8) — a "power rail up, then chip enable" sequence. This
fits the order (rail first, enable second), the 10 ms / 2 ms / ~10 µs / 100 ms spacing, and the
write gate's special-casing of IO27 for reg 0. It also fits the ESS power-down order (CHIP_EN off
first, then the rails). But it is an inference from firmware order, not a measured fact — **only
PCB continuity settles which pin is which**.

### Q4.1 All five outputs, exactly, at board init and at detect

Board init `0xF100`, `0xF69C–0xF6BE` (levels via the helper polarities in §Q1.3):
- IO30 (`0xF69E`): `bl 0xC4D8`, r0 = A = 1 → **LOW** (inverted helper).
- IO27 (`0xF6A6`): `bl 0xBF80`, r0 = B = 0, r1 = A = 1 → **LOW** (inverted helper, level 1 → LOW).
- IO28 (`0xF6AE`): `bl 0xBF80`, r0 = A = 1, r1 = A = 1 → **LOW**.
- GPIO2_IO28 (`0xF6B6`): `bl 0xAA10`, r0 = B = 0, r1 = B = 0 → **LOW** (straight helper).
- GPIO2_IO29 (`0xF6BE`): `bl 0xAA10`, r0 = A = 1, r1 = B = 0 → **LOW**.

Detect `0xB040` (residue proofs in §Q3.4.1): IO30 LOW (`0xB048`), IO28 HIGH (`0xB04E`), IO27
HIGH (`0xB05E`), IO28 HIGH (`0xB06A`), IO27 HIGH (`0xB076`). **State at the first I2C read:
IO30 LOW, IO28 HIGH, IO27 HIGH, GPIO2_IO28/29 LOW.**

### Q4.2 What else the five GPIOs do (post-detect — rules out the alternatives)

- **IO30** is the only GPIO written after detect: the UI/event loop at `0xFCBC` drives it LOW
  immediately after detect, and toggles it in several UI branches (`0xFDD6`, `0xFE38`, `0xFE66`,
  `0x10138`, `0x101DC`, `0x10236` → LOW; `0x1020E` → HIGH from `[sp+4] = 0`). Per
  `DS03_GAIN_GPIO_FINDINGS.md`, IO30 is the most dynamic GPIO and is LOW in most UI paths;
  per `DS03_ES9603Q_CONTROL_FINDINGS.md`, the amp control is PDB + BIAS_CTRL1/2 + FSYNC with
  IO30 as the dynamic line. IO30 = amp-path control, not DAC CHIP_EN (and it is LOW at the
  moment the DAC answers, which a CHIP_EN would not be).
- **GPIO2_IO28/IO29** are set once at board init (both LOW) and never touched again in the whole
  image (only two `BL` callers of helper `0xAA10`: `0xF6B6`/`0xF6BE`). Per
  `DS03_ES9603Q_CONTROL_FINDINGS.md`, GPIO2_IO28/29 are the BIAS_CTRL lines (Low/Low = Low Power
  −98 dB) — set once at boot, both LOW. They are not DAC enables.
- **GPIO1_IO27/IO28** are written only in board init and detect (six `BL` callers of `0xBF80`:
  `0xB04E`/`0xB05E`/`0xB06A`/`0xB076` + `0xF6A6`/`0xF6AE`). They are never written again in the
  whole image — consistent with a one-time power/enable sequence.

### Q4.3 If no GPIO drives it — the alternatives, with the evidence for each

- **Strapped to a 3.3 V rail:** would mean CHIP_EN is HIGH whenever the board is powered, and
  the DAC's I2C silence under the build is then entirely a pads/levels problem, not an enable
  problem. **UNVERIFIED** — settle by continuity (bench check C2) and by the ROM-SDP-mode
  measurement (bench check C7): if pin 18 reads 3.3 V with **no firmware running** (ROM
  downloader mode), it is strapped or hardware-pulled, not firmware-driven.
- **Always-on rails:** the DAC's four 3.3 V rails are not gated by firmware (§Q1) — they are
  always-on from USB power, or enabled by hardware. The multimeter test (bench check C1/C2)
  is the direct evidence: if a rail reads 0 V under the build but 3.3 V under stock, that rail
  has a firmware-controlled enable the audit missed (contradicting §Q1 — which would be a major
  finding); if it reads 3.3 V under both, the rails are firmware-independent and the answer is
  the GPIO levels/pads.
- **Internal reset / power-on reset:** if CHIP_EN is strapped HIGH, the DAC relies on its
  internal POR. The stock sequence's 100 ms settle (§Q3.4.1, S9) then exists for the DAC's
  internal rails/POR and the I2C block to come up — the build's 100 ms delay reproduces this,
  so POR timing alone does not explain the no-ACK.

### Q4.4 What the build's bench facts already rule in/out

- The build reproduces the GPIO *order* and the *delays* — but the old docs' levels were wrong
  (§2, correction 4). If the build drives IO27/IO28 LOW, the DAC is held off and no ACK is
  possible at any address — this is the single most likely cause.
- The build's LPI2C3 "SDA 1, SCL 1, mux 0x11, daisy 2, pad 0x08B8" matches stock's AD_B1_06/07
  (mux `0x11` = mode 1 + SION 1, daisy 2, pad `0x8B8`) — so the build's I2C pads *as
  measured* look right. **UNVERIFIED** which physical pads those mux values are on in the build
  — the same register values on SD_B1_09/10 would read the same way. Settle by scoping the
  physical pads (bench check C4) and by reading the build's mux registers.
- The build's LPI2C2 stuck-low SDA (SD_B1_10) is a red herring for the DAC (§Q2) — but if the
  build muxed LPI2C3 onto SD_B1_09/10, the stuck-low SD_B1_10 could be the build's own LPI2C3
  SDA line held low by a mis-wired DAC SDA — worth checking while scoping (bench check C5).

---

## Q5. MODE / ADDR STRAPS: is MODE (pin 29) I2C and the address 0x48 — and could the build have changed the effective address?

### Verdict

**Yes on both, and no — the build cannot have changed the effective address.** MODE is I2C
(GND) and the address is 0x48, both fixed by hardware strapping. The stock firmware uses only
slave `0x90` (8-bit) = 7-bit `0x48` for the DAC, in every DAC read and write, in every code path.
No 0x49/0x4A/0x4B path exists, no address scan exists, and no firmware GPIO drives ADDR0 (pin 20),
ADDR1 (pin 19) or MODE (pin 29). The no-ACK is power/enable (or wrong pads), not addressing —
the build probing 0x49 was a reasonable sanity check, but 0x48 is the only address stock ever
uses, and nothing in firmware can move it.

### Evidence

- **Single slave address, everywhere:** `0xD238` (DAC read, `0xD244`: `r1 = 0x90`) and `0xD258`
  (DAC write, `0xD272`: `r1 = 0x90`) both hardcode slave `0x90` (8-bit write) = 7-bit `0x48`.
  Every DAC read in detect (`0xB08C`, `0xB1BA`, and the 33/43/46/128-register readback loops)
  and every DAC write (60 `BL → 0xD258` sites, plus the per-DAC register phases) goes through
  these two functions. **No other DAC slave constant exists in the image.**
- **No address scan:** the identification logic (§Q3.4.3) reads register 0x40 once and, only if
  the ID is still 0, register 0xE1 once — both at the same slave `0x90`. There is no loop over
  slave addresses, no probe of 0x49/0x4A/0x4B, no fallback address.
- **No firmware GPIO on the strap pins:** the only GPIO outputs in the whole image are
  GPIO1_IO27/28/30 and GPIO2_IO28/29 (§Q1.2). GPIO3/4/5 have **zero** DR/GDIR/DR_SET/DR_CLEAR
  writes anywhere. The only GPIO inputs are GPIO1 bits 1/2/3/9/10/17 (buttons), GPIO2_IO19
  (B1_03) and GPIO2_IO27 (B1_11). No GPIO reads or writes touch the nets that would drive
  ADDR0/ADDR1 (DAC pins 19/20) or MODE (pin 29) — those are hardware straps (pulled to GND or
  AVDD on the PCB, or left at the DAC's internal default).
- **Address table (ESS datasheet v0.2.3, ADDR1/ADDR0):** 0x48 (GND/GND), 0x49 (GND/AVDD),
  0x4A (AVDD/GND), 0x4B (AVDD/AVDD), 7-bit. Stock uses 0x48 → ADDR1 = GND, ADDR0 = GND on
  the PCB. The build probing 0x49 would only ACK if ADDR0 were AVDD — it is not, per stock.
- **MODE:** stock's I2C traffic to the DAC (reg 0x40 read, reg 0xE1 read, reg 0 writes, 128-reg
  readback) only works if the DAC is in I2C mode; MODE = GND (I2C) per the datasheet, and no
  firmware pin can change it. If MODE were SPI, the DAC would not answer I2C at all — but
  stock plays audio and the DAC answers I2C under stock, so MODE is I2C on this board.
  **UNVERIFIED** at the PCB level (bench check C3: continuity pin 29 → GND) — but the firmware
  evidence is decisive that nothing in software selects the mode.
- **V2.21 agrees:** per `DS03_V221_GAIN_GPIO_FINDINGS.md`, V2.21 also uses slave `0x90` only,
  and its GPIO call sites are byte-identical to V9.76E (§Q3.6).

---

## RANKED BENCH CHECKS (stock vs build, exact pins)

Ordered by value: the first three decide the case. All checks are non-destructive (multimeter /
scope / continuity); none requires flashing anything.

### C1 — Scope IO27, IO28, IO30 on STOCK boot (decides Gap 1 — the leading hypothesis)
- **What:** probe pads AD_B1_11 (IO27), AD_B1_12 (IO28), AD_B1_14 (IO30) with a scope/logic
  analyser from power-on through the first I2C transaction.
- **Expect (stock):** all three LOW at board init; IO30 stays LOW; IO28 rises HIGH, IO27 rises
  HIGH (10 ms / 2 ms / ~10 µs spacing), then a 100 ms settle, then I2C traffic on AD_B1_06/07.
- **Kills/confirms:** confirms the residue-proved levels empirically; gives the exact rise order
  and timing. Then scope the same three pads under the build: if IO27/IO28 stay LOW (or never
  rise), Gap 1 is confirmed as the cause and the fix is the levels, not the sequence.
- **Also scope:** AD_B1_06 (SDA) / AD_B1_07 (SCL) during the build's detect attempt — if the
  build's I2C traffic is on SD_B1_09/10 instead, Gap 7 is confirmed.

### C2 — Multimeter: DAC rails + CHIP_EN, stock vs build (decides rails vs enable)
- **What:** measure, with the board powered, under stock and under the build: AVCC_DAC1 pin 1,
  AVCC_DAC2 pin 8, AVDD pin 10, VCCA pin 31 (all expect 3.3 V), CHIP_EN pin 18 (expect 3.3 V
  under stock at/after detect), DVDD pin 9 (bonus — expect ~1.2 V, the DAC's internal regulator
  output).
- **Branching:**
  - A rail reads 0 V under the build but 3.3 V under stock → that rail has a firmware-controlled
    enable the audit missed (contradicts §Q1 — a major finding; re-open Q1 with the rail's
    regulator/enable net traced on the PCB).
  - All rails 3.3 V under both, CHIP_EN 3.3 V under stock but 0 V under the build → the enable
    line is the culprit; fix is the GPIO levels (Gap 1).
  - All rails + CHIP_EN right under both, still no ACK → DAC chip dead/damaged, or SCL/SDA
    continuity broken (AD_B1_06/07 ↔ DAC pins 15/16); check C3 continuity next.
  - AVDD present but DVDD pin 9 reads 0 V → DAC internal regulator dead → dead chip.
- **Note:** measure CHIP_EN at the moment of detect (right after the 100 ms settle) and again
  after; if it rises late, the settle timing matters.

### C3 — Continuity: DAC pin 18 → which RT1052 pad (settles Q4 — CHIP_EN identity)
- **What:** with power off, continuity from DAC pin 18 (CHIP_EN) to the RT1052 pads: AD_B1_11
  (IO27), AD_B1_12 (IO28), and any 3.3 V rail. Also: DAC pin 15 (SCL) → AD_B1_07; pin 16
  (SDA) → AD_B1_06; pin 19 (ADDR0) → GND; pin 20 (ADDR1) → GND; pin 29 (MODE) → GND.
- **Settles:** which GPIO (if any) is CHIP_EN (U1); whether the I2C pads are really AD_B1_06/07
  (U9); whether MODE/ADDR straps are as stock assumes (Q5). This is the single most
  informative continuity check in the whole job.

### C4 — Which pads does the BUILD mux for LPI2C3 (decides Gap 7)
- **What:** in the build's source (or by reading the build's mux registers at runtime):
  which pads get mode 1 for LPI2C3, and what are the daisy/pad-config values? Compare with
  stock: mux `0x401F8114`/`0x401F8118` mode 1, daisy 2, pad `0x8B8`, SION 1.
- **Also:** scope SD_B1_09/10 during the build's detect attempt — if I2C traffic appears
  there, the build is on the wrong pads.
- **Settles:** whether the 16-combination probe's null result is explained by wrong pads
  (§Q3.5 reconciliation note).

### C5 — GPIO clock gates in the build (decides a silent failure mode)
- **What:** does the build enable the GPIO1/GPIO2 clock gates before writing the DAC GPIOs
  (stock: `0x3F30(0x11A)` / `0x3F30(0x1E)` at board-init top, `0xF108`/`0xF10E`)?
- **Settles:** if the build's GPIO writes are dead because the clock gate is off, the pins
  never move — which looks exactly like "DAC never ACKs" and would survive any GPIO-level
  probe. Cheap to check in source; expensive to miss.

### C6 — Mux registers stock vs build, incl. SD_B1_10 (decides the LPI2C2 question empirically)
- **What:** via the stock debug console (or a debugger), read `0x401F81FC` (SD_B1_09 mux),
  `0x401F83EC` (SD_B1_10 pad), `0x401F84D8` (LPI2C2 SDA daisy), `0x400FC070` (CCM_CCGR2)
  under stock and under the build.
- **Expect (stock):** SD_B1_09/10 mux = reset default (GPIO, mode 5, no I2C function); daisy
  `0x401F84D8` untouched; CCGR2 CG4 (LPI2C2 gate) off.
- **Settles:** whether the build muxes SD_B1_10 differently from stock (§Q2, candidate (iii)),
  and confirms LPI2C2 is unclocked/unmuxed under stock.

### C7 — CHIP_EN with no firmware running (decides strap vs GPIO)
- **What:** hold Vol Down at boot to enter ROM SDP mode (VID 1FC9 PID 0x0130) and measure
  DAC pin 18.
- **Expect:** if pin 18 reads 3.3 V with no firmware running, CHIP_EN is strapped/hardware-pulled
  (not firmware-driven) — the enable hypothesis dies and the answer is pads/rails. If it
  reads 0 V, CHIP_EN is firmware-driven (IO27/IO28) and the levels are the whole story.

### C8 — Console I2C test under stock (confirms the bus is live)
- **What:** using the stock debug-UART console, issue the `i2c_read_byte` command (table
  `0x1c941`) for bus 3, slave `0x48`, reg `0x40` — and for bus 2, any slave — after boot.
- **Expect:** bus 3 returns the reg-0x40 value; bus 2 returns NAK/error for every slave.
- **Settles:** empirically that LPI2C3 is the live DAC bus and LPI2C2 has nothing on it,
  independent of the disassembly.

### C9 — SD_B1_10 electrical state under stock + PCB inspection
- **What:** measure SD_B1_10 (voltage, pull-up/down) under stock; inspect the PCB around
  SD_B1_10 for what (if anything) is wired to that net.
- **Settles:** whether the stuck-low SDA is a board-level net (§Q2, candidate (ii)) and what
  is on it. Low priority for the DAC — this is about closing the LPI2C2 anomaly, not about
  the DAC.

### C10 — DAC-write gate sanity (after the ACK is fixed)
- **What:** once the DAC ACKs, verify the build's DAC register writes actually land
  (read back reg 0 after writing `0x80` then `0x02`, per §Q3.4.4).
- **Settles:** whether the build reproduces the `0xF6F8` gate (writes only while IO27/IO28
  are HIGH) or drops it knowingly — a build that leaves IO27/IO28 LOW will have all writes
  silently dropped (Gap 5).

### C11 — The two unidentified inputs (low priority)
- **What:** scope/logic-probe GPIO2_IO27 (B1_11) and GPIO2_IO19 (B1_03) during stock boot and
  during audio playback; check whether either ever changes state.
- **Settles:** U6 (what these inputs are). Low priority — neither is an output and neither can
  power the DAC; they are listed only for completeness.

---

## WHAT COULD NOT BE DETERMINED (UNVERIFIED register)

| # | Item | Status | What would settle it |
|---|---|---|---|
| U1 | **Which physical GPIO is CHIP_EN (IO27 vs IO28), and whether IO28 is a rail enable** | UNVERIFIED — firmware order suggests IO28 = rail enable (up first), IO27 = CHIP_EN (up second), but this is inference from order, not measurement. | Continuity DAC pin 18 → AD_B1_11 vs AD_B1_12 (bench check C3); scope both pads on stock boot (C1). |
| U2 | The exact link from the 1 ms SysTick to the `0x188A0` delay timer (via `0x17DB8`/`0x18438`) | UNVERIFIED — the ms unit for `0x188A0` rests on the 1 ms SysTick + ms-scale call values, not a fully traced timer chain. | Trace `0x17DB8`/`0x18438` to the SysTick handler; or measure a `0x188A0(100)` delay on the bench. |
| U3 | The exact scheduler-start call site after `0xF9E0`/`0x10DC8` | UNVERIFIED — the main task is what runs next, but the start call was not pinned. | Disassemble the tail of `0xF9E0`/`0x10DC8` for the scheduler-start call. |
| U4 | Full `SystemInit` (`0x8E00`) clock-tree decode (PLL values, clock gates) | UNVERIFIED — only the watchdog sequence and the GPT1-relevant parts were verified. | Disassemble `0x8E00` fully against the RM clock-tree chapter. |
| U5 | Purpose of the flash scan `0xF748` (walks `0x60020000`) and who sets the settings flag `0x200002F6` | UNVERIFIED — no I2C/GPIO relevance, but the pre-detect steps are not fully understood. | Trace `0xF748`'s consumers and the writers of `0x200002F6`. |
| U6 | Function of the two input pins GPIO2_IO27 (B1_11) and GPIO2_IO19 (B1_03) | UNVERIFIED — B1_03 is read at `0xD6D0` (inside FlexIO init `0xD6C0`); B1_11's input is never read anywhere found. | Scope both pads during stock boot/playback (bench check C11); search for other reads of GPIO2_DR. |
| U7 | Whether the Debug UART Thread's generic I2C commands (`0xCE30`/`0xCEB4`) are reachable at runtime | UNVERIFIED — they have no direct `BL` caller and no function-pointer word was found, but a computed/indirect call was not exhaustively excluded. | Runtime trace of the debug-UART command table (`0x1c941`) or a search for computed `BLX` targets. |
| U8 | The filter-select helper `0xC520` (called at `0xB5A4` for ID 0x9038) and the exact GPR2 field written by `0x6838` | UNVERIFIED — not traced; neither affects DAC power/enable. | Disassemble `0xC520` and `0x6838` against the RM GPR2 field table. |
| U9 | Whether the build's 16-combination probe ran on the correct pads (AD_B1_06/07) with correct mux/clock | UNVERIFIED — the probe's null result cannot rule out the level hypothesis until this is known. | Read the build's mux table / scope the pads during the build's detect (bench checks C4, C1). |
| U10 | The DAC rails' actual voltages on this board (are they 3.3 V always-on, or is there a hardware enable?) | UNVERIFIED — the firmware contains no rail control, so the rails' source is a PCB fact, not a firmware fact. | Multimeter stock vs build (bench check C2). |
| U11 | The exact CCGR bit mapping for the GPIO1/GPIO2 clock gates (`0x3F30(0x11A)` / `0x3F30(0x1E)`) | UNVERIFIED per worker C (worker A decoded them as `kCLOCK_Gpio1`/`kCLOCK_Gpio2` from the `fsl_clock.h` enum). | Check the enum in `fsl_clock.h`; read CCM_CCGR0/1 at runtime. |
| U12 | The LPI2C3 daisy mapping (value 2 = AD_B1_06/07 ALT1) as a register-level fact | Corroborated but not independently re-derived here — rests on the earlier RM read plus the bench facts (mux `0x11`, daisy 2, pad `0x08B8`). | Re-check RM §18.4.2 (IOMUXC_LPI2C3_SDA_SELECT_INPUT) against the daisy registers `0x401F84DC`/`0x401F84E0`. |
| U13 | V2.21 cross-check (sequence stable across versions) | Rests on `DS03_V221_GAIN_GPIO_FINDINGS.md`'s byte-identity claim; the V2.21 image was not re-disassembled in this job. | Re-disassemble the V2.21 detect/board-init call sites and compare. |

---

## Sources and worker files

- `~/workspace/kh-fw/DS03_FIRMWARE.BIN` — stock V9.76E, 122,880 B (all addresses are file offsets = loaded addresses, base 0).
- `~/workspace/ds03-gain/DS03_DAC_DETECT_FINDINGS.md`, `DS03_GAIN_GPIO_FINDINGS.md`, `DS03_ES9603Q_CONTROL_FINDINGS.md`, `dis_ds03.txt`, `scan_gpio.py`.
- `~/workspace/ds03-v221-ekf/` — V2.21 analysis (96.5% identical code).
- ESS ES9039Q2M datasheet v0.2.3 — CHIP_EN pin 18 active-HIGH; AVCC_DAC1 pin 1, AVCC_DAC2 pin 8, AVDD pin 10, VCCA pin 31 (all 3.3 V); SDA pin 16, SCL pin 15; ADDR0 pin 20, ADDR1 pin 19; MODE pin 29 (GND = I2C); I2C addresses 0x48/0x49/0x4A/0x4B per ADDR1/ADDR0; power-down order CHIP_EN off, then AVCC_DAC1/2, then VCCA, then AVDD.
- Worker reports (this synthesis is built from them; read them for the full per-address evidence):
  - `~/workspace/ds03-dac-power/worker-a-pmic-chipen.md` — Q1 + Q4 (PMIC/regulator search, GPIO helpers, board-init table, CHIP_EN ranking).
  - `~/workspace/ds03-dac-power/worker-b-lpi2c2.md` — Q2 (LPI2C2 provably unused, stuck-SDA analysis, register-level bench checks).
  - `~/workspace/ds03-dac-power/worker-c-sequence-straps.md` — Q3 + Q5 (full reset→detect sequence, delay units, MODE/ADDR straps, V2.21 cross-check).
- Tooling: Capstone Thumb-2 disassembly (venv at `/home/hatch/workspace/f-audio-pkf/analysis/venv/lib/python3.12/site-packages`) + GNU objdump cross-checks (delay/helper tails verified with `arm-none-eabi-objdump` where noted).

**Scope reminder:** read-only audit. No firmware was written, modified, built or flashed. The next step is bench checks C1–C3, not code.
