# Worker C — DS03 v2.28 (mclk45) clock tree & rate coverage audit

**Scope:** read-only. No tree modified, nothing built. Subject tree
`~/workspace/meow-v228/ds03-meow-mclk45/` (v2.28, `ds03_meow_mclk45`).
References: `~/workspace/meow-v216-fixed/` (BUILD_REPORT.md,
RING_FULL_DIAGNOSIS.md) and `~/workspace/meow-v216/` (DIAGNOSIS.md).
SDK source used only as a cross-check:
`~/workspace/ds03-port/mcux-sdk/` (`fsl_flexio_i2s.c`,
`fsl_clock.c`, MIMXRT1052 drivers).

**Claim labels:** VERIFIED = seen in code in this tree and/or computed
from code values shown here. INFERRED = follows from verified values
plus stated reasoning, not directly observed. UNKNOWN = not
establishable from the tree (needs datasheet/bench).

**Headline.** The clock math in v2.28 is exact at all 10 advertised
rates — zero ppm from the PLL/divider arithmetic, exact integer
division everywhere, no overflow, no out-of-range divider. The
48 kHz bench success (v2.27 log, and Omar's 2026-11-23 01:50 report
that v2.28 "works only at 48 kHz") is consistent with that math.
Nothing in the clock tree, as statically analysed, explains a freeze
on rate change: the PLL switch is bounded, every divider-failure
path returns cleanly with the DMA IRQ re-enabled, and the freeze
signature in the v2.27 log (hang *after* `stream_stop()` returned,
*before* any new SetInterface/SET_CUR was processed, no
`AUDIO rate change start` line) puts the hang in the main loop,
not in `AUDIO_Start`. The clock tree is exonerated on static
evidence; the freeze needs the v2.28 fault/heartbeat bench data.
The real rate-dependent weaknesses are elsewhere: the feedback
ring-trim authority collapses with rate (±4.17% of nominal at
48 kHz → ±0.26% at 768 kHz), the ring shrinks to 10.7 ms at 768 kHz
against an 8 ms feedback cadence, and the DAC's own rate limits
are asserted only in comments — the datasheet PDF is absent from
this VM, so DAC acceptance above 48 kHz is UNKNOWN from the tree.

---

## 0. What "MCLK45" is — and is not

**VERIFIED:** "45" is a sequential build counter, not a clock
experiment. `DIFF_VS_MLK44.txt` lists exactly these changed files
vs mclk44/v2.27: `Makefile`, `README.md`, `src/fault.c`,
`src/fault.h`, `src/main.c`, `src/usb_audio.c`,
`tools/verify_mclk44.py` → `verify_mclk45.py`. `src/audio_engine.c`,
`src/board.c`, `src/board.h`, `src/es9039q2m.c`,
`src/usb_descriptors.c` are **not** in that diff — the entire clock
tree is byte-identical between mclk44 and mclk45. The mclk45
changes are: hard-fault handler + OLED fault display, main-loop
heartbeat + last-task marker, DAC reg 1/57 readback on every start,
BOOT-string bump (README.md "What changed vs mclk44").

**VERIFIED — the trap to avoid:** "MCLK45" is not 45.1584 MHz.
45.1584 MHz was the *v2.16* 44.1k-family FlexIO2 root
(`DS03_FLEXIO2_ROOT_44K1_HZ = 45158400`, v2.16-fixed
`audio_engine.c:44`). In v2.28 that number appears only in two
history comments (`audio_engine.c:54`, `audio_engine.h:19`,
"with the 49.152 / 45.1584 MHz root their timDiv was 1").
The v2.28 44.1k-family root is **90.3168 MHz** (doubled).

**The actual clock experiments in this lineage (VERIFIED):**

| Label | Build | Content | Status |
|---|---|---|---|
| MCLK30 | v2.16 era | `timDivComp = timDiv * 2`, `SetFormat(rate/2)` — program TIMCMP for half the requested rate, on the hypothesis the FlexIO hardware runs 2× the programmed rate | **RESOLVED as FAILED.** v2.24 bench with a real 192 MHz time base: ufpcb 42.66 (exp 21.33), fr1000 3001 (exp 6000), interval 5333 µs (exp 2667 µs), TIMCMP 0x3F0F/0x03FF at 48 kHz — DMA consuming at exactly half rate, static noise. The v2.12 reading that motivated it (cb 2756/s at 176.4 kHz, exp 1378/s) was a firmware-time artifact: the core really ran at 48 MHz while 96 MHz was assumed, so the time base was 2× slow and the real cb rate was already correct. (v2.28 `audio_engine.c:1264-1290`, README "Why the mclk30 compensation was wrong".) |
| MCLK42 | v2.25 | Revert: `timDivComp = timDiv`, `SetFormat(requested rate)` | Kept in v2.28. v2.25 bench: clean 48 kHz audio, interval 2666 µs, cbrate 375/s, ring ~4000–4065, fb 0x00060000, T1. |
| MCLK43 | v2.26 | **Doubled FlexIO2 root** 49.152 → 98.304 MHz (48k family) / 45.1584 → 90.3168 MHz (44.1k family), so timDiv at 768 kHz becomes 2 (valid) instead of 1 (impossible). TIMCMP values doubled to keep the same BCLK/LRCK/MCLK frequencies. 10-rate list (705.6k/768k restored). | Kept in v2.28. Proven by the v2.26 USBPcap at 352.8 kHz: feedback converges to nominal 44.10, which requires root 90.3168 MHz and timDiv 4. |
| MCLK44 | v2.27 | CDC log resilience (peek/commit + restored 100 ms stuck-send timeout) + DMA IRQ re-enabled on every `AUDIO_Start` return path. No clock change. | Kept in v2.28. |
| MCLK45 | **v2.28 (this tree)** | Fault handler, heartbeat/task marker, DAC reg 1/57 readback. **No clock change.** | Bench: Omar 2026-11-23 01:50 — works only at 48 kHz; rate change freezes; not stable. |

**Reconciliation of the v2.12 2× question (VERIFIED from README +
code):** nothing in the FlexIO hardware changed between v2.12 and
v2.28. What changed was the *measurement*: v2.12–v2.23 ran the core
at 48 MHz (AHB /2) while assuming 96 MHz, so every firmware-time
interval read 2× slow. MCLK41 STEP 2 moved the core to a real
192 MHz (ArmDiv /4, AHB /1) and made `DS03_CORE_CLOCK_HZ` read
`SystemCoreClock` instead of a hardcoded guess. The v2.27 bench
(GPT-measured core 192,000,290 Hz, interval 2666 µs, cbrate 375/s
at 48 kHz) closes the loop: with a true time base, uncompensated
TIMCMP gives exactly the requested rate. Any future proposal to
re-introduce a 2× factor must first explain a bench interval that
contradicts 2666 µs at 48 kHz — no such reading exists in this
tree's bench record.

---

## 1. Clock-tree trace (v2.28)

### 1.1 Reference and PLLs — `board.c`, `board.h`

24 MHz crystal is the reference for every PLL
(`board.c:26-35`, `CLOCK_SetXtalFreq(24000000U)`).

| PLL | Config (VERIFIED) | Output | Feeds |
|---|---|---|---|
| ARM PLL1 | loopDivider 64, Fout = Fin × loopDivider / 2 = 24 M × 32 = 768 MHz (`board.c:77-83`); ArmDiv /4 (`CLOCK_SetDiv(kCLOCK_ArmDiv, 3)`, `board.c:53`) | Core **192 MHz**; AHB /1 = 192 MHz; IPG /8 = 24 MHz (`board.c:53-55`) | CPU, AHB, IPG (LPI2C/UART/GPT timing unchanged vs v2.16 — IPG was 24 MHz there too) |
| USB PLL3 | loopDivider 0 → Fout = Fref × 20 = 480 MHz (`board.c:85-91`) | 480 MHz | UART root 80 MHz (USB PLL /6), LPI2C root 60 MHz (USB PLL /8) (`board.h:55-56`; `board.c:59-63`); USB HS PHY 480 MHz (`usb_audio.c:1488-1501`, `CLOCK_EnableUsbhs0Clock(kCLOCK_Usb480M, …)`) |
| **Audio PLL4, 48k family (boot default)** | loopDivider 32, numerator 768, denominator 1000, postDivider 1, src 0 (`board.c:107-115`) | Fout = 24 M × (32 + 768/1000) = 24 M × 32.768 = **786.432 MHz** | FlexIO2 root (below) |
| **Audio PLL4, 44.1k family** | loopDivider 30, numerator 66, denominator 625, postDivider 1 (`audio_engine.c:33-36`; `audio_pll_set_family`, `audio_engine.c:278-345`) | Fout = 24 M × (30 + 66/625) = 24 M × 30.1056 = **722.5344 MHz** | FlexIO2 root (below) |

PLL arithmetic exactness (VERIFIED by computation from the code's
own integers): 768/1000 = 0.768 exactly; 66/625 = 0.1056 exactly.
In `measure_flexio2_root_hz` (`audio_engine.c:377-475`) the 64-bit
intermediate is exact: (24 M × 768)/1000 = 18,432,000 and
(24 M × 66)/625 = 2,534,400, both integers with zero remainder.
**PLL contribution to rate error: 0 ppm in integer math.**
The only ppm source in the chain is the 24 MHz crystal's own
tolerance, which is **UNKNOWN** — no crystal part/tolerance appears
anywhere in the tree.

### 1.2 FlexIO2 root

`board.c:65-72`:
`CLOCK_SetDiv(kCLOCK_Flexio2PreDiv, 3)` → **/4**;
`CLOCK_SetDiv(kCLOCK_Flexio2Div, 1)` → **/2**;
`CLOCK_SetMux(kCLOCK_Flexio2Mux, 0)` → **Audio PLL**.
(`CLOCK_SetDiv` takes divider-minus-one: 3 = /4, 1 = /2 — same
convention as the /8 in v2.16, where the argument was 7.)

- 48k family: 786.432 MHz / 4 / 2 = **98.304 MHz**
  (`board.h:53`, `DS03_FLEXIO2_CLOCK_HZ = 98304000U`;
  `audio_engine.c:49`, `DS03_FLEXIO2_ROOT_48K_HZ`).
- 44.1k family: 722.5344 MHz / 4 / 2 = **90.3168 MHz**
  (`audio_engine.c:50`, `DS03_FLEXIO2_ROOT_44K1_HZ`).

Bench confirmation (reported in README, v2.27 log): measured root
98,304,000 Hz at 48 kHz; core 192,000,290 Hz. VERIFIED in code that
the root is re-measured from hardware on every start (§1.5).

### 1.3 FlexIO2 timers / shifters — the I2S wires

Pin mux (`board.c:152-172`): B0_13 = MCLK (FlexIO2 D13),
B0_12 = LRCLK (D12), B1_01 = DATA (D17), B1_02 = BCLK (D18).
`AUDIO_Init` (`audio_engine.c:843-900`): TX shifter 0 on D17,
timer 0 = BCLK, timer 1 = LRCK; polarities from stock
(BCLK active-high, LRCK active-low, TX TIMPOL rising edge).

Rate-independent timer/shifter configuration — identical values in
v2.16 and v2.28 (VERIFIED by diff; see §6). Only TIMCMP[0]/[1]
vary with rate; TIMCMP[2] is a fixed constant:

| Register | Value (VERIFIED, `audio_engine.c:1008-1018`) | Role |
|---|---|---|
| SHIFTCFG0 | 0x00000001 | TX shifter config |
| SHIFTCTL0 | 0x00031102 | TX, D17, timer 0 |
| SHIFTCTL2 / SHIFTCFG2 | 0 | Unused RX shifter on D13 disabled (else it would fight the MCLK timer) |
| TIMCFG1 / TIMCTL1 | 0x00000100 / 0x22030C83 | LRCK timer, D12 |
| TIMCFG0 / TIMCTL0 | 0x00000202 / 0x01C31201 | BCLK timer, D18 |
| TIMCFG2 / TIMCTL2 | 0x00000200 / 0x01C30D01 | MCLK timer, D13 |
| CTRL | 0x40000005 (DBGE + FASTACC + FLEXEN) | FlexIO on |

`AUDIO_StockClocks` (`audio_engine.c:1026-1069`) writes exactly
these values at boot (48 kHz) before the DAC detect, and preloads
`SHIFTBUFBIS0 = 0xFFFFFFFF` to start BCLK/LRCK/MCLK. Its TIMCMP
values are the 48 kHz row of the §2 table:
TIMCMP1 0x03FF, TIMCMP0 0x3F0F, TIMCMP2 0x7F00.

### 1.4 MCLK generation — FlexIO2 timer 2, pin B0_13 (D13)

**VERIFIED:** MCLK is FlexIO2 timer 2 output on D13.
TIMCMP2 is a **fixed constant, not rate-dependent**:
`MCLK_FLEXIO2_TIMCMP2_VAL = 0x00007F00` (`audio_engine.c:1017`),
restored on every start by `AUDIO_RestoreMclk`
(`audio_engine.c:1077-1084`, called from `AUDIO_Start` at `:1362`).

TIMCMP2 = 0x7F00 means divide-by-128 (high byte 0x7F = 127;
timer output toggles, so the output frequency is root / 128):

- 48k family: 98.304 MHz / 128 = **768 kHz**.
- 44.1k family: 90.3168 MHz / 128 = **705.6 kHz**.

So MCLK is **fixed per family, not per rate**: it does *not*
scale with the sample rate. At 768 kHz LRCK, MCLK/LRCK = 1.0;
at 44.1 kHz, MCLK/LRCK = 16. (Whether that matters is a DAC
question — see §4. The README's datasheet reading says the
software-mode DAC has no 130FS MCLK lower bound; that reading
itself is not re-verifiable here because the datasheet PDF is
absent from this VM — §4.)

Note the family switch changes MCLK: 48k → 44.1k family moves
MCLK 768 kHz → 705.6 kHz, and vice versa. The DAC sees an MCLK
frequency step on every family switch, while BCLK/LRCK are
reprogrammed to the new rate in the same `AUDIO_Start`.

### 1.5 BCLK / LRCK derivation — `AUDIO_Start`

`AUDIO_Start` (`audio_engine.c:1085-1460`), order VERIFIED:

1. `:1150-1157` DMA IRQ disabled; FlexIO I2S eDMA handle
   re-created (queue reset); PendSV cleared.
2. `:1159-1179` Family test `is44k1 = AUDIO_RateIs44k1(rate)`;
   if the family changed, `audio_pll_set_family(is44k1)`.
3. `:1192` `dac_set_mode(dsd)` — reg 1/57/86 (see §4).
4. `:1223-1241` **Root re-measured from hardware**
   (`measure_flexio2_root_hz()`); falls back to the expected
   constant only if measurement returns 0; ROOT ERR is a
   warning only (diff > 9830 Hz = 100 ppm of 98.304 MHz).
5. `:1243-1260` DIV ERR validation (see §2).
6. `:1290-1304` `timDivComp = timDiv` (MCLK30 revert);
   `FLEXIO_I2S_TransferSetFormatEDMA(..., sampleRateHz, rootHz)`.
7. `:1315-1330` Direct TIMCMP programming + readback:
   `timcmp1 = 32*timDivComp - 1`, `timcmp0 = (63<<8)|(timDivComp/2 - 1)`;
   mismatch → DIV ERR, refuse to stream.
8. `:1362` `AUDIO_RestoreMclk()` (timer 2 only).
9. `:1406` `DSP_OnRateChange(rate, dsd)`; buffers primed,
   two submitted; DMA IRQ re-enabled; `AMP_Power(true)`.

**Formulas (VERIFIED against the SDK).** The SDK's
`FLEXIO_I2S_MasterSetFormat`
(`mcux-sdk/drivers/flexio/i2s/fsl_flexio_i2s.c:356-376`) computes
exactly:

```
timDiv  = srcClock_Hz / (sampleRate_Hz * bitWidth * 2)   // bitWidth=32 → /(rate*64)
TIMCMP[fs]   = bitWidth * timDiv - 1                      // 32*timDiv - 1
TIMCMP[bclk] = (timDiv/2 - 1) | ((bitWidth*2 - 1) << 8)   // (timDiv/2-1) | (63<<8)
```

The firmware's direct programming (`audio_engine.c:1315-1316`)
is byte-identical to the SDK formula, and the SDK call at
`:1303-1304` passes the same `sampleRateHz` and `rootHz`, so
SDK and direct values agree by construction. One deliberate
difference: the SDK silently rounds an odd timDiv up (`timDiv += 1`
if odd); the firmware **rejects** odd timDiv with DIV ERR
(`audio_engine.c:1252`) — stricter, and unreachable for the 10
listed rates since every timDiv is even (see §2).

**How TIMCMP maps to frequencies (VERIFIED from code + bench,
toggle factor INFERRED):** the timer output toggles on compare,
so the output is root / (2 × (CMP+1)):

- BCLK: low byte of TIMCMP0 is `timDiv/2 - 1`, so
  BCLK = root / (2 × timDiv/2) = **root / timDiv**.
  The high byte 63 = 64 BCLK edges per frame (32 bits × 2 ch).
- LRCK: TIMCMP1 = `32×timDiv - 1`, so
  LRCK = root / (2 × 32 × timDiv) = **root / (64 × timDiv)**.
- Check at 48 kHz: BCLK = 98.304 M / 32 = 3.072 MHz;
  LRCK = 98.304 M / 2048 = 48 kHz. Both match the v2.27 bench
  (interval 2666 µs, cbrate 375/s, TIMCMP 0x3F0F/0x03FF).
  The verify script's own labels agree
  (`tools/verify_mclk45.py:1619-1623`: "TIMCMP1 0x03FF (LRCK /1024)",
  "TIMCMP0 0x3F0F (BCLK /64)" — the /1024 and /64 are the
  (CMP+1) counts before the toggle halve). The toggle halve is
  INFERRED, not stated in the firmware source; the net
  frequencies are VERIFIED by the 48 kHz bench numbers.

### 1.6 Audio PLL family switch — `audio_pll_set_family`

`audio_engine.c:278-345`. VERIFIED against the SDK's
`CLOCK_InitAudioPll`
(`mcux-sdk/devices/MIMXRT1052/drivers/fsl_clock.c:718-800`) for
postDivider 1: bypass with src 0 → NUM/DENOM → DIV_SELECT +
POST_DIV_SELECT 2 → MISC2 AUDIO_DIV cleared → lock poll →
bypass off. The firmware replicates this register-for-register
with exactly **one** change: the SDK's unbounded
`while (LOCK == 0) {}` is replaced by a bounded poll of at most
`DS03_AUDIO_PLL_LOCK_MAX_POLLS = 1,000,000` (~30–50 ms per the
comment), returning false on timeout, leaving the PLL bypassed
and aborting the start. On failure `s_is44k1` is left at the old
family and the next start retries; the DMA IRQ is re-enabled on
the failure return (`audio_engine.c:1170-1179`).

**VERIFIED consequence:** a PLL lock failure cannot hang the
main loop. During the switch the PLL is bypassed (bypass clock
source 0 = 24 MHz crystal), so while the switch runs the FlexIO2
root transiently drops to 24 MHz / 8 = 3 MHz and BCLK/LRCK/MCLK
all run ~1/32 rate — but the stream is stopped at that point
(`AUDIO_Stop` aborted the transfer first), so no audio flows
during the glitch; the DAC sees a brief clock dip and must
relock its DPLL to the new LRCK afterwards. This is a
click/DPLL-relock event on every family switch, not a hang
mechanism. `dac_set_mode` runs *after* the switch (`:1192`),
so DAC I2C happens with the new root already locked.

**Family test (VERIFIED):** `AUDIO_RateIs44k1(rate)` returns
`(rate % 44100) == 0` (`audio_engine.c:236-240`). Checked for all
10 rates: 44100/88200/176400/352800/705600 → true;
48000/96000/192000/384000/768000 → false (e.g. 768000 % 44100 =
18300). Correct for the whole list. (A rate such as 22050 would
also test true, but it is rejected earlier by `rate_is_supported`.)

---

## 2. Rate table — all 10 advertised rates

### 2a. What the host sees

**VERIFIED:** the rate list is exactly
`g_ds03AudioRates[] = {44100, 48000, 88200, 96000, 176400, 192000,
352800, 384000, 705600, 768000}` (`audio_engine.c:56-61`),
count 10. `GET_RANGE` advertises exactly this list
(`usb_audio.c:949-977`: Layout 3, wNumSubRanges = 10, min=max=res=0
per rate — discrete rates, no range). `SET_CUR` accepts only a
listed rate (`usb_audio.c:888-935`); any other rate is silently
ignored with s_sampleRate unchanged. There is **one** Clock Source
(0x29) and one streaming interface (IF1) with alts 0–4:
alt 0 zero-bandwidth; alt 1 PCM32; alt 2 PCM24; alt 3 PCM16;
alt 4 DSD raw (`usb_descriptors.c`, IF1 alt 1–4). Rate and format
are orthogonal: any alt can run at any listed rate; the alt
selects the *format*, SET_CUR selects the *rate*.

Endpoint sizes (`usb_descriptors.c`): alt 1/4 OUT 776 B,
alt 2 OUT 582 B, alt 3 OUT 388 B; feedback EP 0x81 IN 4 B,
interval 4 (1 ms) on every alt. Class config uses 776 B for every
alt (`usb_audio.c:104-108`) with the comment that the host never
sends more than the active alt's wMaxPacketSize — VERIFIED safe
as a buffer-size choice (buffer ≥ packet).

### 2b. Per-rate arithmetic (all VERIFIED by computation from the code's formulas)

Definitions used below: root = 90.3168 MHz (44.1k family) or
98.304 MHz (48k family); `timDiv = root / (rate × 64)`;
`TIMCMP0 = (63<<8) | (timDiv/2 − 1)`; `TIMCMP1 = 32×timDiv − 1`;
BCLK = rate × 64; LRCK = rate; MCLK = root / 128;
ring = 8192 frames; DMA buffer = 128 frames;
USB bytes/s = rate × 8 (PCM32 stereo); max PCM32 packet =
⌈rate/8000⌉ × 8 bytes per microframe; fb nominal =
(rate << 16) / 8000 in 16.16.

| Rate | Fam | root (Hz) | timDiv = root/(rate·64) | rem | TIMCMP0 / TIMCMP1 | BCLK | LRCK | MCLK | Ring 8192 fr | Half 4096 fr | DMA cb/s | Interval | USB PCM32 | Max pkt/uf vs 776 B | fb nominal (16.16) | ufpcb | fr1000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 44.1k | 44.1 | 90,316,800 | 32 | 0 | 0x3F0F / 0x03FF | 2.8224 MHz | 44.1k | 705.6 kHz | 185.76 ms | 92.88 ms | 344.5 | 2902.5 µs | 352,800 B/s | 48 B | 0x058333 | 23.22 | 5512 |
| 48k | 48 | 98,304,000 | 32 | 0 | 0x3F0F / 0x03FF | 3.072 MHz | 48k | 768 kHz | 170.67 ms | 85.33 ms | 375.0 | 2666.7 µs | 384,000 B/s | 48 B | 0x060000 | 21.33 | 6000 |
| 88.2k | 44.1 | 90,316,800 | 16 | 0 | 0x3F07 / 0x01FF | 5.6448 MHz | 88.2k | 705.6 kHz | 92.88 ms | 46.44 ms | 689.1 | 1451.2 µs | 705,600 B/s | 96 B | 0x0B0666 | 11.61 | 11025 |
| 96k | 48 | 98,304,000 | 16 | 0 | 0x3F07 / 0x01FF | 6.144 MHz | 96k | 768 kHz | 85.33 ms | 42.67 ms | 750.0 | 1333.3 µs | 768,000 B/s | 96 B | 0x0C0000 | 10.67 | 12000 |
| 176.4k | 44.1 | 90,316,800 | 8 | 0 | 0x3F03 / 0x00FF | 11.2896 MHz | 176.4k | 705.6 kHz | 46.44 ms | 23.22 ms | 1378.1 | 725.6 µs | 1,411,200 B/s | 184 B | 0x160CCC | 5.80 | 22050 |
| 192k | 48 | 98,304,000 | 8 | 0 | 0x3F03 / 0x00FF | 12.288 MHz | 192k | 768 kHz | 42.67 ms | 21.33 ms | 1500.0 | 666.7 µs | 1,536,000 B/s | 192 B | 0x180000 | 5.33 | 24000 |
| 352.8k | 44.1 | 90,316,800 | 4 | 0 | 0x3F01 / 0x007F | 22.5792 MHz | 352.8k | 705.6 kHz | 23.22 ms | 11.61 ms | 2756.3 | 362.8 µs | 2,822,400 B/s | 360 B | 0x2C1999 | 2.90 | 44100 |
| 384k | 48 | 98,304,000 | 4 | 0 | 0x3F01 / 0x007F | 24.576 MHz | 384k | 768 kHz | 21.33 ms | 10.67 ms | 3000.0 | 333.3 µs | 3,072,000 B/s | 384 B | 0x300000 | 2.67 | 48000 |
| 705.6k | 44.1 | 90,316,800 | 2 | 0 | 0x3F00 / 0x003F | 45.1584 MHz | 705.6k | 705.6 kHz | 11.61 ms | 5.80 ms | 5512.5 | 181.4 µs | 5,644,800 B/s | 712 B | 0x583333 | 1.45 | 88200 |
| 768k | 48 | 98,304,000 | 2 | 0 | 0x3F00 / 0x003F | 49.152 MHz | 768k | 768 kHz | 10.67 ms | 5.33 ms | 6000.0 | 166.7 µs | 6,144,000 B/s | 768 B | 0x600000 | 1.33 | 96000 |

Notes on the arithmetic (VERIFIED):

- **Remainder is 0 at every rate** (`rootHz % (rate×64) == 0`,
  the `:1243` check passes everywhere), so the DIV ERR
  "not divisible" path is unreachable for listed rates.
  `rate×64` max is 49,152,000 < 2³² — no overflow.
- **timDiv is even and in [2, 512] at every rate** (32/16/8/4/2),
  so the `:1252` validation passes everywhere. No truncation:
  the division is exact, so integer division loses nothing.
- **TIMCMP values fit:** TIMCMP1 max 0x03FF, TIMCMP0 max 0x3F0F —
  both 16-bit values, no overflow. (TIMCMP1 = 1023 at the low
  rates exceeds 8 bits, which is consistent with timer 1 running
  in 16-bit counter mode; TIMCFG1 0x100 is a rate-independent
  constant, so no per-rate mode issue arises.)
- **fb nominal truncation ≤ 0.55 ppm:** `feedback_nominal`
  (`usb_audio.c:351-356`) computes `(rate<<16)/8000` in 64-bit.
  44100 → 361,267.2 → 361,267 (error 0.55 ppm); 88200 →
  722,534.4 → 722,534 (0.55 ppm); 176400 → 1,445,068.8 (0.55 ppm);
  352800 → 2,890,137.6 (0.21 ppm); 705600 → 5,780,275.2
  (0.03 ppm); the 48k-family rates are exact (48000 → 0x060000,
  96000 → 0x0C0000, 192000 → 0x180000, 384000 → 0x300000,
  768000 → 0x600000). Negligible at every rate.
- **USB packet fit:** max PCM32 packet per microframe is
  ⌈rate/8000⌉×8 B: 768 B at 768 kHz ≤ 776 B declared — but with
  only **8 bytes = 1 frame of headroom**. PCM24 max is 576 B ≤
  582 B (6 B headroom); PCM16 max is 384 B ≤ 388 B (4 B
  headroom). All fit; 768 kHz PCM32 is at 99.0% of the declared
  endpoint capacity. The OUT callback caps frames per packet at
  97 (`DS03_USB_MAX_FRAMES_PER_PACKET`, `usb_audio.c:260-266`;
  97×8 = 776 = wMaxPacketSize exactly).
- **USB speed (VERIFIED):** EHCI0 (USB OTG1) with the 480 MHz
  USB PHY (`usb_audio.c:1488-1516`); bcdUSB 2.00; FRINDEX
  increments every 125 µs (microframes); README records SOF at
  ~8000/s. This device enumerates at **High-Speed**. Full-Speed
  (12 Mbps) could not carry even 192 kHz PCM32
  (1,536,000 B/s = 12.29 Mbps before any overhead), so HS is
  required for every rate above 176.4 kHz and is what the
  hardware provides. At 768 kHz the audio stream is
  6.144 MB/s = 49.15 Mbps ≈ 10.2% of the 480 Mbps HS raw rate
  (plus 4 B/ms feedback ≈ 32 kB/s, plus CDC bulk) — comfortable
  headroom on the bus. No FS/HS fallback issue exists in the
  code: there is no speed-dependent endpoint sizing.

### 2c. Per-rate verdicts (clock side only)

| Rate | Clock verdict | Why |
|---|---|---|
| 44.1k | **Works on paper** | Exact timDiv 32, TIMCMP 0x3F0F/0x03FF, BCLK 2.8224 MHz. Bench: not yet demonstrated in v2.28; v2.26 capture proved the 44.1k-family PLL switch works at 352.8 kHz. |
| 48k | **Works — bench-proven** | v2.27 log: interval 2666 µs, cbrate 375/s, ring ~4100, ovr 0, fb 0x00060000, T1, clean audio. Omar 01:50: v2.28 works at 48 kHz. |
| 88.2k | **Works on paper** | Exact timDiv 16. Same family as 44.1k; same PLL as the proven 352.8 kHz capture. |
| 96k | **Works on paper** | Exact timDiv 16. Same family as proven 48 kHz. |
| 176.4k | **Works on paper** | Exact timDiv 8. (v2.12's 2× reading at this rate was the firmware-time artifact — §0.) |
| 192k | **Works on paper** | Exact timDiv 8. |
| 352.8k | **Works on paper — clock proven, audio unproven** | Exact timDiv 4. v2.26 USBPcap proves USB + DMA + feedback all correct at this rate (feedback converges to nominal 44.10, DMA consumes at the correct rate) — but krilix reported *no audio* at 352.8 kHz in v2.26, with the log stalled so the DAC-side cause (T0/T1, mute/volume, amp) could not be diagnosed. Clock exonerated; DAC/amp side open. |
| 384k | **Works on paper** | Exact timDiv 4. Same family as proven 48 kHz. |
| 705.6k | **Works on paper, thinnest margins** | Exact timDiv 2 — at the validation floor. BCLK 45.1584 MHz. Ring 11.61 ms. See §3/§5 for the feedback and latency caveats. |
| 768k | **Works on paper, thinnest margins** | Exact timDiv 2 — at the validation floor. BCLK 49.152 MHz = root/2 (a FlexIO timer divides by ≥2, so this is the fastest BCLK this root can produce). Ring 10.67 ms; endpoint 99% full; feedback trim ±0.26%. See §3/§5. |

No rate in the list fails on clock arithmetic. The rates that
are *impossible on this hardware as configured* vs *merely
unimplemented* are separated in §5. The gap between "works on
paper" and Omar's "works only at 48 kHz" is therefore not in
this table — it is in the rate-change path (freeze before any
start) and/or the DAC/amp side above 48 kHz, neither of which
is a divider error.

---

## 3. Feedback-loop audit across rates

### 3.1 Where it lives and what it computes

- Nominal: `feedback_nominal(rate) = (rate<<16)/8000`
  (`usb_audio.c:351-356`), stored as `s_fbNominal` and seeded
  into `s_fbFiltered` at every `stream_start`
  (`usb_audio.c:461-463`). Rate-generic, 64-bit intermediate —
  no 32-bit overflow (768k<<16 = 50.3×10⁹ needs 64-bit; the code
  uses it).
- Instant rate: `feedback_update` (`usb_audio.c:570-636`):
  `instant = (deltaFrames << 16) / deltaUf`, 64-bit intermediate
  (`:604-606`), where deltaFrames is eDMA frames consumed since
  the last update and deltaUf is USBHS FRINDEX microframes
  elapsed. FRINDEX is the USB bus clock — real time by
  definition, independent of the firmware time base and of SOF
  delivery (the v2.22 SOF rate varied with audio rate; the v2.23
  SysTick base was 2× slow — both prior time bases are
  documented in the comment at `:517-569` as wrong and are no
  longer used).
- Filter: `s_fbFiltered = (7×old + instant) / 8`
  (`:612`) — one-pole low-pass, 1/8 new per update.
- Ring trim: `err = 4096 − level; corr = err × 4`, clamped to
  `±maxCorr`, `maxCorr = nominal / 20` (`:614-624`).
- Total clamp: fb pinned to [90%, 110%] of nominal
  (`:626-633`, `(nominal×9)/10` / `(nominal×11)/10`).
- Cadence: `USB_AUDIO_Task` (`usb_audio.c:1778-1784`) calls
  `feedback_update` when `deltaUf ≥ 64` (8 ms) and
  `feedback_send()` every main-loop iteration; the send is gated
  by `s_fbPrimed` (one feedback transfer in flight at a time,
  `:638-668`, cleared on SendResponse `:750-758`).

**VERIFIED numbers — the clamp is exactly as the prior diagnosis
said:** correction clamp ±5% of nominal (`nominal/20`), total
±10% (`×9/10`, `×11/10`). The prior diagnosis's "±5% correction /
±10% total" is confirmed in v2.28 code, unchanged.

### 3.2 The rate-dependent finding: trim authority collapses with rate

`corr = err × 4` is **rate-independent in absolute units**
(4 units of 16.16 per frame of ring error), while `nominal`
grows with rate. The ring error range is bounded by the ring
itself: `err ∈ [−4095, +4096]`, so `|corr| ≤ 16,384` at **every**
rate. Consequences (VERIFIED by arithmetic):

| Rate | nominal | maxCorr (5%) | Max achievable trim (16,384 units) | Trim as % of nominal | Recenter speed (max) |
|---|---|---|---|---|---|
| 44.1k | 361,267 | 18,063 | 16,384 | **±4.54%** | 2,000 fr/s |
| 48k | 393,216 | 19,660 | 16,384 | **±4.17%** | 2,000 fr/s |
| 88.2k | 722,534 | 36,126 | 16,384 | ±2.27% | 2,000 fr/s |
| 96k | 786,432 | 39,321 | 16,384 | ±2.08% | 2,000 fr/s |
| 176.4k | 1,445,068 | 72,253 | 16,384 | ±1.13% | 2,000 fr/s |
| 192k | 1,572,864 | 78,643 | 16,384 | ±1.04% | 2,000 fr/s |
| 352.8k | 2,890,137 | 144,506 | 16,384 | ±0.57% | 2,000 fr/s |
| 384k | 3,145,728 | 157,286 | 16,384 | ±0.52% | 2,000 fr/s |
| 705.6k | 5,780,275 | 289,013 | 16,384 | ±0.28% | 2,000 fr/s |
| 768k | 6,291,456 | 314,572 | 16,384 | **±0.26%** | 2,000 fr/s |

Three corollaries, all VERIFIED:

1. **The 5% clamp is unreachable via the ring trim at every
   rate** — `|corr|` maxes at 16,384, below `maxCorr` even at
   44.1 kHz (18,063). The clamp only binds if the *measured
   instant* deviates, which is what the v2.24 bench showed
   (half-rate drain → instant 0x00030000, fb pinned at the 90%
   floor 0x00056666). The trim never saturates its own clamp;
   the binding limit is `err×4` itself.
2. **The ±10% total clamp is likewise unreachable via the trim.**
   The loop's rate accuracy is carried by the *instant* term
   (measured consumption), not the trim. The trim is a
   recentering nudge only.
3. **Recentering speed is rate-independent in frames/s but the
   ring is not:** max 2,000 fr/s at every rate (16,384 units =
   0.25 samples/µf = 2,000 samples/s). Recovering a 4,096-frame
   displacement takes ~2.05 s at every rate — but at 48 kHz the
   ring holds 170 ms of audio while it recenters, and at 768 kHz
   it holds 10.7 ms. A disturbance that displaces the ring by
   ~4,000 frames leaves the 768 kHz ring sitting near a rail
   (overrun/underrun territory) for ~2 s; the same disturbance
   at 48 kHz is absorbed. **This is the sharpest rate-dependent
   feedback weakness in the tree.** It does not make 768 kHz
   fail on its own — with exact clocks there is no sustained
   displacement to correct — but it means the loop cannot rescue
   the 768 kHz ring from any %‑level transient, where at 48 kHz
   it could.

### 3.3 Is the loop adequate at 768 kHz? At 44.1 kHz?

**768 kHz — adequate for ppm errors, not for transients
(INFERRED from verified numbers):**

- Update cadence 8 ms = 6,144 frames at 768 kHz = **75% of the
  entire ring per update interval**. Filter time constant ≈
  8 updates × 8 ms ≈ 64 ms ≈ 6 ring-capacity-times. A sustained
  clock error of 100 ppm (crystal-class) drifts the ring at
  77 fr/s — the loop corrects that easily (trim authority
  2,000 fr/s). A 1% error drifts at 7,680 fr/s — beyond trim
  authority; the ring rails in ~0.5 s and the instant term can
  only report the consumption rate, which the host then follows
  (host rate = fb ≈ instant + trim; equilibrium requires
  trim = 0, i.e. level = target — so a *sustained* 1% consumer
  error is actually absorbed by the instant term, with the ring
  recentering at ≤2,000 fr/s; the failure mode is the 2 s
  near-rail dwell, not a steady-state offset). A *transient*
  displacement (e.g. a late refill burst, a USB scheduling gap)
  of a few thousand frames at 768 kHz is a near-rail event the
  loop takes ~2 s to recenter. Verdict: adequate if and only if
  clocks are exact and the DMA/USB paths never glitch — both
  are true on paper (§2) and unproven on the bench above 48 kHz.
- DMA callback interval at 768 kHz is 166.7 µs; the feedback
  update runs in the main loop, not in the ISR, so callback
  rate does not load the loop — but main-loop stalls (OLED I2C
  flush ~10 Hz, DBGLOG drain, 1 s RING block) delay updates.
  During a main-loop stall the ring does *not* swing by itself
  (USB ISR still fills, DMA ISR still drains, both at correct
  rates — the feedback value just goes stale, and a stale
  correct value is harmless). The stall only matters if the
  value was wrong when the stall began — i.e. right after a
  rate change, when the filter is seeded with nominal and the
  first instant measurement is up to 8 ms away. At 768 kHz,
  8 ms of uncorrected 1% error is 61 frames — negligible.
  No main-loop-stall failure is derivable from the code.

**44.1 kHz — integer precision is fine (VERIFIED):**

- Instant quantization: 1 frame per 64-µf window = 1,024
  units of 16.16 = 2,835 ppm of the 44.1 kHz nominal (361,267).
  That is the coarsest quantum in the table (at 768 kHz the
  same quantum is 163 ppm). The 7/8 low-pass averages ~8
  updates, so the steady-state dither is ~±0.1% of nominal,
  i.e. the host rate wobbles by ~±44 fr/s and the ring level
  wanders by tens of frames around target — negligible against
  the 4,096-frame target. No precision failure at 44.1 kHz.
- Trim resolution: 1 frame of ring error = 4 units = 11 ppm of
  nominal at 44.1 kHz — far finer than needed.
- `feedback_nominal` truncation 0.55 ppm (§2b) — negligible.
- `deltaFrames << 16` uses a 64-bit intermediate
  (`usb_audio.c:604-606`); even a 1 s-spaced update at 768 kHz
  (768,000 frames << 16) cannot overflow 64-bit. No overflow
  at any rate.
- FRINDEX 14-bit wrap is masked (`& 0x3FFF`) with a
  `< 8192` sanity guard; updates with `deltaUf == 0` or
  `≥ 8192` are skipped (`usb_audio.c:588-599`). Wrap-safe.
- `s_completedFrames` (32-bit) wraps every 2³²/rate seconds
  (27 h at 44.1 kHz, 93 min at 768 kHz); deltas are unsigned
  subtraction — wrap-safe.

**Verdict on §3:** the feedback *rate measurement* is
rate-correct at every rate (FRINDEX time base, 64-bit math,
exact nominal). The feedback *servo* is rate-degraded by
design (`err×4` absolute): it is a strong recentering servo
at 44.1/48 kHz and a weak one at 705.6/768 kHz. The ±5%/±10%
clamps are not the binding constraint at any rate — the
`err×4` trim law is. If 768 kHz shows ring instability on the
bench, the first suspect is trim authority + 8 ms cadence
against a 10.7 ms ring, not the clamp values and not the
instant measurement.

### 3.4 Rate-dependent constants — 48 kHz assumptions hunt

Searched all `48000` literals in `src/` (VERIFIED):

- `s_sampleRate = 48000U` (`usb_audio.c:248`) and
  `s_rate = 48000U` (`audio_engine.c:179,960,1065`) — boot
  defaults only; overwritten by SET_CUR / `AUDIO_Start`.
  Harmless.
- `DS03_TONE_SAMPLE_RATE_HZ = 48000U` (`board.h:65`) — unused
  tone define (no tone mode exists). Harmless.
- `peq_init(48000U)` (`dsp.c:59`) — initial coefficients before
  the first `DSP_OnRateChange`; recomputed on every start.
  Harmless.
- `if (fs <= 0.0f) fs = 48000.0f` (`ui.c:678`) — OLED EQ-curve
  display fallback only, not audio. Harmless.
- Comments citing 48 kHz examples (interval 2667 µs etc.) —
  documentation, not code.

**Rate-generic by construction (VERIFIED):**
`DS03_AUDIO_RING_TARGET = 4096` frames (`audio_engine.h:63`) —
frame-based, correct at every rate (time depth varies, §2b);
`DS03_USB_MAX_FRAMES_PER_PACKET = 97` (`usb_audio.c:260`) —
sized for the 768 kHz worst case (96 + 1), fine at all rates;
`DS03_USB_OUT_MAX_PACKET = 776` — sized for 768 kHz PCM32,
fine at all rates; DMA buffer 128 frames — rate-independent
frame count; DSP caps are rate *thresholds*, not 48 kHz
constants (§5); refill 60% budget uses `SystemCoreClock /
s_rate` (`audio_engine.c`, `refill_dma_buffer`) — rate-aware.
**No hardcoded-48 kHz constant affects the audio, feedback,
ring, or DMA path.** The one genuine rate-dependent *law*
is the `err×4` trim (§3.2), which is rate-blind rather than
48 kHz-hardcoded — worse at high rates, not wrong at 48 kHz.

---

## 4. Per-rate DAC configuration

**VERIFIED — the DAC is NOT reprogrammed per rate.** The only
DAC writes on the rate path are in `dac_set_mode`
(`audio_engine.c:490-515`), called from `AUDIO_Start` at `:1192`
on every start:

- PCM: reg 1 = 0x81, reg 57 = 0xC0, then reg 86 = 0x00 (unmute,
  non-fatal).
- DSD: reg 1 = 0x83, reg 57 = 0x42, then reg 86 = 0x00.

Everything else is boot-only, in `init_es9039q2m`
(`es9039q2m.c:641-816`, runs once from `ES9039Q2M_Init48k`,
`main.c:332`): reg 0 = 0x02 (DAC enable, after a best-effort
0x80 soft reset), shadow readback regs 0–127, reg 59 TDM_CH_NUM,
reg 58 bit 6 BCK_INV, reg 5 = 0x00 (clock gear SYS_CLK/1),
reg 57 = 0xC0, reg 88 = 0x00 (filter shape 0), reg 130 = 0x03
(soft ramp), volume regs 74/75 = 0x40 (−32 dB). **None of reg 0,
5, 29 (DPLL BW), 59, 88, 130 is touched on a rate change.**
Volume/mute (regs 74/75/86 via `apply_volume`, `usb_audio.c`)
are host-driven and rate-independent. The v2.28 addition is a
*readback* of regs 1/57 (plus 74/75/86) after every start
(`usb_audio.c`, `stream_start`, MCLK45) — it observes the mode,
it does not set anything new.

**What the DAC does when fed a different LRCK (VERIFIED as far
as the tree goes; DAC behaviour itself UNKNOWN):** the tree's
position is stated in one comment — `audio_engine.h:41`:
"The DAC auto-detects the rate (AUTO_FS_DETECT); only the input
mode (PCM vs DSD, regs 1 + 57) is set here." No register write
in the tree enables, configures, or verifies AUTO_FS_DETECT
(grep for `AUTO_FS`/`FS_DETECT` finds only that comment and the
DPLL references). The init comment (`es9039q2m.c:604`) says the
DPLL supplies the DAC clock from BCLK, and reg 29 DPLL BW is
left at its default 4 (`s_shadow[29] = 0x40`, `es9039q2m.c:839`;
UI-adjustable 1–15 via `ES9039Q2M_SetDPLLBandwidth`, never
changed by the rate path). So the firmware's model is: the
ES9039Q2M's DPLL locks to the incoming BCLK/LRCK and the DAC
tracks the rate itself, with MCLK (705.6/768 kHz fixed) present
only as the register-access/system clock.

Whether that model holds at each rate is **UNKNOWN from the
tree** — the ES9039Q2M datasheet PDF
(`ES9039Q2M_Datasheet_v0_1_3-3168946.pdf`) is absent from this
VM, and the tree contains no DAC rate table, no FS-range
statement, and no per-rate DPLL/filter write. In-tree evidence
*for* full-range acceptance is second-hand: the README's stock
claims (stock runs MCLK fixed 768 kHz at all rates 48k–768k and
"plays audio, bench-proven by krilix") and the RING_FULL_DIAGNOSIS
note that advertised DAC rates start at 44.1 kHz. In-tree
evidence *against* nothing in particular — but the v2.26
352.8 kHz bench (USB + DMA + feedback all correct, no audio,
log stalled before T0/T1 could be read) is exactly the symptom
a DAC that fails to lock at the new rate would produce, and it
is still undiagnosed. The bench observable that settles it is
already in the firmware: reg 245 bit 3 TDM_DATA_VALID (T0/T1)
in the RING line (`main.c:591-593` region, `es9039q2m.h:78-82`),
plus the new v2.28 reg 1/57 readback. **Per-rate DAC verdict:
clock side exact; DAC acceptance above 48 kHz is UNKNOWN and
is the largest open item in this audit after the freeze.**

DSD note (INFERRED): alt 4 (DSD raw) has no DSD rate in the
rate list — DSD64/128 rates (2.8224/5.6448 MHz) cannot be
selected via SET_CUR. DSD instead rides the PCM rate setting:
`stream_start(alt=4)` calls `AUDIO_Start(s_sampleRate, dsd=true)`
with the current PCM rate, so "44.1 kHz + alt 4" yields
BCLK 2.8224 MHz / LRCK 44.1 kHz with reg 1 = 0x83 / reg 57 =
0x42 — the DSD64 wire arrangement. DSD128 would need the
88.2 kHz setting. This coupling is INFERRED from the code
path; no DSD bench exists in the tree's record.

---

## 5. Hardware limits — honest separation

### 5.1 FlexIO timers

- Validation in code (`audio_engine.c:1252`): timDiv must be
  exact, even, in [2, 512]. At 705.6/768 kHz timDiv = 2 — the
  floor. **With the current 98.304/90.3168 MHz roots, 768 kHz
  PCM32 is the ceiling**: the next rate up (1.536 MHz) would
  need timDiv = 1, which the firmware rejects and which the
  hardware cannot generate (a FlexIO timer divides by ≥2, so
  max BCLK = root/2 = 49.152 MHz = exactly the 768 kHz BCLK).
  VERIFIED.
- TIMCMP field headroom: TIMCMP1 max 0x03FF, TIMCMP0 max 0x3F0F
  — no field overflows at any listed rate. The 8-bit low byte
  of TIMCMP0 (`timDiv/2 − 1`, max 15) and the 16-bit TIMCMP1
  (max 1023) are both far inside their fields.
- Whether the FlexIO2 root could be raised above 98.304 MHz
  (PreDiv /4 → /2 or /1, or a higher Audio PLL) to enable
  >768 kHz is **UNKNOWN from the tree** — no FlexIO maximum
  clock frequency is stated in-tree, and pad/IO timing at
  BCLK > 49.152 MHz is uncharacterised. Do not claim it.
- BCLK 49.152 MHz pad timing (setup/hold at the DAC, signal
  integrity on D18/D17/D12 at ~50 MHz) is likewise **UNKNOWN**
  — no bench scope data above 48 kHz exists in the record.

### 5.2 eDMA

- Bandwidth at 768 kHz: 768,000 fr/s × 8 B = **6.144 MB/s** —
  trivially within eDMA capability; bytes/s is not the binding
  constraint at any rate (VERIFIED arithmetic; no eDMA limit is
  stated in-tree).
- The binding constraint is **latency, not bandwidth**: DMA
  callback every 166.7 µs at 768 kHz; refill (memcpy 1,024 B
  + DSP) must fit in the 128-frame period (32,000 core cycles
  at 192 MHz). Refill cost model (VERIFIED from code):
  60% budget = 19,200 cycles at 768 kHz, 38,400 at 384 kHz,
  76,800 at 192 kHz, 307,200 at 48 kHz
  (`refill_dma_buffer`, budget = 128 × SystemCoreClock / rate
  × 60%). Above 384 kHz all DSP is bypassed (caps, §5.4), so
  refill is memcpy-only (~1–3k cycles, INFERRED from size —
  not measured in-tree at 768 kHz), ~6–10× inside budget.
  At 352.8/384 kHz tuning-only refill is ~15k cycles estimated
  (dsp.c cycle model) vs 38,400 budget — fits. At 48 kHz the
  measured refill is 55,658 cycles (v2.27 bench) vs 307,200
  budget — fits with DSP on. The ISR itself measured 5 µs max
  at 48 kHz (isrmax 5 µs, v2.27 log); ISR cost at 768 kHz is
  **UNKNOWN** (same code path, but unmeasured — the callback
  does one submit + FRINDEX read + counters, no memcpy/DSP).
- Starve behaviour is graceful by design: if PendSV refill is
  late, the callback submits the permanent zero silence buffer
  and counts a starve (`audio_dma_callback`, silence submit) —
  audible dropout, not a stall; callbacks keep firing and the
  ring keeps draining. No rate makes the DMA itself wedge.

### 5.3 Audio PLL — achievable frequencies

- Both families are **exact** (0 ppm integer math, §1.1).
  Every listed rate divides its family root exactly (§2b).
  There is no approximated rate in the list.
- The PLLs could in principle generate other roots
  (DIV_SELECT + NUM/DENOM are programmable), but no other
  rate is advertised and no other root is computed anywhere in
  the tree. Rates outside the list (32 kHz, 22.05 kHz,
  1.536 MHz, …) are **unimplemented, not proven impossible**:
  e.g. 32 kHz would need root/(32k×64) = 48 (even, valid) from
  the 98.304 MHz root — arithmetically possible, but the
  firmware rejects it (`rate_is_supported`) and the DAC's
  acceptance below 44.1 kHz is UNKNOWN. Do not conflate
  "rejected by the list" with "impossible on hardware".

### 5.4 DAC limits

- **UNKNOWN from the tree** (datasheet absent; see §4). The
  README's datasheet citations — max MCLK 50 MHz; "a system
  clock must be present to access registers"; HW-mode table
  130FS < MCLK < 50 MHz does not apply to software mode — are
  reported in the README, not independently verified here.
  Against those citations, MCLK 705.6/768 kHz is far inside
  the 50 MHz absolute max, and the fixed-MCLK design matches
  stock. The DAC's FS range, DPLL lock range at LRCK 705.6/
  768 kHz, and DPLL BW 4 suitability at those rates are all
  UNKNOWN and are bench questions (T-bit + sound).
- DAC volume/mute/filter/DPLL writes are rate-independent and
  work at every rate in code (I2C 100 kHz, LPI2C3).

### 5.5 DSP caps (rate-dependent by design, not a clock limit)

`dsp.h:54-59`: PEQ ≤ 192 kHz, tuning ≤ 384 kHz, all DSP off
above 384 kHz (bit-perfect passthrough). `DSP_OnRateChange`
(`dsp.c:70-88`) recomputes coefficients on every start and
clears filter state — no stale-coefficient path exists in code.
The caps derive from a 96 MHz-core analytical cycle model
(`dsp.c:14-38`, explicitly "estimates, not measurements") and
were deliberately left unchanged at the 192 MHz core, so they
are conservative by ~2× (`dsp.h:31-42`). The runtime 60%
bypass (`refill_dma_buffer`) is the safety net if a refill
ever exceeds budget. DSP state therefore cannot explain a
rate-change freeze or a no-audio-above-48 kHz symptom except
via the documented bypass (which produces passthrough audio,
not silence). VERIFIED.

### 5.6 What is impossible vs unimplemented

| Item | Verdict |
|---|---|
| PCM32 above 768 kHz on the current roots | **Impossible as configured** — timDiv floor 2, BCLK ceiling root/2. Would need a root change (feasibility UNKNOWN). |
| 705.6/768 kHz themselves | Possible on paper (timDiv 2, exact); thinnest margins (§2c, §3). Bench-unproven above 48 kHz. |
| Rates outside the 10-list (e.g. 32 kHz) | **Unimplemented** (rejected by `rate_is_supported` + GET_RANGE). Some are arithmetically possible; DAC acceptance UNKNOWN. |
| FS operation above 176.4 kHz PCM32 | **Impossible on FS** (bandwidth), but the device is HS — moot. |
| DAC acceptance at 352.8–768 kHz | **UNKNOWN** — no datasheet, no bench. The single biggest hardware unknown. |
| FlexIO root above 98.304 MHz | **UNKNOWN** — no max stated in-tree. |

---

## 6. Comparison vs v2.16-fixed — what v2.28 changed in the clock tree

Diff scope: `board.c`, `board.h`, `audio_engine.c`,
`audio_engine.h` (all other clock-adjacent files identical or
unrelated). VERIFIED by direct diff.

| Area | v2.16-fixed (MCLK30 era) | v2.28 (mclk45) | Effect |
|---|---|---|---|
| Core | ARM PLL 768 MHz /8 → 96 MHz; AHB /2 = 48 MHz; IPG /2 = 24 MHz (`board.c:40-41`) | ARM PLL 768 MHz /4 → **192 MHz**; AHB /1 = 192 MHz; IPG /8 = 24 MHz (`board.c:53-55`) | Fixes the 2×-slow firmware time base that created the MCLK30 false hypothesis. IPG (LPI2C/UART/GPT) unchanged at 24 MHz. `DS03_CORE_CLOCK_HZ` is now `SystemCoreClock`, not a hardcoded 96 MHz (`board.h:44-45`). |
| FlexIO2 root | Audio PLL /8 /2 = **49.152 MHz** (48k) / **45.1584 MHz** (44.1k); `CLOCK_SetDiv(Flexio2PreDiv, 7)` (`board.c:59-61`) | Audio PLL **/4** /2 = **98.304 MHz** / **90.3168 MHz**; `CLOCK_SetDiv(Flexio2PreDiv, 3)` (`board.c:65-72`) | Doubled root (MCLK43). timDiv doubles at every rate; BCLK/LRCK/MCLK frequencies unchanged at a given rate. |
| Audio PLL values | Identical: 32/768/1000 and 30/66/625 (`audio_engine.c:29-33` both trees) | Identical | No PLL change. Both families exact in both versions. |
| PLL switch | `CLOCK_InitAudioPll` via SDK — **unbounded** lock wait (`audio_pll_set_family`, v2.16-fixed `:199-226`); `void` return, no failure path | Bounded replication, 1,000,000 polls, `bool` return, start aborts on timeout (`audio_engine.c:278-345`) | Removes a proven unbounded wait from the rate-change path (MCLK43). A PLL lock failure now fails the start instead of freezing the main loop. |
| Rate list | 8 rates: 44.1–384k (`audio_engine.c:53-56`) | **10 rates**: +705.6k, +768k (`audio_engine.c:56-61`) | The two rates whose timDiv was 1 at the old root are now valid at timDiv 2. |
| TIMCMP (StockClocks) | 0x1FF / 0x3F07 / 0x3F00 (`:733-739`) | 0x03FF / 0x3F0F / 0x7F00 (`:1011-1017`) | Each divider doubled; same frequencies at the doubled root. TIMCFG/TIMCTL/SHIFTCTL values identical. |
| TIMCMP (AUDIO_Start) | `timDivComp = timDiv * 2`; `SetFormat(rate/2)` (`:958,971`); TIMCMP 0x3F0F/0x03FF at 48 kHz = half rate | `timDivComp = timDiv`; `SetFormat(rate)` (`:1290,1303`); TIMCMP 0x3F0F/0x03FF at 48 kHz = correct rate at the doubled root | MCLK30 reverted (MCLK42). Note the trap: the 48 kHz TIMCMP *values* are numerically identical in both versions (0x3F0F/0x03FF) but mean opposite things — half-rate at the 49.152 MHz root, correct-rate at the 98.304 MHz root. TIMCMP values alone do not diagnose rate; root + TIMCMP together do. |
| DIV ERR validation | Same shape (exact / even / 2..512) on the halved rate | Same validation on the requested rate (`:1243-1260`) | At 768 kHz the validation sits exactly at its lower bound (timDiv 2). |
| Root measurement | `measure_flexio2_root_hz` present, same register math; expected roots 49.152/45.1584 MHz; tolerance 4,915 Hz (100 ppm) | Same function; expected roots 98.304/90.3168 MHz; tolerance 9,830 Hz (100 ppm of 98.304 MHz) | Same design. Note the tolerance is an absolute 9,830 Hz for both families in v2.28 — 100 ppm at 98.304 MHz but ~109 ppm at 90.3168 MHz. Cosmetic asymmetry, warning-only. |
| MCLK | TIMCMP2 0x3F00 → /64 → 768 kHz at 49.152 MHz root | TIMCMP2 0x7F00 → /128 → 768 kHz at 98.304 MHz root (705.6 kHz at 90.3168 MHz) | Same MCLK frequencies. |
| Feedback | Same structure (FRINDEX instant, 7/8 filter, `err×4` trim, ±5%/±10% clamps) — the feedback code is unchanged in shape between the trees | Same | The §3 trim-authority analysis applies equally to v2.16; it was not introduced by v2.28. |
| DAC per-rate | `dac_set_mode` reg 1/57/86 on start; boot-only init | Identical | No change. |
| USB descriptors | Same 377-byte config, same alts, same 776/582/388 endpoints, same 10… (8 in v2.16 — GET_RANGE listed 8 rates) | Same descriptors; GET_RANGE now lists 10 rates | Endpoint sizing already accommodated 768 kHz in v2.16's descriptors (776 B); only the rate list grew. |

**Trace of the doubled root through every rate (VERIFIED):**
root ×2 and timDiv ×2 at every rate; BCLK = root/timDiv
unchanged; LRCK = root/(64×timDiv) unchanged; TIMCMP0 low byte
`timDiv/2−1` and TIMCMP1 `32×timDiv−1` each double in the
(CMP+1) sense (e.g. 48 kHz: TIMCMP1 511→1023, TIMCMP0 low 7→15);
MCLK divider 64→128, frequency unchanged per family. The
doubling is a pure clock change, not a timDiv fudge — it is
exactly what makes 705.6/768 kHz possible, and it changes
nothing at 48 kHz except the divider values (which is why the
v2.27 48 kHz bench numbers match the v2.25 ones: interval 2666 µs,
cbrate 375/s, ring ~4100, fb 0x00060000 in both).

---

## 7. What this means for Omar's 2026-11-23 01:50 report

("Works only at 48 kHz; changing the rate freezes; not stable.")

1. **"Works only at 48 kHz"** — consistent with this audit:
   48 kHz is the only rate with a clean bench pass in the
   record (v2.25, v2.27, and now v2.28). The clock math says
   the other nine rates should work; the bench has not shown
   them working, and the v2.26 352.8 kHz datapoint (clocks
   correct, no audio) points downstream of the clock tree
   (DAC lock / mute / volume / amp), not at a divider.
2. **"Changing the rate freezes"** — not explainable by the
   clock tree on static evidence. Every clock operation on the
   rate-change path is bounded or validated: PLL switch ≤
   1M polls with a failure return; DIV ERR paths return with
   the DMA IRQ re-enabled (MCLK44); TIMCMP exact at all rates;
   `dac_set_mode` failure is non-fatal; `DSP_OnRateChange`
   runs while the stream is stopped with the DMA IRQ disabled.
   The v2.27 log shows the freeze *between* `stream_stop()`
   returning and the next SetInterface/SET_CUR being processed
   — i.e. before `AUDIO_Start` runs at all. The v2.28 fault
   handler + heartbeat/task marker exist precisely to capture
   this: the next freeze's OLED FAULT display (HFSR/CFSR/PC)
   or last RING line (`hb`, `task`) is the evidence that
   decides hard-fault vs loop vs storm. **Do not re-open the
   clock tree for the freeze until that bench data exists.**
3. **"Not stable"** — at 48 kHz the v2.27 log already showed
   repeated "CDC send timeout, recovered" (log-path
   instability, not clock). Above 48 kHz there is no v2.28
   bench data to judge stability against; the thinnest
   margins (§2b endpoint 99% full at 768 kHz, §3.2 trim
   ±0.26%, §2b ring 10.7 ms) are where instability would
   first show, and the RING/FB/UF/REG lines are the
   instruments that would show it.

## 8. Open items / bench checks (clock side)

1. **Scope LRCK/BCLK at 96 kHz and 768 kHz** (one probe each):
   expect 96 kHz / 6.144 MHz and 768 kHz / 49.152 MHz. This
   is the direct proof the §2 table holds above 48 kHz.
2. **RING line at 352.8 kHz and 768 kHz:** expect interval
   362.8 µs / 166.7 µs, cbrate 2756 / 6000 /s, ring settling
   near 4096, ovr 0, fb 0x2C1999 / 0x600000, T1. Any interval
   at 2× the expected value means the drain is at half rate
   (MCLK30-style) — the clock tree says this cannot happen,
   so it would point at the timer hardware, not the code.
3. **T-bit at every rate above 48 kHz** (reg 245 bit 3 in the
   RING line): T1 = DAC sees valid I2S at that rate; T0 with
   a healthy ring = DAC not locking — the §4 unknown, and the
   prime suspect for "no audio above 48 kHz".
4. **Reg 1/57 readback on the first start at 96 kHz / 192 kHz
   / 768 kHz** (new in v2.28): must read reg1 0x81, reg57
   0xC0 for PCM. Any other value = the `dac_set_mode` write
   failed after the rate change (the v2.27 static-noise
   hypothesis).
5. **Ring behaviour at 768 kHz over 60 s:** watch `ovr` and
   ring excursions. If the ring repeatedly nears 0/8191 while
   `fb` stays near nominal, the §3.2 trim-authority limit is
   the mechanism, and the fix is a rate-scaled trim
   (e.g. `corr = err × (nominal/393216) × 4`, so trim authority
   stays ±4.17% at every rate) — a proposal only, not applied.
6. **If a freeze recurs:** report the OLED FAULT values
   (HFSR/CFSR/PC) or the last RING line's `hb`/`task` — that
   is the freeze evidence; the clock tree needs no further
   static work until then.

## 9. Sources (all paths VERIFIED read)

- Clock config: `src/board.c:26-115`, `src/board.h:36-56`.
- PLL switch + root measure + TIMCMP: `src/audio_engine.c:28-61`
  (rates/constants), `:236-240` (family test), `:278-345` (PLL),
  `:377-475` (root measure), `:1008-1018` (StockClocks values),
  `:1085-1460` (`AUDIO_Start`), `:490-515` (`dac_set_mode`).
- Ring/DMA: `src/audio_engine.h:60-68` (8192/4096/128),
  `src/audio_engine.c:640-840` (callback/PendSV/refill).
- Feedback: `src/usb_audio.c:351-356` (nominal), `:570-668`
  (update/send), `:1765-1784` (8 ms cadence).
- Descriptors/rates: `src/usb_descriptors.c` (377 B config,
  alts, endpoints), `src/usb_audio.c:888-977` (SET_CUR/GET_RANGE).
- DAC init/mode: `src/es9039q2m.c:641-816`, `:903-917`;
  `src/es9039q2m.h:45-87`.
- DSP caps: `src/dsp.h:31-59`, `src/dsp.c:70-88`.
- v2.16-fixed counterparts: same files under
  `~/workspace/meow-v216-fixed/src/`.
- SDK cross-checks: `~/workspace/ds03-port/mcux-sdk/drivers/flexio/i2s/fsl_flexio_i2s.c:356-376`
  (MasterSetFormat formula),
  `~/workspace/ds03-port/mcux-sdk/devices/MIMXRT1052/drivers/fsl_clock.c:718-800`
  (CLOCK_InitAudioPll), `:995-1012` (GetPllFreq audio).
- Bench record: v2.28 `README.md` ("What changed vs mclk44",
  v2.27 bench result, expected numbers per rate);
  `~/workspace/meow-v216-fixed/RING_FULL_DIAGNOSIS.md` (§0–§2, §5).

## 10. Verdict summary

- **Clock tree: CORRECT on paper at all 10 rates.** Exact PLL
  math (0 ppm), exact dividers, no overflow, no out-of-range
  value, SDK-confirmed formulas, bounded PLL switch, warning-only
  ROOT ERR with measured-root dividers.
- **"MCLK45": no clock experiment.** Sequential build number;
  the clock state is MCLK43 (doubled root) + MCLK42 (MCLK30
  revert) + bounded PLL, inherited unchanged into v2.28.
- **MCLK30: resolved as failed, correctly reverted.** The v2.12
  2× reading was a 48 MHz-core firmware-time artifact; the
  v2.24/v2.27 benches with a true 192 MHz time base prove
  uncompensated TIMCMP is correct. Nothing hardware changed.
- **Feedback: rate measurement correct everywhere; servo
  authority collapses with rate** (±4.17% → ±0.26% trim;
  8 ms cadence vs 10.7 ms ring at 768 kHz). Adequate for
  ppm errors; cannot rescue %‑level transients at 768 kHz.
- **DAC per-rate: not reprogrammed** (reg 1/57/86 only);
  auto-detect is a comment claim, not a verified mechanism.
  **DAC acceptance above 48 kHz is UNKNOWN** (datasheet absent
  from this VM) and is the largest open hardware question.
- **Rate-change freeze: not a clock-tree failure on static
  evidence.** Needs the v2.28 fault/heartbeat bench data.
- **Impossible on this hardware as configured:** PCM32 above
  768 kHz (timDiv floor 2 / BCLK ceiling root/2). Everything
  else in the list is possible on paper and bench-unproven
  above 48 kHz.
