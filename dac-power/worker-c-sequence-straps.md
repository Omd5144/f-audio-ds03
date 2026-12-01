# DS03 stock V9.76E — full power-up sequence + MODE/ADDR straps (worker C)

Source: `~/workspace/kh-fw/DS03_FIRMWARE.BIN` (stock V9.76E, 122,880 B; file offset = linked
address, base 0 — verified: code at 0xb094 loads string pointer 0x1C0F5 and the bytes there are
exactly `audio codec i2c read error!\r\n`; code at 0xb0ac loads 0x1C1A6 = `ESS reg 64 = 0x%X\r\n`).
Disassembly: Capstone (Thumb-2) + GNU `arm-zephyr-eabi-objdump` (used for the MRS/MSR encodings
Capstone does not decode, and to cross-check the delay/GPT residues). Pin names/ALT functions
verified against the NXP MCUX SDK header
`~/workspace/zephyrproject/modules/hal/nxp/mcux/mcux-sdk/devices/MIMXRT1052/drivers/fsl_iomuxc.h`
(`IOMUXC_<PAD>_<FUNC>` tuples: muxReg, mode, inputReg, daisy, configReg).

Read-only audit. No firmware or code was written or modified.

## Headline findings

1. **The detect-sequence GPIO levels are HIGH, not LOW.** Stock drives, in order: IO30 LOW,
   IO28 HIGH, delay 10 ms, IO27 HIGH, delay 2 ms, IO28 HIGH, GPT wait ~10 µs, IO27 HIGH,
   delay 100 ms, then the I2C read. The levels are pinned by callee register residue
   (0xC4D8 leaves r1 = 0x401B8004; 0x188A0 returns r1 = 0; 0xD0B0 returns r1 = 10 — all bit0 = 0,
   and the GPIO1 helpers are inverted, so level 0 = pin HIGH). This **contradicts** the shorthand
   in `DS03_GAIN_GPIO_FINDINGS.md` ("IO27/IO28 LOW" in the boot sequence) and resolves the
   "levels not statically determinable" caveat in `DS03_DAC_DETECT_FINDINGS.md` §1. If the build
   drives IO27/IO28 LOW, it holds the DAC in reset/off and the DAC answers nothing at any
   address — which is exactly the bench symptom.
2. **The LPI2C3 pads are AD_B1_06 (SDA) / AD_B1_07 (SCL), NOT SD_B1_09/10.**
   `DS03_DAC_DETECT_FINDINGS.md` §5 misread the PAD_CTL register address (0x401F83D4) as the
   MUX register address. Header-verified (all five tuple fields match exactly):
   LPI2C3 SDA = AD_B1_06 (MUX 0x401F8114, mode 1, daisy reg 0x401F84E0 = 2),
   SCL = AD_B1_07 (MUX 0x401F8118, mode 1, daisy reg 0x401F84DC = 2);
   LPI2C1 SCL = SD_B1_04 (MUX 0x401F81E4, mode 2, daisy 0x401F84CC = 0),
   SDA = SD_B1_05 (MUX 0x401F81E8, mode 2, daisy 0x401F84D0 = 0).
   The bench facts (LPI2C3 "mux 0x11, daisy 2, pad 0x08B8") agree with AD_B1_06/07.
3. **The third delay is ~10 µs, not ~10 ms.** It is 0xD0B0(10) polling GPT1 CNT (0x401EC024);
   GPT1 is set up at clock init with prescaler = (IPG_Hz / 1,000,000 − 1), so CNT ticks at ~1 MHz.
4. **MODE is I2C and the address is 0x48, fixed in hardware.** The DAC slave 0x90 (7-bit 0x48) is
   hardcoded in the only two DAC I2C paths; no 0x49/0x4A/0x4B path and no address scan exist;
   no firmware GPIO drives the DAC ADDR0/ADDR1 (pins 19/20) or MODE (pin 29) — the only GPIO
   outputs in the whole image are GPIO1_IO27/28/30 and GPIO2_IO28/29, and GPIO3/4/5 have zero
   DR_SET/DR_CLEAR sites.
5. **No I2C transaction of any kind happens before the DAC read at 0xB08C** (except the
   register-only I2C driver creation). The OLED is never touched before detect.

---

## Q3 — FULL POWER-UP SEQUENCE (reset → DAC detect)

### 0. Reset / entry chain (all verified by disassembly)

| Step | Address | What happens |
|---|---|---|
| 0.1 | file 0x2000 | Cortex-M vector table: `[0x2000] = 0x20020000` (initial SP), `[0x2004] = 0x2415` (Reset = 0x2414), NMI 0x8B71, HardFault 0x6649, SVCall 0x184D1, PendSV 0x184E9, SysTick 0x18571. Boot header (NXP IVT) at file 0x1000: header 0x412000D1, entry 0x2000. FCFB magic `FCFB` at file 0x0. |
| 0.2 | 0x2414 | `Reset_Handler`: `cpsid i` (0x2414); `ldr r0,=0xE000ED08` (VTOR, literal at 0x242C) + `ldr r1,=0x2000` (literal at 0x2430) + `str r1,[r0]` → **VTOR = 0x2000** (0x2416–0x241A); `ldr r2,[r1]` → SP = 0x20020000 (0x241C); `msr MSP,r2` (0x241E, GNU-objdump-verified; Capstone does not decode this encoding); `ldr r0,=0x8E01` (literal 0x8E01 at 0x2434) + `blx r0` → **SystemInit 0x8E00** (0x2422–0x2424); `cpsie i` (0x2426); `ldr r0,=0x2401` (literal 0x2401 at 0x2438) + `bx r0` → **C main 0x2400** (0x2428–0x242A). |
| 0.3 | 0x8E00 | `SystemInit`: clock tree setup; watchdog — WDOG1 base 0x400BC000 (0x8E74: reads [0x400BC000], tests bit 13, writes unlock 0xD928C520 to [0x400BC004], timeout 0xFFFF to [0x400BC008], CTRL \|= 0x20, &= ~0x80 at 0x8EBE–0x8ED0); disables SysTick if running (0x8ED2–0x8EF2). Full clock-tree decode not done — see U4. |
| 0.4 | 0x2400 | C `main`: `ldr.w sp,[pc,#0xC]` → SP = 0x20020000 (literal at 0x2410) (0x2400); `bl 0x29E4` (0x2404) — `.init_array` runner: walks a table calling each init entry (`ldm r4,{r0,r1,r2}; blx r3` at 0x29EA–0x29F4); `ldr r0,[pc,#0]` (literal 0xF9E1 at 0x240C) + `bx r0` → app entry 0xF9E0 (0x2408–0x240A). |
| 0.5 | 0xF9E0 | App entry ("MIMXRT1052 cpu start"): `bl 0x10368` (0xF9E2, clock init — see 0.6); prints `MIMXRT1052 cpu start\r\n` (string 0x1C070) via 0x18E44 (0xF9E6–0xF9EE); computes CPU freq, prints `cpu freq = %d MHz` (0xF9F2–0xFA12); `bl 0x10D50` (0xFA16); `bl 0x10DC8` (0xFA1A, SysTick setup — LOAD = CPU_Hz/1000, i.e. **1 ms tick**, divide-by-1000 magic 0x10624DD3 at 0xFA16–0xFA24 region of 0x10DC8); `movs r0,#0; pop {r7,pc}` (0xFA1E–0xFA20). |
| 0.6 | 0x10368 | Clock init; at 0x1037E calls **0xEBD8 = GPT1 setup** (see 0.7). |
| 0.7 | 0xEBD8 | GPT1 setup (called from 0x1037E, i.e. before any main-task code): `r0 = 3; bl 0x4218` (CLOCK_GetFreq(kCLOCK_IpgClk) — enum confirmed in `fsl_clock.h`: `kCLOCK_CpuClk = 0`, `kCLOCK_AhbClk = 1`, `kCLOCK_IpgClk = 3`, `kCLOCK_PerClk = 4`) (0xEBDC–0xEBDE); `r0 = (IPG_Hz * 0x431BDE83) >> 50` (umull + lsr 18 at 0xEBE2–0xEBEE — divide-by-1,000,000, so result = IPG_Hz in MHz) → `[sp+4]` (0xEBF0); `bl 0x3F18(0x114)` (clock gate for GPT1) (0xEBF2–0xEBF6); `[0x401EC000] = 0` then `= 0x8000` (GPT1_CR software reset) (0xEBFA–0xEC0A); poll `[0x401EC000]` until bit 15 (SWR) clears (0xEC0E–0xEC20); `r0 = ([sp+4] − 1) & 0xFFF` → `[0x401EC004]` (GPT1_PR prescaler) (0xEC22–0xEC32); `[0x401EC000] = 0x24E` then `\|= 1` (GPT1_CR = 0x24F: EN, free-running, peripheral clock) (0xEC34–0xEC48). **Net: GPT1 CNT (0x401EC024) ticks at IPG_Hz / (prescaler+1) ≈ 1 MHz → 1 µs per count, by construction.** |
| 0.8 | 0x10D50 | Zeroes RAM 0x2000005C–0x20000074 (loop at 0x10D60–0x10DB6, PRIMASK-guarded), then `bl 0xED50` (0x10DB8). Called from 0xFA16. |
| 0.9 | 0xED50 | Creates the delay-timer object (config: buffer 0x200000BC, 0x214, callback 0x187F1, 0x0F; stored to `[0x2000006C]`) via 0xCC78 (0xED8A–0xED94); then `bl 0xCC28` (0xED9C). |
| 0.10 | 0xCC28 | Creates **"MainTaskApplication"** task: stack 0x20003920, size 0x3000, priority 8, entry **0xFC29** (movw 0xFC29 at 0xCC42), name `MainTaskApplication` (string 0x1C02B), via 0xCC78 (0xCC56–0xCC5C); handle stored at 0x20000324 (0xCC62–0xCC6C). Called from 0xED9C. |
| 0.11 | — | **Scheduler starts** (exact call site UNVERIFIED — see U3; it is after 0xF9E0/0x10DC8, and the main task is what runs next). The main task is a FreeRTOS task, so it runs in thread mode (VECTACTIVE = 0) — this is what makes the delay-return residues in §2 determinate. |

### 1. Main task 0xFC28 (`MainTaskApplication`) — ordered calls up to and past detect

| # | Address | Call | What it does |
|---|---|---|---|
| 1.1 | 0xFC2C–0xFC50 | memcpy + print | `0xEEB0(sp+0x64, sp+0x84, 0x10)`; print string 0x1BFF7; `[sp+0x5B] = [sp+0x2C]`. |
| 1.2 | 0xFC52 | `bl 0xF748` | External-flash scan: walks 0x1000 u32 entries at **0x60020000** (past the 122,880 B image), counts erased/zero entries with a byte-pair XOR check, stores a count to 0x200002F4; also initialises an 8-entry table at 0x1B5A4. No I2C, no GPIO. Exact purpose UNVERIFIED (U5). |
| 1.3 | 0xFC56–0xFC7E | settings-RAM init | If byte `[0x200002F6] != 0`: write `0xC000` to `[0x2000032A]` and `[0x2000032C]`, `0` to `[0x20000328]` (volume/table defaults immediately below the DAC table at 0x2000032E). Otherwise skip. Falls through to 0xFC82. (Who sets 0x200002F6 is UNVERIFIED — U5.) |
| 1.4 | 0xFC82 | `bl 0xF100` | **BOARD INIT** — 21 pin muxes + all five GPIOs LOW. See §2. |
| 1.5 | 0xFC86–0xFC9C | alloc + FlexIO init | `r0 = 0xBB80` (48,000); `bl 0xAAA0` (heap alloc, returns buffer → `[sp+0x4C]`); `bl 0xD6C0(buf, 48000, 1)` — **FlexIO2/audio init**: reads GPIO2_DR bit 19 (0x401BC000, ubfx #0x13 — the B1_03 input pin), prints `flex io init = %d,%d,%d,%d` (string 0x1C582), enables FlexIO2 clock (`0x3F48(0x300)`), writes FLEXIO2 regs (base **0x401B0000** — `FLEXIO2_BASE` in `MIMXRT1052.h`: CTRL at +0x08 = 2 (SWRST) then 0x40000000, +0x30/+0x20 = 0), builds shifter config via 0x5668. **No I2C traffic, no DAC-GPIO writes.** The audio engine is up before DAC detect. |
| 1.6 | 0xFCA0 | `bl 0xF0E0` | **I2C INIT**. See §3. |
| 1.7 | 0xFCA4 | `bl 0x10C90` | Empty stub (`bx lr` at 0x10C90). Does nothing. |
| 1.8 | 0xFCA8 | `bl 0x55B8` | Creates **"Debug UART Thread"** (stack 0x20006920, size 0x2000, byte 0x0A, name `Debug UART Thread` string 0x1C65D) via 0xCC78. Creation only — the thread blocks on UART RX; its only I2C paths are the generic UART-command handlers 0xCE30 (read) / 0xCEB4 (write), which take bus/slave from the command struct. No I2C traffic at boot unless a UART command arrives (see U7). |
| 1.9 | 0xFCAC | `bl 0xB040` | **DAC DETECT**. See §4. |
| 1.10 | 0xFCB0 | `bl 0xCDA8` | Creates **"USB ADC data process"** thread (entry 0x8F61, stack 0x20000718, size 0x1800, priority 5, name `USB ADC data process` string 0x1C0E0) via 0xCC78 (0xCDD6–0xCDE0); returns handle → `[sp+0x5C]`. |
| 1.11 | 0xFCB6 | `bl 0xF6C8` | Creates **"lcd disp thread"** (`bl 0xEDB8` → handle stored at 0x200002E4; name `lcd disp thread` string 0x1C288) + `bl 0xE920` (empty stub → 0x20000710) + `bl 0xEC50` (timer-like object → 0x200002FC). All after detect. |
| 1.12 | 0xFCBA–0xFCBC | IO30 LOW | `r0 = [sp+0x28]` (= 1); `bl 0xC4D8` → **IO30 LOW** (amp off/mute after detect). |
| 1.13 | 0xFCC0–0xFD44 | volume init | If `[0x200002F6] != 0`: `0xB5C8(0, [0x20000328])`, volume bytes from 0x2000032A/0x2000032C via 0xA9D8, `0xB880(1, vol)` / `0xB880(2, vol)`; else `0xB5C8(0, 0)` + `0xB880`. Then `0x16D20(6, vol)`. |
| 1.14 | 0xFD4A → | UI/event loop | SD/USB state via 0x17978, then the event jump table at 0xFDAA (12 event types; IO30 toggles in several branches, e.g. 0xFDD6/0xFE38/0xFE66/0x10138/0x101DC/0x10236 drive IO30 LOW, 0x1020E drives it HIGH from `[sp+4] = 0`). Post-detect; I2C use there is only DAC volume/filter writes (0xD238/0xD258) and OLED writes (0x8D70). |

**Order that matters: board init (1.4) runs BEFORE I2C init (1.6); I2C init runs BEFORE detect
(1.9); FlexIO init (1.5) sits between board init and I2C init; the Debug UART Thread is created
(1.8) between I2C init and detect but issues no I2C traffic.**

### 2. Board init 0xF100 — pin muxes, then all five GPIOs LOW

Entry: `push {r4,lr}; sub sp,#0xE0` (0xF100–0xF102). `bl 0x3F30(0x11A)` (0xF104) and
`bl 0x3F30(0x1E)` (0xF10C) — clock enables (which clocks is UNVERIFIED, U6).
`A = [sp+0xD8] = 1`, `B = [sp+0xDC] = 0` (0xF114–0xF140).

Each pin is configured by a pair of calls with identical 6-arg setup
`(muxReg=r0, mode=r1, inputReg=r2, daisy=r3, configReg=[sp], configValue=[sp+4])`:
- **0x6900 = IOMUXC_SetPinMux**: writes `(mode & 7) | ((configValue & 1) << 4)` (mode + SION bit)
  to the MUX register `[r0]`; if `inputReg != 0`, writes `daisy` to `[inputReg]`.
  (Verified by disassembly: 0x6912–0x6930. The `[sp]` configReg arg is read and discarded.)
- **0x68A0 = IOMUXC_SetPinConfig**: if `[sp] != 0`, writes `[sp+4]` (pad value) to `[[sp]]`
  (the PAD_CTL register). (Verified: 0x68B2–0x68BE.)

All 21 pins (symbolic execution of 0xF100–0xF6C4, cross-checked against `fsl_iomuxc.h` tuples —
the four I2C pins match the header on **all five tuple fields**):

| # | Calls (mux / config) | MUX reg | Pad | Mode | ALT function | Daisy reg = val | PAD_CTL reg = pad value | MUX reg value written |
|---|---|---|---|---|---|---|---|---|
| 1 | 0xF142 / 0xF18E | 0x401F81E4 | SD_B1_04 | 2 | **LPI2C1_SCL** | 0x401F84CC = 0 | 0x401F83D4 = 0x8B8 | 0x12 |
| 2 | 0xF170 / 0xF1A8 | 0x401F81E8 | SD_B1_05 | 2 | **LPI2C1_SDA** | 0x401F84D0 = 0 | 0x401F83D8 = 0x8B8 | 0x12 |
| 3 | 0xF1D4 / 0xF21A | 0x401F8114 | AD_B1_06 | 1 | **LPI2C3_SDA** | 0x401F84E0 = 2 | 0x401F8304 = 0x8B8 | 0x11 |
| 4 | 0xF200 / 0xF234 | 0x401F8118 | AD_B1_07 | 1 | **LPI2C3_SCL** | 0x401F84DC = 2 | 0x401F8308 = 0x8B8 | 0x11 |
| 5 | 0xF25A / 0xF27E | 0x401F8170 | GPIO_B0_13 | 4 | FLEXIO2_D13 | — | 0x401F8360 = 0x110B9 | 0x04 |
| 6 | 0xF2A2 / 0xF2BE | 0x401F816C | GPIO_B0_12 | 4 | FLEXIO2_D12 | — | 0x401F835C = 0x110B9 | 0x04 |
| 7 | 0xF2E2 / 0xF34C | 0x401F8180 | GPIO_B1_01 | 4 | FLEXIO2_D17 | — | 0x401F8370 = 0x11049 | 0x04 |
| 8 | 0xF306 / 0xF368 | 0x401F8184 | GPIO_B1_02 | 4 | FLEXIO2_D18 | — | 0x401F8374 = 0x110B9 | 0x04 |
| 9 | 0xF32C / 0xF380 | 0x401F8188 | GPIO_B1_03 | 5 | GPIO2_IO19 | — | 0x401F8378 = 0x0 | 0x05 |
| 10 | 0xF3A4 / 0xF478 | 0x401F80C0 | GPIO_AD_B0_01 | 5 | GPIO1_IO01 | — | 0x401F82B0 = 0xA008 | 0x05 |
| 11 | 0xF3C8 / 0xF494 | 0x401F80C4 | GPIO_AD_B0_02 | 5 | GPIO1_IO02 | — | 0x401F82B4 = 0xA008 | 0x05 |
| 12 | 0xF3EC / 0xF4B0 | 0x401F80C8 | GPIO_AD_B0_03 | 5 | GPIO1_IO03 | — | 0x401F82B8 = 0xA008 | 0x05 |
| 13 | 0xF410 / 0xF4CC | 0x401F80E0 | GPIO_AD_B0_09 | 5 | GPIO1_IO09 | — | 0x401F82D0 = 0xA008 | 0x05 |
| 14 | 0xF434 / 0xF4E8 | 0x401F80E4 | GPIO_AD_B0_10 | 5 | GPIO1_IO10 | — | 0x401F82D4 = 0xA008 | 0x05 |
| 15 | 0xF458 / 0xF504 | 0x401F8100 | GPIO_AD_B1_01 | 5 | GPIO1_IO17 | — | 0x401F82F0 = 0xA008 | 0x05 |
| 16 | 0xF528 / 0xF544 | 0x401F81A8 | GPIO_B1_11 | 5 | GPIO2_IO27 | — | 0x401F8398 = 0xB008 | 0x05 |
| 17 | 0xF578 / 0xF5BC | 0x401F81AC | GPIO_B1_12 | 5 | **GPIO2_IO28** | — | 0x401F839C = 0x8 | 0x05 |
| 18 | 0xF59C / 0xF5D8 | 0x401F81B0 | GPIO_B1_13 | 5 | **GPIO2_IO29** | — | 0x401F83A0 = 0x8 | 0x05 |
| 19 | 0xF5FC / 0xF660 | 0x401F8128 | GPIO_AD_B1_11 | 5 | **GPIO1_IO27** | — | 0x401F8318 = 0x8 | 0x05 |
| 20 | 0xF620 / 0xF67C | 0x401F812C | GPIO_AD_B1_12 | 5 | **GPIO1_IO28** | — | 0x401F831C = 0x8 | 0x05 |
| 21 | 0xF644 / 0xF698 | 0x401F8134 | GPIO_AD_B1_14 | 5 | **GPIO1_IO30** | — | 0x401F8324 = 0x8 | 0x05 |

Notes: SION (= bit 4 of the MUX value) is 1 for the four I2C pins only (`[sp+4] = 1` at their
0x6900 calls, 0 elsewhere). Pad 0x8B8 on the I2C pins has ODE (open-drain, bit 11) set.
B1_01's pad (0x11049) differs from B1_02/B0_12/B0_13 (0x110B9) — verbatim from the code.
B1_03's pad value is 0x0 (the 0x68A0 call writes 0 to its PAD_CTL register).

GPIO helpers (verified by disassembly; all also OR the pin mask into the GDIR register,
setting the pin to output):
- **0xBF80** (GPIO1 IO27/IO28, r0 = selector, r1 = level): INVERTED. sel 0 → IO27, mask
  0x08000000, GPIO1_DR_SET 0x401B8084 / DR_CLEAR 0x401B8088, GDIR 0x401B8004; sel != 0 → IO28,
  mask 0x10000000. Level bit0 = 1 → DR_CLEAR (pin LOW); bit0 = 0 → DR_SET (pin HIGH).
  Returns with **r1 = 0x401B8004** (0xBFBC/0xBFF8 `movw/movt r1`).
- **0xC4D8** (GPIO1 IO30, r0 = level): INVERTED. Mask 0x40000000, same DR_SET/CLEAR + GDIR
  0x401B8004. Level bit0 = 1 → LOW; 0 → HIGH. Returns with **r1 = 0x401B8004**
  (0xC508–0xC50C).
- **0xAA10** (GPIO2 IO28/IO29, r0 = selector, r1 = level): STRAIGHT. sel 0 → IO28, mask
  0x10000000; sel != 0 → IO29, mask 0x20000000; GPIO2_DR_SET 0x401BC084 / DR_CLEAR 0x401BC088,
  GDIR 0x401BC004. Level bit0 = 1 → HIGH; 0 → LOW. Returns with r1 = 0x401BC004.

The five GPIO writes at board init (0xF69C–0xF6BE), all LOW:
- 0xF69C: `r0 = [sp+0xD8]` (= A = 1); 0xF69E `bl 0xC4D8` → **IO30 LOW**.
- 0xF6A2: `r1 = [sp+0xD8]` (= 1), `r0 = [sp+0xDC]` (= B = 0); 0xF6A6 `bl 0xBF80` → sel 0 = **IO27, level 1 → LOW**.
- 0xF6AA: `r1 = [sp+0xD8]` (= 1), `r0 = r1` (= 1); 0xF6AE `bl 0xBF80` → sel 1 = **IO28, level 1 → LOW**.
- 0xF6B2: `r1 = [sp+0xDC]` (= 0), `r0 = r1` (= 0); 0xF6B6 `bl 0xAA10` → sel 0 = **GPIO2_IO28, level 0 → LOW**.
- 0xF6BA: `r0 = [sp+0xD8]` (= 1), `r1 = [sp+0xDC]` (= 0); 0xF6BE `bl 0xAA10` → sel 1 = **GPIO2_IO29, level 0 → LOW**.
- 0xF6C2: `add sp,#0xE0; pop {r4,pc}` — board init returns.

### 3. I2C init 0xF0E0 (called from 0xFCA0, after board init)

```
0xF0E0: push {r7,lr}
0xF0E2: r0 = 3; r1 = 0x186A0 (100,000); bl 0xEC90   ; idx3 = DAC, 100 kHz
0xF0F0: r0 = 1; r1 = 0x61A80 (400,000); bl 0xEC90   ; idx1 = OLED, 400 kHz
0xF0FE: pop {r7,pc}
```

0xEC90 (I2C create, r0 = idx, r1 = rate): idx 1 → state struct 0x20002320, 0x800-byte buffer,
handle cell **0x20000304**; idx 3 → state struct 0x20002B20, 0x800-byte buffer, handle cell
**0x20000308**; idx 2/4/5/6 → no-op return (0xECBC–0xED08 branches to 0xED4A). Then builds a
config struct: `[sp+4]` = state ptr, `[sp+8]` = 0x800, `[sp+0xC]` = 0x6661, `[sp+0x10]` = 3,
`[sp+0x14]` = 0x1C430 (name string `I2C Driver`); `bl 0xCC78(config, rate | (idx << 28), 0)`
(0xED28–0xED34); stores the returned handle to the handle cell; `bl 0x17358(handle, 1000)`
(0xED38–0xED44). **No bus traffic is generated here** — this only writes peripheral/driver
registers; the only START generator is the transfer fn 0x179B8 (see §4.5).
Only idx1 and idx3 exist. There is no LPI2C2 or LPI2C4 instance.

LPI2C init wrappers (called via function pointers from the driver objects — no BL callers
found, which is expected for driver vtables): 0x71C8 = LPI2C1/idx1, 0x71F0 = LPI2C2/idx2,
**0x7208 = LPI2C3/idx3** (`movw r0,#0x8000; movt r0,#0x403F` → base **0x403F8000**, `r1 = 3`,
`bl 0x7290`), 0x7240 = LPI2C4/idx4 (base 0x403FC000, idx 4).

Handle getter 0xE318(idx): idx 1 → `*(0x20000304)`; idx 3 → `*(0x20000308)`; anything else → NULL
(tbb jump table at 0xE32A; verified).

### 4. DAC detect 0xB040 (called from 0xFCAC, after I2C init) — full trace

Entry: `push {r7,lr}; sub sp,#0x98` (0xB040–0xB042). Return value: `[sp+0x97]` (1 = DAC found,
0 = not found), returned in r0 at 0xB5AE.

#### 4.1 GPIO sequence + delays (the part the build must reproduce exactly)

| # | Address | Instruction | Net effect (verified — see residue proofs below) |
|---|---|---|---|
| S1 | 0xB044–0xB048 | `[sp+0x2C] = 1`; `bl 0xC4D8` (r0 = 1) | **IO30 LOW** (inverted helper, explicit level 1). |
| S2 | 0xB04C–0xB04E | `r0 = [sp+0x2C]` (= 1); `bl 0xBF80` (r1 = residue) | sel 1 = **IO28, level = r1 bit0 = 0 → HIGH**. |
| S3 | 0xB052–0xB056 | `[sp+0x30] = 10`; `bl 0x188A0` | **delay(10 ms)**. |
| S4 | 0xB05A–0xB05E | `r0 = 0`; `[sp+0x34] = 0`; `bl 0xBF80` (r1 = residue) | sel 0 = **IO27, level = r1 bit0 = 0 → HIGH**. |
| S5 | 0xB062–0xB064 | `r0 = 2`; `bl 0x188A0` | **delay(2 ms)**. |
| S6 | 0xB068–0xB06A | `r0 = [sp+0x2C]` (= 1); `bl 0xBF80` (r1 = residue) | sel 1 = **IO28, level = r1 bit0 = 0 → HIGH**. |
| S7 | 0xB06E–0xB070 | `r0 = [sp+0x30]` (= 10); `bl 0xD0B0` | **GPT1 wait, 10 counts ≈ 10 µs** (not ms — see §4.2). |
| S8 | 0xB074–0xB076 | `r0 = [sp+0x34]` (= 0); `bl 0xBF80` (r1 = residue) | sel 0 = **IO27, level = r1 bit0 = 0 → HIGH**. |
| S9 | 0xB07A–0xB07C | `r0 = 0x64` (100); `bl 0x188A0` | **delay(100 ms)** — the settle before the first I2C read. |
| S10 | 0xB080–0xB08C | clear read buffer; `r0 = 0x40`, `r1 = &buf`; `bl 0xD238` | **First I2C transaction on any bus: read DAC register 0x40.** |

At the moment of the first I2C read the pin state is: IO30 LOW, IO28 HIGH, IO27 HIGH,
GPIO2_IO28 LOW, GPIO2_IO29 LOW (untouched since board init).

**Residue proofs (why the levels are HIGH — this is the correction to the prior audit):**
- S2: the call before it is 0xC4D8 (S1). 0xC4D8's tail (0xC508–0xC516) sets `r1 = 0x401B8004`
  and never changes it before `bx lr`; between the return (0xB04C) and the call (0xB04E) only
  `ldr r0,[sp+0x2C]` executes, which does not touch r1. r1 = 0x401B8004 → low byte 0x04 →
  bit0 = 0 → level 0 → HIGH (inverted helper). GNU-objdump-verified tail.
- S4/S6: the call before each is 0x188A0 (delay). 0x188A0's thread-mode exits all converge on
  0x18912 `movs r1,#0` (GNU-objdump-verified: 0x188F6–0x18916; the only other exit is the
  `itt ne / popne` ISR early-return at 0x188AE–0x188B4, not taken — detect runs in the main
  task, thread mode, VECTACTIVE = 0, checked at 0x188AA–0x188AC via SCB ICSR 0xE000ED04).
  Between the delay return and the 0xBF80 call only `movs r0,#imm` / `str` / `ldr r0` execute
  (r1 untouched). r1 = 0 → bit0 = 0 → HIGH. The `mrs r6,PRIMASK` (0x188C0) / `msr PRIMASK,r6`
  (0x188E2) inside the delay (GNU-objdump-verified) do not touch r1.
- S8: the call before it is 0xD0B0 (S7). 0xD0B0's exit (0xD0D0–0xD0DA, GNU-objdump-verified)
  reloads `r1 = [sp+4]` (= the argument, 10) immediately before the `bhs` exit branch.
  Between the return (0xB074) and the call (0xB076) only `ldr r0,[sp+0x34]` executes.
  r1 = 10 → bit0 = 0 → HIGH.
- Net: the stock sequence releases IO28 then IO27 (both to HIGH) after pulling IO30 LOW;
  board init had driven all five LOW, so detect is a LOW → HIGH release of the two DAC lines,
  not a toggle to LOW. The repeated writes (IO28 twice, IO27 twice, all HIGH) are redundant
  in effect but are what the compiled code does.

#### 4.2 The two delay functions (units matter — the third delay is µs)

- **0x188A0(delay_ms)**: PRIMASK-guarded OS delay. Entry checks SCB ICSR (0xE000ED04):
  `lsls r1,r1,#23` + `itt ne` → if in handler mode (VECTACTIVE != 0), return −1 immediately
  (0x188A2–0x188B4). Otherwise saves count in r5, arms the timer object at `[0x2000006C]`
  (`[r4+0x18] = count`, `[r4+0x14] = 2`, via 0x17D28/0x17DB8/0x18438), then polls
  `[r4+0x14]` until 0 or bit 3 set (0x188E8–0x188F4), and returns r1 = 0 (0x18912).
  Units: **ms** — the OS tick is 1 ms (SysTick LOAD = CPU_Hz/1000, set in 0x10DC8), the call
  values across the firmware are ms-scale (2, 5, 10, 100, 200), and the bench facts agree.
  (The link from the 1 ms SysTick to this timer object via 0x17DB8/0x18438 was not fully
  traced — see U2 — but the ms reading is consistent on all three legs.)
- **0xD0B0(wait_counts)**: polls GPT1 CNT at **0x401EC024**: `start = CNT; loop: elapsed = CNT − start;
  exit when elapsed >= arg` (0xD0B0–0xD0DA). GPT1 was configured at clock init (§0.7) with
  prescaler = (IPG_Hz/1,000,000 − 1), so CNT ticks at ~1 MHz → **0xD0B0(10) ≈ 10 µs**.
  Returns with r1 = the argument (10). Called only from 0xB070 (verified: sole BL caller).

#### 4.3 Identification (0xB08C onwards)

- 0xB090: `cbz r0 → 0xB0A8` (read OK). On failure: print `audio codec i2c read error!`
  (string 0x1C0F5, via 0x18E44 at 0xB094–0xB09C); `[sp+0x97] = 0`; `b 0xB5AE` (return 0) —
  **the DAC is skipped entirely; nothing else in detect runs**.
- 0xB0A8–0xB0B4: print `ESS reg 64 = 0x%X` (string 0x1C1A6) with the reg-0x40 value.
  `reg64 & 0xFC` (0xB0B8–0xB0CA) compared at 0xB0CC–0xB0F8:
  `0x40 → ESS9018Q2C, ID 0x9018` (0xB132); `0x70 → ESS9038Q2M, ID 0x9038` (0xB0FA);
  `0xA8 → ES9038PRO, print only, no ID stored` (0xB16A); `0xC0 → ESS9118EC, ID 0x9118`
  (0xB116); `0xD0/0xD4 → ES9218P, ID 0x9218` (0xB14E); else if `(reg64 & 0x1C) == 4 →
  ESS9028Q2M, ID 0x9028` (0xB178–0xB1A0). DAC ID lives at RAM 0x200002DC.
- 0xB1A4–0xB1B0: if ID still 0, read **register 0xE1** (0xB1B4: `r0 = 0xE1`; 0xB1BA: `bl 0xD238`):
  `0x50` or `0x52` → **ES9039Q2M, ID 0x9039** (0xB1E0); `0x63` → ES9039PRO, ID 0x90391
  (0xB1FC, `movw 0x391; movt 0x9` → 0x90391). (0xB1BE: if the 0xE1 read itself fails, skip to
  0xB21E.)
- 0xB21E–0xB232: if ID still 0 → `[sp+0x97] = 0`, return 0. Otherwise fall into the per-DAC
  register phase (§4.4).

#### 4.4 Per-DAC register phase (runs only after a successful ID)

The RAM table is at **0x2000032E**. The register write fn is **0xD258(reg, value)** (see §4.5).

- **ID 0x9118** (0xB236–0xB2A0): `memcpy` 0x22 bytes from flash **0x19764** → `[sp+0x73]` →
  `memcpy` → table 0x2000032E (0xB24A–0xB26C); loop `i = 1..0x21` (33): `0xD258(i, table[i])`
  (0xB27E–0xB28C), `delay(5)` after each (0xB290–0xB292).
- **ID 0x9218** (0xB2A2–0xB30C): same with flash **0x19786**, 0x21 bytes; loop `i = 1..0x21`
  (33 writes + 5 ms each).
- **ID 0x9018** (0xB30E–0xB3B6): read regs `0..0x2A` (43 reads via 0xD238 into the table,
  0xB328–0xB34A); patch table: `[1] = 0x84`, `[7] = 0xA0`, `[0xF] = 0x40`, `[0x10] = 0x40`,
  `[5] |= 0x80`, `[0xD] = 0`, `[0xE] = 0x6A`, `[0x2A] = 0x60` (0xB34C–0xB376); write regs
  7, 1, 5, 0xD, 0xE, 0x2A (0xB37A–0xB3B2, **no delays between them**).
- **ID 0x9028 / 0x9038** (0xB3B8–0xB40C): read regs `0..0x2D` (46 reads into the table,
  0xB3E6–0xB408); no writes in this block.
- **ID 0x9039 / 0x90391 — the DS03 case** (0xB412–0xB4F8):
  `0xD258(0, 0x80)` (0xB43E–0xB444); `delay(10)` (0xB448–0xB44C);
  `0xD258(0, 0x02)` (0xB450–0xB454); `delay(10)` (0xB458–0xB45A);
  read regs `0..0x7F` (128 reads via 0xD238 into the table, 0xB45E–0xB486);
  if `table[0x3B] & 0xF != 1`: `table[0x3B] = (table[0x3B] & 0xF0) + 1`, `0xD258(0x3B, table[0x3B])`
  (0xB488–0xB4BA); if DAC == 0x90391 (PRO): `table[0x3A] |= 0x40`, `0xD258(0x3A, table[0x3A])`
  (0xB4C0–0xB4F2).
- **ID 0x9028** (0xB4FA–0xB56E): patch table `[1] = 0x84`, `[5] |= 0x80`, `[7] = 0x80`,
  `[8] = 0x8F`, `[0xD] = 0`, `[0xE] = 0x6A`; write regs 7, 1, 8, 5, 0xD, 0xE (no delays).
- **ID 0x9038** (0xB570–0xB5A4): `table[0xE] |= 0x80`; `0xD258(0xE, table[0xE])`;
  `bl 0xC520(2)` (filter-select helper — reads `table[0x27] & 3`; not fully traced, U8).
- 0xB5A6: `[sp+0x97] = 1`; 0xB5AE: return `r0 = [sp+0x97]`.

#### 4.5 The I2C read/write path (exact addresses)

- **0xD238(reg, buf)** — DAC register read (0xD238–0xD252): `r0 = 3` (bus idx), `r1 = 0x90`
  (slave, 8-bit write = 7-bit **0x48**), `r2 = reg`, `r3 = buf`; `bl 0xE5E0` (0xD248–0xD24C).
  **No gate — reads always attempt the bus.**
- **0xD258(reg, value)** — DAC register write (0xD258–0xD28A): first `bl 0xF6F8(reg)` (0xD264);
  if 0xF6F8 returns **0**, the write proceeds (`0xE8C8(3, 0x90, reg, value)`, 0xD272–0xD27E);
  if nonzero, returns 0 **without any I2C traffic** (0xD26C–0xD270).
- **0xF6F8(reg)** — the write gate (0xF6F8–0xF740, sole caller 0xD264): reads GPIO1_DR
  (0x401B8000); reg == 0 → tests bit 27 (IO27), returns `1 ^ bit27`; reg != 0 → tests bit 28
  (IO28), returns `1 ^ bit28`. I.e. **the write proceeds only if the corresponding GPIO is
  HIGH**: reg 0 gated on IO27 HIGH, all other regs gated on IO28 HIGH. Since detect leaves
  both HIGH (§4.1), all stock writes proceed. (If a build leaves them LOW, its DAC writes are
  silently dropped — see Gap 5.)
- **0xE5E0(bus, slave, reg, buf)** — generic I2C read (0xE5E0–0xE62C): handle = `0xE318(bus)`
  (0xE5EC–0xE5EE); transfer struct at `[sp+4]`: `[sp+4] = 0xCC`, `[sp+8] = slave`,
  `[sp+0xC] = reg`, `[sp+0x10] = buf`, `[sp+0x14] = 1` (length); `bl 0x179B8(handle, dir = 0,
  struct, timeout = −1)` (0xE608–0xE612); returns the transfer status, or −1 on failure.
- **0xE8C8(bus, slave, reg, value)** — generic I2C write (0xE8C8–0xE918): same shape, but
  `dir = 2` (0xE8F6) and `[sp+0x10] = &value_byte` (0xE8EA–0xE8EE); `bl 0x179B8` (0xE8F4–0xE8FE).
- **0x179B8** — the FreeRTOS LPI2C master transfer (the only function that generates a START
  condition). Its BL callers are: 0xE612 (inside 0xE5E0), 0xE8FE (inside 0xE8C8), and USB/SD/UI
  code (0x662C, 0x8DF4, 0x90FA, 0x922C, 0x92BE, 0x92EE, 0x9330, 0x9358, 0xBE04, 0xBEBA, 0xC172,
  0xC312, 0xFDEE, 0xFE8C, 0x10208, 0x10242, 0x108C6, 0x10C42, 0x12DB6, 0x12F58, 0x12F92, 0x130DC,
  0x130EA, 0x16D38) — **none of them is reachable before the DAC read at 0xB08C**.

#### 4.6 Other I2C traffic before the DAC read: NONE

- The only BL callers of 0xE5E0 are 0xD24C (inside 0xD238, the DAC read) and **0xCE30**
  (debug-UART generic I2C read). The only BL callers of 0xE8C8 are 0xD27E (inside 0xD258),
  **0xCEB4** (debug-UART generic I2C write) and 0x8D9E (inside the OLED write 0x8D70).
- 0xCE30/0xCEB4 live in the debug-UART command handlers (functions at ~0xCDE8/0xCE60): they
  fetch bus/slave/reg/value from the UART command struct via 0xC730 and print the result
  (strings 0x1C5F0/0x1C5B8). They run only when a UART command arrives; the Debug UART Thread
  is created at 0xFCA8 but blocks on UART RX.
- **OLED write 0x8D70** (0x8D70–0x8DB0): `r0 = 1` (bus idx1), `r1 = 0x78` (slave, 8-bit = 7-bit
  **0x3C**), `r2 = (value ? 1 : 0) << 6` (control byte), `r3 = reg`; `bl 0xE8C8` (0x8D9A–0x8D9E);
  gated on RAM flag 0x200002D0 == 0. It has ~70 BL callers, all in display code
  (0x8CB2–0x10B88) that runs **after** detect (LCD thread / UI loop). No OLED I2C happens
  before the DAC read.
- The other 0xD238 callers are 0xAD9E (volume-path read), 0xB08C/0xB1BA (detect), and
  0xB33E/0xB3FC/0xB47A (detect's per-DAC readback loops) — all at or after detect.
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
   semantics are unambiguous: LOW = DAC off, HIGH = DAC on, via the 0xF6F8 write gate.)
2. **GAP 2 — ordering: board init BEFORE I2C init.** Stock: mux (0xFC82) → FlexIO (0xFC86) →
   I2C create (0xFCA0) → detect (0xFCAC). If the build creates the I2C driver before muxing
   the pins, the LPI2C3 pads are not in I2C mode (mode 1, SION, pad 0x8B8 with open-drain)
   when the driver starts. Verify the build's order matches.
3. **GAP 3 — the third delay is ~10 µs, not ~10 ms.** Stock's 0xD0B0(10) is 10 GPT1 counts at
   ~1 MHz (§4.2). If the build waits 10 ms there, that is 1000× longer — harmless to the DAC
   (more settle time), NOT a cause of no-ACK, but a sequence difference. Conversely, if the
   build has no running GPT1/µs timer at that point, its wait would hang or be meaningless —
   check the build configures GPT1 (or an equivalent) before detect.
4. **GAP 4 — pre-detect steps the build may have skipped.** (a) Flash scan 0xF748 + settings-RAM
   init (0xFC52–0xFC7E, volume defaults 0xC000 at 0x2000032A/0x2000032C) before board init;
   (b) FlexIO2 init 0xD6C0 (48 KB buffer + FlexIO2 clock/CTRL/SHIFT config) between board
   init and I2C init — the audio engine is up before detect; (c) Debug UART Thread creation
   between I2C init and detect (no traffic, but the thread exists); (d) the empty stub 0x10C90
   (nothing). None of these generates I2C traffic, so none explains the no-ACK by itself —
   but (b) matters if the build's DAC power/enable depends on FlexIO state (UNVERIFIED, U9),
   and (a) matters for the volume defaults the DAC table later uses.
5. **GAP 5 — the DAC-write gate (0xF6F8).** Stock's 0xD258 writes proceed only while IO27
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
   against §2 (MUX regs 0x401F8114/0x401F8118, mode 1, daisy 2, pad 0x8B8).
8. **GAP 8 — post-detect register phase (for after the ACK is fixed).** For the 9039, stock
   writes reg 0 = 0x80, delay 10 ms, reg 0 = 0x02, delay 10 ms, reads 128 regs, then
   conditionally writes 0x3B (and 0x3A for PRO) (§4.4). A build that only does the detect read
   and skips this phase leaves the DAC in reset defaults. The 33/43/46/128-register readback
   loops also populate the RAM table at 0x2000032E that later volume/filter writes patch —
   skipping them breaks later volume control.

### 6. Cross-check against V2.21

`DS03_V221_GAIN_GPIO_FINDINGS.md`: the GPIO helper call sites are byte-identical between V2.21
and V9.76E (detect 0xB04E/0xB05E/0xB06A/0xB076, board init 0xF69E/0xF6A6/0xF6AE/0xF6B6/0xF6BE),
and the delay functions 0x188A0/0xD0B0 lie outside the listed diff ranges — so the sequence,
including the HIGH levels in §4.1, is stable across both versions. (The V2.21 image was not
re-disassembled here; this rests on that doc's byte-identity claim.)

---

## Q5 — MODE / ADDR STRAPS: verdict

### Verdict

- **MODE (pin 29) is I2C (GND) on this board. The DAC address is 0x48 (7-bit), fixed by hardware
  strapping. No firmware — stock or build — can change either one.** The build's no-ACK at both
  0x48 and 0x49 is a power/enable problem (Gap 1), not an addressing problem.

### Evidence

1. **The only DAC slave address in the firmware is 0x90 (8-bit) = 7-bit 0x48.**
   - 0xD238 (0xD248–0xD24A): `r0 = 3, r1 = 0x90` → 0xE5E0. 0xD258 (0xD27A–0xD27C):
     `r0 = 3, r1 = 0x90` → 0xE8C8. Both hardcode it.
   - Byte-pattern scan for `movs r1,#imm` (instruction-aligned, even addresses only):
     `0x90` occurs only at 0xD24A and 0xD27C (the two DAC paths). `0x92`/`0x94`/`0x96`
     (0x49/0x4A/0x4B) have **zero** real sites — the raw hits at 0x4100, 0x1B0C4, 0x9296 are
     other code (clock divider, MP3-decoder math, data) or cross-instruction-boundary false
     positives (odd addresses). `0x78` (OLED) occurs only at 0x8D9C (OLED write) and 0x52EE
     (unrelated CCM write).
   - **No address-scan loop exists for the DAC**: no code increments a slave address and
     retries; the only other I2C read/write entry points (0xCE30/0xCEB4) take bus/slave from a
     UART command struct (parsed by 0xC730), not from a scan.
2. **ADDR0/ADDR1 (pins 19/20) are never driven by firmware — strapping is purely hardware.**
   - DR_SET/DR_CLEAR scan (movw/movt-pair search, same method as `scan_gpio.py`):
     GPIO1_DR_SET (0x401B8084) 3 sites, GPIO1_DR_CLEAR (0x401B8088) 3 sites, GPIO2_DR_SET
     (0x401BC084) 2 sites, GPIO2_DR_CLEAR (0x401BC088) 2 sites — **all inside the three
     helpers** 0xBF80 (2+2), 0xC4D8 (1+1), 0xAA10 (2+2). GPIO3_DR_SET/CLEAR (0x401C0084/88),
     GPIO4 (0x401C4084/88), GPIO5 (0x401C8084/88): **zero sites**.
   - The five GPIOs are therefore the firmware's only outputs, and they map (helpers + §2
     mux table) to IO27 = AD_B1_11, IO28 = AD_B1_12, IO30 = AD_B1_14, GPIO2_IO28 = B1_12,
     GPIO2_IO29 = B1_13 — none of which is a DAC ADDR pin. Per the datasheet table
     (ADDR1/ADDR0 GND/GND = 0x48), the board strap is 0x48, and the stock code's exclusive use
     of 0x48 is consistent with that strap.
3. **MODE (pin 29) is GND = I2C, proved by the working I2C path.** Stock identifies the DAC
   exclusively through I2C transfers (0xE5E0/0xE8C8 → 0x179B8 LPI2C master transfer) and the
   DAC answers. In SPI mode (MODE = AVDD) the part would not respond to I2C at all. There is
   no SPI code path to the DAC anywhere in the image, and no firmware output drives pin 29
   (same GPIO evidence as (2)). A build cannot put the DAC in SPI mode by firmware — that
   would require changing the board strap.
4. **What could change the *effective* address in the build (none of these is a firmware
   address change):** (a) wrong bus — LPI2C1 (OLED) instead of LPI2C3; (b) wrong pads —
   SD_B1_09/10 per the old doc instead of AD_B1_06/07 (§2 correction); (c) DAC held in
   reset / CHIP_EN low — the DAC answers at no address (Gap 1); (d) wrong pad config on
   SDA/SCL (stock uses 0x8B8, open-drain set) — without open-drain/pull-up the bus cannot
   signal. The address itself stays 0x48 throughout.

---

## Corrections to the prior audit (please amend the source docs)

1. `DS03_DAC_DETECT_FINDINGS.md` §1 caveat ("IO27/IO28 levels NOT statically determinable"):
   **resolved** — the levels are HIGH for all four writes (§4.1, residue proofs with
   GNU-objdump verification). The "depend on a caller register" note is correct as far as it
   goes, but the caller registers are themselves determinate (0xC4D8 → r1 = 0x401B8004;
   0x188A0 → r1 = 0; 0xD0B0 → r1 = 10).
2. `DS03_DAC_DETECT_FINDINGS.md` §5 pad guess ("SD_B1_09/10 are the prime candidates for the
   LPI2C3 lines", "AD_B1_11/12 mode 1"): **wrong**. Verified truth is AD_B1_06/07 for LPI2C3
   and SD_B1_04/05 for LPI2C1 (§2). The error came from reading the PAD_CTL address as the
   MUX address. (AD_B1_11/12 remain correct as the GPIO1_IO27/28 *pads* — mode 5 — just not
   as I2C lines.)
3. `DS03_GAIN_GPIO_FINDINGS.md` ("Boot power sequence 0xb040: IO30 LOW, IO27/IO28 LOW … delay,
   IO27 LOW again"): **wrong on the levels** — IO27/IO28 are HIGH at 0xB04E/0xB05E/0xB06A/0xB076
   (§4.1). IO30 LOW is correct.
4. `DS03_DAC_DETECT_FINDINGS.md` §6 checklist item 3 ("IO27 is the most likely DAC reset …
   IO30 the most likely master/power enable"): the reset/enable assignment is still
   UNVERIFIED at the PCB level (U1), but the firmware polarity is now pinned: IO27 and IO28
   are both active-LOW enables (LOW = DAC off, HIGH = DAC on), and IO30 is a separate line
   (most likely the shared ES9603Q AMP_PDB per `DS03_ES9603Q_CONTROL_FINDINGS.md`, LOW in
   most UI paths, HIGH only at 0x1020E during playback).

---

## UNVERIFIED inferences (each with what would settle it)

- **U1 — Which DAC pin IO27 / IO28 drives (CHIP_EN pin 18 vs another enable/reset).**
  Firmware proves both are active-LOW enables (LOW = off, HIGH = on) and that the DAC is
  released by driving them HIGH, but not which physical DAC pin each lands on. Settle by:
  PCB continuity from AD_B1_11 / AD_B1_12 to the ES9039Q2M pins, plus scoping both lines
  during a stock boot (both should rise before the first I2C START; CHIP_EN pin 18 must be
  HIGH at the 0xB08C read).
- **U2 — 0x188A0 delay unit is ms.** Three legs agree (1 ms SysTick from 0x10DC8,
  ms-scale call values, bench facts), but the link from the 1 ms tick to the 0x188A0 timer
  object (armed via 0x17DB8/0x18438) was not fully traced. Settle by: tracing 0x17DB8/0x18438
  to the tick source, or scoping a `delay(100)` call.
- **U3 — Exact scheduler-start site.** The chain ResetHandler → SystemInit → C main 0x2400 →
  init-array 0x29E4 → app entry 0xF9E0 → 0x10D50 → 0xED50 → MainTaskApplication creation is
  verified, but which call starts the scheduler (inside 0x10DC8's tail, or on return into the
  FreeRTOS start) was not traced. Settle by: disassembling 0x10DC8's tail and finding the
  `vTaskStartScheduler` caller. Immaterial to the sequence inside the main task.
- **U4 — SystemInit 0x8E00's full clock tree (exact IPG frequency feeding GPT1).**
  The GPT1 ~1 µs tick conclusion does not depend on it (divide-by-1,000,000 construction),
  but the exact IPG Hz does. Settle by: fully decoding 0x8E00 + 0x10368 + CLOCK_GetFreq(3).
- **U5 — Purpose of the 0xF748 flash scan and the 0x200002F6 flag.** Described as a scan of
  0x1000 words at 0x60020000 with a count stored at 0x200002F4; the flag gates the volume
  defaults at 0xFC56. Settle by: reading the flash sector at 0x60020000 and correlating
  0x200002F6 with the settings area.
- **U6 — Clock-gate IDs 0x11A / 0x1E in board init (0xF104/0xF10C, via 0x3F30).**
  Described only as "clock enables". Settle by: the SDK clock-gate enum for 0x3F30's argument.
- **U7 — Whether the Debug UART Thread can preempt main before detect.** It is created at
  0xFCA8 with priority byte 0x0A vs main's 8, so it could run before 0xFCAC — but it blocks
  on UART RX and issues no I2C traffic without a command. Settle by: a boot UART log / logic
  capture showing no I2C traffic between I2C init and the DAC read.
- **U8 — 0xC520(2) in the 0x9038 branch.** Filter-select helper (reads `table[0x27] & 3`);
  not fully traced. Irrelevant to the 9039 path.
- **U9 — Whether the build's LPI2C3 pads are AD_B1_06/07 (correct) or SD_B1_09/10 (old doc).**
  Settle by: reading the build's pin-mux code, or scoping SDA/SCL on AD_B1_06/07 during the
  build's detect attempt (a START there proves the pads; silence there + activity on
  SD_B1_09/10 proves the old-doc wiring).
- **U10 — The DAC rails and CHIP_EN voltage during the build's detect (bench side).**
  The firmware side is closed; the remaining question is power. Settle by: multimeter/scope
  on AVCC_DAC1 (pin 1), AVCC_DAC2 (pin 8), AVDD (pin 10), VCCA (pin 31) — all 3.3 V — and
  CHIP_EN (pin 18) during the build's detect attempt, stock vs build. Per the datasheet
  power-down order (CHIP_EN off, then AVCC_DAC1/2, then VCCA, then AVDD), the power-up
  order is the reverse; if any rail is down or CHIP_EN is LOW in the build, the DAC cannot ACK.
