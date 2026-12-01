# DS03: verifying the "amps via DAC registers + MCLK before probe" analysis

Date: 2026-11-22. Source: `~/workspace/kh-fw/DS03_FIRMWARE.BIN` (stock V9.76E, base 0).
Verified by Capstone disassembly against the forwarded analysis. This REVISES the
earlier `DS03_ES9603Q_CONTROL_FINDINGS.md` guess that GPIO2 IO28/29 were the amp BIAS lines.

## CONFIRMED

### 1. Amp bias is set through DAC registers, not MCU GPIO — 0xC520
Function at 0xC520 takes a mode (r0) and programs DAC regs 0x27 and 0x2D via the
DAC write helper 0xd258, reading/writing a RAM cache at 0x2000032e:
- mode 0: reg 0x27[1:0] = 01, reg 0x2D[0] = 0. (0xc532-0xc5d4)
- mode 1: reg 0x27[1:0] = 01, reg 0x2D[0] = 1. (0xc5e0-0xc682)
- mode 2: reg 0x27[1:0] = 11, reg 0x2D[0] = 1. (0xc684-0xc726)
This matches the forwarded table exactly (low / normal / best performance).
The function only writes a register when its cached value differs, and only updates
the cache when the I2C write succeeds.

### 2. Only caller passes mode 2 (best performance)
Raw BL scan (decoder validated on 0xc564->0xd258): the sole caller is at 0xb59e,
inside the DAC detect/init function 0xb040, immediately after writing reg 0x0E:
`0xb59c: movs r0, #2 ; 0xb59e: bl 0xc520`. So the stock leaves the amps in
best-performance bias. No other caller exists (no direct BL, no 0xC520/0xC521
literal in any table).

### 3. DAC register writes are gated by GPIO1 DR bits — guard 0xf6f8 (NEW)
The DAC write helper 0xd258 calls 0xf6f8(reg) FIRST; if it returns nonzero the
write is silently skipped (returns 0, no I2C traffic). 0xf6f8 reads GPIO1 DR
(0x401B8000):
- reg == 0: returns 0 (proceed) only if IO27 (bit 27) is HIGH; returns 1 if LOW.
- reg != 0: returns 0 (proceed) only if IO28 (bit 28) is HIGH; returns 1 if LOW.
So IO28 HIGH is required for all normal register writes, IO27 HIGH for reg-0 writes.
0xf6f8 has exactly ONE caller (0xd264, inside 0xd258).

### 4. The guard does NOT gate the probe read
The DAC read helper 0xd238 goes straight to the I2C read (0xe5e0) with NO call
to 0xf6f8. So the GPIO guard explains why DAC WRITES can silently fail, but it
does NOT explain a silent probe (NAK on read). Omar's sweep got NAK on reads,
so the guard is not the cause of the silent DAC.

### 5. A 48 kHz clock setup runs BEFORE the DAC probe
Main flow (0xfc80): `bl 0xf100` (board init) -> `movw r0,#0xbb80` (48000) ->
`bl 0xaaa0` (clock/rate computation from 48000) -> `bl 0xd6c0` (applies it,
builds peripheral config structs, calls 0x5668) -> `bl 0xf0e0` (I2C init) ->
`bl 0x10c90` (stub, bx lr) -> `bl 0x55b8` -> `bl 0xb040` (DAC detect).
So the stock does run a clock/rate setup for 48 kHz before probing.

### 6. No SAI driver
No reference to SAI1 base 0x402C0000 anywhere (the one 0x402c low-half hit pairs
with movt 0x4018 -> 0x4018402C, not SAI1). Audio is FlexIO2 + DMA, per the
earlier DS03 DAC pins report (FlexIO2 B0_12 LRCLK, B0_13 MCLK, B1_01 DATA,
B1_02 BCLK).

## NOT CONFIRMED / NOT FOUND

### A. Reg 0x2A = 0x60 (amp enable)
A write to reg 0x2A exists at 0xb3b0 (`movs r0,#0x2a; bl 0xd258`), but the value
comes from the RAM cache (0x2000032e + 0x2A); the cache's initial value for
reg 0x2A was not traced to a flash table, so 0x60 is NOT directly confirmed.

### B. MCLK on GPIO_B0_13 (SAI1_MCLK ALT3) + IOMUXC_GPR direction — NOT FOUND
- No mode-3 (ALT3) mux in board init 0xf100 (modes seen: 2, 4, 5 only).
- No write to the AD_B0_13 MUX register found (0x401F80DC under the assumed
  IOMUXC layout; layout itself not independently verified).
- No IOMUXC_GPR access found at all (no movt 0x400a anywhere; the 0xC004
  low-half hits pair with movt 0x401b -> GPIO2 GDIR 0x401BC004, not GPR).
So the specific B0_13 ALT3 + GPR mechanism is NOT proven from the disassembly.
The clock-setup-before-probe (item 5) is real, and the earlier DAC-pins report
says FlexIO2 is fully configured + FLEXEN set BEFORE any I2C, which is
consistent with MCLK running before the probe — but the B0_13/GPR detail is
unproven. Treat MCLK as the best hypothesis to test, not a proven fact.

### C. ES9039Q2M register bit layout
The forwarded message itself flags this: reg 0x2A bit 6 = HPSDb and regs
0x27/0x28 = FSYNC come from the C2M datasheet; the ES9038Q2M register map was
not readable, so the exact bit layout for the ES9039Q2M is unconfirmed.

## What this changes
- WITHDRAWN: the earlier inference that GPIO2 IO28/29 are the amp BIAS lines
  (DS03_ES9603Q_CONTROL_FINDINGS.md). The amp bias is set via DAC regs
  0x27/0x2D, and the only caller uses mode 2 (best performance). GPIO2 IO28/29
  are set as outputs at boot and never changed; what they physically drive is
  still unknown (only PCB continuity settles it).
- NEW: DAC register writes silently fail unless IO28 is HIGH (IO27 HIGH for
  reg 0). Any build that writes DAC registers must hold IO28 HIGH first, or
  the writes vanish with no error.
- The silent probe is NOT explained by the GPIO guard (read path has no guard).
  The MCLK-before-probe hypothesis remains the best lead for why the DAC is
  silent on the bus.

## The forwarded task brief (MCLK test builds)
Not built yet. The brief is a pasted task, so per the standing rule it is an
audit, not a command — awaiting Omar's explicit go. The plan itself (MCLK on
B0_13 at 24.576 MHz first, re-run the 16-combo sweep with MCLK on/off, log
ACK/NAK, stop at chip ID, do not write registers, do not flash) is sound and
matches the verified facts, except the B0_13 ALT3 + GPR mechanism is the
unproven part — the build should treat the MCLK output as the thing under test.
