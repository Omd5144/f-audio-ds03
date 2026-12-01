# DS03 V2.21 EKF — gain GPIO findings

Source: `~/workspace/user/files/DS03_V2.21_20250612.ekf` (57,496 B) +
`~/workspace/user/files/UpdateTool.exe` (vendor flasher, not run).
Extracted: `~/workspace/ds03-v221-ekf/CORE.BIN` (110,612 B,
SHA256 b618100edf5876a59c8b32d75a04f33337a8a6955ef004364a460433ec27a1e4).

## The EKF container (older EROS-style, NOT the .KH and NOT the .pkf)

- Header: u32 @0x004 = 0x13C (header size), u32 @0x008 = file size,
  u32 @0x01C = 1 (entry count), UTF-16LE name field @0x20 = **"EROS AM1"**.
- One entry: name "[CORE.BIN]" @0x15C, CZip1.00 data @0x16C,
  stored 57,130 B, uncompressed 110,612 B, JAMCRC verified (0xd157ea9a),
  2 trailing zero bytes after the entry.
- CZip1.00 = raw DEFLATE (same wrapper as the .pkf firmware blobs).
- UpdateTool.exe contains the strings `CZip1.00` and `[CORE.BIN]` — it is
  the matching vendor flasher for this EKF format.

## CORE.BIN vs the V9.76E stock firmware

- CORE.BIN is the **same code base** as DS03 V9.76E (the .KH image):
  96.5% byte-identical over the 110,612-byte overlap (3,867 bytes differ,
  177 ranges).
- CORE.BIN loads at address **0x2000** (its string-table pointers are
  +0x2000 from its file offsets) — exactly the V9.76E layout minus the
  0x2000-byte FCFB/IVT prefix. So loaded addresses match V9.76E exactly.
- V9.76E has 4,076 extra bytes at the end (extra data/assets) that V2.21
  lacks. The "EROS AM1" name is in the EKF header only — no "EROS",
  "DS03" or "V2.21" string inside CORE.BIN itself.

## Verdict: SAME as V9.76E — no GPIO for gain

- Gain variable: same byte at RAM **0x200002d5** (0 = low, 1 = normal,
  2 = high). Same 6 references in V2.21: gain-cycle handler 0x10c0a,
  display 0x10a2a, volume offsets 0xb8ce / 0xb90a, save 0x10c20 / 0x10c2e.
- GPIO helper call sites: **byte-identical to V9.76E** (same 18 sites):
  - GPIO1_IO27/28 (0xbf80): 0xb04e, 0xb05e, 0xb06a, 0xb076 (boot power
    sequence), 0xf6a6, 0xf6ae (board init).
  - GPIO1_IO30 (0xc4d8): 0xb048 (boot), 0xf69e (board init), 0xfcbc,
    0xfdd6, 0xfe38, 0xfe66, 0x10138, 0x101dc, 0x1020e, 0x10236 (UI events).
  - GPIO2_IO28/29 (0xaa10): 0xf6b6, 0xf6be (board init only).
- No GPIO helper call site is driven by the gain byte in either version.
  Gain is a digital volume offset in both.

## The one gain-adjacent difference between V2.21 and V9.76E

- V9.76E **added** two volume-scaling functions at 0x1b7d6 and 0x1b7f4
  (they read bits 4-5 of the settings byte — the DAC-filter field — and
  scale the volume). In V2.21 that whole region (0x1b7d6-0x1b83b) is just
  NOP padding (`movs r0, r0`). So V2.21 lacks that DAC-filter volume
  scaling; it is a newer-feature addition in V9.76E, not a gain change.
- Other changed blocks between the versions (for reference, loaded
  addresses): 0x8708-0x8afc (~1 KB code), 0x16d40-0x171ff (~1.5 KB code),
  0x198d8-0x19a62, 0x19f74-0x19f9f, 0x1b940-0x1b9d0, 0x1c86e-0x1cd77
  (data/strings), plus small constant changes at 0x1019a, 0x1308a, 0xe920,
  0xfe2e. Not individually identified — none touch the gain or GPIO paths.
