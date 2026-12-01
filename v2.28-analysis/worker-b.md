# Worker B — DS03 v2.28 rate-change freeze + instability

**Scope:** read-only analysis. No tree modified, nothing built.
**Subject tree:** `~/workspace/meow-v228/ds03-meow-mclk45/` (mclk45 / v2.28, build
`build/ds03_meow_mclk45.bin`, 131,072 B, built 2026-11-22 20:10).
**References:** `~/workspace/meow-v216-fixed/` (BUILD_REPORT.md, RING_FULL_DIAGNOSIS.md),
`~/workspace/meow-v216/` (DIAGNOSIS.md).
**SDK examined:** `~/workspace/ds03-port/mcux-sdk` — the Makefile's default SDK path
(`Makefile:119`), i.e. the SDK this tree builds against. All SDK file:line cites are
to that copy.
**ELF examined:** `build/ds03_meow_mclk45.elf` (read-only `nm`/`objdump`).

**Bench facts (ground truth):**
- v2.27 (2026-11-23 ~01:26 IST, Omar): 48 kHz plays clean (ufpcb 21.33, fr1000 6001–6013,
  interval 2666 µs, cbrate 375/s, ring ~4100, ovr 0, fb 0x00060000, T1, TIMCMP
  0x3F0F/0x03FF, root 98304000). Same-rate restart 48→48 works twice. Rate change to a
  DIFFERENT rate freezes: log shows `[24167] USB set interface 1 alt 0`,
  `[24167] AUDIO stop reason set interface alt 0`, `[24167] AUDIO stop (was alt 1 rate
  48000)` — then nothing. No RING after [23599], no alt 1, no SET_CUR, no rate-change
  start/done, no AUDIO start. OLED, UART and audio all frozen. After a reconnect,
  48 kHz plays as static.
- v2.28 (2026-11-23 01:50 IST, Omar): *"this code only works at 48khz when i change
  the rate it freezes and its not stable."* No v2.28 log or OLED report was supplied.
- No watchdog is enabled anywhere in the tree (README: "No watchdog is enabled",
  "No watchdog reset is enabled (not authorised)"; grep finds no WDOG enable). A
  freeze therefore never self-recovers; only a re-plug reboots the board. **[VERIFIED]**

**Headline result:** the v2.28 README's freeze analysis is wrong in one decisive
respect. It claims "no main-loop task has an unbounded loop and no ISR can block, so
the hang is a hard fault or an interrupt storm". That is true of the *app* code. It
is **false of the NXP EHCI USB driver code that runs on this exact path**: every EP0
SETUP packet runs an **unbounded EPFLUSH/EPSR spin inside the USB ISR**
(`usb_device_ehci.c`, `USB_DeviceEhciCancelControlPipe`), and the SetInterface
endpoint teardown runs the same spin (`USB_DeviceEhciCancel`). That is the
rank-1 freeze mechanism (§2.1). It matches the v2.27 signature exactly, needs no
fault and no storm, and is invisible to the v2.28 fault handler and heartbeat — which
is why v2.28 still freezes.

**Claim labels used below:** **[VERIFIED]** = seen in source, SDK source, or the
v2.28 ELF. **[INFERRED]** = follows from verified facts but not directly observed.
**[UNKNOWN]** = cannot be settled from the tree; a bench observation is named.

---

## 1. The complete rate-change path

### 1.1 Host → ISR (records only)

| Step | Code | What happens |
|---|---|---|
| Host sends SetInterface (streaming IF, alt 0 or 1–4) | `src/usb_audio.c:1263-1289` (`device_callback`, `kUSB_DeviceEventSetInterface`) | ISR records `s_setIfNum`/`s_setIfAlt`, sets `s_setIfPending = true` (`:1283-1286`). No start/stop here. **[VERIFIED]** |
| Host sends SET_CUR sampling freq | `src/usb_audio.c:880-946` (`audio_class_callback`, `USB_DEVICE_AUDIO_CS_SET_CUR_SAMPLING_FREQ_CONTROL`) | ISR validates the rate against `g_ds03AudioRates`, sets `s_sampleRate = rate` immediately (`:920`), and **only if `s_streamAlt != 0`** sets `s_rateChangeAlt`/`s_rateChangePending = true` (`:921-924`). Unsupported rates are ignored silently (`:925-935`). No AUDIO call, no I2C, no DSP in the ISR. **[VERIFIED]** |
| Host sends SetConfiguration 0 | `src/usb_audio.c:1227-1261` | ISR writes the *same* `s_setIfNum`/`s_setIfAlt`/`s_setIfPending` slot with alt 0 (`:1240-1246`). **[VERIFIED]** |
| Bus reset | `src/usb_audio.c:1215-1225` | ISR sets `s_streamAlt = 0`, `s_configuration = 0`, `s_fbPrimed = false`, logs only. **It does NOT stop the audio engine** — see §4.5. **[VERIFIED]** |
| OUT audio packet completes | `src/usb_audio.c:680-754` (`kUSB_DeviceAudioEventStreamRecvResponse`) | ISR unpacks (alt 2/3) or passes through (alt 1/4) and calls `AUDIO_WriteFrames`, then `prime_out()` unconditionally. Write is gated on `s_streamAlt != 0` (`:684`). **[VERIFIED]** |
| SOF | `src/usb_audio.c:~1325-1360` (`kUSB_DeviceEventSOF`) | ISR counts SOF, reads FRINDEX, counts lost/duplicate SOF. Does not drive feedback. **[VERIFIED]** |

**Single-slot hazard (deferred flags are one bool + one byte each):**
`s_setIfPending`/`s_setIfAlt` (`usb_audio.c:233-234`) and `s_rateChangePending`/
`s_rateChangeAlt` (`:235-236`) hold exactly one pending event. If the host sends
two SetInterface requests before the main loop runs once — the normal Windows
rate-change burst is SetInterface alt 0 → SET_CUR → SetInterface alt 1, ~1 ms
apart, while one main-loop iteration can exceed that during the 1 s RING block
or a slow OLED flush — the second overwrites the first and the first is lost
silently. The loss is *mostly* benign (see §2.6), but it is real and unlogged.
**[VERIFIED — code shape; loss on the bench is INFERRED, never observed.]**

### 1.2 Main loop — `USB_AUDIO_Task` (`src/usb_audio.c:1671-1800`)

Order per iteration: `usb_audio_log_deferred()` (`:1676`, drains ISR-recorded log
events, disables IRQs only to copy-and-clear flags, `:1605`) →
`AUDIO_DrainDeferredLog()` (`:1677`) → SetInterface block (`:1681-1728`) → SET_CUR
rate-change block (`:1732-1767`) → feedback block (`:1776-1795`, every ≥64
microframes while streaming).

**SetInterface block** (`:1681-1728`):
- alt 0 → log `"stop reason set interface alt 0"` → `stream_stop()` (`:1684-1688`).
- alt 1–4, stream already running → log `"restart start old %lu new %lu alt %u"`
  and `"stop reason set interface alt %u (restart)"` → `stream_stop()` →
  `stream_start(alt)` → log `"restart done …"` or `"restart FAILED …"`
  (`:1695-1727`).
- alt 1–4, stream stopped → `stream_start(alt)` directly (`:1711`).

**SET_CUR rate-change block** (`:1732-1767`): if `s_rateChangePending`, clear it,
and if still streaming log `"rate change start old %lu new %lu alt %u"` →
`stream_stop()` → `stream_start(alt)` → log `"rate change done …"` or
`"rate change FAILED …"`. If the stream already stopped, the pending flag is
cleared and nothing restarts (`:1736-1738`).

**Feedback block** (`:1776-1795`): while `s_streamAlt != 0`, every ≥64 FRINDEX
microframes call `feedback_update(AUDIO_GetFramesConsumed(), frNow)` (`:570-640`)
then `feedback_send()` (`:642-668`). `feedback_send` returns at once if
`s_fbPrimed` (a send is in flight); a lost `StreamSendResponse` completion
leaves `s_fbPrimed` true forever and feedback silently stops updating.
**[VERIFIED]**

### 1.3 `stream_stop` / `stream_start` (`src/usb_audio.c:503-514`, `:442-501`)

`stream_stop()` (`:503-514`):
1. Early return if `s_streamAlt == 0` (`:505-508`).
2. `DBGLOG_Printf("AUDIO", "stop (was alt %u rate %lu)")` (`:510`) — **this log
   line is queued BEFORE `AUDIO_Stop` runs** (see §6 correction 1).
3. `s_streamAlt = 0U` (`:511`).
4. `AUDIO_Stop()` (`:512`).

`stream_start(alt)` (`:442-501`):
1. `AUDIO_Start(s_sampleRate, dsd)` (`:451`); on failure log `ERROR … AUDIO_Start
   failed …` and return **without setting `s_streamAlt` and without priming OUT**
   (`:452-459`).
2. `s_streamAlt = alt`; `s_fbNominal = feedback_nominal(s_sampleRate)`;
   `s_fbFiltered = s_fbNominal`; seed FRINDEX base; `s_fbPrimed = false`
   (`:460-471`).
3. `prime_out()` (`:472`).
4. DAC readback — **new in v2.28**: five blocking I2C reads
   (`ES9039Q2M_Read` regs 74, 75, 86, 1, 57) and two log lines (`:484-500`).
   This runs **after** streaming has started, with the USB ISR still filling
   the ring and the DMA callback still draining it.

### 1.4 `AUDIO_Stop` / `AUDIO_Start` (`src/audio_engine.c:1453-1500`, `:1085-1451`)

`AUDIO_Stop()` (`:1453-1500`): early return if `!s_running` (`:1455-1458`) →
`NVIC_DisableIRQ(DMA0_DMA16_IRQn)` + `NVIC_ClearPendingIRQ` (`:1478-1479`) →
`s_running = false` (`:1480`) → clear PendSV (`SCB->ICSR = PENDSVCLR`, `:1485`) →
reset triple-buffer state (`:1488-1492`) →
`FLEXIO_I2S_TransferAbortSendEDMA` (`:1494`) → `AMP_Power(false)` (`:1496`).
**The DMA IRQ stays disabled until the next `AUDIO_Start` re-enables it.**
The FlexIO peripheral itself is **never stopped** — no `CTRL`/`FLEXEN` write,
timers keep running (see §6 correction 2). **[VERIFIED]**

`AUDIO_Start(rate, dsd)` (`:1085-1451`), all in the main loop:
1. Guards: `!s_i2sInit` → false (`:1099`); unsupported rate → false (`:1103`).
2. If running, `AUDIO_Stop()` (`:1105-1108`).
3. `NVIC_DisableIRQ(DMA0_DMA16_IRQn)` + clear pending + `PENDSVCLR`
   (`:1150-1153`); re-create the FlexIO I2S EDMA handle — this **memsets the
   handle, zeroing the queue, the TCD pool and the callback** — and re-enable
   channel interrupts (`:1155-1159`).
4. **PLL family switch, only if `is44k1 != s_is44k1`** (`:1161-1187`):
   `audio_pll_set_family()` (`:278-337`) replicates the SDK's
   `CLOCK_InitAudioPll` sequence (bypass → NUM/DENOM → DIV_SELECT +
   POST_DIV_SELECT 2 → MISC2 clear → lock poll → unbypass) with a **bounded**
   lock wait: at most `DS03_AUDIO_PLL_LOCK_MAX_POLLS = 1000000` polls
   (`:277`, `:324-334`), ~30–50 ms claimed, `false` on timeout. On failure the
   start aborts and the DMA IRQ is re-enabled (`:1170-1183`).
5. `dac_set_mode(dsd)` (`:1192`) — see §1.5. Failure is **non-fatal and
   unlogged**; the start continues.
6. Re-measure the FlexIO2 root from CCM registers (`measure_flexio2_root_hz()`,
   `:377-467`; `:1223`), compute `timDiv = root / (rate*64)`, reject if not
   exactly divisible, odd, or outside [2, 512] (`:1247-1268`). `s_rootError` is
   a warning only.
7. `timDivComp = timDiv` (MCLK42 revert of the MCLK30 halving — §5) (`:~1290`);
   `FLEXIO_I2S_TransferSetFormatEDMA` with the requested rate and measured root
   (`:~1305`); direct `TIMCMP[1] = 32*timDivComp - 1`,
   `TIMCMP[0] = (63<<8)|(timDivComp/2 - 1)` with readback check (`:1317-1335`).
   **TIMCMP is rewritten while the FlexIO timers are still running**
   (see §1.4 note above).
8. `AUDIO_RestoreMclk()` — rewrites timer 2 only (`:1072-1083`).
9. Prime all three DMA buffers with silence, mark READY, reset the in-flight
   FIFO, `s_refillPending`, `s_starveCount`; **reset `s_writeIdx = 0` /
   `s_readIdx = 0`** (`:1389-1390`); `s_running = true`; `s_rate = rate`
   (`:1393-1395`). The ring reset happens with the **USB ISR still enabled** —
   see §2.7 for why this is (narrowly) safe.
10. `DSP_OnRateChange(sampleRateHz, dsd)` (`:1406`, `src/dsp.c:70-88`):
    `peq_on_rate_change()` (clears filter state under brief `__disable_irq`,
    recomputes biquads, `src/dsp/peq_dsp.cpp:304`) + `tuning_set_rate()`
    (8 biquads, double-precision `pow`/`sin`/`cos`/`sqrt`, `src/dsp/tuning.cpp:134`).
    Bounded loops, no waits. **[VERIFIED]**
11. Submit buf0, buf1 via `FLEXIO_I2S_TransferSendEDMA` (`:1408-1435`); either
    failure sets `s_running = false`, re-enables the DMA IRQ and returns false.
12. `EnableIRQ(DMA0_DMA16_IRQn)` (`:1441`); `AMP_Power(true)` (`:1448`); return true.

**DMA-IRQ balance (MCLK44 fix, VERIFIED):** every `AUDIO_Start` return path —
success (`:1441`) and all six failure returns (`:1179`, `:1248`, `:1258`,
`:1325`, `:1416`, `:1429`) — re-enables the DMA IRQ. The v2.26 failure mode
(failed start leaves the IRQ masked) is closed in this tree.

### 1.5 DAC on the rate path — `dac_set_mode` only, no re-init

`dac_set_mode(dsd)` (`src/audio_engine.c:490-521`) writes reg 1 = 0x81 (PCM) /
0x83 (DSD), reg 57 = 0xC0 / 0x42, then unmute reg 86 = 0x00, via
`ES9039Q2M_WriteForce` → `i2c_write_reg_at` (`src/es9039q2m.c:130-162`): up to
**10 attempts, 10 ms apart** per register, each attempt a blocking
`LPI2C_MasterTransferBlocking`. The full DAC init (`ES9039Q2M_Init48k`,
`src/es9039q2m.c`) is **never re-run on a rate change** — only the three mode
registers are touched. If the DAC has lost its init state (e.g. clock glitch
during the PLL switch, §4.4), no rate change restores it. **[VERIFIED]**

### 1.6 Consumer — DMA callback + PendSV (`src/audio_engine.c:640-845`, `:616-637`)

`audio_dma_callback` (eDMA major-loop-complete, DMA0 ch 0, NVIC priority 0):
counts the callback, measures the DWT inter-callback interval, reads FRINDEX,
returns at once if `!s_running` (`:739`), pops the finished buffer from the
in-flight FIFO, submits the next READY buffer (or the permanent zero silence
buffer, counting a starve), re-submits via `FLEXIO_I2S_TransferSendEDMA`, sets
`s_refillPending` and pends PendSV. `PendSV_Handler` (priority 6) refills every
FREE buffer from the ring (`refill_dma_buffer`, `:525-610`: memcpy + DSP,
zero-fill + `s_underruns++` on short take, `:559`) and marks it READY.
`refill_dma_buffer`'s 60%-budget check trips `s_dspBypass` (sticky per rate).

**SDK layer beneath the callback (VERIFIED in the SDK source):**
`FLEXIO_I2S_TxEDMACallback` (`fsl_flexio_i2s_edma.c:66-82`) memsets the finished
queue slot, advances `queueDriver`, calls our callback, and **then, if
`queue[queueDriver].data == NULL`, calls `FLEXIO_I2S_TransferAbortSendEDMA`**
(`:79-82`) — i.e. the SDK aborts the transfer if our callback did not queue a
next buffer. Our callback always submits something (real or silence), so this
fires only if our `TransferSendEDMA` fails (e.g. QueueFull). `EDMA_HandleIRQ`
(`fsl_edma.c:1398`) clears the channel interrupt flag (`CINT`) on entry, so a
correctly-completing transfer cannot re-trigger. `EDMA_AbortTransfer`
(`fsl_edma.c:1345-1368`) is register writes only, no waits. **[VERIFIED]**

### 1.7 Ring, feedback, amp state on the path

- Ring: 8192 frames, 64 KiB (`src/audio_engine.h:70`, `audio_engine.c:60-65`);
  level = `s_writeIdx - s_readIdx`; full ⟺ 8191 (one frame kept empty);
  overrun drops the **newest** data, `s_overruns++` once per packet
  (`audio_engine.c:1540-1555`). Producer = USB ISR (`AUDIO_WriteFrames`,
  `:1505-1570`, refuses writes while `!s_running`, `:1537`). Consumer = PendSV
  refill. Nothing wedges on a full ring. **[VERIFIED — as in RING_FULL_DIAGNOSIS.md]**
- Feedback (`usb_audio.c:570-640`): measured rate via FRINDEX delta
  (`instant = deltaFrames<<16 / deltaUf`), low-pass 7/8 + 1/8, ring-level trim
  `corr = err*4` clamped to **±5% of nominal** (`maxCorr = nominal/20`), total
  clamped to **±10%** (`nominal*9/10 … nominal*11/10`). A true rate error
  beyond ±10% pins `fb` at the floor/ceiling and the ring still fills/drains.
  **[VERIFIED]**
- Amp: `AMP_Power(true)` only at the end of a successful `AUDIO_Start`
  (`audio_engine.c:1448`); `AMP_Power(false)` in `AUDIO_Stop` (`:1496`). Amp
  state never gates the drain. **[VERIFIED]**

---

## 2. Ranked freeze candidates

### 2.1 RANK 1 — Unbounded EPFLUSH/EPSR spin in the EHCI driver, inside the USB ISR, on every EP0 SETUP

**Mechanism (VERIFIED in SDK source):** `USB_DeviceEhciCancelControlPipe`
(`middleware/usb/device/usb_device_ehci.c:509-615`) contains two unbounded
waits with no timeout, no counter, no exit except the hardware bit clearing:

```c
/* :544-555 */
do {
    ehciState->registerBase->EPFLUSH |= primeBit;
    while (0U != (ehciState->registerBase->EPFLUSH & primeBit)) { }
} while (0U != (ehciState->registerBase->EPSR & primeBit));
```

It is called from `USB_DeviceEhciInterruptTokenDone` (`:617-852`) at `:646` and
`:648` — **twice per SETUP packet** (data phase, then status phase), whenever
`EPSETUPSR != 0` (`:631-637`). TokenDone runs inside the USB ISR
(`USB_OTG1_IRQHandler`, `src/usb_audio.c:~1412`, priority 5). The same spin
exists in the generic `USB_DeviceEhciCancel` (`:1781`, `:1789`), called from
endpoint init/deinit/stall/unstall (`:249`, `:254`, `:340`, `:345`, `:393-400`,
`:408`, `:413`, `:452`, `:457`) — and the audio class driver tears down and
re-creates the streaming endpoints on every SetInterface alt change, via
`USB_DeviceCh9SetInterface` (`output/source/device/usb_device_ch9.c:794-841`),
**synchronously in the control-transfer path, before the app's deferred
`device_callback` ever runs**. Critically, that teardown happens while the OUT
endpoint is still primed: the app's `stream_stop()` is deferred to the main
loop and has not run yet when the stack processes the SetInterface request.

If the flush never completes — endpoint in a state where EPFLUSH/EPSR does not
clear (e.g. an isochronous transfer still active/primed at teardown, a flush
racing a concurrent prime from `prime_out()`) — the CPU spins inside the USB
ISR forever. Consequences, all matching the bench signature exactly:
- Main loop starves → OLED frozen (`UI_Task` never runs), CDC/UART log frozen
  (`DBGLOG_Task` never runs), no further RING lines.
- `SysTick` (lowest priority) starves → `DS03_Millis()` freezes → heartbeat
  frozen, CDC 100 ms timeout recovery never fires.
- No further USB requests are processed → the host never gets past the
  SET_CUR / SetInterface alt 1 that follows the alt 0 → no `"SET_CUR rate"`,
  no `"set interface 1 alt 1"`, no `"rate change start"`, no `"AUDIO start"` in
  the log — exactly the v2.27 log.
- No hard fault occurs → the v2.28 fault handler never runs and the OLED shows
  **no** FAULT display — consistent with Omar's v2.28 report mentioning no FAULT.
- No watchdog exists → the freeze is permanent until re-plug.
- The DMA ISR (priority 0) still pre-empts the spinning USB ISR, so the DMA
  keeps draining the ring into silence buffers — "audio stopped" without the
  clocks necessarily stopping.

**Why it is rate-change-specific:** a rate change is the only normal operation
that issues a burst of EP0 SETUPs (SetInterface alt 0 → SET_CUR → SetInterface
alt 1) **while a live, primed isochronous OUT endpoint is being torn down**.
At first play (48 kHz) there is a single SetInterface alt 1 and the OUT
endpoint was never primed, so there is nothing active to flush. Every
subsequent rate change re-enters the teardown-with-live-endpoint case.

**What would prove it:** (a) after the freeze, the device is dead on the bus —
USBView shows it gone / not responding, the host stops seeing SOF traffic
(USBPcap: SET_CUR or alt-1 SETUP sent, no status-stage completion, no further
USB traffic); (b) the OLED shows no FAULT and the last RING line's `hb` is
frozen with `task 1` (the spin starts while the main loop is in
`USB_AUDIO_Task`, or the task value at the moment the ISR took over);
(c) a USBPcap of a freezing rate change shows the stall beginning exactly at a
SETUP packet, not mid-stream. **What would disprove it:** the device still
enumerates and answers EP0 after the freeze (then the spin is not in the USB
ISR — see rank 4), or the OLED shows FAULT (rank 3).

**Trigger precondition: [UNKNOWN].** The spin is unbounded in code, but the
hardware normally clears EPFLUSH/EPSR promptly — the tree contains no proof of
*which* endpoint state makes it stick. The most likely trigger is the
teardown of the still-primed OUT endpoint (deferred stop), i.e. the
SetInterface alt 0 arriving while an OUT transfer is active/primed. That is
**[INFERRED]** from the ordering (stack teardown in ISR precedes deferred
`stream_stop`), not observed.

### 2.2 RANK 2 — Unbounded SUTW tripwire spin on every SETUP (`FillSetupBuffer`)

**Mechanism (VERIFIED in SDK source):** `USB_DeviceEhciFillSetupBuffer`
(`usb_device_ehci.c:472-508`) runs on **every** setup packet
(`TokenDone :655`), inside the USB ISR:

```c
/* :480-491 */
while (0U != waitingSafelyAccess) {
    ehciState->registerBase->USBCMD |= USBHS_USBCMD_SUTW_MASK;
    /* copy setupBuffer -> setupBufferBack */
    if (0U != (ehciState->registerBase->USBCMD & USBHS_USBCMD_SUTW_MASK))
        waitingSafelyAccess = 0U;
}
```

If the SUTW bit never reads back set, the USB ISR spins forever, with the same
observable signature as rank 1 (everything frozen, no FAULT, no RING, host
stalled at the SETUP). It is ranked below 2.1 only because SUTW is a
single-register tripwire that the hardware sets within a bus cycle in normal
operation, while the EPFLUSH/EPSR flush depends on endpoint transfer state
that the rate change actively disturbs. **Trigger precondition: [UNKNOWN].**
Same bench discriminators as rank 1 (USB liveness, no FAULT, stall at a SETUP).

### 2.3 RANK 3 — Hard fault (including double-fault lockup); stack size is a red herring

**Mechanism:** a fault (null/garbage dereference, bad DMA address, corrupted
dTD pointer walked by `TokenDone`, `:705-742`) puts the CPU in
`HardFault_Handler`. In v2.27 the default handler looped silently — a perfect
match for "everything froze". In v2.28 the new handler (`src/fault.c:94-108`)
captures HFSR/CFSR/stacked PC and shows FAULT on the OLED
(`Fault_Capture`, `src/fault.c:30-88`), then loops. **Omar's v2.28 report
mentions no FAULT display.** If the OLED genuinely shows no FAULT after a
v2.28 freeze, a single hard fault is excluded — but two escape hatches remain:
(a) a fault *inside* `Fault_Capture` itself (it calls `DBGLOG_Printf` before
`__disable_irq()`, `:48-60`, and the OLED flush does blocking I2C) escalates
to lockup with no display; (b) Omar may simply not have looked at / reported
the OLED. **[UNKNOWN — needs the OLED reading.]**

**Stack-overflow sub-case — checked and DEMOTED (VERIFIED, not causal):**
the ELF proves the main stack is exactly 1 KiB (`__StackLimit 0x2001FC00`,
`__StackTop 0x20020000`) and `main`'s prologue reserves 744 B for its whole
lifetime (`stmdb sp!, {r4-r11,lr}` + `sub.w sp, sp, #708`, `main @ 0xd75c`),
leaving **280 B** for everything nested under the main loop. The deepest
chains exceed that (`DBGLOG_Printf` alone is 216 B: 160 B `line[]` + pushes,
`src/dbglog.c:259-300` region; `USB_AUDIO_Task` 36 B + `stream_start` 44 B +
`DBGLOG_Printf` 216 B ≈ 296 B > 280 B before any ISR). **But the overflow is
benign in this build:** `.bss` ends at `0x20017CD4`, the heap ends at
`0x200180D8`, and nothing is allocated between `0x200180D8` and `0x2001FC00` —
**31,528 bytes of unallocated DTCM** sit below the stack. An overflow of a few
hundred bytes writes into dead RAM, corrupts nothing, and cannot fault. The
1 KiB stack is a latent hazard (it becomes real if `.bss`/heap grows into the
gap, and there is no guard or paint check), not the freeze cause. Do not
"fix" the freeze by enlarging the stack.

**What would prove rank 3:** OLED shows `FAULT` + HFSR/CFSR/PC after a v2.28
freeze (the PC then names the faulting instruction — disassemble it against
the ELF). **What would disprove it:** no FAULT on the OLED *and* the device
dead on the bus (→ rank 1/2) or alive on the bus (→ rank 4).

### 2.4 RANK 4 — Bounded-but-long I2C stall in `dac_set_mode` (+ v2.28 readback): a multi-second pause, not a permanent freeze

**Mechanism (VERIFIED):** every `AUDIO_Start` calls `dac_set_mode`
(`audio_engine.c:1192`), which does 3 blocking I2C writes (regs 1, 57, 86).
Each write retries up to 10× with 10 ms gaps (`es9039q2m.c:130-162`). Each
blocking transfer's waits are bounded by `I2C_RETRY_TIMES = 100000`
(`Makefile:141-147`; **verified in the v2.28 ELF itself**: `LPI2C_MasterWaitForTxReady
@ 0x85dc` loads `0x000186a0` = 100,000, decrements per iteration, returns
timeout 909; the constant appears at 8 sites in the LPI2C code). Worst case if
the DAC NAKs every attempt: ~3 registers × 10 attempts × (several bounded
waits each, each up to ~10+ ms) + 270 ms of inter-attempt delays ≈ **seconds**
of main-loop stall, during which the OLED, log and RING all stop — but the USB
ISR keeps running, the host keeps getting EP0 responses, and the stall **ends**
(`dac_set_mode` returns false, the start continues, `AUDIO_Start` does not
abort on it). v2.28 adds five more blocking reads in `stream_start`
(`usb_audio.c:484-497`) and one read per second in the RING block
(`main.c`, `ES9039Q2M_Read(reg 245)`), so a sick I2C bus stretches every
second, not just rate changes.

**Why it cannot be the permanent freeze:** the waits are bounded and the
function always returns; a v2.27 log gap that never ends is not this. It *can*
explain "not stable" (multi-second hesitation on every rate change **if** the
DAC stops answering I2C at that moment — e.g. because the PLL switch glitches
MCLK, §4.4 — followed by static if `dac_set_mode` failed silently and reg 1
stayed 0x80). **What would prove it:** RING lines resume after a few seconds
with a `"rate change done"` or `"rate change FAILED"` line and/or the DAC
readback showing `reg1 0x80` / `reg57 != 0xC0`; the device stays enumerated
throughout. **What would disprove it:** the gap never ends, or the device is
dead on the bus.

### 2.5 RANK 5 — DMA consumer death (N1-class): silence + full ring, not a freeze

**Mechanism (INFERRED from the v2.16 diagnosis, unchanged in v2.28):** the
eDMA error interrupt (`DMA_ERROR_IRQn`) is enabled nowhere in the tree. If a
transfer errors (bad TCD, address error), the channel halts, no major-loop
interrupt ever fires, `audio_dma_callback` never runs, the ring fills and
`ovr` climbs — while the main loop, OLED and log keep running. The EDMA error
status register is never read or logged anywhere. The SDK's abort-if-empty
path (`fsl_flexio_i2s_edma.c:79-82`) can also kill the stream silently if our
callback's submit fails. This explains *silence with a live UI*, which is the
opposite of Omar's freeze report, so it ranks low here — but it is the leading
candidate for the "no sound above 48 kHz" half of the history and for any
fixed-rate silence. **What would prove it:** `cb 0`, `interval 0`, ring pinned
8191, `ovr` rising, RING lines still flowing (the RING_FULL_DIAGNOSIS §4
discriminator). **Not** a freeze mechanism.

### 2.6 RANK 6 — Single-slot deferred-event loss: desync/silence, not a freeze

**Mechanism (VERIFIED code shape):** §1.1 — two SetInterface (or SET_CUR)
events between main-loop iterations collapse to the last one. The collapse is
*mostly* benign because the SetInterface alt-1 path re-runs stop+start
(`usb_audio.c:1695-1727`) and the SET_CUR path re-runs stop+start
(`:1732-1767`). The harmful case is narrow: if the **alt-1 is lost and alt-0
wins** (host sent alt 0 then alt 1, loop saw only alt 0), the device stops
while the host believes it is streaming — silence with a *live* UI and flowing
RING lines (`rate <new>`, `ring 0`, `alt 0`). No freeze. A second harmful
interleaving: SET_CUR arrives while `s_streamAlt == 0` (between the deferred
alt-0 stop and the alt-1 start) — `s_rateChangePending` is *not* set
(`usb_audio.c:921`), which is correct, because the later alt-1 start uses the
already-updated `s_sampleRate`. **[VERIFIED logic; bench occurrence UNKNOWN.]**

### 2.7 Checked and ruled out as freeze causes

- **Audio PLL lock wait** — bounded (1,000,000 polls, `audio_engine.c:324-334`);
  returns false, start aborts gracefully. The *unbounded* SDK wait this
  replaced was a v2.16 defect, already fixed. **[VERIFIED]**
- **DMA IRQ left disabled after a failed start** — fixed in MCLK44; all seven
  `AUDIO_Start` return paths re-enable it (§1.4). **[VERIFIED]**
- **DMA/FlexIO reconfigure-while-running** — `AUDIO_Start`/`AUDIO_Stop` run
  with the DMA IRQ disabled and the transfer aborted first; the DMA callback
  cannot interleave (`audio_engine.c:1150-1159`, `:1478-1494`). TIMCMP *is*
  rewritten while the FlexIO timers run (§1.4) — that can glitch clocks
  (§4.4), but it cannot stall the CPU. **[VERIFIED]**
- **Ring-index reset race** — `s_writeIdx`/`s_readIdx` are reset in
  `AUDIO_Start` (`:1389-1390`) with the USB ISR still enabled, but the USB
  write path is gated twice: `s_streamAlt == 0` in the ISR callback
  (`usb_audio.c:684`) and `!s_running` in `AUDIO_WriteFrames`
  (`audio_engine.c:1537`), and `s_running` is set true only *after* the reset
  (`:1393`). A packet arriving mid-reset is dropped, never corrupting.
  **[VERIFIED]**
- **PendSV/DMA-callback deadlock** — both check `!s_running` and return at
  once (`audio_engine.c:620`, `:739`); `s_refillPending` is cleared on stop
  (`:1485`); no shared lock exists. The in-flight FIFO is self-healing
  (pop guarded on `head != tail`, `:745-755`). **[VERIFIED]**
- **`s_running` not `volatile`** (`audio_engine.c:177`) — it is read in ISR
  context (DMA callback `:739`, PendSV `:620`, `AUDIO_WriteFrames` `:1537`
  from the USB ISR) but written only in the main loop. In practice each
  function reloads it per invocation; no loop hoists it. Latent hygiene issue,
  not a freeze mechanism. **[VERIFIED code fact; consequence INFERRED low.]**
- **UI/OLED blocking** — `UI_Task` (`src/ui.c:1083-1203`) has no loops except
  bounded drawing loops; `SSD1306_Flush` (`src/ssd1306.c:140-160`) breaks out
  of the page loop on a failed push; all LPI2C waits are bounded (§2.4).
  **[VERIFIED]**
- **DBGLOG/CDC stall** — `DBGLOG_Task` (`src/dbglog.c`) never blocks: peek/
  commit staging, Busy/Error retries the same bytes, 100 ms stuck-send timeout
  recovery force-clears `s_sending`. A stalled log loses *lines*, never the
  main loop. (The v2.27 `"CDC send timeout, recovered"` repeats show
  SendResponse completions are still being lost — a diagnostic-quality issue,
  §4.6.) **[VERIFIED]**
- **DSP recalc** — `DSP_OnRateChange` (`src/dsp.c:70-88`) is bounded loops +
  double-precision trig; `peq_on_rate_change`'s `__disable_irq` windows cover
  only two `memset`s (`peq_dsp.cpp:304-325`). No wait, no loop that depends on
  the rate. **[VERIFIED]**
- **Preset-flash unbounded waits** (`src/preset_flash.c:163`, `:368` — FlexSPI
  `while` loops with no timeout, run with IRQs off) — real, but reachable only
  from the PEQ save path (`PRESET_FLASH_SaveConfig`, called from the UI
  inactivity-timeout save, `src/ui.c:~1180`), **not from the rate-change path**.
  Latent, not causal here. **[VERIFIED]**
- **Fault-handler re-entry** — `Fault_Capture` calls `DBGLOG_Printf` before
  `__disable_irq()` (`src/fault.c:48-60`); if the original fault happened
  inside the log ring code, the handler briefly re-enables interrupts in fault
  context. Edge case, ranked under §2.3, not a primary mechanism.
  **[VERIFIED code fact; consequence INFERRED.]**

---

## 3. Why 48 kHz is the only stable rate

**[VERIFIED]** 48 kHz is the boot default of *everything*:

- `s_sampleRate = 48000` (`usb_audio.c:248`), `s_rate = 48000`,
  `s_is44k1 = false` (`audio_engine.c:959-962`, `:1065-1066`).
- `BOARD_ClockInit` boots the Audio PLL in the 48k family, 786.432 MHz
  (`src/board.c:96-108`), FlexIO2 root 98.304 MHz (PreDiv /4, Div /2,
  `:71-73`).
- `AUDIO_StockClocks` programs the 48 kHz TIMCMP values 0x3F0F/0x03FF/0x7F00
  (`audio_engine.c:1043-1071`).
- The first stream start at 48 kHz therefore needs **no PLL family switch, no
  timDiv change, and only one SetInterface** — and the OUT endpoint was never
  primed, so the EHCI teardown in §2.1 has nothing active to flush.

A change to any other rate adds, in varying combination:
- **A different timDiv** (32 @48k/44.1k → 16 @96k/88.2k → 8 @192k/176.4k →
  4 @384k/352.8k → 2 @768k/705.6k) — TIMCMP[0]/[1] rewritten while FlexIO runs.
- **A PLL family switch** for the five 44.1k-family rates (44.1k, 88.2k,
  176.4k, 352.8k, 705.6k): `is44k1 != s_is44k1` (`audio_engine.c:1168`) —
  bypass → reprogram → relock → unbypass, with the FlexIO timers still running
  off the PLL being reprogrammed (§4.4).
- **A three-SETUP burst** (alt 0 → SET_CUR → alt 1) against a live primed
  endpoint — the rank-1 trigger window — where the first play has one SETUP
  against a virgin endpoint.
- **A new DMA callback cadence** (2667 µs @48k → 1333 µs @96k → 167 µs @768k)
  and a new USB packet size, so any ISR-nesting timing hazard is hit 2–16×
  more often per second.

**Rate table (VERIFIED, `audio_engine.c:53-58`):** 44100, 48000, 88200, 96000,
176400, 192000, 352800, 384000, 705600, 768000. Every rate divides the correct
family root exactly with an even `timDiv` in [2, 512] — there is **no
48-kHz-only correctness pattern in the divider math**. In particular a
wrong-family root can never silently produce a valid-but-wrong rate: e.g.
90.3168 MHz root at 48 kHz gives `timDiv` 29.4 (not divisible → DIV ERR,
`audio_engine.c:1247-1258`), and the same holds for every cross-family pair
(the 98.304/90.3168 ratio is not rational over these rates). So the 48-kHz
monopoly is **not** a divider-table bug — it is the combination of
boot-default + no PLL switch + single-SETUP first start + lowest ISR rate.
**[INFERRED from the verified facts above.]**

**Honest gap:** the v2.27 bench shows same-rate restart 48→48 working twice,
and the rank-1 mechanism does not by itself explain why those two restarts
survived while a different-rate change froze. Two reconciliations, both
**[UNKNOWN]**:
(a) timing luck — the spin needs an OUT transfer *active* at the exact moment
of the teardown; same-rate restarts may simply not have had one, or the host
spaced their SETUPs differently;
(b) the trigger is downstream of the clock change rather than the SETUP burst
(e.g. PLL-switch MCLK glitch → DAC stops answering I2C → long main-loop stall
— but that is bounded, §2.4, and does not freeze the USB ISR).
The bench test in §7 (repeat same-rate and different-rate changes 10× each)
discriminates (a) from (b): if same-rate restarts also freeze sometimes, it is
timing; if they never do, the trigger is tied to the clock change itself.

**Also note:** the v2.27 log is the *only* bench evidence that any rate other
than 48 kHz works at all in this lineage (352.8 kHz streamed correctly in the
v2.26 USBPcap, feedback converging to nominal). The per-rate expected numbers
in the README (interval/cbrate/TIMCMP per rate) are predictions, not bench
facts, for every rate except 48 kHz.

---

## 4. Instability even at fixed rates

### 4.1 Feedback clamp: a >10% true error cannot be corrected

`feedback_update` (`usb_audio.c:570-640`): the ring-level correction is clamped
to ±5% of nominal and the total feedback to ±10%. If the true consumer/producer
mismatch exceeds 10% — half-rate drain (the old MCLK30 signature), a wrong
PLL family that somehow passes DIV ERR, or a dead consumer (§2.5) — `fb` pins
at the floor/ceiling and the ring still fills at the residual rate. The loop
is a *rate* servo with a small level trim, not a level controller: it cannot
recover a gross mismatch, only ride it out. At 48 kHz the v2.27 bench shows it
converged (`fb` 0x00060000 exactly nominal), so the loop itself is healthy
there; at untested rates a mismatch would present as ring pinned 8191 + `ovr`
climbing + `fb` pinned at the 10% floor. **[VERIFIED code; bench at other
rates UNKNOWN.]**

### 4.2 Ring budget collapses with rate; feedback cadence does not

8192 frames = 170.7 ms @48 kHz but **10.7 ms @768 kHz**; the DMA buffer period
falls from 2667 µs to 167 µs, while `feedback_update` still runs only every
≥64 microframes (8 ms) — at 768 kHz one feedback interval is ~75% of the whole
ring. A single transient (one missed PendSV refill, one NAK, one slow I2C
read in the main loop delaying `prime_out` re-arm) moves the ring by a large
fraction at high rates and a negligible one at 48 kHz. The consumer is
DMA-driven so main-loop delays do not starve it directly — but the *producer*
re-prime (`prime_out` from the ISR) and the feedback cadence both live on
loops whose timing budget shrinks 16× from 48 kHz to 768 kHz.
**[VERIFIED arithmetic from `audio_engine.h:70-80` + `usb_audio.c:1776-1795`.]**

### 4.3 DSP bypass is a cliff, and the underrun counter is noise

- `refill_dma_buffer` trips `s_dspBypass` (sticky per rate) when one refill
  exceeds 60% of the buffer period (`audio_engine.c:585-610`). The v2.27 log
  shows a refill of 55,658 cycles (~290 µs @192 MHz) at 48 kHz against a 400 µs
  budget — close enough that a slower refill (cache-cold, pre-empted by USB
  ISR) trips the bypass mid-stream, audibly changing the sound, with only the
  `dspByp` flag in the RING line marking it. At 192 kHz the budget is 400 µs
  for a ~187 µs typical refill; at 384 kHz it is 200 µs for tuning-only.
  **[VERIFIED]**
- `s_underruns++` fires on *every* short refill (`audio_engine.c:559`),
  including the first refills of every stream when the ring is legitimately
  empty. `und` therefore climbs at every start and is not by itself evidence
  of a fault. **[VERIFIED]**
- Starve (callback finds no READY buffer, submits silence) is counted
  (`s_starveCount`) and must be 0 in steady state; any PendSV delay past one
  buffer period produces an audible dropout, not a freeze. **[VERIFIED]**

### 4.4 The PLL switch glitches the DAC clocks, and the DAC is never re-initialised

`audio_pll_set_family` is called with the FlexIO timers still running — the
comment "The FlexIO is stopped here, so the PLL change cannot glitch audio"
(`audio_engine.c:1161-1162`) is **false**: `AUDIO_Stop` never writes `CTRL`/
`FLEXEN` and never stops a timer. During the switch the Audio PLL is bypassed,
reprogrammed, relocked and unbypassed while BCLK/LRCK/MCLK keep clocking from
it. The DAC therefore sees a clock glitch on every cross-family rate change.
What the ES9039Q2M does with a glitched MCLK/DPLL is **[UNKNOWN from the
tree]** — but the firmware's response is fixed: it never re-runs
`ES9039Q2M_Init48k`; only `dac_set_mode` (regs 1/57/86) runs per start, and a
`dac_set_mode` failure is swallowed silently (`audio_engine.c:1192-1199`).
Any DAC state lost to the glitch persists until reboot — consistent with the
v2.27 "clean at 48 kHz, static after reconnect + rate change to 48 kHz"
report, and the reason v2.28 added the reg 1 / reg 57 readback
(`usb_audio.c:484-497`). **[VERIFIED code facts; DAC behaviour INFERRED.]**

### 4.5 Bus-reset desync: engine keeps running on silence

`device_callback` on bus reset sets `s_streamAlt = 0` but never calls
`AUDIO_Stop` (`usb_audio.c:1215-1225`). The DMA consumer keeps running
(`s_running` still true), draining an empty ring into silence buffers, and the
amp stays on (`AMP_Power(true)` is never undone). After a bus reset with no
re-enumeration the board plays silence forever with a live UI. The next
SetInterface alt 1 recovers it (`AUDIO_Start` calls `AUDIO_Stop` first,
`audio_engine.c:1105-1108`). **[VERIFIED]**

### 4.6 Log path: SendResponse completions are still being lost

The v2.27 log shows `"CDC send timeout, recovered"` repeatedly ([4963],
[10502], [19718], [19819], [23700], [23801]) plus `"CDC send busy, retry 64
bytes"`. The 100 ms timeout recovery (restored in MCLK44, `src/dbglog.c`)
keeps the log alive, but the underlying loss is not fixed: every lost
completion stalls the log up to 100 ms and delays RING lines, so bench
diagnosis of the *other* faults is itself degraded. `s_fbPrimed` has the same
single-bit-completion fragility for the feedback endpoint
(`usb_audio.c:642-668`). **[VERIFIED from the v2.27 log quoted in the README;
mechanism of the loss UNKNOWN.]**

### 4.7 One missed callback / one slow I2C write cascades

- One missed DMA callback: the next callback still submits the next READY
  buffer; the triple buffer absorbs one miss. Two consecutive misses starve
  → silence buffer → dropout, then self-heals. No latch. **[VERIFIED]**
- One slow I2C write: `dac_set_mode` retries up to 10×10 ms per register
  (§2.4); a transient NAK costs ~100 ms of main-loop time, not a freeze, but
  it delays the *next* start and the RING cadence. **[VERIFIED]**
- One NAK on the OUT pipe: the host retries isochronous data next microframe;
  the ring absorbs it. **[INFERRED from isochronous semantics + ring size.]**

---

## 5. Comparison with v2.16-fixed — what changed on this path

The rate path is **not** identical to v2.16-fixed. The shape (deferred
SetInterface + SET_CUR → main-loop stop/start → `AUDIO_Start`/`AUDIO_Stop`)
is the same, but nearly every step inside it changed between MCLK33 (v2.16)
and MCLK45 (v2.28):

| Item | v2.16-fixed | v2.28 | Consequence for the freeze |
|---|---|---|---|
| Audio PLL switch | SDK `CLOCK_InitAudioPll` — **unbounded** LOCK wait (`audio_engine.c:~219`) | Manual sequence, bounded 1,000,000 polls (`audio_engine.c:278-337`) | The old unbounded-PLL freeze is **fixed**; it cannot be the current cause |
| FlexIO2 root | 49.152 MHz (PreDiv /8) | **98.304 MHz** (PreDiv /4, `board.c:71`) | TIMCMP values doubled; 768 kHz reachable |
| Core clock | 96 MHz (ArmDiv /8) | **192 MHz** (ArmDiv /4, `board.c:49`) | All DWT/µs numbers doubled; old "2×" readings invalidated |
| `timDivComp` | `timDiv * 2` (MCLK30 half-rate experiment, `audio_engine.c:958`) | `timDiv` (MCLK42 revert) | Half-rate drain fixed; 48 kHz verified correct in v2.27 |
| DMA refill | Inline in the DMA callback (priority 0) | **Triple buffer + PendSV refill** (priority 6), short ISR | Removes the 1.02 ms ISR that starved the USB ISR in v2.26 — but adds the PendSV/in-flight-FIFO state machine |
| Stop/start exclusion | No IRQ exclusion | **DMA IRQ disabled across the whole transition** (MCLK43) | Closes the callback-vs-recreate race; leaves the IRQ masked on failure paths until MCLK44 closed that too |
| `AUDIO_WriteFrames` guard | None (writes whenever called) | Returns 0 while `!s_running` (MCLK43) | Closes the ring-reset race (§2.7) |
| Feedback time base | SOF count (`usb_audio.c:472`) | **USB FRINDEX** (`usb_audio.c:570`) | SOF-rate unreliability removed (v2.22 bench) |
| DAC reg 1 on start | 0x80 (TDM decode off — v2.23 silence cause) | **0x81** (MCLK41 fix) | Static-from-mode fixed in code; silent-failure mode remains |
| Rates advertised | 8 (up to 384 kHz) | **10** (705.6k, 768k added) | New highest-rate timing corner (§4.2) |
| DMA IRQ on failed start | Left disabled (v2.26 latent bug) | Re-enabled on **every** return (MCLK44) | Closed |
| CDC log | Read-then-send (drop on Busy), no timeout recovery (mclk41 removal) | **Peek/commit + 100 ms timeout recovery** (MCLK44) | Log stall fixed as a *symptom*; completion loss persists (§4.6) |
| Diagnostics | None of these | **Hard-fault handler + main-loop heartbeat/task marker + DAC reg 1/57 readback** (MCLK45, new in v2.28) | First build that can distinguish fault vs spin vs stall — if the bench reports them |
| EHCI spin waits (§2.1/2.2) | Present (same SDK driver) | **Present, unchanged** | The freeze mechanism predates v2.28 and was never addressed |

**Bottom line:** the freeze cause is *not* something v2.28 newly introduced on
the app path — the app-side unbounded waits (PLL lock, DMA-IRQ imbalance) were
fixed in MCLK43/44. What remains is the SDK EHCI layer's unbounded flush/
tripwire spins, which no MCLK version has touched, and which the v2.28 README's
freeze analysis did not examine (it reviewed app tasks and asserted "the EHCI
ISR is single-pass" without following `TokenDone` into `CancelControlPipe`).

---

## 6. Corrections to the v2.28 README found during this analysis

1. **Stop-line ordering (README "Freeze analysis" §1 / "The freeze"):** the
   README says the `"AUDIO stop"` line "is logged after AUDIO_Stop returns".
   In v2.28 it is logged **before** `AUDIO_Stop` runs (`usb_audio.c:510-512`).
   The conclusion the README draws from it — the hang is after the stop — is
   still correct, but for a different reason: the line is *drained* by
   `DBGLOG_Task` later in the same main-loop iteration, so seeing it proves
   that iteration (including `AUDIO_Stop`) completed. **[VERIFIED]**
2. **"The FlexIO is stopped here" (`audio_engine.c:1161-1162`):** false.
   `AUDIO_Stop` (`:1453-1500`) never stops FlexIO; BCLK/LRCK/MCLK keep running
   through the PLL switch. The PLL change *can* glitch audio (§4.4).
   **[VERIFIED]**
3. **"No ISR can block" (README freeze analysis §5):** false for the SDK EHCI
   code (§2.1/2.2). The EHCI *ISR dispatch* is single-pass; the functions it
   calls are not. **[VERIFIED]**

---

## 7. Bench observations that would prove each candidate

Omar's one sentence proves none of these. In order of value, on the next
freezing rate change (48 kHz → 96 kHz is the cleanest test: same PLL family,
so a freeze there excludes the PLL switch entirely):

1. **OLED contents at the freeze** — does it show `FAULT` + HFSR/CFSR/PC
   (rank 3 proven; the PC names the faulting instruction — disassemble it
   against `build/ds03_meow_mclk45.elf`), or the frozen status screen (rank 3
   excluded, rank 1/2/4 live)? And the last RING line's `hb`/`task` values
   (heartbeat frozen proves the main loop stopped; `task` names the task it
   died in).
2. **USB liveness after the freeze** — does the device still enumerate in
   USBView / answer EP0 / show SOF traffic? Dead on the bus → rank 1/2 (ISR
   spin). Alive on the bus with a frozen OLED → rank 4 (main-loop stall) or a
   task-context spin. This single check separates rank 1/2 from rank 4.
3. **USBPcap of the freezing change** — which SETUP is the last one the device
   completes (alt 0? SET_CUR? alt 1?), and does traffic stop mid-SETUP (rank
   1/2) or after the status stage (rank 4)? The v2.26 capture is the model for
   this check.
4. **Repeat counts** — same-rate restart 48→48 ten times vs different-rate
   48→96 ten times: freezes in both → timing trigger (§3 gap (a)); freezes
   only on different-rate → clock-change-linked trigger (§3 gap (b)).
5. **A 48 kHz → 96 kHz freeze specifically** — same PLL family, so it excludes
   the PLL switch as a necessary condition; a 48 kHz → 44.1 kHz freeze
   implicates it.
6. **If it recovers:** how long until RING lines resume, and what do the
   `"rate change done/FAILED"` and DAC `reg1/reg57` lines say (rank 4: resume
   after seconds with `reg1 0x80` or a FAILED line; rank 1/2/3: never resumes
   without re-plug).
7. **For the fixed-rate instability:** at each rate, one RING + FB + UF + REG
   line set — `interval`/`cbrate`/`fr1000`/`ufpcb` vs the README's per-rate
   table, `ring` level, `ovr`/`und`, `fb` vs nominal (pinned at the ±10% floor
   = >10% true error, §4.1), `starve`, `shifterr`, `tcd`.

---

## Files referenced

- Subject: `~/workspace/meow-v228/ds03-meow-mclk45/src/usb_audio.c`,
  `src/audio_engine.c`, `src/audio_engine.h`, `src/main.c`, `src/board.c`,
  `src/es9039q2m.c`, `src/dsp.c`, `src/dsp/peq_dsp.cpp`, `src/dsp/tuning.cpp`,
  `src/dbglog.c`, `src/ui.c`, `src/ssd1306.c`, `src/preset_flash.c`,
  `src/fault.c`, `Makefile`, `README.md`, `build/ds03_meow_mclk45.elf`.
- SDK (Makefile default path): `~/workspace/ds03-port/mcux-sdk/middleware/usb/device/usb_device_ehci.c`,
  `middleware/usb/output/source/device/usb_device_ch9.c`,
  `drivers/flexio/i2s/fsl_flexio_i2s_edma.c`, `drivers/edma/fsl_edma.c`,
  `drivers/lpi2c/fsl_lpi2c.c`.
- References: `~/workspace/meow-v216-fixed/RING_FULL_DIAGNOSIS.md`,
  `~/workspace/meow-v216/DIAGNOSIS.md`.
