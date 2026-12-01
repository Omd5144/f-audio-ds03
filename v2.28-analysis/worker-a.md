# Worker A — DS03 v2.28 (mclk45) inventory + diff vs v2.16-fixed

**Scope:** read-only. Nothing modified, nothing built. No ARM toolchain exists on this VM, so no disassembly was possible; ELF checks are `strings` + timestamps only.
**Subject tree:** `~/workspace/meow-v228/ds03-meow-mclk45/` (extracted from `~/workspace/user/files/meow-full-build-v2.28.zip`)
**Reference tree:** `~/workspace/meow-v216-fixed/` (the tree that produced the bench-confirmed DAC-init fix)
**Pristine tree:** `~/workspace/meow-v216/` (read: `DIAGNOSIS.md`; also read `BUILD_REPORT.md` and `RING_FULL_DIAGNOSIS.md` in the fixed tree)

Conventions: **VERIFIED** = I saw it in the file named. **INFERRED** = follows from the evidence but not directly observed (e.g. second-hand bench text in the README).

---

## 1. Inventory of v2.28

### 1.1 Identity / version strings (VERIFIED)

| Item | Value |
|---|---|
| README header | `# DS03 Meow v2 non-XIP MCLK45 (MEOW-DS03-V2-MCLK45)` — `README.md:1` |
| Target | `ds03_meow_mclk45`, `build/ds03_meow_mclk45.bin` (131,072 B) — `README.md:3` |
| Delivered as | "meow full build v2.28" (`~/workspace/meow-full-build-v2.28.zip`) — `README.md:5` |
| Base | mclk44/v2.27; "This build is the next one, mclk45/v2.28" — `README.md:6-10` |
| main.c banner | `DBGLOG_Printf("BOOT", "DS03 Meow v2 non-XIP MCLK45 start")` — `src/main.c:259`; `DBG_Puts("DS03 Meow v2 non-XIP (MEOW-DS03-V2-MCLK45)\r\n")` — `src/main.c:267` |
| Makefile target | `TARGET = ds03_meow_mclk45` — `Makefile:121`; verify runs `tools/verify_mclk45.py` — `Makefile:348` |

### 1.2 Prebuilt outputs (VERIFIED)

| File | Size | SHA256 | mtime (UTC) |
|---|---|---|---|
| `build/ds03_meow_mclk45.bin` | 131,072 B | `9e93254efe8c2d392ff2d62f8ad5a4e75c59fced769af4b7181157adeb5c6cac` | 2026-11-22 20:10:58 |
| `build/ds03_meow_mclk45.elf` | 436,732 B | `003d3fac4790a2396b4897c8340b4131cb857500f39c36cd85eda0f842769015` | 2026-11-22 20:10:58 |

Both hashes match the task statement exactly. The zip's SHA256 also matches: `2696c02b49078fb1b28bfc0d81e27a78b0962d39154f8b7dfb2afc698e7f4319` (1,603,601 B).

**Zip vs extracted tree (VERIFIED):** the zip contains exactly the extracted tree — same file list, same sizes, same timestamps (e.g. `build/ds03_meow_mclk45.elf` 436,732 B at 2026-11-22 20:10:58 in both). No extra files, no `meow-full-build-v2.28.bin` loose file inside the zip despite `README.md:5` mentioning that path.

### 1.3 Full file list with sizes (VERIFIED — `find` + `ls -l`)

Tree total 5.8 MB. 69 files:

- Root: `DIFF_VS_MCLK38.txt` 20,641; `DIFF_VS_MCLK39.txt` 32,107; `DIFF_VS_MLK39.txt` 32,107; `DIFF_VS_MLK40.txt` 741,955; `DIFF_VS_MLK41.txt` 682,974; `DIFF_VS_MLK43.txt` 714,311; `DIFF_VS_MLK44.txt` 728,389; `Makefile` 16,221; `README.md` 156,761.
- `build/`: `.bin` 131,072; `.elf` 436,732. **No `.hex`, no `.map` shipped** (v2.16-fixed shipped `.hex` + `.map`; v2.28 does not).
- `linker/`: `MIMXRT1052xxxxx_flexspi_nor.ld` 8,799; `ds03_meow_nx.ld` 14,126.
- `src/` (35 files): `amp.c` 3,817; `amp.h` 3,836; `audio_engine.c` 75,854; `audio_engine.h` 13,102; `board.c` 10,162; `board.h` 3,702; `boot_hdr.c` 3,272; `dbg_uart.c` 1,031; `dbg_uart.h` 689; `dbglog.c` 22,198; `dbglog.h` 4,220; `diag2_probe.c` 1,842; `diag2_probe.h` 2,497; `ds03_config.h` 10,436; `ds03_gpio.c` 7,208; `ds03_gpio.h` 4,268; `dsp.c` 5,796; `dsp.h` 4,508; `es9039q2m.c` 34,268; `es9039q2m.h` 12,921; `fault.c` 3,156 (NEW in mclk45); `fault.h` 1,720 (NEW); `flexspi_nor_config.c` 4,695; `font5x7.h` 9,079; `main.c` 39,272; `mclk_diag.c` 14,735; `mclk_diag.h` 8,346; `peq_ctrl.c` 32,865; `peq_ctrl.h` 5,519; `preset_flash.c` 19,842; `preset_flash.h` 4,411; `ssd1306.c` 8,700; `ssd1306.h` 2,992; `ui.c` 39,528; `ui.h` 2,614; `usb_audio.c` 75,824; `usb_audio.h` 7,501; `usb_descriptors.c` 15,696; `usb_descriptors.h` 3,056; `usb_device_config.h` 4,145; `usb_phy_nochg.c` 2,805; `usb_phy_nochg.h` 3,240.
- `src/dsp/`: `peq.h` 11,891; `peq_coeff.cpp` 6,758; `peq_dsp.cpp` 29,192; `peq_int.h` 2,348; `tuning.cpp` 7,320; `tuning.h` 2,975.
- `src/usb_cdc/`: `usb_device_cdc_acm.c` 41,429; `usb_device_cdc_acm.h` 17,184.
- `tools/`: `verify_dac.py` 53,291; `verify_mclk5.py` 74,765; `verify_mclk7.py` 88,485; `verify_mclk9.py` 98,946; `verify_mclk14.py` 118,671; `verify_mclk15.py` 123,129; `verify_mclk16.py` 126,847; `verify_mclk17.py` 132,810; `verify_mclk23.py` 172,092; `verify_mclk24.py` 175,204; `verify_mclk45.py` 342,037 (6,849 lines). **No `verify_mclk33.py`** (replaced by `verify_mclk45.py`); also absent: `verify_mclk25.py`–`verify_mclk44.py` (only `verify_mclk44.py` is mentioned as removed, `README.md:45-47`).

### 1.4 DIFF files present (VERIFIED)

| File | Lines | Bytes | Format |
|---|---|---|---|
| `DIFF_VS_MCLK38.txt` | 446 | 20,641 | `=== Modified:` style, `--- mclk38/...` headers, no timestamps |
| `DIFF_VS_MCLK39.txt` | 664 | 32,107 | `=== MODIFIED:` style, `--- mclk39/...` headers, no timestamps |
| `DIFF_VS_MLK39.txt` | 664 | 32,107 | **Byte-identical to `DIFF_VS_MCLK39.txt`** (`cmp` clean) — same mclk39→mclk40 diff under two names |
| `DIFF_VS_MLK40.txt` | 14,714 | 741,955 | `diff -ruN --exclude=build` with timestamps |
| `DIFF_VS_MLK41.txt` | 13,414 | 682,974 | `diff -ruN --exclude=build` with timestamps |
| `DIFF_VS_MLK43.txt` | 14,059 | 714,311 | `diff -ruN` with extra `--exclude=DIFF_VS_MLK42.txt --exclude=DIFF_VS_MLK43.txt` |
| `DIFF_VS_MLK44.txt` | 14,327 | 728,389 | `diff -ruN --exclude=build` with timestamps |

**Naming inconsistency (VERIFIED):** the filename is the "from" version in every case (e.g. `DIFF_VS_MLK44.txt` diffs mclk44→mclk45), but the prefix flips between `MCLK` (38, 39) and `MLK` (39–44, missing the C), and the mclk39→mclk40 step exists twice under both spellings. **Missing steps:** there is **no `DIFF_VS_MLK42.txt`** (mclk42→mclk43) and no diff at all for mclk33→mclk38 in this tree (the fixed tree holds only `DIFF_VS_MCLK32.txt`). The diff formats also change across files (three different header styles), so they were not all generated by one command.

---

## 2. Diff v2.28 vs v2.16-fixed (`diff -rq`, then full unified diffs read)

`diff -rq -x build` between the two trees: **17 files differ, 2 files are new in v2.28, 1 file exists only in the fixed tree.** (The fixed tree's `build/` contains `.o` files + `ds03_meow_mclk33.{bin,elf,hex,map}`; v2.28's `build/` contains only `.bin` + `.elf`. Worker files `worker-*.md`, `BUILD_REPORT.md`, `RING_FULL_DIAGNOSIS.md`, `DIAGNOSIS.md`, `build-20261122-2212.log`, `es9039q2m-fixed.{o,dis}`, `build-fixed-2.15-attempt.log` in the fixed tree are not source and are excluded from the comparison.)

### 2.1 Files byte-identical (VERIFIED by `cmp`)

Linkers: `linker/MIMXRT1052xxxxx_flexspi_nor.ld`, `linker/ds03_meow_nx.ld`. Sources: `src/amp.c/.h`, `src/dbg_uart.c/.h`, `src/diag2_probe.c/.h`, **`src/ds03_config.h`**, `src/ds03_gpio.c/.h`, `src/dsp.c`, `src/dsp/peq.h`, `src/dsp/peq_coeff.cpp`, `src/dsp/peq_dsp.cpp`, `src/dsp/peq_int.h`, `src/dsp/tuning.cpp/.h`, `src/flexspi_nor_config.c`, `src/font5x7.h`, `src/mclk_diag.h`, `src/peq_ctrl.h`, `src/preset_flash.c/.h`, `src/ssd1306.c/.h`, `src/ui.h`, `src/usb_cdc/usb_device_cdc_acm.c/.h`, `src/usb_descriptors.c/.h`, `src/usb_device_config.h`, `src/usb_phy_nochg.c/.h`. Tools: all `verify_mclk*.py` except 33/45, and `verify_dac.py`, are identical between the trees.

Notable: **`src/ds03_config.h` is unchanged** — GPIO detect levels, amp mapping, all config defines are exactly as in v2.16-fixed.

### 2.2 Changed files, one line per change cluster (all VERIFIED from the unified diffs)

**`src/es9039q2m.c` (99 diff lines) — the DAC-init fix is REVERTED (see §4 for full verdict):**
- Header comment `src/es9039q2m.c:6-12`: chip-ID line changed to "chip ID is reg 225 = 0x63, not reg 64" (the 0x50/0x52 mention deleted).
- Detect comment `src/es9039q2m.c:361-372`: the stock-map comment (citing verified stock disassembly) replaced with "CORRECTION to the brief … the brief's reg 0xE1 table is SWAPPED … datasheet v0.1.3 says register 225 = 0x63 for the ES9039Q2M, and the V2.21 audit confirms".
- Detect print strings `src/es9039q2m.c:384,389`: 0x50/0x52 now prints `"ES9039PRO (0x9039)\r\n"`, 0x63 now prints `"ES9039Q2M (0x90391)\r\n"` — the labels are swapped back to the v2.16-pristine reading.
- `init_es9039q2m()` `src/es9039q2m.c:641`: signature reverted from `init_es9039q2m(int chipCode)` to `init_es9039q2m(void)`; the PRO-gate comment removed.
- Reg 58 write `src/es9039q2m.c:761-766`: the `if (chipCode == 0x90391)` gate is gone; `reg 58 |= 0x40` (BCK_INV) is now written **unconditionally**, with the comment "Reg 58 bit 6 BCK_INV = 1, ES9039Q2M only (stock 0xb4c0). The old code never wrote reg 58."
- Dispatch `src/es9039q2m.c:890-917`: `case 0x9039:` deleted; only `case 0x90391:` runs the init; 0x9039 now falls to `default:` → fail step 11, "init branch not ported, init skipped", return false. The dispatch comment now lists ES9039PRO among the unported chips.

**`src/es9039q2m.h` (52 diff lines):**
- Macro labels `src/es9039q2m.h:33-34`: `0x9039` now `/* ES9039PRO */`, `0x90391` now `/* ES9039Q2M */` (swapped back).
- Detect doc `src/es9039q2m.h:96-101`: reg-225 map now "0x50/0x52=ES9039PRO 0x9039, 0x63=ES9039Q2M 0x90391", called "the CORRECTED one (datasheet reg 225 = 0x63 … V2.21 audit)".
- Init doc `src/es9039q2m.h:115-117`: "ES9039Q2M (0x90391)" only; reg 58 BCK_INV no longer "for the PRO (0x90391) only" — now ungated.
- Step-11 / never-ran comments `src/es9039q2m.h:162,195,213,229`: "non-9039/90391" → "non-90391" throughout; "never on the DS03 (0x9039)" → "(0x90391)".

**`src/audio_engine.c` (1,059 diff lines — the largest code diff):**
- FlexIO2 root doubled: `DS03_FLEXIO2_ROOT_48K_HZ` 49,152,000 → 98,304,000, 44K1 45,158,400 → 90,316,800; tolerance 4,915 → 9,830 Hz (`audio_engine.c:36-46`, MCLK43).
- Rate list restored to 10 rates: 705,600 and 768,000 Hz back in `g_ds03AudioRates[]` (`audio_engine.c:56-60`, MCLK43).
- Triple DMA buffering replaces ping-pong: `s_dmaBuf[3]`, `s_bufState[]`, `s_inFlight[4]` FIFO, `s_silenceBuf`, `s_refillPending`, `s_starveCount`, `s_isrMaxCycles/Us` (`audio_engine.c:70-100`, MCLK41 step 3).
- FRINDEX ground-truth instrumentation: `s_frPrevIndex/TotalUf/TotalCb/StartCompFrames/StartUf/StartValid` (`audio_engine.c:104-115`, MCLK41 step 1a).
- `s_totalWritten` producer counter added (`audio_engine.c:120-126`, MCLK38-DIAG).
- DWT interval conversion now uses `DS03_CORE_CLOCK_HZ` (192 MHz) instead of hardcoded 96 MHz (`audio_engine.c:90-99`).
- `audio_pll_set_family()` rewritten (`audio_engine.c:256-330`, MCLK43): SDK `CLOCK_InitAudioPll` replaced by a line-for-line register replication with a **bounded** PLL lock wait (`DS03_AUDIO_PLL_LOCK_MAX_POLLS` = 1,000,000, ~30–50 ms); returns `bool`, fails gracefully instead of hanging the main loop on a lock timeout.
- `dac_set_mode()` PCM value reg 1: **0x80 → 0x81** (`audio_engine.c:502-505`, MCLK41): keeps reg 1 bit 0 (ENABLE_TDM_DECODE) set, matching stock's effective value; the 0x80 write is blamed for the v2.23 bench symptom (T0, no sound despite correct DMA rate/feedback).
- New `PendSV_Handler()` (`audio_engine.c:606-631`, MCLK41 step 3): refill + DSP moved out of the DMA ISR into PendSV (priority 6).
- `audio_dma_callback()` rewritten (`audio_engine.c:633-795`): ISR-time measurement (DWT, <50 µs requirement), FRINDEX delta accumulation, in-flight FIFO pop, READY-buffer submit or silence-buffer submit on starve, PendSV pend on exit. No memcpy/DSP/log in the ISR anymore.
- Stock FlexIO2 TIMCMP constants doubled (`audio_engine.c:1011-1017`, MCLK43): TIMCMP1 0x1FF → 0x3FF, TIMCMP0 0x3F07 → 0x3F0F, TIMCMP2 0x3F00 → 0x7F00 (same frequencies at the doubled root; MCLK stays 768 kHz).
- `AUDIO_Start()` runs with the DMA IRQ disabled throughout (MCLK43 Goal 1, `audio_engine.c:1110-1160`): `NVIC_DisableIRQ` + clear-pending + `PENDSVCLR` at entry, handle re-create, IRQ re-enabled after both submits; **MCLK44: IRQ re-enabled on EVERY return path, including all failure returns** (PLL fail, DIV ERR, TIMCMP mismatch, submit fail) — before mclk44 a failed start left the IRQ masked.
- MCLK30 half-rate experiment **REVERTED** (`audio_engine.c:1258-1300`, MCLK42): `timDivComp = timDiv` (was `timDiv * 2`); `SetFormatEDMA` now passed the requested rate, not `sampleRate_Hz / 2`. Comment records the v2.24 bench proof (ufpcb 42.66, fr1000 3001, interval 5333 µs at 48 kHz = exactly half rate; the v2.12 "2×" reading was a 2×-slow firmware time base, core really 48 MHz vs assumed 96 MHz).
- `AUDIO_Stop()` is now IRQ-excluded too (`audio_engine.c:1459-1490`, MCLK43/44): disables DMA IRQ first, clears PendSV, resets triple-buffer state, then aborts.
- `AUDIO_WriteFrames()` refuses writes while `!s_running` (`audio_engine.c:1528-1538`, MCLK43 Goal 1) and increments `s_totalWritten` (`:1574`).
- New getters (`audio_engine.c:1622-1771+`, MCLK38/41): `AUDIO_GetCompletedFrames`, `AUDIO_GetTotalWritten`, `AUDIO_GetUframesPerCallbackAvgX100`, `AUDIO_GetFramesPer1000Uframes`, `AUDIO_GetDmaIsrMaxUs`, `AUDIO_GetDmaStarveCount`, `AUDIO_GetFlexioShifterr`, `AUDIO_GetFlexioTimcmp2`, `AUDIO_GetFlexioTimctl`, `AUDIO_GetCcmCscmr2/Cs1cdr/Cbcdr/Cbcmr`, `AUDIO_GetPllAudio/Num/Denom`, `AUDIO_GetEdmaTcdUsed`, `AUDIO_GetFlexio2RootComputedHz`.
- `AUDIO_Init()` root check now expects 98.304 MHz (`audio_engine.c:914-927`).

**`src/audio_engine.h` (149 diff lines):**
- Clocking doc: root Audio PLL /4 /2, 98.304/90.3168 MHz, 10 rates, 768 kHz max (`audio_engine.h:9-46`).
- Triple-buffer defines `DS03_AUDIO_DMA_BUF_COUNT (3U)`, `DS03_AUDIO_BUF_FREE/READY/PLAYING/SILENCE` (`audio_engine.h:82-92`, MCLK41 step 3).
- Declarations for all the new getters above (`audio_engine.h:178-179, 228-268`); rate-list comment still says "The 8 sample rates" (stale — the list is now 10).

**`src/board.c` (42 diff lines, MCLK41 step 2):**
- Core 96 → **192 MHz**: `CLOCK_SetDiv(kCLOCK_ArmDiv, 3)` (/4), AHB /1, IPG /8 (`board.c:40-47`); comment: AHB 192 MHz, IPG stays 24 MHz so LPI2C/UART/GPT timing is unchanged.
- FlexIO2 root: `FlexIO2PreDiv` /8 → **/4** (`board.c:62-70`, MCLK43); FlexIO2Div stays /2; MCLK timer re-divided /128 so MCLK stays 768 kHz.

**`src/board.h` (49 diff lines, MCLK41 step 2):**
- `DS03_CORE_CLOCK_HZ` is now `(SystemCoreClock)`, never a hardcoded guess (`board.h:36-45`); `DS03_AHB_CLOCK_HZ` 48 MHz → 192 MHz; `DS03_FLEXIO2_CLOCK_HZ` 49,152,000 → 98,304,000; clock-plan doc updated (ARM /4, AHB /1, IPG /8, FlexIO2 /4 /2, TIMCMP2 0x7F00 → /128).

**`src/boot_hdr.c` (4 diff lines):** comment only — boot-data size comment "(whole image, MCLK33)" → "(whole image, MCLK41)"; the value 0x00020000 is unchanged (`boot_hdr.c:66`).

**`src/dbglog.c` (277 diff lines, MCLK34–36, MCLK44):**
- Header doc rewritten: MCLK34 no-DTR-gate (webuart.app never sets DTR); MCLK35 ZLP removal + 100 ms timeout; MCLK41 REMOVED the timeout (assumed short DMA ISR would prevent lost SendResponse); **MCLK44 RESTORED the 100 ms timeout** after the v2.26 bench proved the assumption wrong (20.08 s USBPcap capture: zero EP 0x83 packets while audio feedback flowed).
- `s_sendStartMs` added (`dbglog.c:126-129`, MCLK44); `s_lastSendStatus`/`s_sendAttempts` added (`dbglog.c:136-142`, MCLK36 diag).
- New getters `DBGLOG_GetCount/IsSending/GetLastSendStatus/GetSendAttempts` (`dbglog.c:422-442`).
- New `dbglog_peek()` / `dbglog_commit()` (`dbglog.c:471-517`, MCLK44): peek-then-commit — bytes leave the ring only after a successful send, so a Busy/Error return retries instead of dropping up to 64 B per iteration.
- `DBGLOG_Task()` rewritten (`dbglog.c:533-642`): waits for `USB_AUDIO_IsConfigured()` (MCLK35), 100 ms stuck-send timeout recovery with "CDC send timeout, recovered" log, CDC send now passes endpoint **NUMBER** 3 (`DS03_USB_EP_CDC_BULK_IN_NUM`) not address 0x83 (MCLK37 — passing 0x83 never matched the class driver's `bulkIn.ep`, so every send returned `kStatus_USB_Error` and nothing was ever primed in mclk31–mclk36), "send busy, retry …" / "send error …, retry …" wording (was "dropped").

**`src/dbglog.h` (42 diff lines):** doc updated (no DTR wait, no send before configuration, 100 ms recovery); MCLK36 getter declarations added (`dbglog.h:60-73`).

**`src/dsp.h` (7 diff lines):** rate-cap comment — caps derived at 96 MHz are UNCHANGED at 192 MHz, "so they are now conservative" (`dsp.h:31-35`).

**`src/main.c` (251 diff lines):**
- Header doc: "192 MHz core … FlexIO2 root 98.304 MHz, MCLK43 doubled" (`main.c:18-19`); USB identity comment MCLK33 → MCLK43 (`main.c:5`).
- New statics `s_mainLoopHeartbeat` / `s_mainLoopTask` (`main.c:102-108`, MCLK45).
- New `measure_core_freq_gpt()` (`main.c:137-208`, MCLK41 step 1d): measures the real core frequency with DWT over a 100 ms interval timed by GPT1 on the 24 MHz crystal; called at boot, prints "core: measured … CLOCK_GetCpuClkFreq … configured …" to UART + CDC (`main.c:275-289`).
- Clock-check warnings now say 192 MHz / 98.304 MHz (`main.c:230,234`); boot banner "cpu freq = 192 MHz" (`main.c:270`).
- Main loop: heartbeat increment + task marker (1 = USB task, 2 = log drain, 3 = UI task, 4 = status block) around the four tasks (`main.c:666-688`, MCLK45).
- RING line extended (`main.c:728`): adds `comp %lu wr %lu hb %lu task %lu` (completed frames, total written, heartbeat, task marker).
- New 1 s `FB` diagnostic line (`main.c:741-757`, MCLK41 step 5): sof/fbu/uf/inst/filt/fb/soflost/sofdup.
- New 1 s `UF` line (`main.c:758-774`, MCLK41 step 1a): ufpcb/fr1000/isrmax/starve.
- New 1 s `REG` line (`main.c:775-803`, MCLK41 step 1c): shifterr, cmp0/1/2, ctl0/1/2, cscmr2, cs1cdr, cbcdr, cbcmr, pll/num/denom, root, tcd.

**`src/mclk_diag.c` (18 diff lines):** only the FlexIO2 timer-expectation values changed (`mclk_diag.c:164-171`): TIMCMP0 0x3F07 → 0x3F0F, TIMCMP1 0x1FF → 0x3FF, TIMCMP2 0x3F00 → 0x7F00; verdict strings now say "as MCLK43, doubled-root stock" / "differs from MCLK43 (expect CMP 0x3F0F/0x3FF/0x7F00)". **Nothing else in this file changed** (see §4 on the labels).

**`src/peq_ctrl.c` (8 diff lines):** comment only — "Cycles available per 64-frame block on the 192 MHz DS03 core (MCLK41)" (was 96 MHz) (`peq_ctrl.c:764-767`).

**`src/ui.c` (127 diff lines):**
- Expected TIMCMP/root/timDiv values updated for the doubled root (`ui.c:347-356`): 48 kHz now T03F0F T103FF, D32; 768 kHz T03F00 T1003F, D2; root R98304 correct, R49152 old.
- Diagnostic rotation 3 → **6 displays** (`ui.c:477`): A, B, C, **D1, D2, D3** (MCLK36 CDC/log diagnostics: CFG/CDC/RING, SND/LAST/DTR, ATT) (`ui.c:528-552`).
- `#include "dbglog.h"` added (`ui.c:52`); cosmetic comment rewording ("BUTTON MAP — UNCONFIRMED" → "BUTTON MAP, UNCONFIRMED").

**`src/usb_audio.c` (395 diff lines):**
- CDC DTR comment: DTR "still tracked and still reported … but it no longer gates the debug log send" (MCLK34) (`usb_audio.c:189-192`).
- New FRINDEX feedback state `s_fbLastFr/s_fbLastDeltaUf/s_fbUpdateCount/s_fbLastInstant` (MCLK41 step 5) and SOF loss/dup counters `s_sofPrevFr/PrevValid/Lost/Dup` (MCLK41 step 1b) (`usb_audio.c:285-313`).
- `stream_start()`: seeds FRINDEX time base; **MCLK45: reads back reg 1 (SYS_MODE) and reg 57 (INPUT_SEL)** alongside regs 74/75/86; DAC log line now `"stream start volL … muteReg … reg1 0x%02X reg57 0x%02X"`; for a PCM start it must show reg1 0x81 reg57 0xC0 (`usb_audio.c:448-500`).
- `feedback_update()` rewritten XMOS-style (MCLK41 step 5, `usb_audio.c:517-638`): `instant = deltaFrames * 65536 / deltaUf` measured against the FRINDEX microframe counter (was `deltaFrames << 10`, assuming 64 microframes per 8 SOFs). Long comment records why MCLK39 (SOF count) and MCLK40 (SysTick ms) were both wrong in fact: SOF rate is not 8000/s and varies with audio rate (~16000/s at 192 kHz, ~13250/s at 48 kHz); SysTick time base ran at half speed. Skips updates with deltaUf 0 or ≥8192.
- `feedback_send()` now called from `USB_AUDIO_Task` (main loop, MCLK40), not from SOF (`usb_audio.c:638-641`).
- CDC SendResponse handler (MCLK35, `usb_audio.c:1032-1047`): ZLP-after-64-byte-packet removed; `DBGLOG_SendDone()` called unconditionally (the old ZLP path could stall the log forever after the first 64-byte packet).
- CDC serial-state send (MCLK37, `usb_audio.c:1171`): passes endpoint NUMBER `DS03_USB_EP_CDC_INT_IN_NUM` (4), not address 0x84.
- SOF handler (MCLK41 step 1b, `usb_audio.c:1343-1375`): no longer drives feedback; only counts SOF events and lost/duplicate SOF notifications from the FRINDEX delta.
- Rate-change logging (MCLK43 Goal 1, `usb_audio.c:1695-1755`): "restart start old/new/alt" + "restart done … TIMCMP … root" (or "restart FAILED"), and "rate change start/done/FAILED" lines bracketing every stop/start.
- Main-loop FRINDEX feedback driver (MCLK41 step 5, `usb_audio.c:1758-1777`): every ≥64 microframes while streaming, `feedback_update()` + `feedback_send()` from `USB_AUDIO_Task`.
- New getters `USB_AUDIO_GetFbUpdateCount/GetFbLastInstant/GetFbFiltered/GetFbLastDeltaUf/GetSofLostCount/GetSofDupCount` (`usb_audio.c:1828-1867`).

**`src/usb_audio.h` (44 diff lines):**
- `DS03_USB_EP_CDC_BULK_IN_NUM (3U)` / `DS03_USB_EP_CDC_INT_IN_NUM (4U)` added with a long MCLK37 comment explaining the NXP class-driver endpoint-number trap (`usb_audio.h:68-88`).
- `USB_AUDIO_GetSofCount` doc: SOF rate is NOT a reliable time base (MCLK40).
- MCLK41 feedback-diagnostic getter declarations added (`usb_audio.h:129-146`).

**`Makefile` (44 diff lines):**
- Header/target MCLK33 → MCLK45 (`Makefile:1,121,348`); `src/fault.c` added to `APP_C_SOURCES` (`Makefile:219`).
- ID-map comments flipped to the "CORRECTED" reading: "0x50/0x52 = ES9039PRO, 0x63 = ES9039Q2M" (`Makefile:38-40, 58-61, 339-341`); the "verified stock disassembly" note is gone.
- Verify comment: total size 122,880 → **131,072** bytes; FlexIO2 root 49.152 → **98.304 MHz** (`Makefile:329,338`); verify script `verify_mclk33.py` → `verify_mclk45.py` (`Makefile:348`).

**`README.md` (2,161 diff lines):** full rewrite of the version header + "What changed vs mclk44" + the v2.27 bench result + freeze analysis + expected-per-rate table + acceptance criteria (see §5). The bulk of the diff lines are the accumulated version history being rewritten for the new version.

**`tools/verify_mclk45.py` (NEW, 6,849 lines, 342,037 B) / `tools/verify_mclk33.py` (REMOVED):** the verifier is a fresh per-version script (the older `verify_mclk*.py` files are cumulative copies; 45 is the largest). Its ID-table check encodes the v2.28 map: "Corrected ID table: reg 225 = 0x63 -> ES9039Q2M (0x90391), 0x50/0x52 -> ES9039PRO (0x9039)" (`verify_mclk45.py:84-86`); check 22 requires the `#99` (0x63) compare in `ES9039Q2M_Detect` disassembly (`:926-947`); check 23 requires the BCK_INV `orr #64` in `ES9039Q2M_Init48k` disassembly (`:949-972`) — i.e. the verifier **expects** the unconditional reg-58 write. It also adds checks 236–240 for the BOOT string, hard-fault diagnostic, heartbeat/task marker, reg 1/57 readback, and the I2C bound (per `README.md:286-292`).

**New files `src/fault.c` (102 lines) / `src/fault.h` (38 lines) — MCLK45:**
- `Fault_Capture(uint32_t *stackFrame)` (`fault.c:29-102`): reads SCB HFSR/CFSR/MMFAR/BFAR + stacked PC/LR, disables IRQs, logs a `FAULT` line to the ring, draws the fault on the OLED, then loops forever (same as the default handler, but visible). No reset, no watchdog — "a reset on fault is not authorised" (`fault.h:18`).
- `fault.h` states the rationale: the v2.27 freeze cannot be proven statically; every main-loop task returns, LPI2C waits are bounded at 100,000 iterations (`-DI2C_RETRY_TIMES=100000U`, "confirmed by disassembly of the compiled fsl_lpi2c.o"), ISRs only record flags, EHCI ISR is single-pass — so the remaining causes are a hard fault or an interrupt storm, and this handler identifies the former.

### 2.3 What did NOT change vs v2.16-fixed (VERIFIED)

- Both linker scripts byte-identical. `src/ds03_config.h` byte-identical. `src/amp.c/.h`, `src/ds03_gpio.c/.h`, `src/diag2_probe.c/.h`, `src/dbg_uart.c/.h`, `src/preset_flash.c/.h`, `src/ssd1306.c/.h`, `src/usb_descriptors.c/.h`, `src/usb_cdc/*`, all DSP sources, `src/mclk_diag.h`, `src/ui.h`, `src/peq_ctrl.h` byte-identical.
- No change to the DAC detect GPIO sequence, I2C bus/pads/baud, FlexIO2 SHIFTCTL/TIMCTL values, amp/PDB wiring, or USB descriptors.

---

## 3. DIFF_VS_MLK44.txt — what it actually covers

**It diffs mclk44 (v2.27) → mclk45 (v2.28) only.** (VERIFIED: header `diff -ruN '--exclude=build' ds03-meow-mclk44/Makefile ds03-meow-mclk45/Makefile`, timestamps mclk44 2026-11-22 19:51:14 → mclk45 2026-11-22 20:09:17.)

**Sections (8, VERIFIED):** `Makefile`, `README.md`, `src/fault.c` (new file, `--- 1970-01-01`), `src/fault.h` (new file), `src/main.c`, `src/usb_audio.c`, `tools/verify_mclk44.py` (deleted, `+++ 1970-01-01`), `tools/verify_mclk45.py` (new file). It contains **zero** sections for `src/es9039q2m.c` (0 hits as a diff target; the 153 `es9039q2m` mentions are all inside the Makefile/README/verify-script text).

**Does it match the real v2.28-vs-v2.16-fixed diff? No — and it does not claim to.** It is a single-step diff (mclk44→mclk45), while my computed diff spans twelve steps (mclk33→mclk45). It is **complete for its own step** as far as can be checked from this side: its `+++` side matches the v2.28 files exactly for the new files (fault.c section has 102 content `+` lines = `src/fault.c`'s 102 lines; fault.h 38 = 38), and the main.c `+` lines include the MCLK45 BOOT string present at `src/main.c:259`. Its `---` side (the mclk44 tree) **cannot be verified from this VM** — no mclk44 tree exists here — so the claim that mclk44 is exactly as shown is INFERRED from the file's internal consistency, not verified. The README's own "What changed vs mclk44" list (`README.md:40-47`) agrees with the file's section list exactly (Modified: Makefile, README, main.c, usb_audio.c, verify_mclk45.py; New: fault.c, fault.h, verify_mclk45.py, DIFF_VS_MLK44.txt; Removed: verify_mclk44.py).

**Consequence:** the DAC-init revert (§4) is **not** in DIFF_VS_MLK44.txt. It happened in an earlier, undocumented-here step: none of the shipped DIFF files touches `src/es9039q2m.c` at all (0 diff-target hits in all seven files). The revert therefore sits in one of the uncovered steps — mclk33→34, 34→35, 35→36, 36→37, 37→38, or 42→43 (the missing `DIFF_VS_MLK42.txt`). By mclk44 it was already in place: MLK43 (mclk43→mclk44) shows no es9039q2m.c change, and the v2.27 bench in the README reports clean 48 kHz audio under this map (see §4.4).

### 3.1 The other DIFF files' steps (VERIFIED from headers)

| File | Step covered | Files touched |
|---|---|---|
| `DIFF_VS_MCLK38.txt` | mclk38 → mclk39 | Makefile, README, audio_engine, board, dbglog, dsp.h, main, peq_ctrl, ui, usb_audio, usb_audio.h, verify scripts (446 lines — small step) |
| `DIFF_VS_MCLK39.txt` = `DIFF_VS_MLK39.txt` | mclk39 → mclk40 | Makefile, README, + same core set (664 lines) |
| `DIFF_VS_MLK40.txt` | mclk40 → mclk41 | Makefile, README, audio_engine(.h), board(.h), boot_hdr, dbglog, dsp.h, main, peq_ctrl, usb_audio(.h), verify_mclk40/41 — the big MCLK41 step (192 MHz core, triple buffering, PendSV, FRINDEX feedback) |
| `DIFF_VS_MLK41.txt` | mclk41 → mclk42 | Makefile, README, audio_engine(.h), main, ui, verify_mclk41/42 — the MCLK42 step (MCLK30 revert) |
| `DIFF_VS_MLK43.txt` | mclk43 → mclk44 | Makefile, README, audio_engine, dbglog, main, verify_mclk43/44 — the MCLK44 step (DMA-IRQ balance on failure returns, peek/commit restore) |
| `DIFF_VS_MLK44.txt` | mclk44 → mclk45 | Makefile, README, fault.c/h (new), main, usb_audio, verify_mclk44 (deleted)/45 (new) |

Note the MLK43 diff command excludes `DIFF_VS_MLK42.txt` and `DIFF_VS_MLK43.txt` itself, which implies a `DIFF_VS_MLK42.txt` existed at generation time even though it is not shipped in this tree.

---

## 4. DAC-init fix: CONFIRM OR REFUTE

### 4.1 Verdict: REFUTED — v2.28 does NOT contain the v2.16 DAC-init fix. It reverts all three of its elements. (VERIFIED)

| Fix element (v2.16-fixed, per `BUILD_REPORT.md` §1) | v2.28 state | Evidence |
|---|---|---|
| Stock ID map in Detect: reg 0xE1 0x50/0x52 → 0x9039 (Q2M), 0x63 → 0x90391 (PRO) | **Reverted to the v2.16-pristine reading:** 0x50/0x52 → 0x9039 labelled "ES9039PRO", 0x63 → 0x90391 labelled "ES9039Q2M" | `src/es9039q2m.c:381-391` (`DBG_Puts("ES9039PRO (0x9039)\r\n")` for 0x50/0x52; `DBG_Puts("ES9039Q2M (0x90391)\r\n")` for 0x63); `src/es9039q2m.h:33-34` macro labels swapped; `ES9039Q2M_CHIP_ID_EXPECTED` is `(0x63U)` (`es9039q2m.h:47`) |
| Dispatch runs init for BOTH 0x9039 and 0x90391 | **Reverted:** only `case 0x90391:` runs `init_es9039q2m()`; 0x9039 falls to `default:` → `s_initFailStep = 11`, "DAC chip 0x%X: init branch not ported, init skipped", return false | `src/es9039q2m.c:903-917` (switch at `:903`; `case (int)ES9039Q2M_CHIP_90391: return init_es9039q2m();` at `:904-905`; no `case 0x9039`) |
| PRO-only reg 0x3A gate on 0x90391 | **Reverted:** the gate is gone; reg 58 `\|= 0x40` is written **unconditionally** inside `init_es9039q2m()` | `src/es9039q2m.c:641` (signature back to `init_es9039q2m(void)`), `src/es9039q2m.c:761-766` (ungated `ES9039Q2M_WriteForce(58U, s_shadow[58] \| 0x40U)`; comment now claims it is "ES9039Q2M only (stock 0xb4c0)") |

The fixed tree's three changes are all undone, and the comments now assert the opposite authority: the v2.16-pristine "datasheet v0.1.3 + V2.21 audit" reading is presented as the correction, and the stock-disassembly reading (the basis of the fix) is called "the brief's swapped mapping" and explicitly rejected (`src/es9039q2m.c:361-372`, `src/es9039q2m.h:96-101`, `Makefile:58-61`).

### 4.2 mclk_diag.c swapped labels (VERIFIED)

**The labels are present in v2.28, byte-identical to the fixed tree.** `src/mclk_diag.c:285-291`:

```c
if (dac_ok && (r->reg225 == 0x63))
    ...
    (void)snprintf(l4, sizeof(l4), "DAC FOUND ES9039Q2M");   // :287
else if (dac_ok && ((r->reg225 == 0x50) || (r->reg225 == 0x52)))
    ...
    (void)snprintf(l4, sizeof(l4), "DAC FOUND ES9039PRO");   // :291
```

So 0x63 is labelled ES9039Q2M and 0x50/0x52 labelled ES9039PRO — the exact lines flagged as "old swapped labelling" in `RING_FULL_DIAGNOSIS.md` §3. Two nuances:

1. In the **fixed tree** those labels contradicted the fix (the fix says 0x50/0x52 = Q2M). In **v2.28** they are *consistent* with v2.28's own ID map — the "swap" is now the tree's deliberate position, not a stale leftover.
2. The only change to `mclk_diag.c` vs the fixed tree is the TIMCMP expectation values (`:164-171`); the label lines were not touched in either direction.

### 4.3 What this means on the real hardware (INFERRED — read carefully)

Whether the reverted fix matters on the DS03 depends on what reg 225 actually returns on the hardware, and the two sources in this workspace disagree:

- **v2.16 `DIAGNOSIS.md` §3.1–3.2** (stock-disassembly basis): the real DS03 returns 0x50/0x52. Under v2.28's map that is 0x9039 → `default:` → **init skipped, step 11, DAC never enabled — the exact v2.16 failure signature** (`DAC NOT FOUND`, reg 0 never written).
- **v2.28 `README.md:56-60`** (second-hand bench report, krilix 2026-11-23 ~01:26 IST, v2.27/mclk44): "DAC detect 0x90391, T1. 48 kHz plays clean". Under v2.27's map (same as v2.28's — no es9039q2m.c change in MLK43 or MLK44), 0x90391 means **reg 225 = 0x63**, and init ran and audio played clean.

If the README bench report is accurate, the hardware returns 0x63, v2.28's 0x90391-only dispatch runs the init on this hardware, and the reverted fix is **harmless in practice** — but the init then also writes reg 58 `|= 0x40` unconditionally, which per the stock reading is a PRO-only write applied here to the Q2M. If the DIAGNOSIS claim (0x50/0x52) is right instead, v2.28 fails exactly like pristine v2.16. **This is the single most consequential open question for the coordinator: the live reg-225 value on the DS03.** Neither claim is directly verified by this worker — the README text is a bench report, not a measurement I took, and the DIAGNOSIS claim rests on stock disassembly, not a live read either.

### 4.4 Supporting evidence from the v2.28 tree itself (VERIFIED)

- `tools/verify_mclk45.py:84-86` encodes the v2.28 map as the expected one and check 22/23 require the 0x63 compare in Detect and the `orr #64` (reg 58) in Init48k — so `make verify` **passes** a binary with the reverted fix and would **fail** the v2.16-fixed binary (the inverse of the warning in `BUILD_REPORT.md` §1, which said `make verify` would fail its ID-table check against any fixed binary).
- The prebuilt `.bin` contains the strings `"ES9039PRO (0x9039)"` and `"ES9039Q2M (0x90391)"` and `"DAC chip 0x%X: init branch not ported, init skipped"` — consistent with the v2.28 sources, inconsistent with the fixed tree's strings (`"ES9039Q2M (0x9039)"` / `"ES9039PRO (0x90391)"`).

---

## 5. Other deliberate experiments / notable content in v2.28

**The "45" is a build number, not a numbered experiment.** `README.md:6-16`: "mclk45/v2.28 … investigates the v2.27 main-loop freeze on a rate change to a different rate, and the static noise at 48 kHz after a reconnect and a rate change to 48 kHz. It adds a hard-fault diagnostic (OLED fault display plus a main-loop heartbeat and last-task marker) and a DAC mode readback on every start, so the next bench log identifies the hang or the static cause exactly. The 768 kHz support from v2.26 is kept, nothing is reverted."

**The v2.27 bench result that motivates mclk45** (`README.md:49-99`, krilix 2026-11-23 ~01:26 IST): CDC log flows; core measured 192,000,290 Hz, FlexIO2 root 98,304,000 Hz, DAC detect 0x90391, T1; 48 kHz clean with ufpcb 21.33, fr1000 6001–6013, interval 2666 µs, cbrate 375/s, ring ~4100, ovr 0, fb 0x00060000, isrmax 5 µs, TIMCMP 0x3F0F/0x03FF, refill ~55,658 cycles, dspByp 0. Same-rate restart works. Two new symptoms: (1) **freeze** — rate change to a different rate at [24167]: log stops after "AUDIO stop (was alt 1 rate 48000)", OLED/UART/audio all frozen, no RING line; (2) **static noise** at 48 kHz after a reconnect + rate change to 48 kHz. Plus repeated "CDC send timeout, recovered" ([4963], [10502], [19718], [19819], [23700], [23801]) — the README calls it "a clue, not just noise". The README's freeze analysis (`README.md:100-270`, five numbered sections) rules out USB_AUDIO_Task, DBGLOG_Task, UI_Task/OLED, the stop/start path and PendSV by code review, corrects the earlier claim that LPI2C waits spin forever (Makefile defines `-DI2C_RETRY_TIMES=100000U`, "proven by disassembly of the compiled `build/fsl_lpi2c.o`"), and concludes the hang is a hard fault or an interrupt storm — which is what the MCLK45 diagnostic is built to distinguish.

**Experiments carried over from mclk41–44 (not new in 45, but new vs v2.16-fixed):**
- **MCLK43 doubled FlexIO2 root** (98.304/90.3168 MHz, Audio PLL /4 /2) so BCLK reaches 49.152 MHz at 768 kHz 32-bit stereo; TIMCMP values doubled to keep the same frequencies; 705.6/768 kHz rates restored.
- **MCLK41 192 MHz core** (ARM /4, AHB /1, IPG /8) with `DS03_CORE_CLOCK_HZ = SystemCoreClock` and a GPT1/DWT ground-truth core-frequency measurement at boot.
- **MCLK41 triple buffering + PendSV refill** (DMA ISR <50 µs requirement, silence buffer on starve) and **FRINDEX-based feedback** (XMOS-style measured rate, replacing the SOF-count and SysTick time bases that the v2.22/v2.23 benches proved wrong).
- **MCLK42 revert of the MCLK30 half-rate test** (proven failed by the v2.24 bench: DMA consuming at exactly half rate).
- **MCLK34–37 CDC log fixes**: no DTR gate, ZLP removal, endpoint-NUMBER trap fix (the reason the log never printed in mclk31–36), OLED display D diagnostics; **MCLK44** restored the 100 ms stuck-send timeout + peek/commit after v2.26 proved the mclk41 assumption wrong.

**New flags/defines in v2.28 vs v2.16-fixed (VERIFIED):** `DS03_AUDIO_DMA_BUF_COUNT (3U)`, `DS03_AUDIO_BUF_FREE/READY/PLAYING/SILENCE`, `DS03_AUDIO_PLL_LOCK_MAX_POLLS (1000000U)`, `DS03_USB_EP_CDC_BULK_IN_NUM (3U)` / `DS03_USB_EP_CDC_INT_IN_NUM (4U)`; statics `s_mainLoopHeartbeat`, `s_mainLoopTask`, `s_totalWritten`, `s_fbLastFr/LastDeltaUf/UpdateCount/LastInstant`, `s_sofLost/Dup`, `s_sendStartMs`, `s_lastSendStatus`, `s_sendAttempts`, `s_isrMaxCycles/Us`, `s_starveCount`, FRINDEX totals.

**Rate-behaviour notes in the README (VERIFIED):** "Expected bench numbers per rate (same as v2.26)" table (`README.md:298-317`) for all 10 rates (44.1k–768k) with ufpcb/fr1000/interval/cbrate/TIMCMP/DSP state; "Bench acceptance" (`README.md:319-331`): first play 48 kHz clean with the listed numbers + BOOT line "MCLK45 start" + DAC line reg1 0x81 reg57 0xC0; rate changes 48k→96k→192k→44.1k→48k must not freeze; after a reconnect, changing to 48 kHz must play CLEAN (not static).

---

## 6. Prebuilt .bin/.elf vs the v2.28 sources

**Hashes and sizes:** as §1.2 (bin 131,072 B, elf 436,732 B; both SHA256 match the task statement).

**Timestamp consistency (VERIFIED):** every source file predates the outputs. Newest sources: `README.md` 20:10:25, `Makefile` 20:09:17, `tools/verify_mclk45.py` 20:06:56, `src/main.c` 20:06:02, `src/fault.c` 20:05:27, `src/fault.h` 20:05:20, `src/usb_audio.c` 20:04:47; all other sources 19:58:05 (extraction time). Outputs: `.elf` and `.bin` both 2026-11-22 20:10:58 UTC. The build is ~33 s after the last source edit (README) — consistent with a build from exactly these sources. No source is newer than the outputs.

**String evidence the .elf/.bin match the v2.28 sources (VERIFIED via `strings`; no ARM toolchain on this VM, so no disassembly check was possible):**
- `.elf` and `.bin` both contain `"DS03 Meow v2 non-XIP (MEOW-DS03-V2-MCLK45)"` and `"DS03 Meow v2 non-XIP MCLK45 start"`; **zero** occurrences of `"MCLK44"` in either file.
- Both contain the v2.28 DAC strings `"ES9039PRO (0x9039)"` / `"ES9039Q2M (0x90391)"` and `"DAC chip 0x%X: init branch not ported, init skipped"`.
- Both contain the MCLK43 diagnostic strings `"(TIMERS OK: BCLK/LRCK/MCLK as MCLK43, doubled-root stock)"` / `"(TIMER MISMATCH: … MCLK43 (expect CMP 0x3F0F/0x3FF/0x7F00))"`.
- `.elf` contains `"FAULT"` and the `Fault_Capture`-era log strings; `.bin` contains 3 `fault`-case-insensitive string hits.
- **Limit:** without `arm-none-eabi-objdump`/`nm` this is string-level consistency only. It proves the binary was built from a tree with the v2.28 version strings and the v2.28 DAC map; it does not prove the linked image is byte-for-byte the product of these exact sources (e.g. the fault handler's wiring into the vector table, the dispatch, and the PRO-gate removal were not disassembly-verified). The task forbade building, so no rebuild comparison was done.

---

## What Worker A hands to the coordinator — the 5 most important diff facts

1. **The v2.16 DAC-init fix is REVERTED in v2.28, all three elements.** Detect maps 0x50/0x52 → "ES9039PRO" (0x9039) and 0x63 → "ES9039Q2M" (0x90391) (`src/es9039q2m.c:381-391`); dispatch runs init only for 0x90391, 0x9039 hits `default:` → step 11, init skipped (`src/es9039q2m.c:903-917`); reg 58 `|= 0x40` is now written unconditionally with no PRO gate (`src/es9039q2m.c:761-766`). The verifier encodes the reverted map (`tools/verify_mclk45.py:84-86`), so `make verify` passes it.
2. **Whether the revert matters hinges on one unanswered hardware fact: the live reg-225 value.** The v2.16 diagnosis says 0x50/0x52 (→ v2.28 would fail like pristine v2.16); the v2.28 README's v2.27 bench report says "DAC detect 0x90391" with clean 48 kHz audio (→ reg 225 = 0x63, init runs, revert harmless in practice). The coordinator must treat this as the top open question, not as settled by either document.
3. **v2.28 is a diagnostics build, not a fix build.** MCLK45 adds only: hard-fault handler (`src/fault.c/.h`, new), main-loop heartbeat + last-task marker in the RING line (`src/main.c:102-108, 666-688, 728`), and DAC reg 1/57 readback on every start (`src/usb_audio.c:448-500`). Everything else is mclk44 unchanged. It targets the v2.27 freeze on rate change to a different rate and the post-reconnect 48 kHz static noise.
4. **The big engine changes vs v2.16-fixed are all inherited from mclk41–44, and they are large:** 192 MHz core, doubled FlexIO2 root (98.304 MHz) with 768 kHz support, triple buffering with PendSV refill, FRINDEX-based feedback, MCLK30 half-rate revert (proven failed by the v2.24 bench), bounded PLL lock wait, DMA-IRQ-excluded stop/start with IRQ re-enable on every failure return (MCLK44), and the CDC log fixes (no-DTR gate, endpoint-number trap, peek/commit + restored 100 ms timeout). The MCLK30 experiment the RING_FULL diagnosis ranked #1 is gone — `timDivComp = timDiv`.
5. **DIFF_VS_MLK44.txt is a single-step diff (mclk44→mclk45), not the v2.28-vs-v2.16 diff.** It is complete for its step (8 sections; `+++` side matches v2.28 files exactly for the new files) but contains no DAC code at all — the revert happened in an uncovered step (mclk33→38 or 42→43; `DIFF_VS_MLK42.txt` is missing from the tree). The prebuilt `.bin`/`.elf` are timestamp- and string-consistent with the v2.28 sources (MCLK45 strings, no MCLK44 string, v2.28 DAC strings), but no disassembly verification was possible on this VM.
