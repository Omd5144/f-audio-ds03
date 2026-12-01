# Worker A — UART evidence: how the STOCK DS03 firmware handles a sample-rate change

**Scope:** read-only. UART-log half only — no firmware modified, built, or flashed.
**Question (Omar, 2026-11-23):** how did the stock DS03 firmware handle a sample-rate change — FlexIO and frequencies, as seen in the UART logs.

## HEADLINE — a rate-change capture DOES exist on disk

**A rate-change capture exists.** Omar's 2026-10-26 stock UART captures (`~/workspace/your_files/ds03-uart-output.txt`, 452 lines) contain **live, hot sample-rate switches with no reboot and no USB drop**, across PCM 44.1k / 48k / 96k / 384k / 768k and DSD64 / DSD256 / DSD512. The full per-switch print sequence is visible and repeatable across five logs. So §4 of this report is **not** a "no capture exists" notice — it is a list of the **gaps inside the existing capture** (rates never switched, lines the firmware never prints, one garbled DSD256 block) plus exactly what a fresh capture should contain to close them.

What the logs prove, in one paragraph: on every rate/format switch the stock firmware prints `sample rate <new> => PLL <mclk>`, then (format-change path only) `sample rate = <new>`, then `audio DMA Stop` **only if a stream was actually running**, then `flex io init = <mclk>,<rate>,<c>,<d>`, then `audio dma start = <rate>,0x20204a80,0x10000,0x108a9` — and prints `audio clk = <old> => <new>` **only when the Audio PLL family changes** (786.432 MHz for the 48k family, 722.5344 MHz for the 44.1k family). The DMA buffer is fixed at 0x20204a80, 64 KiB, at every rate and format. **No DAC re-init is ever printed on a rate change** — `ESS reg 64` / `CODEC:ESS9039Q2M` appear only in boot blocks, never next to a switch. No SET_CUR / SetInterface / alt-change / PLL-lock / register-dump line exists anywhere in the captures.

---

## 1. Inventory — every stock UART/boot log found on disk

### 1a. The only raw stock UART capture on disk

| # | Path | Size / date | What it is | Rate change? |
|---|---|---|---|---|
| 1 | `~/workspace/your_files/ds03-uart-output.txt` | 9,702 B, 2026-10-26 20:39 | **The canonical stock UART capture.** Every DS03 UART line Omar pasted on 2026-10-26: Logs 1–5 + the interactive `help` probe, transcribed verbatim from the session pastes. 452 lines. File header: "DS03 UART OUTPUT - captured by Omar from the DS03 debug UART, 2026-10-26 / F.Audio DS03, firmware V9.76, RT1052". | **Yes — extensive.** See §2. |
| 2 | `~/workspace/flexio-notes/ds03-flexio-sessions-and-meoow-dac-plan.md` | 29,479 B, 2026-10-26 03:43 | **Source document for file 1.** §1 "Raw session logs" (lines 27–503) holds the same five logs + probe; §2 "Distilled findings" (lines 506–623) is the 2026-10-26 analysis of them (clock tree, FlexIO init params, DMA, DSD, volume). No additional raw log lines beyond file 1. | Yes — same logs. |

Notes on file 1 (from its own header, verified against the contents):
- Log 2 is the **same session** as Log 1, extended window — its head is Log 1 verbatim, only the new tail is reproduced.
- "A later paste identical to Log 1 was a re-paste, not a new session - not repeated here."
- Bracketed `[NOTE]` lines are transcription notes, **not firmware output**.
- Log 1 line 9 carries a leading replacement character (`�MIMXRT1052 cpu start`) — a capture artifact from connecting mid-stream; everything after it is clean.
- File header line 2 says "dual ES9039Q2M" — **stale annotation, not firmware output.** Omar later verified the DS03 holds **one** ES9039Q2M + dual ES9603Q amps; the "dual DAC" wording is superseded. Do not quote it as a finding.

### 1b. Places searched that contain NO stock UART log

| Place searched | Result |
|---|---|
| `~/workspace/bench-logs/` (8 files, 2026-11-18–19) | **No stock DS03 content.** All eight files are Maestro (Teensy 4.1 / Zephyr) DAP bench logs (`maestro-dap flexio 2026-11-17`, FlexIO1 BCLK 2 / LRCLK 3 / DATA 4, 44.1k/48k FLAC playback). Grep for `MIMXRT1052 cpu start`, `flex io init = `, `CODEC:ESS9039Q2M` across the directory: **zero hits**. The `48000`/`44100`/`FlexIO` hits there are Maestro's own `flexio-hw: CLOCK set_rate` lines, not stock DS03. |
| `~/workspace/kh-fw/` | **No log files.** Only the firmware images (`DS03_FIRMWARE.BIN`, 122,880 B, stock V9.76E; `DS02_FIRMWARE.BIN`), `DS03_README.txt` / `DS02_README.txt` (boot-logo notes), manifests, `kh_decrypt.py`, and the decrypted zips. No `.log`/`.txt` capture. |
| `~/workspace/user/files/` | **No stock UART log file.** `rg "MIMXRT1052 cpu start|flex io init = |CODEC:ESS9039Q2M" user/files/` returns nothing. The two pasted-text files (`pasted-text.txt`, `pasted-text-2.txt`, Nov 17–19) contain no stock strings. |
| `~/workspace/ds03-gain/`, `~/workspace/ds03-dac-power/` | **No raw log files — analysis docs only.** These hold disassembly findings (`DS03_DAC_DETECT_FINDINGS.md`, `DS03_DAC_PINS_AND_BOOT_SEQUENCE.md`, `DS03_DAC_POWER_FINDINGS.md`, worker reports). They quote the stock print *format strings* from disassembly (e.g. `flex io init = %d,%d,%d,%d`, `ESS reg 64 = 0x%X`, `audio codec i2c read error!`) and reference the same Oct 26 captures — **no additional captured log lines** beyond file 1. |
| Whole-workspace filename search (`*uart*`, `*stock*`, `*capture*`, `*serial*`, `*ds03*log*`, `*boot*log*`) | No other stock-log candidate. The only `ds03-uart-output.txt` hit is file 1. (`meow-v216/worker-uart.md` is the *meow build's* UART diagnosis — "no UART print on DS03 meow v2.16" — not stock.) |
| `~/workspace/your_files/` (other DS03 files) | `flexio-brief-ds02-ds03.md`, the `ds03-dac-amp-control-brief/` and `ds03-meow-dacinit-fix/` dirs — briefs/fixes, no UART logs. |

**Inventory conclusion:** exactly **one** raw stock UART capture exists on disk (file 1, sourced in file 2 §1). Everything else on the rate-change question is disassembly or analysis of that same capture.

---

## 2. Rate / frequency / FlexIO lines — quoted EXACTLY with file:line

All quotes below are from `~/workspace/your_files/ds03-uart-output.txt` (abbreviated `UART` in the citations). Line numbers verified by `grep -n`. Quoting is verbatim, including the firmware's own spellings.

### 2a. Boot banner — the audio-clock defaults (all four fresh boots are identical)

Log 1 (lines 9–17), Log 3 (lines 166–174), Log 4 (lines 260–268), Log 5 (lines 378–386) print the same boot block. Log 1:

```
UART:9   �MIMXRT1052 cpu start
UART:10  cpu freq = 96 MHz
UART:11  USB-ADC main thread start!
UART:12  sample rate 48000 => PLL 24576000
UART:13  flex io init = 24576000,48000,1,0
UART:14  audio clk = 24000000 => 786432000
UART:15  ESS reg 64 = 0x0
UART:16  CODEC:ESS9039Q2M
UART:17  usb process start
```

Anchors this establishes:
- **Default rate at boot is 48 kHz** (`UART:12`, repeated at `UART:169`, `UART:263`, `UART:381`).
- **Boot MCLK is 24.576 MHz** (`UART:13`, `UART:170`, `UART:264`, `UART:382`).
- **Boot Audio PLL transition is 24 MHz → 786.432 MHz** (`UART:14`, `UART:171`, `UART:265`, `UART:383`) — the "old" value 24000000 is the 24 MHz boot clock, not a previous audio rate.
- **CPU prints as 96 MHz** (`UART:10`, `UART:167`, `UART:261`, `UART:379`) — on a 600 MHz-capable chip. (Caveat from flexio-notes §2: the print could be a clock domain rather than the core itself; either way the platform runs far below its ceiling.)
- DAC identification prints exactly once per boot, right after the clock lines: `ESS reg 64 = 0x0` + `CODEC:ESS9039Q2M` (`UART:15–16`, `UART:172–173`, `UART:266–267`, `UART:384–385`). **It never re-appears on any rate change** (see §2e).

The menu line, printed once per boot/resume cycle (`UART:27`, `UART:177`, `UART:285`, `UART:403`):

```
UART:27  DS03 V9.76 SYNC AUDIO MENU
```

### 2b. The per-switch sequence — every rate change in the capture

Each switch prints the same ordered block. Two complete examples, quoted in full:

**48 kHz → 96 kHz (Log 3, stream idle — note: NO `audio DMA Stop`):**
```
UART:219  sample rate 96000 => PLL 24576000
UART:220  sample rate = 96000
UART:221  flex io init = 24576000,96000,0,0
UART:222  audio dma start = 96000,0x20204a80,0x10000,0x108a9
```

**48 kHz → 44.1 kHz (Log 3, stream running — WITH `audio DMA Stop` and a PLL-family change):**
```
UART:243  sample rate 44100 => PLL 22579200
UART:244  sample rate = 44100
UART:245  audio DMA Stop
UART:246  flex io init = 22579200,44100,0,1
UART:247  audio clk = 786432000 => 722534400
UART:248  audio dma start = 44100,0x20204a80,0x10000,0x108a9
```

**44.1 kHz → 768 kHz (Log 3, stream running — family change back):**
```
UART:251  sample rate 768000 => PLL 98304000
UART:252  sample rate = 768000
UART:253  audio DMA Stop
UART:254  flex io init = 98304000,768000,0,1
UART:255  audio clk = 722534400 => 786432000
UART:256  audio dma start = 768000,0x20204a80,0x10000,0x108a9
```

**384 kHz switch (Log 2, the first switch ever captured):**
```
UART:83  sample rate 384000 => PLL 49152000
UART:84  sample rate = 384000
UART:85  flex io init = 49152000,384000,0,1
UART:86  audio dma start = 384000,0x20204a80,0x10000,0x108a9
```

**DSD64 switch (Log 4, 48 kHz family → 44.1 kHz family):**
```
UART:336  sample rate 2822400 => PLL 22579200
UART:337  sample rate = 2822400
UART:338  audio DMA Stop
UART:339  flex io init = 22579200,2822400,0,0
UART:340  audio clk = 786432000 => 722534400
UART:341  audio dma start = 2822400,0x20204a80,0x10000,0x108a9
```

**DSD512 switch (Log 5, from a 48 kHz state — family change present):**
```
UART:428  sample rate 22579200 => PLL 45158400
UART:429  sample rate = 22579200
UART:430  flex io init = 45158400,22579200,0,1
UART:431  audio clk = 786432000 => 722534400
UART:432  audio dma start = 22579200,0x20204a80,0x10000,0x108a9
```
(Note: Log 5's DSD512 switch has **no** `audio DMA Stop` line before it — the stream was idle at that point.)

**DSD512 switch (Log 4, from a DSD64 state — family change ABSENT, same 44.1k family):**
```
UART:342  sample rate 22579200 => PLL 45158400
UART:343  sample rate = 22579200
UART:344  audio DMA Stop
UART:345  flex io init = 45158400,22579200,0,0
UART:346  audio dma start = 22579200,0x20204a80,0x10000,0x108a9
```
No `audio clk` line here — the PLL family did not change (DSD64 and DSD512 both use 722.5344 MHz).

### 2c. The complete `flex io init` table (every distinct line observed)

Format: `flex io init = <mclk>,<rate>,<c>,<d>`. All 27 occurrences in the file:

| mclk | rate | c | d | Count | First seen at |
|---|---|---|---|---|---|
| 24576000 | 48000 | 1 | 0 | 10 | `UART:13` (boot, all 4 boots + resumes) |
| 24576000 | 48000 | 1 | 1 | 1 | `UART:204` (Log 3 resume, first of a double-init) |
| 24576000 | 96000 | 0 | 0 | 2 | `UART:221`, `UART:329` |
| 24576000 | 96000 | 0 | 1 | 1 | `UART:333` (second half of a double-init) |
| 22579200 | 44100 | 0 | 1 | 1 | `UART:246` |
| 98304000 | 768000 | 0 | 0 | 3 | `UART:312`, `UART:353`, `UART:357` |
| 98304000 | 768000 | 0 | 1 | 1 | `UART:254` |
| 49152000 | 384000 | 0 | 1 | 2 | `UART:85`, `UART:362` |
| 49152000 | 384000 | 0 | 0 | 1 | `UART:365` (second half of a double-init) |
| 22579200 | 2822400 (DSD64) | 0 | 0 | 1 | `UART:339` |
| 45158400 | 22579200 (DSD512) | 0 | 0 | 2 | `UART:345`, `UART:372` |
| 45158400 | 22579200 (DSD512) | 0 | 1 | 2 | `UART:348`, `UART:430` |

Two empirical patterns (from flexio-notes §2, verified against the file — **meanings UNKNOWN, do not guess**):
- **c = 1 ONLY at 48 kHz**, in all five logs. Every other rate has c = 0.
- **d flips WITHIN the same rate** (96k, 384k, 768k, DSD512 all seen with both 0 and 1), so d is state-dependent, not rate-dependent.
- **Double-inits recur:** the same rate initialized twice with a DMA stop/start between, sometimes with d flipped (96k `UART:329–334`, 384k `UART:362–366`, DSD512 `UART:345–349`, 768k `UART:353–358`), sometimes not. Resume also double-inits: Log 3 resume was `(1,1)` then `(1,0)` (`UART:204`, `UART:206`); Logs 4–5 resumes were `(1,0)` twice (`UART:272–275`, `UART:390–393`).

### 2d. The complete `audio clk` table (every occurrence)

| Line | Text |
|---|---|
| `UART:14`, `UART:171`, `UART:265`, `UART:383` (×4, boot only) | `audio clk = 24000000 => 786432000` |
| `UART:247`, `UART:340`, `UART:431` (×3) | `audio clk = 786432000 => 722534400` |
| `UART:255`, `UART:354` (×2) | `audio clk = 722534400 => 786432000` |

Reading (seen in the logs, not inferred): the Audio PLL takes **exactly two values** — 786,432,000 (48k family = 48,000 × 16,384) and 722,534,400 (44.1k family = 44,100 × 16,384). The `audio clk` line prints **exactly on a family change, and only then**: present on 48k → 44.1k, 44.1k → 768k, 48k → DSD64, DSD512 → 768k, 48k → DSD512; absent on DSD64 → DSD512 (same family) and absent on every same-family PCM switch (48k → 96k, 48k → 384k, 96k → 96k re-init, 768k → 768k re-init, 384k → 384k re-init).

### 2e. The complete `audio dma start` / `audio DMA Stop` picture

`audio dma start` — identical shape at every rate and format; buffer address, size, and 4th field **never vary**:

```
UART:86   audio dma start = 384000,0x20204a80,0x10000,0x108a9
UART:222  audio dma start = 96000,0x20204a80,0x10000,0x108a9
UART:248  audio dma start = 44100,0x20204a80,0x10000,0x108a9
UART:256  audio dma start = 768000,0x20204a80,0x10000,0x108a9
UART:313  audio dma start = 768000,0x20204a80,0x10000,0x108a9
UART:330  audio dma start = 96000,0x20204a80,0x10000,0x108a9
UART:334  audio dma start = 96000,0x20204a80,0x10000,0x108a9
UART:341  audio dma start = 2822400,0x20204a80,0x10000,0x108a9
UART:346  audio dma start = 22579200,0x20204a80,0x10000,0x108a9
UART:349  audio dma start = 22579200,0x20204a80,0x10000,0x108a9
UART:355  audio dma start = 768000,0x20204a80,0x10000,0x108a9
UART:358  audio dma start = 768000,0x20204a80,0x10000,0x108a9
UART:363  audio dma start = 384000,0x20204a80,0x10000,0x108a9
UART:366  audio dma start = 384000,0x20204a80,0x10000,0x108a9
UART:373  audio dma start = 22579200,0x20204a80,0x10000,0x108a9
UART:432  audio dma start = 22579200,0x20204a80,0x10000,0x108a9
```

- Buffer is **fixed at 0x20204a80, 64 KiB (0x10000)**, at every rate/format (16 occurrences, zero variation). The 4th field `0x108a9` is also constant everywhere — **undecoded; do not assume it is a count** (flexio-notes §2).
- `audio DMA Stop` — 12 occurrences: `UART:245`, `UART:253`, `UART:328`, `UART:332`, `UART:338`, `UART:344`, `UART:347`, `UART:352`, `UART:356`, `UART:361`, `UART:364`, `UART:371`. It appears on a switch **only when a stream was running** and is **absent when idle** (Log 3's idle 96k switch at `UART:219–222` has no stop; Log 4's running 96k switch at `UART:326–330` has one). It also appears before the *second* half of double-inits (`UART:332`, `UART:347`, `UART:356`, `UART:364`) — i.e. the re-init path stops the DMA it just started.

### 2f. Resume / enumeration lines (context, not rate changes)

```
UART:20   usb need resume!
UART:202  usb need resume!
UART:271  usb need resume!
UART:389  usb need resume!
UART:23   USB ADC max sample rate = 768000
UART:24   HID Set Idle = 0
```

- `USB ADC max sample rate = 768000` prints **19×** in the file (1× in Log 1, 6× in Log 3 at `UART:208–214`, 6× in Log 4 at `UART:277–283`, 6× in Log 5 at `UART:395–400`), always clustered around resume/enumeration. Per flexio-notes §2 this is the **host probing the ceiling**, not a rate change — the value 768000 is the device's advertised maximum, and it never varies.
- On resume the firmware re-runs the boot-rate init at 48 kHz (`sample rate 48000 => PLL 24576000` + `flex io init = 24576000,48000,...` at `UART:21–22`, `UART:203–206`, `UART:272–275`, `UART:390–393`) **without** printing `audio clk`, `ESS reg 64`, or `CODEC:` again — i.e. resume re-inits FlexIO but does not re-run the PLL-family print or DAC identification.

### 2g. The interactive probe (RX confirmed — relevant to any fresh capture)

```
UART:447  unkonw read buf = help
```

Omar typed `help`; the firmware replied with its own string `unkonw read buf = %s` (the firmware's own "unkonw" typo — `help` is not a known command). This proves the debug console **accepts input** (RX works), so a fresh capture could also use console commands (`readmem32`, `i2c_read_byte`, etc. — strings present in the firmware per flexio-notes §2) if needed.

### 2h. The garbled DSD256 block (Log 4 — partial data loss in the paste, not in the device)

```
UART:367  sample rate 11289600 => PLL 45158400
UART:368  sample r0000,0x108a9
```

Only the rate line and a tail fragment survived; the `sample rate = 11289600` / `flex io init` / `audio dma start` lines for DSD256 are **lost in the paste**. The file's own note (line 374): "[NOTE: the DSD256 block in Log 4 is partially garbled in the original paste - the sample-rate / flex-io-init / audio-dma-start lines for 11289600 are lost; only the rate line and the tail fragment survived.]" The surviving rate line still proves DSD256 (11,289,600 = 44,100 × 256) switches live with MCLK 45.1584 MHz.

---

## 3. Which rates appear in the logs — and which do NOT

### 3a. Rates that DO appear (as a switch or boot/resume rate)

| Rate (as printed) | Meaning | MCLK printed | Seen as |
|---|---|---|---|
| 48000 | PCM 48 kHz | 24,576,000 | Boot default (×4 boots), resume (×4), never as a *switch target* |
| 44100 | PCM 44.1 kHz | 22,579,200 | Switch target, Log 3 `UART:243–248` |
| 96000 | PCM 96 kHz | 24,576,000 | Switch target, Log 3 `UART:219–222` + Log 4 `UART:326–334` (double-init) |
| 384000 | PCM 384 kHz | 49,152,000 | Switch target, Log 2 `UART:83–86` + Log 4 `UART:359–366` (double-init) |
| 768000 | PCM 768 kHz | 98,304,000 | Switch target, Log 3 `UART:251–256` + Log 4 `UART:310–313`, `UART:350–358` (double-init) |
| 2822400 | DSD64 (44,100 × 64) | 22,579,200 | Switch target, Log 4 `UART:336–341` |
| 11289600 | DSD256 (44,100 × 256) | 45,158,400 | Switch target, Log 4 `UART:367` (rate line only — rest garbled, §2h) |
| 22579200 | DSD512 (44,100 × 512) | 45,158,400 | Switch target, Log 4 `UART:342–349` (double-init) + Log 5 `UART:428–432` |

Master-clock table as **observed in the logs** (not computed): 48k ×512 = 24.576M; 96k ×256 = 24.576M; 44.1k ×512 = 22.5792M; 384k ×128 = 49.152M; 768k ×128 = 98.304M; DSD64 ×8 = 22.5792M; DSD256 ×4 = 45.1584M; DSD512 ×2 = 45.1584M. The multiplier is **not** a fixed ratio — it is picked from a small set of family multiples (matches the disassembly's rate→MCLK table `0xAAA0` in `DS03_DAC_PINS_AND_BOOT_SEQUENCE.md` §3.3, which the logs corroborate for every rate observed).

### 3b. Rates that do NOT appear anywhere in the capture

Searched the file for every value; **zero hits** for each of these as a rate:
- **88200** (88.2 kHz), **176400** (176.4 kHz), **192000** (192 kHz), **352800** (352.8 kHz), **705600** (705.6 kHz) — no switch to any of these in any log. (The disassembly table covers them, but the UART capture never shows them live.)
- **32000 / 16000 / 8000** and any other low rates — never appear.
- **DSD128 (5,644,800)** — never appears as a switch; only DSD64/256/512 are seen live. (The firmware's rate classifier knows DSD128 per disassembly, but no DSD128 switch was captured.)
- No rate above 768 kHz PCM and no DSD rate above DSD512 appear.

### 3c. Lines that do NOT appear anywhere in the capture

Verified by grep across the whole 452-line file — **none of these strings occur** (other than inside a `[NOTE]`):
- `SET_CUR`, `SetInterface`, `alt`, `AUDIO stop` (the stop line is always `audio DMA Stop`, never an "AUDIO stop"), `PLL lock` / `lock`, `register`, `0x3A`, `0x3B`, `0x39`, `re-init`, `reinit`, `DAC init` / `init DAC`.
- **No DAC re-init on rate change:** `ESS reg 64 = 0x0` and `CODEC:ESS9039Q2M` occur exactly 4× each (`UART:15–16`, `UART:172–173`, `UART:266–267`, `UART:384–385`) — once per fresh boot, never adjacent to a switch, never on resume. The stock firmware does **not** re-run DAC identification or print any DAC register write on a rate change, as far as the UART shows.
- **No BCLK / LRCK / MCLK pin frequencies printed as such:** the logs print only the `sample rate => PLL` value (the MCLK) and the Audio PLL value. BCLK and LRCLK frequencies are **never printed** — they are only derivable from the disassembly formulas (BCLK = 64×fs, LRCLK = fs; see `DS03_DAC_PINS_AND_BOOT_SEQUENCE.md` §3.3), not from any UART line.
- **No per-rate register dump, no `flex io init` register values, no TIMCMP values** in the UART output. The `flex io init` 3rd/4th fields (c, d) are printed but their meaning is **unknown** (§2c).
- **No freeze / error / timeout line on any switch.** Every switch in the capture completes with `audio dma start`; nothing prints an error, a stall, or a retry around a rate change. (This is the UART half of the story only — it says nothing about whether the DAC actually locked at each rate; see §4.)

### 3d. What I SAW vs what I infer (explicit split)

**Seen directly in the logs (above, with line numbers):** the boot banner and its values; the per-switch 4–6 line block and its exact ordering; the `audio DMA Stop` present-when-running / absent-when-idle rule; the `audio clk` line printing only on PLL-family change; the fixed DMA buffer (0x20204a80, 0x10000, 0x108a9); the `flex io init` c/d patterns; the absence of any DAC re-init / SET_CUR / SetInterface / lock line; the DSD256 garble.
**Inferred (from disassembly + the Oct 26 analysis in flexio-notes §2, NOT from a UART line):** that BCLK = 64×fs and LRCLK = fs (disassembly formulas); that the `sample rate = %d` second print marks a distinct format-change code path from bring-up (two code paths — consistent with disassembly: UI sample-rate-change calls pass mode 0, boot passes mode 1); that `USB ADC max sample rate = 768000` ×19 is host probing during re-enumeration; that the doubled `set vol` prints are one set per DAC chip (hypothesis, unproven — and superseded in its "dual DAC" premise anyway). None of these inferences is presented above as a log fact.

---

## 4. Gaps in the existing capture + what a fresh capture should contain

The existing capture settles the *sequence* of a stock rate change. It does **not** settle the following. A fresh capture from Omar (same bench: stock V9.76E DS03, debug UART on the 3 back pins, LPUART1 115200, RX confirmed working) should be taken to close them:

1. **Rates never switched live — 88.2k / 176.4k / 192k / 352.8k / 705.6k.** Play (or switch the host to) each of 88200, 176400, 192000, 352800, 705600 in turn from a 48 kHz state, and also 44.1k → 88.2k (same-family) and 48k → 176.4k (cross-family). Look for: the `sample rate N => PLL M` value for each (disassembly predicts 22.5792M / 22.5792M / 24.576M / 45.1584M / 90.3168M), whether `audio clk` prints (family change or not), and whether `flex io init` c/d behave as at the known rates. **705.6k / 768k matter most:** disassembly predicts MCLK 90.3168M / 98.304M, which exceeds the ES9039Q2M datasheet's 50 MHz MCLK maximum — the UART will show whether the firmware really programs those values live.
2. **DSD128 (5,644,800) and a clean DSD256 block.** The DSD256 lines were garbled in the paste (`UART:367–368`). Re-capture a DSD256 switch cleanly, plus a DSD128 switch (never captured), and record the full `sample rate => PLL` / `sample rate =` / `flex io init` / `audio dma start` block for each.
3. **A switch *away* from 48 kHz and *back to* 48 kHz as a switch target.** 48 kHz is only ever seen as boot/resume, never as a switch target. Capture 96k → 48k and 768k → 48k: does the `sample rate = 48000` second print appear, what are c/d (`flex io init = 24576000,48000,?,?` — is c=1 a boot-only thing or a 48k thing?), and does `audio clk` print on the way back to the 48k family?
4. **SET_CUR / SetInterface visibility.** The stock UART prints **nothing** for the USB control transfer itself — no SET_CUR, no SetInterface, no alt number. If the question needs the host-side event correlated with the firmware-side prints, the fresh capture must be taken **with a simultaneous USB trace** (or host log with timestamps, e.g. `dmesg`/USB packet capture showing the SET_CUR + SetInterface alt 1), so the USB event and the first `sample rate => PLL` line can be aligned. The UART alone cannot show it — that is a property of the firmware's print set, not a gap in this capture.
5. **Whether the DAC is reprogrammed per rate.** The UART shows no DAC register traffic on a rate change — but absence of a print is not proof of absence of writes. To settle it, use the interactive console (RX proven working, §2g) to dump DAC registers before and after a switch — e.g. `i2c_read_byte` on regs 0x00, 0x05 (CLK GEAR), 0x39 (INPUT SELECTION), 0x3A, 0x3B, 0x58 (FILTER SHAPE) at 48 kHz and at 768 kHz — and/or `readmem32` the FlexIO TIMCMP registers. Record the exact commands used and their replies in the capture.
6. **The `flex io init` c/d fields.** Capture switches that flip d within the same rate (already seen: 96k, 384k, 768k, DSD512) **with a note of what the host was doing at that moment** (stream running vs idle, first switch after boot vs repeat switch, resume vs fresh switch). The current logs show d flipping but not *why*; the bench note is what turns the pattern into a meaning. Do not guess c/d in the meantime.
7. **A rate change that fails.** All switches in the existing capture succeed (`audio dma start` always follows). If the v2.28 "rate change freezes" symptom is to be compared against stock, capture a stock switch under the same host/conditions that freeze the build (same rates, same player, same switch cadence) and note any missing `audio dma start`, any repeated `audio DMA Stop` without a start, or any line not seen before. A clean stock run under those exact conditions is the control.
8. **Capture hygiene for the fresh log:** start the terminal *before* power-on (Log 1's leading `�` came from connecting mid-stream); keep the whole session in one file with no re-pastes (Log 2's head duplicated Log 1); mark the exact moment of each host rate switch in the log (a typed marker line or a timestamped host-side note); keep the `set vol` sweeps in (they are harmless) but do not trim the lines between switches — the `usb need resume!` / `HID Set Idle` / `USB ADC max sample rate` lines are the resume/enumeration context.

**Bottom line for the parent:** the UART half of Omar's question is answerable from disk — the stock firmware hot-switches rates with a fixed 4–6 line print block, re-programs FlexIO + Audio PLL per switch, never re-inits the DAC on the UART, and the DMA buffer never moves. What the UART cannot answer (BCLK/LRCLK numbers, TIMCMP values, whether DAC registers change per rate, SET_CUR timing) needs the disassembly half (Worker B territory) and, for the un-captured rates, one fresh bench session as specified above.

---

## Sources consulted

- `~/workspace/your_files/ds03-uart-output.txt` (452 lines, 9,702 B, 2026-10-26) — sole raw stock UART capture; all §2 quotes from here.
- `~/workspace/flexio-notes/ds03-flexio-sessions-and-meoow-dac-plan.md` (§1 raw logs, §2 distilled findings) — source doc + Oct 26 analysis; c/d "meaning UNKNOWN" and DMA/PLL readings cross-checked here.
- `~/workspace/ds03-dac-power/DS03_DAC_PINS_AND_BOOT_SEQUENCE.md` (§3.3 rate→MCLK table, §6.3 mode-0 re-init paths) — disassembly context only, no additional UART lines.
- `~/workspace/ds03-gain/DS03_DAC_DETECT_FINDINGS.md`, `~/workspace/ds03-dac-power/DS03_DAC_POWER_FINDINGS.md` — read first per task; boot/DAC-detect context.
- `~/memory/2026-10-26.md` (lines 35–38) — memory record of the five captures; used only to locate the files, all claims re-verified against the files on disk.
- Negative checks: `~/workspace/bench-logs/` (8 Maestro logs, zero stock strings), `~/workspace/kh-fw/` (firmware + READMEs only), `~/workspace/user/files/` (no stock strings in any paste), `~/workspace/ds03-gain/` + `~/workspace/ds03-dac-power/` (analysis docs, no raw logs), whole-workspace filename search.
