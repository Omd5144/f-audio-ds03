# Worker H — Function 0xC520: instruction-level audit (stock DS03 V9.76E)

**Source:** `~/workspace/kh-fw/DS03_FIRMWARE.BIN` (stock V9.76E, 122,880 B, load base 0; file offset = address).
**Method:** read-only disassembly. **Tool note:** `~/workspace/ds03-gain/dis_ds03.txt` is NOT a disassembly — it is 139 bytes containing only an `arm-none-eabi-objdump: No such file or directory` error line, so nothing could be read from it. All disassembly below is fresh, done with Capstone 5.0.7 (Thumb-2) via `~/workspace/f-audio-pkf/analysis/venv/bin/python` (script `/tmp/capdis.py`, plus whole-image `BL`-target census with `skipdata`). `arm-none-eabi-objdump` is not installed on this VM. No firmware was written, modified, built or flashed; no DAC register was written.
**Register map authority:** ES9039Q2M datasheet v0.1.3 as given in the task brief (NOT C2M, NOT ES9028/ES9038):
- 0x25 GPIO1/2 config, 0x26 GPIO3/4, 0x27 GPIO5/6, 0x28 GPIO7/8 — 4 bits per pin.
- 0x29 GPIO output enable (bit 7 = GPIO8 … bit 0 = GPIO1). 0x2A input enable, 0x2B wake enable, 0x2C invert.
- **0x2D GPIO read, READ ONLY.** 0x2E / 0x2F GPIO output logic.
- GPIO config values: 0 = analog shutdown, 1 = output 0, 2 = output 1, 3 = clock output, 4 = interrupt, 5 = mute all input, 6 = system mode input, 7 = lock status, 9–11 = PWM1–3, 12 = minimum volume, 13 = automute status, 14 = soft ramp done.

## Verdict (one paragraph)

**0xC520 is a 9038-only GPIO-pin-function helper that can never run on the DS03's ES9039Q2M.** Its sole caller in the whole image is at `0xB59E`, inside the `ID == 0x9038` block of DAC detect/init `0xB040`, called once at boot with argument 2. On a DS03 the DAC identifies as `0x9039` (reg 0xE1 = 0x50/0x52), so the `0xB570` gate (`cmp ID, 0x9038; bne 0xB5A4`) skips the block and 0xC520 never executes — not at boot, not on stream start, not on any volume/gain/UI path (full-image `BL` census finds exactly one call site). What it does, when it does run (only on a 9038 board): it takes a mode byte and, using the RAM register cache at `0x2000032E` as its read source, writes **DAC reg 0x27** (GPIO5/6 config — low 2 bits to `01` for modes 0/1, to `11` for any other mode value) and **DAC reg 0x2D** (bit 0 to 0 for mode 0, to 1 otherwise) via the real I2C write helper `0xD258` — the 0x2D write issued **twice** in a row per call — updating the cache only if the write helper returns 0. The old "writes regs 0x27 and 0x2D for amp bias" claim gets the register numbers and bit targets right but the meaning wrong on every count that matters: under the v0.1.3 map 0x27 is a GPIO pin-function config (not an amp-bias register), **0x2D is a READ-ONLY GPIO input readback, so writing it has no defined effect**, and no DAC register bit can set the bias of the ES9603Q amps, which are a separate chip with no I2C. There is no cache/register addressing confusion in 0xC520 itself — it reads the RAM cache, writes the real DAC register through 0xD258, then writes the cache back — but the 0x2D "write" it performs is a write to a read-only register.

## 1. Function 0xC520, instruction by instruction (VERIFIED)

Span: `0xC520–0xC72A` inclusive (`push {r7, lr}` / `sub sp, #0x18` … `add sp, #0x18` / `pop {r7, pc}` at `0xC728`). Next function starts at `0xC730` (padding `movs r0, r0` at `0xC72C–0xC72E`). One argument, in `r0`, stored as a byte at `[sp, #0x17]` and re-loaded for each dispatch compare. Dispatch is **not** a 3-way switch: `arg == 0` → mode-0 block, `arg == 1` → mode-1 block, **any other value** → the else block (so arg 2, 3, 4… all take the same path; the old "mode 2" is the catch-all else branch).

Full listing (Capstone Thumb-2; `bl` targets resolved):

```
0000c520: 80b5         push     {r7, lr}
0000c522: 86b0         sub      sp, #0x18
0000c524: 8df81700     strb.w   r0, [sp, #0x17]        ; save mode byte
0000c528: 9df81700     ldrb.w   r0, [sp, #0x17]
0000c52c: 0028         cmp      r0, #0
0000c52e: 52d1         bne      #0xc5d6                ; !=0 -> test for 1
0000c530: ffe7         b        #0xc532                ; ==0 -> MODE 0 block
; ---- MODE 0 (arg == 0), 0xC532-0xC5D4 ----
0000c532: 40f22e30     movw     r0, #0x32e
0000c536: c2f20000     movt     r0, #0x2000            ; r0 = 0x2000032E (cache base)
0000c53a: 90f82700     ldrb.w   r0, [r0, #0x27]         ; r0 = cache[0x27]
0000c53e: 00f00300     and      r0, r0, #3
0000c542: 0128         cmp      r0, #1
0000c544: 1cd0         beq      #0xc580                ; low bits already 01 -> skip 0x27 write
0000c546: ffe7         b        #0xc548
0000c548: 40f22e30     movw     r0, #0x32e
0000c54c: c2f20000     movt     r0, #0x2000
0000c550: 90f82700     ldrb.w   r0, [r0, #0x27]
0000c554: 00f0fc00     and      r0, r0, #0xfc
0000c558: 0130         adds     r0, #1                 ; new = (cache & 0xFC) | 0x01
0000c55a: 8df81600     strb.w   r0, [sp, #0x16]
0000c55e: 9df81610     ldrb.w   r1, [sp, #0x16]         ; r1 = new value
0000c562: 2720         movs     r0, #0x27              ; r0 = DAC reg 0x27
0000c564: 00f078fe     bl       #0xd258                ; DAC WRITE reg 0x27 = new
0000c568: 48b9         cbnz     r0, #0xc57e             ; write failed -> skip cache update
0000c56a: ffe7         b        #0xc56c
0000c56c: 9df81600     ldrb.w   r0, [sp, #0x16]
0000c570: 40f22e31     movw     r1, #0x32e
0000c574: c2f20001     movt     r1, #0x2000
0000c578: 81f82700     strb.w   r0, [r1, #0x27]         ; cache[0x27] = new (on success only)
0000c57c: ffe7         b        #0xc57e
0000c57e: ffe7         b        #0xc580
0000c580: 40f22e30     movw     r0, #0x32e
0000c584: c2f20000     movt     r0, #0x2000
0000c588: 90f82d00     ldrb.w   r0, [r0, #0x2d]         ; r0 = cache[0x2D]
0000c58c: c007         lsls     r0, r0, #0x1f          ; bit0 -> bit31 (r0==0 iff bit0==0)
0000c58e: 08b3         cbz      r0, #0xc5d4            ; bit0 already 0 -> skip 0x2D write
0000c590: ffe7         b        #0xc592
0000c592: 40f22e30     movw     r0, #0x32e
0000c596: c2f20000     movt     r0, #0x2000
0000c59a: 90f82d00     ldrb.w   r0, [r0, #0x2d]
0000c59e: 00f0fe00     and      r0, r0, #0xfe          ; new = cache & 0xFE (bit0 -> 0)
0000c5a2: 8df81500     strb.w   r0, [sp, #0x15]
0000c5a6: 9df81510     ldrb.w   r1, [sp, #0x15]
0000c5aa: 2d20         movs     r0, #0x2d              ; r0 = DAC reg 0x2D
0000c5ac: 0390         str      r0, [sp, #0xc]         ; stash reg no.
0000c5ae: 00f053fe     bl       #0xd258                ; DAC WRITE reg 0x2D = new (1st time; return IGNORED)
0000c5b2: 0398         ldr      r0, [sp, #0xc]         ; r0 = 0x2D again
0000c5b4: 9df81510     ldrb.w   r1, [sp, #0x15]         ; r1 = new again
0000c5b8: 00f04efe     bl       #0xd258                ; DAC WRITE reg 0x2D = new (2nd time, identical)
0000c5bc: 48b9         cbnz     r0, #0xc5d2             ; 2nd write failed -> skip cache update
0000c5be: ffe7         b        #0xc5c0
0000c5c0: 9df81500     ldrb.w   r0, [sp, #0x15]
0000c5c4: 40f22e31     movw     r1, #0x32e
0000c5c8: c2f20001     movt     r1, #0x2000
0000c5cc: 81f82d00     strb.w   r0, [r1, #0x2d]         ; cache[0x2D] = new (on success only)
0000c5d0: ffe7         b        #0xc5d2
0000c5d2: ffe7         b        #0xc5d4
0000c5d4: a8e0         b        #0xc728                ; -> epilogue
; ---- dispatch, 2nd test ----
0000c5d6: 9df81700     ldrb.w   r0, [sp, #0x17]
0000c5da: 0128         cmp      r0, #1
0000c5dc: 52d1         bne      #0xc684                ; !=1 -> ELSE block
0000c5de: ffe7         b        #0xc5e0                ; ==1 -> MODE 1 block
; ---- MODE 1 (arg == 1), 0xC5E0-0xC682 ----
0000c5e0: 40f22e30     movw     r0, #0x32e
0000c5e4: c2f20000     movt     r0, #0x2000
0000c5e8: 90f82700     ldrb.w   r0, [r0, #0x27]         ; cache[0x27]
0000c5ec: 00f00300     and      r0, r0, #3
0000c5f0: 0128         cmp      r0, #1
0000c5f2: 1cd0         beq      #0xc62e                ; low bits already 01 -> skip
0000c5f4: ffe7         b        #0xc5f6
0000c5f6: 40f22e30     movw     r0, #0x32e
0000c5fa: c2f20000     movt     r0, #0x2000
0000c5fe: 90f82700     ldrb.w   r0, [r0, #0x27]
0000c602: 00f0fc00     and      r0, r0, #0xfc
0000c606: 0130         adds     r0, #1                 ; new = (cache & 0xFC) | 0x01
0000c608: 8df81400     strb.w   r0, [sp, #0x14]
0000c60c: 9df81410     ldrb.w   r1, [sp, #0x14]
0000c610: 2720         movs     r0, #0x27
0000c612: 00f021fe     bl       #0xd258                ; DAC WRITE reg 0x27 = new
0000c616: 48b9         cbnz     r0, #0xc62c             ; failed -> skip cache update
0000c618: ffe7         b        #0xc61a
0000c61a: 9df81400     ldrb.w   r0, [sp, #0x14]
0000c61e: 40f22e31     movw     r1, #0x32e
0000c622: c2f20001     movt     r1, #0x2000
0000c626: 81f82700     strb.w   r0, [r1, #0x27]         ; cache[0x27] = new
0000c62a: ffe7         b        #0xc62c
0000c62c: ffe7         b        #0xc62e
0000c62e: 40f22e30     movw     r0, #0x32e
0000c632: c2f20000     movt     r0, #0x2000
0000c636: 90f82d00     ldrb.w   r0, [r0, #0x2d]         ; cache[0x2D]
0000c63a: c007         lsls     r0, r0, #0x1f          ; bit0 -> bit31
0000c63c: 08bb         cbnz     r0, #0xc682            ; bit0 already 1 -> skip 0x2D write
0000c63e: ffe7         b        #0xc640
0000c640: 40f22e30     movw     r0, #0x32e
0000c644: c2f20000     movt     r0, #0x2000
0000c648: 90f82d00     ldrb.w   r0, [r0, #0x2d]
0000c64c: 40f00100     orr      r0, r0, #1              ; new = cache | 0x01 (bit0 -> 1)
0000c650: 8df81300     strb.w   r0, [sp, #0x13]
0000c654: 9df81310     ldrb.w   r1, [sp, #0x13]
0000c658: 2d20         movs     r0, #0x2d
0000c65a: 0290         str      r0, [sp, #8]
0000c65c: 00f0fcfd     bl       #0xd258                ; DAC WRITE reg 0x2D = new (1st; return IGNORED)
0000c660: 0298         ldr      r0, [sp, #8]
0000c662: 9df81310     ldrb.w   r1, [sp, #0x13]
0000c666: 00f0f7fd     bl       #0xd258                ; DAC WRITE reg 0x2D = new (2nd, identical)
0000c66a: 48b9         cbnz     r0, #0xc680             ; 2nd write failed -> skip cache update
0000c66c: ffe7         b        #0xc66e
0000c66e: 9df81300     ldrb.w   r0, [sp, #0x13]
0000c672: 40f22e31     movw     r1, #0x32e
0000c676: c2f20001     movt     r1, #0x2000
0000c67a: 81f82d00     strb.w   r0, [r1, #0x2d]         ; cache[0x2D] = new
0000c67e: ffe7         b        #0xc680
0000c680: ffe7         b        #0xc682
0000c682: 50e0         b        #0xc726                ; -> epilogue
; ---- ELSE (arg != 0 and != 1; the actual call passes 2), 0xC684-0xC726 ----
0000c684: 40f22e30     movw     r0, #0x32e
0000c688: c2f20000     movt     r0, #0x2000
0000c68c: 90f82700     ldrb.w   r0, [r0, #0x27]         ; cache[0x27]
0000c690: 00f00300     and      r0, r0, #3
0000c694: 0328         cmp      r0, #3
0000c696: 1bd0         beq      #0xc6d0                ; low bits already 11 -> skip
0000c698: ffe7         b        #0xc69a
0000c69a: 40f22e30     movw     r0, #0x32e
0000c69e: c2f20000     movt     r0, #0x2000
0000c6a2: 90f82700     ldrb.w   r0, [r0, #0x27]
0000c6a6: 40f00300     orr      r0, r0, #3              ; new = cache | 0x03 (low bits -> 11)
0000c6aa: 8df81200     strb.w   r0, [sp, #0x12]
0000c6ae: 9df81210     ldrb.w   r1, [sp, #0x12]
0000c6b2: 2720         movs     r0, #0x27
0000c6b4: 00f0d0fd     bl       #0xd258                ; DAC WRITE reg 0x27 = new
0000c6b8: 48b9         cbnz     r0, #0xc6ce             ; failed -> skip cache update
0000c6ba: ffe7         b        #0xc6bc
0000c6bc: 9df81200     ldrb.w   r0, [sp, #0x12]
0000c6c0: 40f22e31     movw     r1, #0x32e
0000c6c4: c2f20001     movt     r1, #0x2000
0000c6c8: 81f82700     strb.w   r0, [r1, #0x27]         ; cache[0x27] = new
0000c6cc: ffe7         b        #0xc6ce
0000c6ce: ffe7         b        #0xc6d0
0000c6d0: 40f22e30     movw     r0, #0x32e
0000c6d4: c2f20000     movt     r0, #0x2000
0000c6d8: 90f82d00     ldrb.w   r0, [r0, #0x2d]         ; cache[0x2D]
0000c6dc: c007         lsls     r0, r0, #0x1f
0000c6de: 08bb         cbnz     r0, #0xc724            ; bit0 already 1 -> skip
0000c6e0: ffe7         b        #0xc6e2
0000c6e2: 40f22e30     movw     r0, #0x32e
0000c6e6: c2f20000     movt     r0, #0x2000
0000c6ea: 90f82d00     ldrb.w   r0, [r0, #0x2d]
0000c6ee: 40f00100     orr      r0, r0, #1              ; new = cache | 0x01
0000c6f2: 8df81100     strb.w   r0, [sp, #0x11]
0000c6f6: 9df81110     ldrb.w   r1, [sp, #0x11]
0000c6fa: 2d20         movs     r0, #0x2d
0000c6fc: 0190         str      r0, [sp, #4]
0000c6fe: 00f0abfd     bl       #0xd258                ; DAC WRITE reg 0x2D = new (1st; return IGNORED)
0000c702: 0198         ldr      r0, [sp, #4]
0000c704: 9df81110     ldrb.w   r1, [sp, #0x11]
0000c708: 00f0a6fd     bl       #0xd258                ; DAC WRITE reg 0x2D = new (2nd, identical)
0000c70c: 48b9         cbnz     r0, #0xc722             ; 2nd write failed -> skip cache update
0000c70e: ffe7         b        #0xc710
0000c710: 9df81100     ldrb.w   r0, [sp, #0x11]
0000c714: 40f22e31     movw     r1, #0x32e
0000c718: c2f20001     movt     r1, #0x2000
0000c71c: 81f82d00     strb.w   r0, [r1, #0x2d]         ; cache[0x2D] = new
0000c720: ffe7         b        #0xc722
0000c722: ffe7         b        #0xc724
0000c724: ffe7         b        #0xc726
0000c726: ffe7         b        #0xc728
; ---- epilogue ----
0000c728: 06b0         add      sp, #0x18
0000c72a: 80bd         pop      {r7, pc}
```

Behavioural summary of the walk (VERIFIED):
- **Only two DAC registers are ever touched: 0x27 and 0x2D, both via `0xD258` (write). No `0xD238` (read) call exists anywhere in 0xC520.** The only "reads" are RAM-cache loads: `cache[0x27]` at `0x2000032E + 0x27 = 0x20000355` and `cache[0x2D]` at `0x2000035B`.
- **Change-only writes:** each register is written only if its cached value differs from the target in the bits the function owns (0x27: low 2 bits; 0x2D: bit 0). All other bits are preserved from the cache (`& 0xFC | target`, `| 0x03`, `& 0xFE`, `| 0x01`).
- **0x27 is written once per call; 0x2D is written TWICE per call** (two consecutive identical `bl 0xD258` with the same `(0x2D, new)` arguments: mode 0 at `0xC5AE` + `0xC5B8`, mode 1 at `0xC65C` + `0xC666`, else at `0xC6FE` + `0xC708`). The first call's return value is discarded (no test after it); only the second call's return decides the cache update. Why it is doubled is not visible in the disassembly (UNVERIFIED — looks like a duplicated statement / compiler artifact in the original source; no comment or second purpose is present).
- **Cache update rule:** after each write, `cbnz r0, skip` — the cache byte is updated only if `0xD258` returned 0. Return convention 0 = success is VERIFIED by usage on the read side (`0xB090`: `cbz r0, 0xB0A8` treats 0 as a successful reg-0x40 read in detect); the internal mechanism (the I2C worker overwriting the `0xCC` sentinel word in the transfer struct) is INFERRED, not traced to the worker task.
- **Latent gate flaw (VERIFIED logic, latent at the real call site):** `0xD258` returns 0 without any bus traffic when the `0xF6F8` gate blocks the write (see §3). 0xC520 therefore treats a gate-blocked write as a success and updates the cache as if the value had landed. At the real call site (`0xB59E`, inside detect, IO28 HIGH) the gate passes, so this does not bite there — but any reuse of 0xC520 while IO28 is LOW would silently desync cache from chip.

## 2. Table — every DAC register access in 0xC520

| Mode (arg) | DAC reg | Value written | Read / Write | Helper | BL site(s) | Cache effect |
|---|---|---|---|---|---|---|
| 0 | 0x27 | `(cache[0x27] & 0xFC) \| 0x01` — low 2 bits → `01`, bits 7:2 preserved | WRITE | `0xD258` | `0xC564` (once) | `cache[0x27]` updated iff write returns 0; skipped entirely if low bits already `01` |
| 0 | 0x2D | `(cache[0x2D] & 0xFE)` — bit 0 → 0, bits 7:1 preserved | WRITE (×2, identical) | `0xD258` | `0xC5AE` + `0xC5B8` | `cache[0x2D]` updated iff 2nd write returns 0; skipped entirely if bit 0 already 0 |
| 1 | 0x27 | `(cache[0x27] & 0xFC) \| 0x01` — same as mode 0 | WRITE | `0xD258` | `0xC612` (once) | as mode 0 |
| 1 | 0x2D | `(cache[0x2D] \| 0x01)` — bit 0 → 1, bits 7:1 preserved | WRITE (×2, identical) | `0xD258` | `0xC65C` + `0xC666` | `cache[0x2D]` updated iff 2nd write returns 0; skipped entirely if bit 0 already 1 |
| ≠0, ≠1 (actual call: 2) | 0x27 | `(cache[0x27] \| 0x03)` — low 2 bits → `11`, bits 7:2 preserved | WRITE | `0xD258` | `0xC6B4` (once) | `cache[0x27]` updated iff write returns 0; skipped entirely if low bits already `11` |
| ≠0, ≠1 (actual call: 2) | 0x2D | `(cache[0x2D] \| 0x01)` — same as mode 1 | WRITE (×2, identical) | `0xD258` | `0xC6FE` + `0xC708` | as mode 1 |

Notes:
- **No DAC register is ever READ by 0xC520** (zero `0xD238` calls). The "read" side is purely the RAM cache at `0x2000032E + reg`.
- **No write to 0x2E or 0x2F** (the actual GPIO-output-logic registers under v0.1.3) occurs anywhere in 0xC520 — or anywhere else in the image (whole-image `BL → 0xD258` census, §4: no site writes reg 0x2E/0x2F).
- **Whole-image census check:** reg 0x27 is written at exactly 3 `BL → 0xD258` sites in the entire image, all inside 0xC520 (`0xC564`, `0xC612`, `0xC6B4`); reg 0x2D at exactly 6 sites, all inside 0xC520 (`0xC5AE`, `0xC5B8`, `0xC65C`, `0xC666`, `0xC6FE`, `0xC708`). No other function touches either register. (Correction to the prior pins report's "0x27/0x2D (3+3)" shorthand: it is 3 + **6**, because the double-write of 0x2D was not counted there.)
- The written **values are not absolute constants** — they are computed from the cached byte, so the final byte on the bus depends on what the 9028/9038 readback loop (§5) read from the live chip. Only the owned bits are pinned: 0x27 bits[1:0] → `01`/`11`, 0x2D bit 0 → `0`/`1`.

## 3. Cache-vs-register confusion check (the §2 question, answered)

Settled by the quoted instructions above:
1. **Does 0xC520 write a RAM cache offset mistaken for a DAC register? No.** The cache offsets and the DAC registers are used distinctly and correctly in the code: `ldrb r0, [r0, #0x27]` with `r0 = 0x2000032E` reads **RAM** `0x20000355`, while `movs r0, #0x27; bl 0xD258` writes **DAC register** 0x27 over I2C. Same for 0x2D (`ldrb [r0, #0x2D]` = RAM `0x2000035B` vs `movs r0, #0x2D; bl 0xD258` = DAC reg 0x2D). The old claim's register numbers are the real `r0` immediates passed to the write helper — there is no addressing confusion in 0xC520.
2. **Does it read via 0xD238? No** — zero `BL → 0xD238` in the function. (Whole image has only 6 `D238` sites: `0xAD9E` reg 0x3A, `0xB08C` reg 0x40, `0xB1BA` reg 0xE1, and the three readback loops `0xB33E` / `0xB3FC` / `0xB47A`. Reg 0x2D is **never** read via `0xD238` anywhere.)
3. **Does it write 0x2E/0x2F instead? No** — neither register appears in 0xC520 or anywhere else in the image's write census.
4. **The real problem is semantic, not addressing:** 0xC520 genuinely attempts I2C writes to DAC reg **0x2D**, but under the v0.1.3 map 0x2D is **GPIO READ, READ ONLY**. A write to it has no defined effect on the chip (whether the chip ACKs-and-ignores it or NAKs it cannot be settled by static analysis — UNVERIFIED). So the old claim is wrong not about *which* register number goes on the bus, but about what that write *does*: it cannot set any output, bias, or mode. Likewise 0x27 is GPIO5/6 **pin-function config**, not an amplifier control.

## 4. Helpers called by 0xC520

### 4.1 `0xD258` — DAC I2C write helper (r0 = reg, r1 = value). VERIFIED, disassembled in full.
```
0000d258: 80b5         push     {r7, lr}
0000d25a: 82b0         sub      sp, #8
0000d25c: 8df80300     strb.w   r0, [sp, #3]      ; stash reg
0000d260: 8df80210     strb.w   r1, [sp, #2]      ; stash value
0000d264: 02f048fa     bl       #0xf6f8            ; gate(reg)
0000d268: 18b1         cbz      r0, #0xd272        ; gate==0 -> proceed to bus
0000d26a: ffe7         b        #0xd26c
0000d26c: 0020         movs     r0, #0            ; gate BLOCKED: return 0, NO bus traffic
0000d26e: 0190         str      r0, [sp, #4]
0000d270: 09e0         b        #0xd286
0000d272: 9df80320     ldrb.w   r2, [sp, #3]      ; reg
0000d276: 9df80230     ldrb.w   r3, [sp, #2]      ; value
0000d27a: 0320         movs     r0, #3            ; bus idx 3 (LPI2C3)
0000d27c: 9021         movs     r1, #0x90          ; slave 0x90 (8-bit) = 7-bit 0x48
0000d27e: 01f023fb     bl       #0xe8c8            ; I2C write
0000d282: 0190         str      r0, [sp, #4]
0000d286: 0198         ldr      r0, [sp, #4]
0000d288: 02b0         add      sp, #8
0000d28a: 80bd         pop      {r7, pc}
```
`0xE8C8` builds a transfer struct (`[sp+4] = 0xCC` sentinel, slave, reg, value pointer, length 1), resolves the bus-3 handle via `0xE318(3)`, and hands it to the queue/IPC wrapper `0x179B8` (timeout −1); it returns the struct's first word, or −1 if the queue call itself failed. Return convention 0 = success is VERIFIED by usage on the sibling read helper (see §4.2); the worker-side overwrite of the `0xCC` sentinel is INFERRED.

### 4.2 `0xD238` — DAC I2C read helper (r0 = reg, r1 = buffer). VERIFIED, disassembled in full. NOT called by 0xC520.
```
0000d238: 80b5         push     {r7, lr}
0000d23a: 82b0         sub      sp, #8
0000d23c: 8df80700     strb.w   r0, [sp, #7]
0000d240: 0091         str      r1, [sp]
0000d242: 9df80720     ldrb.w   r2, [sp, #7]
0000d246: 009b         ldr      r3, [sp]
0000d248: 0320         movs     r0, #3            ; bus idx 3 (LPI2C3)
0000d24a: 9021         movs     r1, #0x90          ; slave 0x48
0000d24c: 01f0c8f9     bl       #0xe5e0            ; I2C read (same struct/IPC shape as write)
0000d250: 02b0         add      sp, #8
0000d252: 80bd         pop      {r7, pc}
```
No gate call: reads always attempt the bus.

### 4.3 `0xF6F8` — the write gate (called only from `0xD258` at `0xD264`; sole `BL → 0xF6F8` site in the image). VERIFIED.
```
0000f6f8: 81b0         sub      sp, #4
0000f6fa: 8df80200     strb.w   r0, [sp, #2]      ; reg
0000f6fe: 9df80200     ldrb.w   r0, [sp, #2]
0000f702: 68b9         cbnz     r0, #0xf720        ; reg != 0 -> IO28 test
0000f706: 48f20000     movw     r0, #0x8000
0000f70a: c4f21b00     movt     r0, #0x401b        ; r0 = 0x401B8000 (GPIO1_DR)
0000f70e: 0068         ldr      r0, [r0]
0000f710: 00f00061     and      r1, r0, #0x8000000 ; bit 27 (IO27)
0000f714: 0120         movs     r0, #1
0000f716: 80ead160     eor.w    r0, r0, r1, lsr #27; return 1 ^ IO27
0000f720: ... (reg != 0) and r1, r0, #0x10000000   ; bit 28 (IO28)
0000f72e: 0120         movs     r0, #1
0000f730: 80ea1170     eor.w    r0, r0, r1, lsr #28; return 1 ^ IO28
```
Returns 0 (proceed) iff the corresponding GPIO is HIGH; nonzero (block) iff LOW. Reg 0 is gated on IO27; every other register (including 0x27 and 0x2D) is gated on IO28. At the real 0xC520 call site IO28 is HIGH (set in detect, §5), so the gate passes — but a gate-blocked write returns 0, which 0xC520 reads as success (see §1 latent flaw).

## 5. ALL callers of 0xC520

Whole-image census (Capstone skipdata sweep, 49,585 instructions; every `BL`/`B`/`BLX` target collected):
- **`BL → 0xC520`: exactly ONE site — `0xB59E`.** Enclosing function: DAC detect/init `0xB040`. Exact context (VERIFIED):
```
0000b570: 40f2dc20     movw     r0, #0x2dc
0000b574: c2f20000     movt     r0, #0x2000
0000b578: 0068         ldr      r0, [r0]           ; r0 = DAC ID at 0x200002DC
0000b57a: 49f23801     movw     r1, #0x9038
0000b57e: 8842         cmp      r0, r1
0000b580: 10d1         bne      #0xb5a4            ; ID != 0x9038 -> SKIP the whole block
0000b582: ffe7         b        #0xb584
0000b584: ... table[0x0E] |= 0x80 (cache) ...
0000b598: 01f05efe     bl       #0xd258            ; write reg 0x0E = table[0x0E]
0000b59c: 0220         movs     r0, #2             ; arg = 2
0000b59e: 00f0bfff     bl       #0xc520            ; <-- SOLE CALLER
0000b5a2: ffe7         b        #0xb5a4
0000b5a4: ffe7         b        #0xb5a6            ; fall through to detect return (return 1)
```
- **No literal `0xC520` / `0xC521` word exists anywhere in the image** (32-bit little-endian scan) — no function-pointer table references 0xC520, so no indirect/table call to it exists.
- **Two `movw r0, #0xC520` hits (`0x8E8E`, `0x8EA2`) are a checked false positive:** both are the low half of the 32-bit constant `0xD928C520` (`movw #0xC520` + `movt #0xD928`) stored to `0x400BC004` in SystemInit/WDOG code — a timeout/count constant, not a code address.
- 170 `BLX` (indirect-call) sites exist image-wide, but no instruction sequence materialises `0xC520`/`0xC521` as a call target anywhere (see above); there is no evidence of any second caller. Residual risk of an undiscovered computed call is negligible but, strictly, UNVERIFIED by static scan alone.

## 6. Full call chains — and the verdict per chain on the 9039 path

### 6.1 Boot chain (the only chain that reaches 0xC520)
```
Reset_Handler 0x2414 -> C main 0x2400 -> app entry 0xF9E0
  -> MainTask created at 0xCC28 (entry 0xFC29, "MainTaskApplication")
  -> MainTask body 0xFC80: bl 0xF100 (board init)
  -> 0xFC8E bl 0xAAA0(48000) -> 0xFC9C bl 0xD6C0 (FlexIO2 init)
  -> 0xFCA0 bl 0xF0E0 (I2C init) -> 0xFCA8 bl 0x55B8 (debug UART thread)
  -> 0xFCAC bl 0xB040 (DAC DETECT/INIT)      <-- sole BL -> 0xB040 in the image
     -> 0xB048..0xB07C GPIO sequence (IO30 LOW, IO28/IO27 HIGH, delays)
     -> 0xB08C bl 0xD238(0x40)               ; read reg 0x40
     -> identification: reg0x40 & 0xFC == 0x70 -> ID 0x9038 (0xB0A8..)
        (else if no match and ID still 0: 0xB1BA bl 0xD238(0xE1);
         0xE1 == 0x50/0x52 -> ID 0x9039; 0x63 -> ID 0x90391)
     -> 0xB3B8 gate: ID==0x9028 or 0x9038 -> readback regs 0..0x2D into
        cache 0x2000032E (loop 0xB3E6-0xB408, bl 0xD238 at 0xB3FC)
        -- this populates cache[0x27] and cache[0x2D] that 0xC520 later uses
     -> 0xB412 gate: ID==0x9039 or 0x90391 -> 9039 block (reg 0 writes,
        128-reg readback, 0x3B/0x3A); else -> 0xB4FA
     -> 0xB4FA gate: ID==0x9028 -> 9028 block (writes regs 7/1/8/5/0xD/0xE);
        else -> 0xB570
     -> 0xB570 gate: ID==0x9038 -> table[0x0E] |= 0x80, bl 0xD258(0x0E),
        movs r0,#2, bl 0xC520 at 0xB59E
        else (bne 0xB5A4) -> skip; detect returns 1 at 0xB5A6-0xB5B4
```
**Verdict for the DS03 (ES9039Q2M, ID 0x9039): CANNOT RUN.** The `0xB570` gate compares the stored ID against `0x9038` and branches away (`bne 0xB5A4`) for any other ID. A 9039 executes only the 9039 block (`0xB43E–0xB4F8`), then falls through the 9028 gate (no-op) and the 9038 gate (no-op) and returns. The fall-through layout does not help 0xC520: every per-DAC block is ID-gated. Additionally, the cache bytes 0xC520 reads (`cache[0x27]`, `cache[0x2D]`) are populated only by the 9028/9038 readback loop at `0xB3B8`, which is itself gated off for a 9039 (the 9039 block does its own 128-reg readback at `0xB45E–0xB486`, which *would* fill those cache bytes — but nothing then calls 0xC520 to use them).

### 6.2 Stream-start / mode-change / volume / gain / UI paths
**None of them can reach 0xC520, on any DAC.** The whole-image `BL` census finds exactly one `BL → 0xC520` site (`0xB59E`); there is no second caller in the event loop (`0xFD4A–0x10364`, events 1–12), the USB audio path (`0xD290` DMA setup, `0x1B940`/`0x1B996`), the sample-rate-change paths (events 4/5/6 → `0xD6C0` re-init), or the volume/mute paths. Those paths use different helpers: volume `0xB880` (writes regs 0x4A/0x4B groups), mute `0xB5C8` (writes reg 0x56), filter `0xBDA2` (writes reg 0x58) — none of which calls 0xC520. The event-11 stream-start path only toggles IO30 (amp) via `0xC4D8` and posts to the USB queue; it performs no DAC register writes at all.

### 6.3 Other DAC IDs (for completeness — same function, same verdict structure)
| DAC ID | Path through 0xB040 | 0xC520 runs? |
|---|---|---|
| 0x9018 (reg 0x40 & 0xFC == 0x40) | 0xB30E block: readback regs 0..0x2A, patched writes incl. reg 0x2A = 0x60 | No |
| 0x9028 ((reg & 0x1C) == 4) | 0xB3B8 readback + 0xB4FA block: writes regs 7/1/8/5/0xD/0xE | No |
| **0x9038 (reg 0x40 & 0xFC == 0x70)** | 0xB3B8 readback + 0xB570 block: reg 0x0E write, then `bl 0xC520(2)` | **Yes — once, at boot** |
| 0x9039 / 0x90391 (0xE1 = 0x50/0x52 / 0x63) | 0xB412 block only (reg 0, 128-readback, 0x3B, PRO-only 0x3A) | No |
| 0x9118 / 0x9218 | Flash-table loops (0xB236 / 0xB2A2), 5 ms per write | No |
| ES9038PRO (reg 0x40 & 0xFC == 0xA8) | Print only; no ID stored, no block | No |

## 7. What the values mean under the v0.1.3 map

- **Reg 0x27 = GPIO5/6 config, 4 bits per pin.** 0xC520 touches only bits[1:0]. Per the register naming order (GPIO5 listed first) the low nibble is GPIO5 and the high nibble GPIO6 — **nibble order is UNVERIFIED from this firmware alone** (nothing else in the image touches 0x27, so no cross-check exists in-code; it rests on the naming convention in the task's map). On that reading, bits[1:0] are the low 2 bits of GPIO5's 4-bit config.
  - Modes 0/1 set bits[1:0] = `01`. If the cached byte's bits[3:2] are `00` (i.e. the chip's reset value for GPIO5 config, which static analysis cannot pin — the byte comes from the live-chip readback), the full GPIO5 config becomes `0001` = **1 = output 0** (GPIO5 pin driven LOW). If bits[3:2] were nonzero, the resulting config value would be 5/9/13 instead — **the full-byte meaning is therefore conditional on the readback value, UNVERIFIED statically**; only the low-2-bit target (`01`) is VERIFIED.
  - Else-branch (arg 2, the real call) sets bits[1:0] = `11`. If bits[3:2] are `00`, GPIO5 config becomes `0011` = **3 = clock output**. Same conditional caveat.
  - Bits[7:4] (GPIO6 config) are never touched by 0xC520 in any mode.
- **Reg 0x2D = GPIO READ, READ ONLY.** Bit 0 is GPIO1's read state. 0xC520 writes bit 0 to 0 (mode 0) or 1 (modes 1/else). **Under the v0.1.3 map this write has no defined meaning** — a read-only status register cannot be configured by writing it; the DAC presumably ignores the write (whether it ACKs-and-ignores or NAKs the byte is UNVERIFIED and untestable statically). The write is genuinely attempted on the bus (real `0xD258` → I2C transactions, twice per call), but it cannot do what the old claim says it does.
- **"Amp bias" — refuted.** No bit of 0x27 or 0x2D under the v0.1.3 map is an amplifier-bias control; 0x27 selects a GPIO pin function and 0x2D reports GPIO input states. The ES9603Q amps are a separate chip with no I2C interface, so no DAC-register write of any kind can set their bias. The forwarded "low / normal / best performance" table (mode 0/1/2) describes bit patterns that exist in the code, but the labels are an interpretation imported from the wrong datasheet (C2M) and do not survive the v0.1.3 map.

## 8. Corrections to the old claims (DS03_MCLK_AMP_VERDICT.md §1–2)

| Old claim | Status after this audit |
|---|---|
| "0xC520 programs DAC regs 0x27 and 0x2D via 0xD258, reading/writing a RAM cache at 0x2000032e" | **Register numbers and helper correct** (real `movs r0,#0x27/#0x2D; bl 0xD258`); cache role correct (read cache → write DAC → write cache on success). Not a cache/addressing confusion. |
| "mode 0: reg 0x27[1:0]=01, reg 0x2D[0]=0; mode 1: …=01/1; mode 2: …=11/1" | **Bit targets correct**, with two corrections: (a) the dispatch is `==0 / ==1 / else`, not a 3-case switch — arg 2 takes the else branch and any arg ≠0,≠1 would do the same; (b) reg 0x2D is written **twice** per call, not once (6 `BL → 0xD258` sites for 0x2D, not 3). |
| "The function only writes a register when its cached value differs, and only updates the cache when the I2C write succeeds" | **Mostly correct, one latent flaw:** cache updates iff `0xD258` returns 0 — but a gate-blocked write also returns 0 with zero bus traffic, so the cache would be updated as if the write had landed. Does not bite at the real call site (IO28 HIGH). |
| "Amp bias is set through DAC registers — 0xC520" (§1 title) | **REFUTED.** 0x27 is GPIO pin-function config; 0x2D is read-only GPIO status. Neither controls ES9603Q bias. |
| "Only caller passes mode 2 (best performance)… sole caller at 0xb59e" | **Caller/site correct** (`0xB59E`, arg 2, inside the 9038 block). The "(best performance)" label is the refuted interpretation. No other caller exists (verified by whole-image BL census + literal-word scan). |
| "The stock leaves the amps in best-performance bias" | **REFUTED as a consequence of the above** — and doubly moot on the DS03, where 0xC520 never runs at all (9039 path). |

## 9. What remains UNVERIFIED / INFERRED (do not treat as fact)

- **U-H1 (nibble order):** whether GPIO5 is the low nibble of reg 0x27 (assumed from naming order). No in-firmware cross-check exists.
- **U-H2 (full-byte meaning):** the final byte written to reg 0x27 depends on the cached bits[7:2] from the live-chip readback; only bits[1:0] are pinned statically. Same for 0x2D bits[7:1].
- **U-H3 (0x2D write behaviour):** whether the ES9039Q2M/ES9038Q2M ACKs-and-ignores or NAKs a write to read-only reg 0x2D. Static analysis cannot settle it; it is only observable on a live 9038 board, which the DS03 is not.
- **U-H4 (D258 return mechanism):** return 0 = success is VERIFIED by usage (read-side `cbz` at `0xB090`); the internal step (I2C worker overwriting the `0xCC` sentinel in the transfer struct) is INFERRED — the worker task itself was not traced.
- **U-H5 (double-write reason):** why 0x2D is written twice per call (first return ignored). Observed, unexplained.
- **U-H6 (residual indirect call):** no second caller was found by BL census + literal scan + `movw` scan, but a computed call through a register that static scanning missed cannot be excluded with absolute certainty. No evidence for one exists.
- **Scope note:** this audit says nothing about what reg 0x27/0x2D *should* be on a 9038 board — only what this firmware does with them and that the DS03 never executes it.

## 10. Evidence index (addresses)

- 0xC520 function: §1 full listing. Sole caller `0xB59E` (arg 2), inside 9038 block `0xB570–0xB5A4`: §5.
- Helpers: `0xD258` (§4.1), `0xD238` (§4.2), gate `0xF6F8` (§4.3).
- Whole-image censuses: `BL → 0xC520` = 1 site (`0xB59E`); `BL → 0xB040` = 1 site (`0xFCAC`, MainTask); `BL → 0xD258` = 60 sites; `BL → 0xD238` = 6 sites; `BL → 0xF6F8` = 1 site (`0xD264`); literal words `0xC520`/`0xC521` = 0 sites; `movw #0xC520` false positives at `0x8E8E`/`0x8EA2` (constant `0xD928C520`).
- Gates in detect `0xB040`: 9039 gate `0xB412–0xB43C`, 9028 block `0xB4FA–0xB56E`, 9038 block `0xB570–0xB5A4`, return `0xB5A6–0xB5B4`; readback loops `0xB3B8–0xB40C` (9028/9038, regs 0..0x2D) and `0xB45E–0xB486` (9039, regs 0..0x7F); MainTask call `0xFCAC`.
