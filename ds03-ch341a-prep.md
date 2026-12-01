# DS03 + CH341A — prep note (research stage, 2026-11-21 15:19 IST)

## Status as of now
- CH341A + NeoProgrammer now WORK: programmer reads other chips (Omar, 2026-11-21 ~15:18 IST, source:180 in this run's conversation). Driver/USB is no longer the suspect.
- DS03 flash still NOT detected in-circuit: the RT1052 boots and fights the programmer for the FlexSPI bus.
- I2C-short idea: already answered NO in main chat 2026-11-21 09:49:31 UTC (message `assistant-msg-a51f974e-a002-46fb-86c1-1c1a79cf1b25`) — RT1052 boots from SPI flash, I2C has nothing to do with boot; shorting SDA/SCL only risks the OLED/DAC drivers. Do not repeat this to Omar.
- Pending on Omar: (1) Volume Down → SDP retry, exactly: hold Vol Down BEFORE any power, keep holding while plugging USB in, hold 2–3 s after; check Device Manager for VID 1FC9 / PID 0x0130. (2) Photo of the DS03 back, to hunt for real reset / BOOT_MODE test points. (3) If SDP fails, desolder flash and read in the ZIF socket — the sure way.
- MEMORY.md (updated 2026-11-21) records the same: "Vol Down → SDP retry pending; desolder-and-read-in-ZIF is the fallback."

## Verified: RT1052 BOOT_MODE encoding
Checked 2026-11-21 via web search (NXP MIMXRT1050 EVKB Hardware User's Guide Rev. 1, 11/2020; RT1052 reference schematics):
- BOOT_MODE[1:0] = `00` Boot from Fuses
- BOOT_MODE[1:0] = `01` Serial Downloader
- BOOT_MODE[1:0] = `10` Internal Boot (default)
- BOOT_MODE[1:0] = `11` Reserved
- So hardware SDP = MODE1 low, MODE0 high, sampled at power-on reset. This is the hardware alternative if the Volume Down button path (GPIO1_IO02 → ROM SDP) does not work on his board — but only if BOOT_MODE test points / pull resistors are identifiable on the DS03 back photo. Do NOT guess their location.
- POR_B is the chip's reset input (EVKB has a POR Reset button; reference schematics show POR_B in the reset system). Holding POR_B low holds the chip in reset. Whether POR_B is exposed on the DS03 back is UNKNOWN — do not claim a pad until the photo shows one.

## Already known, do not re-derive
- SWDIO = G14, SWDCLK = E14 (MAPBGA-196, column-14 edge); USB_OTG1_DP = L8, DM = M8 — SWD is NOT near USB. The two back pins near USB are suspected USB D+/D- test points, not SWD (5 failed OpenOCD attempts, 2026-11-20).
- DS03: one ES9039Q2M + dual ES9603Q amps, no battery, USB-powered only. Flash chip part number is UNKNOWN — read it off the chip marking / JEDEC ID in the photo; do not assume a W25Q part.
- In-circuit clipping rule already given: board powered from its own USB, do NOT connect the programmer's 3.3V (no double-feeding the rail).

## What remains unknown
- Whether the Volume Down SDP sequence enumerates on his unit (he has not reported back yet).
- Whether any BOOT_MODE / POR_B / ONOFF test point exists on the DS03 back.
- The flash chip's exact part number and pin 1 orientation on his board.
