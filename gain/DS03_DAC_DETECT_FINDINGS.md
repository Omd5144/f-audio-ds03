# How the DS03 stock firmware finds the DAC (V9.76E, verified by disassembly)

Source: `~/workspace/kh-fw/DS03_FIRMWARE.BIN` (the stock V9.76E image).
All addresses are file offsets = loaded addresses (base 0).

## The short version

The DAC is on **LPI2C3, 100 kHz, slave 0x48 (7-bit) / 0x90 (8-bit write)**.
The firmware does a GPIO power/reset sequence, waits 100 ms, then reads
**register 64 (0x40)**. If that doesn't identify the DAC, it reads
**register 0xE1 (225)** — and the **ES9039Q2M is identified by reg 0xE1
== 0x50 or 0x52** (reg 64 alone does NOT identify it).
If the I2C read fails, it prints `audio codec i2c read error!` and skips
the DAC entirely.

## 1. The detect function (0xb040) — power/reset sequence, then I2C

```
0xb040  push {r7, lr}; sub sp, #0x98
0xb044  [sp+0x2c] = 1
0xb048  bl 0xc4d8            ; GPIO1_IO30(1) -> IO30 LOW (inverted: 1->LOW)
0xb04c  r0 = 1
0xb04e  bl 0xbf80            ; GPIO1 pair(sel=1 -> IO28, level=r1) -> IO28 HIGH
                             ; (r1 = 0x401B8004 left by 0xc4d8; low byte 0x04, bit0=0)
0xb052  [sp+0x30] = 10
0xb056  bl 0x188a0           ; delay(10)
0xb05a  [sp+0x34] = 0
0xb05e  bl 0xbf80            ; GPIO1 pair(sel=0 -> IO27, level=r1 after delay)
0xb062  delay(2)
0xb068  r0 = 1
0xb06a  bl 0xbf80            ; GPIO1 pair(sel=1 -> IO28, level=r1 after delay)
0xb06e  r0 = 10
0xb070  bl 0xd0b0            ; wait-for-systick(10)
0xb074  r0 = 0
0xb076  bl 0xbf80            ; GPIO1 pair(sel=0 -> IO27, level=r1)
0xb07a  delay(100)           ; <-- the 100 ms settle
0xb080  clear read buffer [sp+0x96] = 0
0xb086  r0 = 0x40 (register 64)
0xb088  r1 = &buffer
0xb08c  bl 0xd238            ; I2C read register 0x40 into buffer
0xb090  cbz r0 -> 0xb0a8     ; if return == 0 (success), use the value
0xb094  print "audio codec i2c read error!" (string at 0x1c0fb)
0xb0a0  [sp+0x97] = 0        ; flag: detect failed
0xb0a6  b 0xb5ae              ; skip DAC identification entirely
```

CAVEAT (honest): the IO27/IO28 *levels* inside this sequence are NOT
statically determinable — they come from r1, which is whatever the
previous callee (delay / 0xd0b0) left in that register (the delay
function clobbers r1 with systick state). Only the IO28 level at 0xb04e
is pinned (HIGH, because 0xc4d8 leaves r1 = 0x401B8004). The recovery
header's note says the same: the IO27/IO28 levels "depend on a caller
register". Do NOT treat a guessed level as fact. What IS certain is the
order (IO30 first, then IO28, IO27, IO28, IO27), the delays (10, 2,
~10, 100 ms), and that the I2C read happens only after the 100 ms.

## 2. The I2C read path

- `0xd238` (read reg, 1 byte): calls `0xe5e0` with r0 = 3 (bus index),
  r1 = **0x90** (slave address, 8-bit write = 7-bit **0x48**), r2 = register,
  r3 = buffer.
- `0xe5e0` builds a transfer struct: [sp+4] = 0xCC, [sp+8] = 0x90,
  [sp+0xc] = register, [sp+0x10] = buffer, [sp+0x14] = 1 (length),
  gets the handle via `0xe318(3)`, then calls the FreeRTOS transfer
  `0x179b8`.
- `0xe318(index)`: index 1 -> handle *(0x20000304); index 3 -> handle
  *(0x20000308) (the DAC); index 2/4/5/6 -> NULL.
- I2C init (function at 0xf0e0, called from board init): index 3 (DAC)
  is created at **100,000 Hz**; index 1 (the other I2C device, almost
  certainly the OLED) at **400,000 Hz**.
- Index 3 = **LPI2C3** (base 0x403F8000): the LPI2C init wrappers are
  0x71c8 = LPI2C1/idx1, 0x71f0 = LPI2C2/idx2, 0x7208 = LPI2C3/idx3,
  0x7240 = LPI2C4/idx4.

## 3. The DAC identification (0xb0a8 onwards)

Register 64 value is masked with 0xFC and compared (in [sp+0x28]):

| reg64 & 0xFC | DAC | stored ID |
|---|---|---|
| 0x40 | ESS9018Q2C | 0x9018 |
| 0x70 | ESS9038Q2M | 0x9038 |
| 0xA8 | ES9038PRO | (prints only) |
| 0xC0 | ESS9118EC | 0x9118 |
| 0xD0 / 0xD4 | ES9218P | 0x9218 |
| (reg64 & 0x1C) == 4 | ESS9028Q2M | 0x9028 |

If NONE of those match (DAC ID at 0x200002dc is still 0), it reads
**register 0xE1 (225)** and compares:

| reg 0xE1 | DAC | stored ID |
|---|---|---|
| 0x50 or 0x52 | **ESS9039Q2M** | 0x9039 |
| 0x63 | ESS9039PRO | 0x90391 |

So the ES9039Q2M in the DS03 is found by reg 0xE1 == 0x50/0x52.
The debug print is `ESS reg 64 = 0x%X` (string at 0x1c1a6).

After identification it writes the per-DAC register table (function
0xd258, one byte per 5 ms from a table at 0x2000032e).

## 4. The five control GPIOs (verified helpers)

| pin | pad | helper | polarity |
|---|---|---|---|
| GPIO1_IO27 | AD_B1_11 | 0xbf80 sel=0 | INVERTED: level 1 -> LOW, 0 -> HIGH |
| GPIO1_IO28 | AD_B1_12 | 0xbf80 sel!=0 | INVERTED: level 1 -> LOW, 0 -> HIGH |
| GPIO1_IO30 | AD_B1_14 | 0xc4d8 | INVERTED: level 1 -> LOW, 0 -> HIGH |
| GPIO2_IO28 | B1_12 | 0xaa10 sel=0 | STRAIGHT: level 1 -> HIGH, 0 -> LOW |
| GPIO2_IO29 | B1_13 | 0xaa10 sel!=0 | STRAIGHT: level 1 -> HIGH, 0 -> LOW |

Board init (real function at 0xf100, NOT 0xf010) sets A = [sp+0xd8] = 1
and B = [sp+0xdc] = 0, then at 0xf69c-0xf6be drives:
IO30 <- A=1 -> LOW; IO27 <- A=1 -> LOW; IO28 <- A=1 -> LOW;
GPIO2_IO28 <- B=0 -> LOW; GPIO2_IO29 <- B=0 -> LOW.
**So the stock firmware drives ALL FIVE outputs LOW at board init.**
(This contradicts the recovery header's "GPIO2 boot HIGH" — the stock
disassembly above is the authority; the header claim is not reproduced
here and should be treated as unproven.)

## 5. Pin mux (board init 0xf100, 21 SetPinMux calls)

- SD_B1_09 mode 2 (daisy 0x401F84CC), SD_B1_10 mode 2 (daisy 0x401F84D0)
- AD_B1_11 (IO27) mode 1, daisy 0x401F84E0 (GPIO1_IO27 select), daisy val 2
- AD_B1_12 (IO28) mode 1, daisy 0x401F84DC (GPIO1_IO28 select), daisy val 2
- B1_01, B1_02, B1_06, B1_07 mode 4 (no daisy)
- AD_B0_06/07/08/14/15, AD_B1_06, SD_B0_00/01/02, B0_00/01/03, B1_08
  mode 5 (no daisy) — the GPIO batch

NOT pinned from static analysis: the exact physical pads for LPI2C3
SCL/SDA. The two mode-2 pins (SD_B1_09/10) are the only ones with a
peripheral ALT + daisy input besides IO27/IO28, so they are the prime
candidates for the LPI2C3 lines — but the ALT table for those pads was
not verified against the RT1052 datasheet here, so confirm by
continuity from the ES9039Q2M SCL/SDA pins (or by scoping for the
100 kHz traffic at boot) rather than trusting the guess.

## 6. Why "can't find DAC on bus" — the bench checklist

1. **Wrong bus.** The OLED is LPI2C1 (400 kHz); the DAC is LPI2C3
   (100 kHz). If you are scanning the OLED bus you will never see the DAC.
2. **Wrong address.** Stock uses 0x48 (7-bit). If the DAC's ADDR strap
   is high it answers at 0x49. Scan 0x48 AND 0x49 (and the full range).
3. **DAC held in reset.** The DAC does not answer I2C while its RESET
   is asserted. The stock sequence drives IO30 LOW first, toggles
   IO27/IO28, then waits 100 ms before the read. If you hold the wrong
   GPIO low (or leave the real reset line low) the bus stays silent.
   IO27 is the most likely DAC reset (matches the M20 precedent), IO30
   the most likely master/power enable — but confirm by watching which
   line the stock firmware releases just before the I2C read.
4. **No 100 ms settle.** The read happens only after the 100 ms delay.
   Reading immediately after releasing reset can fail.
5. **Register, not just scan.** Even with the device ACKing, the 9039Q2M
   is only *identified* by reg 0xE1 == 0x50/0x52. A plain bus scan
   proves the device is there; reg 0xE1 proves it is the 9039Q2M.
6. **Power.** The DAC needs its supplies up before it answers. The
   stock sequence powers/enables first (IO30) and only then talks I2C.
