// IOP module rwa, part 4 of 7 (75 functions), in offset order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0B080_TransferBlockDone
//   0B1AC_SpuTransferIrq
//   0B1F4_SpuSetEffect
//   0B3C4_SpuApplyEffect
//   0B45C_SpuSetEffectVolume
//   0B4F4_SpuSetOutputMode
//   0B558_SpuSuspend
//   0B680_SpuResume
//   0B8E4_OutputOpen
//   0B99C_OutputClose
//   0BA88_VoiceInit
//   0BB58_Nop_BB58
//   0BB60_VoiceSync
//   0BCC4_VoiceKeyOff
//   0BCF8_VoiceStart
//   0BDF4_VoiceSetPitch
//   0BE28_VoiceGetPosition
//   0BEB4_VoiceSetVolume
//   0BFB4_VoiceUpdateVolume
//   0C53C_DmaQueueInit
//   0C55C_DmaBlockCancel
//   0C600_DmaQueuePush
//   0C634_DmaQueueKick
//   0C710_DmaQueueBlockDone
//   0C82C_DmaStart
//   0C894_EventFire
//   0C930_ChannelInit
//   0CA64_ChannelsOpen
//   0CD14_ChannelsClose
//   0CE24_ChannelsSetMode
//   0CEE4_ChannelQueueIdle
//   0CFDC_ChannelTick
//   0D230_ChannelRun
//   0D2A8_ChannelsFlush
//   0D334_ChannelsUnflush
//   0D3B8_ChannelHold
//   0D474_ChannelRelease
//   0D4DC_ChannelIsFree
//   0D514_ChannelStreamFn
//   0D66C_ChannelSetCallback
//   0D6A4_StreamsInit
//   0D79C_Nop_D79C
//   0D7A4_StreamFill
//   0DA8C_StreamStarted
//   0DAC0_StreamDone
//   0DBC8_StreamAdd
//   0DC74_StreamAddMany
//   0DD54_StreamRemove
//   0DDFC_FillerAdd
//   0DEAC_FillerRemove
//   0DF04_SpuSlotAddress
//   0DF48_Nop_DF48
//   0DF50_RingFillerNext
//   0E028_BufferRingInit
//   0E304_BufferRingStart
//   0E394_BlockDoneWakeup
//   0E3D8_BufferRingStop
//   0E508_SpuSlotClear
//   0E5B8_BufferRingSubmit
//   0E6AC_BufferRingSubmitRecord
//   0E7A0_PlayBlockStarted
//   0E7D0_PlayBlockDone
//   0E89C_RecordBlockStarted
//   0E8CC_RecordBlockDone
//   0E984_CoreWaitWake
//   0E9C8_DmaCoreOpen
//   0EA3C_DmaCoreRestoreHandler
//   0EAB8_DmaCoreHookHandler
//   0EB40_DmaCoreClose
//   0EBE0_Spu2Irq
//   0EC54_IrqQueueOpen
//   0ECA8_Spu2IrqRestore
//   0ED64_Spu2IrqHook
//   0EE2C_IrqQueueClose
//   0EEFC_IrqDispatch

// ===== 0B080_TransferBlockDone (was 0B080_TransferBlockDone.cpp) =====
// rwa 0xB080 TransferBlockDone(a0, a1, Request *r): a block of r is through. When it was the last one in flight,
// the next min(maxBlocks, left) blocks are queued, carrying on from the last block (its destination moved on by
// its size); when none are left the done callback (if any) is fired through 0xC894 on the request's done event
// (set to 2).
#include "rwa.h"
namespace fn_rwa_0B080_TransferBlockDone {
using namespace rwa;

static constexpr uint32_t QueueBlocks = 0xDC74, TransferFillBlocks = 0xAEAC, FireEvent = 0xC894;

IOP_DECOMP(rwa, 0xB080, TransferBlockDone)
{
    const uint32_t r = arg(c, 2);
    frame(c, 0x28);
    st32(c, r + xfer::inFlight, ld32(c, r + xfer::inFlight) - 1);
    if (ld32(c, r + xfer::inFlight) != 0)
        return;
    uint32_t left = ld32(c, r + xfer::blocksLeft);
    const uint32_t previous = ld32(c, r + xfer::maxBlocks);
    if (left == 0)
    {
        if (ld32(c, r + xfer::doneCallback) != 0)
        {
            st32(c, r + xfer::doneEvent, 2);
            call(c, mod(c, FireEvent), r + xfer::doneEvent);
        }
        return;
    }
    const uint32_t now = previous < left ? previous : left;
    left -= now;
    st32(c, r + xfer::blocksLeft, left);
    st32(c, r + xfer::inFlight, now);
    const uint32_t last = r + (previous - 1) * xfer::blockSize;
    st32(c, last + xfer::bDest, ld32(c, last + xfer::bDest) + ld32(c, last + xfer::bBytes));
    call(c, mod(c, TransferFillBlocks), r, now, last + xfer::bKind, 0, ld32(c, last + xfer::bBytes), 0);
    if (left == 0)
        st32(c, r + (now - 1) * xfer::blockSize + xfer::bBytes, ld32(c, r + xfer::lastBytes));
    call(c, mod(c, QueueBlocks), r, now, 1);
}
} // namespace fn_rwa_0B080_TransferBlockDone

// ===== 0B1AC_SpuTransferIrq (was 0B1AC_SpuTransferIrq.cpp) =====
// rwa 0xB1AC SpuTransferIrq(a0, a1, SpuDevice *d): runs 0xB3C4 on the device and, while a transfer is being
// waited for (state 2), signals the device semaphore.
#include "rwa.h"
namespace fn_rwa_0B1AC_SpuTransferIrq {
using namespace rwa;

static constexpr uint32_t SpuTransferStep = 0xB3C4;

IOP_DECOMP(rwa, 0xB1AC, SpuTransferIrq)
{
    const uint32_t d = arg(c, 2);
    frame(c, 0x18);
    call(c, mod(c, SpuTransferStep), d);
    if (ld32(c, mod(c, g_transferState)) == 2)
        call(c, mod(c, stub::SignalSema), ld32(c, d + spu::sema));
}
} // namespace fn_rwa_0B1AC_SpuTransferIrq

// ===== 0B1F4_SpuSetEffect (was 0B1F4_SpuSetEffect.cpp) =====
// rwa 0xB1F4 SpuSetEffect(SpuDevice *d, uint32_t mode): when the device uses a core, takes the effect settings
// (mode - 1, the effect volume, delay and feedback last sent) into its sceSdEffectAttr. Unless a transfer is still
// running (the device semaphore at zero), it then mutes the effect volume and turns effects off on the cores in
// use and starts clearing the effect work area with silence (0x20000 bytes per core from 0x1C0000 or 0x1E0000,
// blocks of 0x800, 16 at a time); SpuTransferIrq applies the new effect when that is done.
#include "rwa.h"
namespace fn_rwa_0B1F4_SpuSetEffect {
using namespace rwa;

static constexpr uint32_t TransferStart = 0xAF60, SpuTransferIrq = 0xB1AC, s_silence = 0x1FFC0;

IOP_DECOMP(rwa, 0xB1F4, SpuSetEffect)
{
    const uint32_t d = arg(c, 0), mode = arg(c, 1);
    const uint32_t f = frame(c, 0x48);
    if ((ld32(c, d + spu::cores) & 3) == 0)
        return;
    st32(c, d + spu::effectSent, ld32(c, d + spu::effect));
    const uint32_t state = f + 0x44;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    const uint32_t attr = d + spu::effectAttr;
    st32(c, attr + 4, mode - 1);
    st16(c, attr + 8, lds16(c, d + spu::effectVolumeSent));
    st16(c, attr + 0xA, lds16(c, d + spu::effectVolumeSent + 2));
    st32(c, attr + 0xC, ld32(c, d + spu::effectDelaySent));
    st32(c, attr + 0x10, ld32(c, d + spu::effectFeedbackSent));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    if (static_cast<int32_t>(call(c, mod(c, stub::PollSema), ld32(c, d + spu::sema))) == KE_SEMA_ZERO)
        return;
    for (uint32_t core = 0; core < 2; ++core)
        if ((ld32(c, d + spu::cores) & (1u << core)) != 0)
        {
            call(c, mod(c, stub::sceSdSetParam), (core | 0xB80) & 0xFFFF, 0); // effect volume left
            call(c, mod(c, stub::sceSdSetParam), (core | 0xC80) & 0xFFFF, 0); // and right
        }
    call(c, mod(c, stub::CpuSuspendIntr), state);
    for (uint32_t core = 0; core < 2; ++core)
        if ((ld32(c, d + spu::cores) & (1u << core)) != 0)
            call(c, mod(c, stub::sceSdSetCoreAttr), (core | 2) & 0xFFFF, 0); // SD_C_EFFECT_ENABLE off
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    const uint32_t desc = f + 0x34; // {kind 1, source, SPU2 address, block bytes}
    st32(c, desc, 1);
    st32(c, desc + 4, mod(c, s_silence));
    st32(c, desc + 8, (ld32(c, d + spu::cores) & 1) != 0 ? 0x1C0000 : 0x1E0000);
    st32(c, desc + 0xC, 0x800);
    const uint32_t done = f + 0x2C; // {SpuTransferIrq, d}
    st32(c, done, mod(c, SpuTransferIrq));
    st32(c, done + 4, d);
    const uint32_t bytes = (ld32(c, d + spu::cores) & 3) == 3 ? 0x40000 : 0x20000;
    call(c, mod(c, TransferStart), desc, bytes, d + spu::effectClear, 0x10, done);
}
} // namespace fn_rwa_0B1F4_SpuSetEffect

// ===== 0B3C4_SpuApplyEffect (was 0B3C4_SpuApplyEffect.cpp) =====
// rwa 0xB3C4 SpuApplyEffect(SpuDevice *d): on each core in use, sets the device's sceSdEffectAttr and turns effects
// on (off for mode -1, i.e. SpuSetEffect mode 0), with interrupts off.
#include "rwa.h"
namespace fn_rwa_0B3C4_SpuApplyEffect {
using namespace rwa;

IOP_DECOMP(rwa, 0xB3C4, SpuApplyEffect)
{
    const uint32_t d = arg(c, 0);
    const uint32_t state = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    for (uint32_t core = 0; core < 2; ++core)
        if ((ld32(c, d + spu::cores) & (1u << core)) != 0)
        {
            call(c, mod(c, stub::sceSdSetEffectAttr), core, d + spu::effectAttr);
            const bool on = ld32(c, d + spu::effectAttr + 4) + 2 != 1;
            call(c, mod(c, stub::sceSdSetCoreAttr), (core | 2) & 0xFFFF, on ? 1 : 0);
        }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
} // namespace fn_rwa_0B3C4_SpuApplyEffect

// ===== 0B45C_SpuSetEffectVolume (was 0B45C_SpuSetEffectVolume.cpp) =====
// rwa 0xB45C SpuSetEffectVolume(SpuDevice *d, int16_t left, int16_t right): notes it as sent and sets the effect
// return volume of each core in use.
#include "rwa.h"
namespace fn_rwa_0B45C_SpuSetEffectVolume {
using namespace rwa;

IOP_DECOMP(rwa, 0xB45C, SpuSetEffectVolume)
{
    const uint32_t d = arg(c, 0), left = arg(c, 1), right = arg(c, 2);
    frame(c, 0x28);
    st16(c, d + spu::effectVolumeSent, left);
    st16(c, d + spu::effectVolumeSent + 2, right);
    for (uint32_t core = 0; core < 2; ++core)
        if ((ld32(c, d + spu::cores) & (1u << core)) != 0)
        {
            call(c, mod(c, stub::sceSdSetParam), (core | 0xB80) & 0xFFFF, left & 0xFFFF);
            call(c, mod(c, stub::sceSdSetParam), (core | 0xC80) & 0xFFFF, right & 0xFFFF);
        }
}
} // namespace fn_rwa_0B45C_SpuSetEffectVolume

// ===== 0B4F4_SpuSetOutputMode (was 0B4F4_SpuSetOutputMode.cpp) =====
// rwa 0xB4F4 SpuSetOutputMode(SpuDevice *d, uint32_t mode): notes it as sent and sets core attribute 0xA to
// (mode == 5), with interrupts off.
#include "rwa.h"
namespace fn_rwa_0B4F4_SpuSetOutputMode {
using namespace rwa;

IOP_DECOMP(rwa, 0xB4F4, SpuSetOutputMode)
{
    const uint32_t d = arg(c, 0), mode = arg(c, 1);
    const uint32_t state = frame(c, 0x20) + 0x1C;
    st32(c, d + spu::outputModeSent, mode);
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::sceSdSetCoreAttr), 0xA, mode == 5 ? 1 : 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
} // namespace fn_rwa_0B4F4_SpuSetOutputMode

// ===== 0B558_SpuSuspend (was 0B558_SpuSuspend.cpp) =====
// rwa 0xB558 SpuSuspend(SpuDevice *d, const uint32_t flags[2]): saves each core's SPU2 state so SpuResume can put it
// back: the main volume (0xF80/0x1080, unless flags[core] has bit 24), param 0x800, the master volume
// (0x980/0xA80) and core attributes 2 and 6; then core attribute 0xA.
#include "rwa.h"
namespace fn_rwa_0B558_SpuSuspend {
using namespace rwa;

IOP_DECOMP(rwa, 0xB558, SpuSuspend)
{
    const uint32_t flags = arg(c, 1);
    frame(c, 0x28);
    for (uint32_t core = 0; core < 2; ++core)
    {
        if ((ld32(c, flags + core * 4) & 0x1000000) == 0)
        {
            const uint32_t volume = mod(c, spusave::mainVolume) + core * 4;
            st16(c, volume, call(c, mod(c, stub::sceSdGetParam), (core | 0xF80) & 0xFFFF));
            st16(c, volume + 2, call(c, mod(c, stub::sceSdGetParam), (core | 0x1080) & 0xFFFF));
        }
        st16(c, mod(c, spusave::param800) + core * 2, call(c, mod(c, stub::sceSdGetParam), (core | 0x800) & 0xFFFF));
        const uint32_t master = mod(c, spusave::masterVolume) + core * 4;
        st16(c, master, call(c, mod(c, stub::sceSdGetParam), (core | 0x980) & 0xFFFF));
        st16(c, master + 2, call(c, mod(c, stub::sceSdGetParam), (core | 0xA80) & 0xFFFF));
        st16(c, mod(c, spusave::attr2) + core * 2, call(c, mod(c, stub::sceSdGetCoreAttr), (core | 2) & 0xFFFF));
        st16(c, mod(c, spusave::attr6) + core * 2, call(c, mod(c, stub::sceSdGetCoreAttr), (core | 6) & 0xFFFF));
    }
    st16(c, mod(c, spusave::attrA), call(c, mod(c, stub::sceSdGetCoreAttr), 0xA));
}
} // namespace fn_rwa_0B558_SpuSuspend

// ===== 0B680_SpuResume (was 0B680_SpuResume.cpp) =====
// rwa 0xB680 SpuResume(SpuDevice *d, const uint32_t flags[2]): makes the next SpuUpdate send the effect settings
// again (each "sent" value bumped by 1), re-arms every voice not flagged in flags[core] (its saved values bumped
// by 1, then 0xBB60), and puts back the SPU2 state SpuSuspend saved (a core whose flags have bit 24 keeps its main
// volume; param 0x800 is read there and dropped).
#include "rwa.h"
namespace fn_rwa_0B680_SpuResume {
using namespace rwa;

static constexpr uint32_t VoiceRestore = 0xBB60, g_voiceSlots = 0x2817C;

IOP_DECOMP(rwa, 0xB680, SpuResume)
{
    const uint32_t d = arg(c, 0), flags = arg(c, 1);
    frame(c, 0x30);
    st32(c, d + spu::effectSent, ld32(c, d + spu::effectSent) + 1);
    st16(c, d + spu::effectVolumeSent, lds16(c, d + spu::effectVolumeSent) + 1);
    st16(c, d + spu::effectVolumeSent + 2, lds16(c, d + spu::effectVolumeSent + 2) + 1);
    st32(c, d + spu::effectDelaySent, ld32(c, d + spu::effectDelaySent) + 1);
    st32(c, d + spu::effectFeedbackSent, ld32(c, d + spu::effectFeedbackSent) + 1);
    for (uint32_t i = 0; i < ld32(c, mod(c, g_voiceSlots)); ++i)
    {
        const uint32_t core = i >= 24 ? 1 : 0, bit = i < 24 ? i : i - 24;
        if ((ld32(c, flags + core * 4) & (1u << bit)) != 0)
            continue;
        const uint32_t v = mod(c, g_voices) + i * kVoiceSize;
        static constexpr uint32_t kBumped[4] = {0x8, 0xC, 0x18, 0x1C};
        for (uint32_t o : kBumped)
            st32(c, v + o, ld32(c, v + o) + 1);
        call(c, mod(c, VoiceRestore), v);
    }
    for (uint32_t core = 0; core < 2; ++core)
    {
        if ((ld32(c, flags + core * 4) & 0x1000000) == 0)
        {
            const uint32_t volume = mod(c, spusave::mainVolume) + core * 4;
            call(c, mod(c, stub::sceSdSetParam), (core | 0xF80) & 0xFFFF, ld16(c, volume));
            call(c, mod(c, stub::sceSdSetParam), (core | 0x1080) & 0xFFFF, ld16(c, volume + 2));
        }
        else
            call(c, mod(c, stub::sceSdGetParam), (core | 0x800) & 0xFFFF);
        call(c, mod(c, stub::sceSdSetParam), (core | 0x800) & 0xFFFF, ld16(c, mod(c, spusave::param800) + core * 2));
        const uint32_t master = mod(c, spusave::masterVolume) + core * 4;
        call(c, mod(c, stub::sceSdSetParam), (core | 0x980) & 0xFFFF, ld16(c, master));
        call(c, mod(c, stub::sceSdSetParam), (core | 0xA80) & 0xFFFF, ld16(c, master + 2));
        call(c, mod(c, stub::sceSdSetCoreAttr), (core | 2) & 0xFFFF, ld16(c, mod(c, spusave::attr2) + core * 2));
        call(c, mod(c, stub::sceSdSetCoreAttr), (core | 6) & 0xFFFF, ld16(c, mod(c, spusave::attr6) + core * 2));
    }
    call(c, mod(c, stub::sceSdSetCoreAttr), 0xA, ld16(c, mod(c, spusave::attrA)));
}
} // namespace fn_rwa_0B680_SpuResume

// ===== 0B8E4_OutputOpen (was 0B8E4_OutputOpen.cpp) =====
// rwa 0xB8E4 OutputOpen(uint32_t bytes): when bytes is a multiple of 0x400 and no output buffer is open, allocates
// it (MemAlloc, 128-byte aligned inside the block), clears it and starts the double-buffered output: 0xF8C8 gets
// OutputSubmitHalf, 0xFFD4 (0, 0x10, buffer, bytes) starts it. g_outputAlloc keeps the block itself.
#include "rwa.h"
namespace fn_rwa_0B8E4_OutputOpen {
using namespace rwa;

static constexpr uint32_t MemAlloc = 0x5AFC, OutputSetHandler = 0xF8C8, OutputControl = 0xFFD4,
                          OutputSubmitHalf = 0xA2B8, g_outputAlloc = 0x1FF48;

IOP_DECOMP(rwa, 0xB8E4, OutputOpen)
{
    const uint32_t bytes = arg(c, 0);
    frame(c, 0x18);
    if ((bytes & 0x3FF) != 0 || ld32(c, mod(c, g_outputBuffer)) != 0)
        return;
    const uint32_t block = call(c, mod(c, MemAlloc), bytes, 0x3080C);
    st32(c, mod(c, g_outputAlloc), block);
    st32(c, mod(c, g_outputBuffer), block);
    if (block == 0)
        return;
    st32(c, mod(c, g_outputBytes), bytes);
    st32(c, mod(c, g_outputBuffer), (block + 0x7F) & ~0x7Fu);
    call(c, mod(c, stub::memset), ld32(c, mod(c, g_outputBuffer)), 0, ld32(c, mod(c, g_outputBytes)));
    call(c, mod(c, OutputSetHandler), 0, mod(c, OutputSubmitHalf), bytes);
    call(c, mod(c, OutputControl), 0, 0x10, ld32(c, mod(c, g_outputBuffer)), ld32(c, mod(c, g_outputBytes)));
}
} // namespace fn_rwa_0B8E4_OutputOpen

// ===== 0B99C_OutputClose (was 0B99C_OutputClose.cpp) =====
// rwa 0xB99C OutputClose(): when the output buffer is open, stops the output (0xFFD4 with 2), frees the buffer and
// plays silence through 0x10EA0 on 0x4000 and 0x4800 before the closing call (0x1D).
#include "rwa.h"
namespace fn_rwa_0B99C_OutputClose {
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74, OutputControl = 0xFFD4, OutputTransfer = 0x10EA0,
                          g_outputAlloc = 0x1FF48, s_silence = 0x1FFC0;

IOP_DECOMP(rwa, 0xB99C, OutputClose)
{
    frame(c, 0x28);
    if (ld32(c, mod(c, g_outputAlloc)) == 0)
        return;
    call(c, mod(c, OutputControl), 0, 2, 0, 0);
    call(c, mod(c, MemFree), ld32(c, mod(c, g_outputAlloc)));
    st32(c, mod(c, g_outputAlloc), 0);
    st32(c, mod(c, g_outputBuffer), 0);
    call(c, mod(c, stub::memset), mod(c, s_silence), 0, 0x800);
    call(c, mod(c, OutputTransfer), 0x4000, mod(c, s_silence), 0x800, 5, 0, 0, 0, 0);
    call(c, mod(c, OutputTransfer), 0x4800, mod(c, s_silence), 0x800, 5, 0, 0, 0, 0);
    call(c, mod(c, OutputTransfer), 0, 0, 0, 0x1D, 0, 0, 0, 0);
}
} // namespace fn_rwa_0B99C_OutputClose

// ===== 0BA88_VoiceInit (was 0BA88_VoiceInit.cpp) =====
// rwa 0xBA88 int VoiceInit(Voice *v, const uint32_t desc[2]): v becomes SPU voice desc[0] of device desc[1]: the
// device's voice slot (stopped, state 3, start and loop 0x5000, pitch 0x5622) is linked at v+0x24, v gets its
// index, the libsd voice number (core | voice << 1), pitch 0x5622 and full volume; then the start address is set
// and 0xBDF4 / 0xBEB4 run on it. Returns 1.
#include "rwa.h"
namespace fn_rwa_0BA88_VoiceInit {
using namespace rwa;

static constexpr uint32_t VoiceSetup = 0xBDF4, VoiceKeyOn = 0xBEB4;

IOP_DECOMP(rwa, 0xBA88, VoiceInit)
{
    const uint32_t v = arg(c, 0), desc = arg(c, 1);
    frame(c, 0x18);
    const uint32_t slot = ld32(c, desc + 4) + ld32(c, desc) * spu::voiceSize;
    st32(c, v + 0x24, slot);
    st32(c, slot + 4, 0x5000);
    st32(c, slot + spu::vLoop, 0x5000);
    st32(c, slot + spu::vState, 3);
    st32(c, slot + 0xC, 0x5622);
    st32(c, slot + spu::vFlags, 0);
    st32(c, v + 0, ld32(c, desc));
    st32(c, v + 8, 0x5622);
    const int32_t index = static_cast<int32_t>(ld32(c, v));
    st32(c, v + 4, (index >= 24 ? 1u : 0u) | static_cast<uint32_t>(index % 24) << 1);
    st32(c, v + 0x28, ld32(c, desc + 4));
    st32(c, v + 0x20, 0);
    st32(c, v + 0x10, 0x7FFF);
    st32(c, v + 0x14, 0x7FFF);
    call(c, mod(c, stub::sceSdSetAddr), (ld32(c, v + 4) | 0x2040) & 0xFFFF, ld32(c, slot + 4));
    call(c, mod(c, VoiceSetup), v);
    call(c, mod(c, VoiceKeyOn), v);
    ret(c, 1);
}
} // namespace fn_rwa_0BA88_VoiceInit

// ===== 0BB58_Nop_BB58 (was 0BB58_Nop_BB58.cpp) =====
// rwa 0xBB58: an empty function (returns at once, v0 untouched).
#include "rwa.h"
namespace fn_rwa_0BB58_Nop_BB58 {
using namespace rwa;

IOP_DECOMP(rwa, 0xBB58, Nop_BB58)
{
}
} // namespace fn_rwa_0BB58_Nop_BB58

// ===== 0BB60_VoiceSync (was 0BB60_VoiceSync.cpp) =====
// rwa 0xBB60 VoiceSync(Voice *v): brings the voice in line with its slot: a starting slot with no sample becomes
// off; a starting or off slot is keyed off; a changed sample rate sets the pitch; the slot's packed volume is
// unpacked into the voice. Then a starting slot is started (VoiceStart); a playing slot whose envelope reached 0
// is keyed off and becomes off, and one still sounding without a loop gets its loop address 0x5010.
#include "rwa.h"
namespace fn_rwa_0BB60_VoiceSync {
using namespace rwa;

static constexpr uint32_t VoiceKeyOff = 0xBCC4, VoiceStart = 0xBCF8, VoiceSetPitch = 0xBDF4;

IOP_DECOMP(rwa, 0xBB60, VoiceSync)
{
    const uint32_t v = arg(c, 0);
    frame(c, 0x20);
    const uint32_t slot = ld32(c, v + voice::slot);
    const uint32_t state = slot + voice::sState;
    if (ld32(c, slot + voice::sStart) == 0 && ld32(c, state) == 2)
        st32(c, state, 1);
    if (ld32(c, state) == 2)
        call(c, mod(c, VoiceKeyOff), v);
    if (ld32(c, state) == 1)
        call(c, mod(c, VoiceKeyOff), v);
    if (ld32(c, v + voice::pitchSent) != ld32(c, slot + voice::sRate))
        call(c, mod(c, VoiceSetPitch), v);
    st32(c, v + voice::pitchSent, ld32(c, slot + voice::sRate));
    const uint32_t left = static_cast<uint32_t>(static_cast<int32_t>(ld32(c, slot + voice::sVolume)) >> 16);
    if (ld32(c, v + voice::volumeL) != left)
        st32(c, v + voice::volumeL, left);
    const uint32_t right = ld16(c, slot + voice::sVolume);
    if (ld32(c, v + voice::volumeR) != right)
        st32(c, v + voice::volumeR, right);
    if (ld32(c, state) == 2)
    {
        call(c, mod(c, VoiceStart), v);
        return;
    }
    if (ld32(c, state) != 4)
        return;
    const uint32_t envelope = call(c, mod(c, stub::sceSdGetParam), (ld32(c, v + voice::sdVoice) | 0x500) & 0xFFFF);
    if ((envelope & 0xFFFF) == 0)
    {
        call(c, mod(c, VoiceKeyOff), v);
        st32(c, state, 1);
        return;
    }
    if ((ld32(c, slot + voice::sFlags) & 1) == 0)
        call(c, mod(c, stub::sceSdSetAddr), (ld32(c, v + voice::sdVoice) | 0x2140) & 0xFFFF, 0x5010);
}
} // namespace fn_rwa_0BB60_VoiceSync

// ===== 0BCC4_VoiceKeyOff (was 0BCC4_VoiceKeyOff.cpp) =====
// rwa 0xBCC4 VoiceKeyOff(Voice *v): adds the voice to its device's key-off mask for its core (sent by SpuUpdate).
// Leaf; v0 untouched.
#include "rwa.h"
namespace fn_rwa_0BCC4_VoiceKeyOff {
using namespace rwa;

IOP_DECOMP(rwa, 0xBCC4, VoiceKeyOff)
{
    const uint32_t v = arg(c, 0);
    const int32_t sdv = static_cast<int32_t>(ld32(c, v + voice::sdVoice));
    const uint32_t mask = ld32(c, v + voice::device) + spu::keyOff + (sdv & 1) * 4;
    st32(c, mask, ld32(c, mask) | 1u << (sdv >> 1));
}
} // namespace fn_rwa_0BCC4_VoiceKeyOff

// ===== 0BCF8_VoiceStart (was 0BCF8_VoiceStart.cpp) =====
// rwa 0xBCF8 VoiceStart(Voice *v): for a slot whose sample starts at 0x5010 or later: sets the start address past
// the slot's size (size * 16 / 28), the ADSR (attack 0x1B, or 0 for size 0, sustain 0xFF; release 7), adds the
// voice to the device's key-on mask and, for a non-looping slot, parks the loop address at 0x5000.
#include "rwa.h"
namespace fn_rwa_0BCF8_VoiceStart {
using namespace rwa;

IOP_DECOMP(rwa, 0xBCF8, VoiceStart)
{
    const uint32_t v = arg(c, 0);
    frame(c, 0x20);
    const uint32_t slot = ld32(c, v + voice::slot);
    const uint32_t start = ld32(c, slot + voice::sStart);
    if (start < 0x5010)
        return;
    const uint32_t skip = divu(ld32(c, slot + voice::sSize) << 4, 0x1C);
    call(c, mod(c, stub::sceSdSetAddr), (ld32(c, v + voice::sdVoice) | 0x2040) & 0xFFFF, start + skip);
    const uint32_t attack = ld32(c, slot + voice::sSize) != 0 ? 0x1B : 0;
    call(c, mod(c, stub::sceSdSetParam), (ld32(c, v + voice::sdVoice) | 0x300) & 0xFFFF,
         ((attack & 0x7F) << 8 | 0xFF) & 0xFFFF);
    call(c, mod(c, stub::sceSdSetParam), (ld32(c, v + voice::sdVoice) | 0x400) & 0xFFFF, 7);
    const int32_t sdv = static_cast<int32_t>(ld32(c, v + voice::sdVoice));
    const uint32_t mask = ld32(c, v + voice::device) + spu::keyOn + (sdv & 1) * 4;
    st32(c, mask, ld32(c, mask) | 1u << (sdv >> 1));
    if ((ld32(c, slot + voice::sFlags) & 1) == 0)
        st32(c, slot + voice::sLoop, 0x5000);
}
} // namespace fn_rwa_0BCF8_VoiceStart

// ===== 0BDF4_VoiceSetPitch (was 0BDF4_VoiceSetPitch.cpp) =====
// rwa 0xBDF4 VoiceSetPitch(Voice *v): sets the voice's pitch to its slot's sample rate * 4096 / 48000 (a tail jump
// to sceSdSetParam; a2/a3 pass through).
#include "rwa.h"
namespace fn_rwa_0BDF4_VoiceSetPitch {
using namespace rwa;

IOP_DECOMP(rwa, 0xBDF4, VoiceSetPitch)
{
    const uint32_t v = arg(c, 0);
    const int32_t rate = static_cast<int32_t>(ld32(c, ld32(c, v + voice::slot) + voice::sRate) << 12);
    const uint32_t pitch = static_cast<uint32_t>(rate / 48000);
    c.v0 = pitch;
    call(c, mod(c, stub::sceSdSetParam), (ld32(c, v + voice::sdVoice) | 0x200) & 0xFFFF, pitch & 0xFFFF, c.a[2],
         c.a[3]);
}
} // namespace fn_rwa_0BDF4_VoiceSetPitch

// ===== 0BE28_VoiceGetPosition (was 0BE28_VoiceGetPosition.cpp) =====
// rwa 0xBE28 int VoiceGetPosition(Voice *v): how far the voice has played in samples: the slot's size for a slot
// still starting (state 2), else (current address - start, at least 0) * 28 / 16.
#include "rwa.h"
namespace fn_rwa_0BE28_VoiceGetPosition {
using namespace rwa;

IOP_DECOMP(rwa, 0xBE28, VoiceGetPosition)
{
    const uint32_t v = arg(c, 0);
    frame(c, 0x18);
    const uint32_t slot = ld32(c, v + voice::slot);
    if (ld32(c, slot + voice::sState) == 2)
    {
        ret(c, ld32(c, slot + voice::sSize));
        return;
    }
    const uint32_t now = call(c, mod(c, stub::sceSdGetAddr), (ld32(c, v + voice::sdVoice) | 0x2240) & 0xFFFF);
    int32_t played = static_cast<int32_t>(now - ld32(c, slot + voice::sStart));
    if (played < 0)
        played = 0;
    ret(c, static_cast<uint32_t>(static_cast<int32_t>(static_cast<uint32_t>(played) * 28) / 16));
}
} // namespace fn_rwa_0BE28_VoiceGetPosition

// ===== 0BEB4_VoiceSetVolume (was 0BEB4_VoiceSetVolume.cpp) =====
// rwa 0xBEB4 VoiceSetVolume(Voice *v): sends the voice's left and right volume (halved, inverted when the slot
// says so, with flags 4/2 noting that) and notes them as sent (flags 8/0x10 cleared).
#include "rwa.h"
namespace fn_rwa_0BEB4_VoiceSetVolume {
using namespace rwa;

IOP_DECOMP(rwa, 0xBEB4, VoiceSetVolume)
{
    const uint32_t v = arg(c, 0);
    frame(c, 0x18);
    const uint32_t flags = v + voice::flags;
    uint32_t left = ld32(c, v + voice::volumeL);
    if ((ld32(c, ld32(c, v + voice::slot) + voice::sFlags) & 4) != 0)
    {
        left = 0u - left;
        st32(c, flags, ld32(c, flags) | 4);
    }
    else
        st32(c, flags, ld32(c, flags) & ~4u);
    call(c, mod(c, stub::sceSdSetParam), ld16(c, v + voice::sdVoice),
         static_cast<uint32_t>(static_cast<int32_t>(left) >> 1) & 0x7FFF);
    st32(c, v + voice::volumeLSent, ld32(c, v + voice::volumeL));
    st32(c, flags, ld32(c, flags) & ~8u);
    uint32_t right = ld32(c, v + voice::volumeR);
    if ((ld32(c, ld32(c, v + voice::slot) + voice::sFlags) & 2) != 0)
    {
        right = 0u - right;
        st32(c, flags, ld32(c, flags) | 2);
    }
    else
        st32(c, flags, ld32(c, flags) & ~2u);
    call(c, mod(c, stub::sceSdSetParam), (ld32(c, v + voice::sdVoice) | 0x100) & 0xFFFF,
         static_cast<uint32_t>(static_cast<int32_t>(right) >> 1) & 0x7FFF);
    st32(c, v + voice::volumeRSent, ld32(c, v + voice::volumeR));
    st32(c, flags, ld32(c, flags) & ~0x10u);
}
} // namespace fn_rwa_0BEB4_VoiceSetVolume

// ===== 0BFB4_VoiceUpdateVolume (was 0BFB4_VoiceUpdateVolume.cpp) =====
// rwa 0xBFB4 VoiceUpdateVolume(Voice *v): the voice thread's per-voice volume step, for left then right:
// 1. A side whose inversion changed starts over from target 0. A side still sweeping (flag 8 left / 0x10 right)
//    reads the SPU2's current volume (VOLXL/VOLXR; a negative reading is negated, -0x8000 read as 0x7FFF) and,
//    when the voice's phase disagrees with the reading, writes it back halved. While the target is more than 0x180
//    away from what the SPU2 reached, that reached value counts as sent; within 0x180 the target is sent as a fixed
//    volume (halved, inverted as the slot says) and the sweep ends.
// 2. When the target moved by 128 or more since the last send, a sweep toward it is started instead (rate from
//    the table at 0x1E284, by the distance / 128: 0xA000 | rate + 1 down, 0x8000 | rate up, 0x1000 inverted) and
//    flagged; otherwise an inversion change resends the fixed volume.
#include "rwa.h"
namespace fn_rwa_0BFB4_VoiceUpdateVolume {
using namespace rwa;

static constexpr uint32_t s_sweepRates = 0x1E284; // indexed from 1 (the word at index 0 is g_voiceSema)

IOP_DECOMP(rwa, 0xBFB4, VoiceUpdateVolume)
{
    const uint32_t v = arg(c, 0);
    frame(c, 0x20);
    const uint32_t slot = ld32(c, v + voice::slot);
    const uint32_t flags = v + voice::flags;
    struct Side
    {
        uint32_t invert, sweeping, target, sent, volumeParam, currentParam;
    };
    static constexpr Side kLeft = {4, 8, voice::volumeL, voice::volumeLSent, 0x000, 0x600};
    static constexpr Side kRight = {2, 0x10, voice::volumeR, voice::volumeRSent, 0x100, 0x700};
    auto reg = [&](const Side &s) { return (ld32(c, v + voice::sdVoice) | s.volumeParam) & 0xFFFF; };
    auto setFlag = [&](uint32_t bit, bool on) { st32(c, flags, on ? ld32(c, flags) | bit : ld32(c, flags) & ~bit); };

    // sends the target as a fixed volume and notes it as sent
    auto sendFixed = [&](const Side &s) {
        uint32_t volume = ld32(c, v + s.target);
        const bool inverted = (ld32(c, ld32(c, v + voice::slot) + voice::sFlags) & s.invert) != 0;
        if (inverted)
            volume = 0u - volume;
        setFlag(s.invert, inverted);
        call(c, mod(c, stub::sceSdSetParam), reg(s), static_cast<uint32_t>(static_cast<int32_t>(volume) >> 1) & 0x7FFF);
        st32(c, v + s.sent, ld32(c, v + s.target));
        setFlag(s.sweeping, false);
    };

    static constexpr const Side *kSides[2] = {&kLeft, &kRight};
    for (const Side *s : kSides)
        if ((ld32(c, flags) & s->invert) != (ld32(c, slot + voice::sFlags) & s->invert))
            st32(c, v + s->target, 0);

    auto settle = [&](const Side &s) {
        if ((ld32(c, flags) & s.sweeping) == 0)
            return;
        const uint32_t current = (ld32(c, v + voice::sdVoice) | s.currentParam) & 0xFFFF;
        int16_t reached = static_cast<int16_t>(call(c, mod(c, stub::sceSdGetParam), current));
        if ((reached & 0x8000) != 0)
        {
            reached = static_cast<int16_t>(reached == -0x8000 ? 0x7FFF : -reached);
            if ((ld32(c, flags) & s.invert) == 0)
                call(c, mod(c, stub::sceSdSetParam), reg(s), static_cast<uint32_t>(reached >> 1) & 0xFFFF);
        }
        else if ((ld32(c, flags) & s.invert) != 0)
            call(c, mod(c, stub::sceSdSetParam), reg(s), static_cast<uint32_t>(-reached >> 1) & 0x7FFF);
        const int32_t diff = static_cast<int32_t>(ld32(c, v + s.target)) - reached;
        if (diff > 0x180 || diff < -0x180) // still far from the target: what was reached counts as sent
            st32(c, v + s.sent, static_cast<uint32_t>(static_cast<int32_t>(reached)));
        else
            sendFixed(s);
    };
    settle(kLeft);
    settle(kRight);

    const int32_t stepL = static_cast<int32_t>(ld32(c, v + voice::volumeL) - ld32(c, v + voice::volumeLSent)) >> 7;
    const int32_t stepR = static_cast<int32_t>(ld32(c, v + voice::volumeR) - ld32(c, v + voice::volumeRSent)) >> 7;
    auto sweep = [&](const Side &s, int32_t step) {
        if (step != 0)
        {
            uint32_t mode = step < 0 ? (ld32(c, mod(c, s_sweepRates) + 4u * static_cast<uint32_t>(-step)) + 1) | 0xA000
                                     : ld32(c, mod(c, s_sweepRates) + 4u * static_cast<uint32_t>(step)) | 0x8000;
            mode &= 0xFFFF;
            if ((ld32(c, flags) & s.invert) != 0)
                mode = (mode | 0x1000) & 0xFFFF;
            call(c, mod(c, stub::sceSdSetParam), reg(s), mode);
            setFlag(s.sweeping, true);
            return;
        }
        if ((ld32(c, flags) & s.invert) != (ld32(c, slot + voice::sFlags) & s.invert))
            sendFixed(s);
    };
    sweep(kLeft, stepL);
    sweep(kRight, stepR);
}
} // namespace fn_rwa_0BFB4_VoiceUpdateVolume

// ===== 0C53C_DmaQueueInit (was 0C53C_DmaQueueInit.cpp) =====
// rwa 0xC53C DmaQueue *DmaQueueInit(DmaQueue *q, channel): an empty idle queue on that channel, no idle event.
// Returns q.
#include "rwa.h"
namespace fn_rwa_0C53C_DmaQueueInit {
using namespace rwa;

IOP_DECOMP(rwa, 0xC53C, DmaQueueInit)
{
    const uint32_t q = arg(c, 0);
    st32(c, q + dmaq::next, q);
    st32(c, q + dmaq::prev, q);
    st32(c, q + dmaq::channel, arg(c, 1));
    st32(c, q + dmaq::state, 1);
    st32(c, q + dmaq::idle + event::kind, event::kNone);
    ret(c, q);
}
} // namespace fn_rwa_0C53C_DmaQueueInit

// ===== 0C55C_DmaBlockCancel (was 0C55C_DmaBlockCancel.cpp) =====
// rwa 0xC55C int DmaBlockCancel(Block *b): a block still queued (state 3) gets its started event, leaves the queue,
// becomes done and gets its done event. Returns the state it had.
#include "rwa.h"
namespace fn_rwa_0C55C_DmaBlockCancel {
using namespace rwa;

static constexpr uint32_t EventFire = 0xC894;

IOP_DECOMP(rwa, 0xC55C, DmaBlockCancel)
{
    const uint32_t b = arg(c, 0);
    frame(c, 0x20);
    const uint32_t was = ld32(c, b + dmaq::bState);
    if (ld32(c, b + dmaq::bState) == 3)
    {
        if (ld32(c, b + dmaq::bStarted + event::kind) != event::kNone)
            call(c, mod(c, EventFire), b + dmaq::bStarted, 0, b);
        const uint32_t node = b + dmaq::bNode;
        st32(c, ld32(c, node + 4), ld32(c, node));     // prev->next = next
        st32(c, ld32(c, node) + 4, ld32(c, node + 4)); // next->prev = prev
        st32(c, b + dmaq::bState, 2);
        if (ld32(c, b + dmaq::bDone + event::kind) != event::kNone)
            call(c, mod(c, EventFire), b + dmaq::bDone, 0, b);
    }
    ret(c, was);
}
} // namespace fn_rwa_0C55C_DmaBlockCancel

// ===== 0C600_DmaQueuePush (was 0C600_DmaQueuePush.cpp) =====
// rwa 0xC600 DmaQueuePush(DmaQueue *q, Block *b): puts b at the front of the queue (queued, state 3) and marks the
// queue as having work (state 2). Leaf; v0 untouched.
#include "rwa.h"
namespace fn_rwa_0C600_DmaQueuePush {
using namespace rwa;

IOP_DECOMP(rwa, 0xC600, DmaQueuePush)
{
    const uint32_t q = arg(c, 0), b = arg(c, 1);
    const uint32_t node = b + dmaq::bNode;
    st32(c, node, ld32(c, q + dmaq::next));
    st32(c, node + 4, q);
    st32(c, ld32(c, q + dmaq::next) + 4, node);
    st32(c, q + dmaq::next, node);
    st32(c, b + dmaq::bState, 3);
    st32(c, q + dmaq::state, 2);
}
} // namespace fn_rwa_0C600_DmaQueuePush

// ===== 0C634_DmaQueueKick (was 0C634_DmaQueueKick.cpp) =====
// rwa 0xC634 int DmaQueueKick(DmaQueue *q): an empty queue goes idle (state 1) and fires its idle event (channel,
// q); returns 1. Otherwise it becomes its channel's running queue and starts its oldest block: on failure the
// queue is stuck (state 4) and 0 is returned; else the queue runs (3), the block runs (4), its started event fires
// (q, block) and 1 is returned.
#include "rwa.h"
namespace fn_rwa_0C634_DmaQueueKick {
using namespace rwa;

static constexpr uint32_t EventFire = 0xC894, DmaStart = 0xC82C;

IOP_DECOMP(rwa, 0xC634, DmaQueueKick)
{
    const uint32_t q = arg(c, 0);
    frame(c, 0x20);
    if (ld32(c, q + dmaq::next) == q)
    {
        st32(c, q + dmaq::state, 1);
        if (ld32(c, q + dmaq::idle + event::kind) != event::kNone)
            call(c, mod(c, EventFire), q + dmaq::idle, ld32(c, q + dmaq::channel), q);
        ret(c, 1);
        return;
    }
    st32(c, mod(c, dmaq::g_running) + ld32(c, q + dmaq::channel) * 32, q);
    const uint32_t b = ld32(c, q + dmaq::prev) - dmaq::bNode;
    if (call(c, mod(c, DmaStart), ld32(c, q + dmaq::channel), b) == 0)
    {
        st32(c, q + dmaq::state, 4);
        ret(c, 0);
        return;
    }
    st32(c, q + dmaq::state, 3);
    st32(c, b + dmaq::bState, 4);
    if (ld32(c, b + dmaq::bStarted + event::kind) != event::kNone)
        call(c, mod(c, EventFire), b + dmaq::bStarted, q, b);
    ret(c, 1);
}
} // namespace fn_rwa_0C634_DmaQueueKick

// ===== 0C710_DmaQueueBlockDone (was 0C710_DmaQueueBlockDone.cpp) =====
// rwa 0xC710 int DmaQueueBlockDone(a0, DmaQueue *q): the queue's oldest block is through: it is done (state 2),
// leaves the queue and its done event fires (q, block). The next block is started (on failure the queue is stuck,
// state 5); once the queue is empty it goes idle (1) and fires its idle event (a0, q). Returns 1.
#include "rwa.h"
namespace fn_rwa_0C710_DmaQueueBlockDone {
using namespace rwa;

static constexpr uint32_t EventFire = 0xC894, DmaStart = 0xC82C;

IOP_DECOMP(rwa, 0xC710, DmaQueueBlockDone)
{
    const uint32_t a0 = arg(c, 0), q = arg(c, 1);
    frame(c, 0x20);
    const uint32_t node = ld32(c, q + dmaq::prev), done = node - dmaq::bNode;
    st32(c, done + dmaq::bState, 2);
    st32(c, ld32(c, node + 4), ld32(c, node));     // prev->next = next
    st32(c, ld32(c, node) + 4, ld32(c, node + 4)); // next->prev = prev
    if (ld32(c, done + dmaq::bDone + event::kind) != event::kNone)
        call(c, mod(c, EventFire), done + dmaq::bDone, q, done);
    if (ld32(c, q + dmaq::next) != q)
    {
        const uint32_t b = ld32(c, q + dmaq::prev) - dmaq::bNode;
        if (call(c, mod(c, DmaStart), ld32(c, q + dmaq::channel), b) == 0)
        {
            st32(c, q + dmaq::state, 5);
            ret(c, 1);
            return;
        }
        st32(c, b + dmaq::bState, 4);
        if (ld32(c, b + dmaq::bStarted + event::kind) != event::kNone)
            call(c, mod(c, EventFire), b + dmaq::bStarted, q, b);
    }
    if (ld32(c, q + dmaq::next) == q)
    {
        st32(c, q + dmaq::state, 1);
        if (ld32(c, q + dmaq::idle + event::kind) != event::kNone)
            call(c, mod(c, EventFire), q + dmaq::idle, a0, q);
    }
    ret(c, 1);
}
} // namespace fn_rwa_0C710_DmaQueueBlockDone

// ===== 0C82C_DmaStart (was 0C82C_DmaStart.cpp) =====
// rwa 0xC82C int DmaStart(int16_t channel, Block *b): starts the block's sceSdVoiceTrans on the channel (kind 1:
// IOP to SPU2 RAM, mode 0; otherwise SPU2 to IOP, mode 1, the addresses swapped) and marks it running. Returns 1.
#include "rwa.h"
namespace fn_rwa_0C82C_DmaStart {
using namespace rwa;

IOP_DECOMP(rwa, 0xC82C, DmaStart)
{
    const uint32_t channel = arg(c, 0), b = arg(c, 1);
    frame(c, 0x20);
    const uint32_t bytes = ld32(c, b + dmaq::bBytes);
    const bool write = ld32(c, b + dmaq::bKind) == 1;
    const uint32_t mode = write ? 0 : 1;
    const uint32_t iop = write ? ld32(c, b + dmaq::bIop) : ld32(c, b + dmaq::bSpu);
    const uint32_t spu2 = write ? ld32(c, b + dmaq::bSpu) : ld32(c, b + dmaq::bIop);
    call(c, mod(c, stub::sceSdVoiceTrans), static_cast<uint32_t>(static_cast<int16_t>(channel)), mode & 0xFFFF, iop, spu2,
         bytes);
    st32(c, b + dmaq::bState, 4);
    ret(c, 1);
}
} // namespace fn_rwa_0C82C_DmaStart

// ===== 0C894_EventFire (was 0C894_EventFire.cpp) =====
// rwa 0xC894 EventFire(Event *e, a, b): kind 2 calls e->fn(a, b, e->arg) (a3 still holds e), 3 signals semaphore
// e->arg, 4 wakes thread e->fn; kind 1 (none) and anything else do nothing.
#include "rwa.h"
namespace fn_rwa_0C894_EventFire {
using namespace rwa;

IOP_DECOMP(rwa, 0xC894, EventFire)
{
    const uint32_t e = arg(c, 0), a = arg(c, 1), b = arg(c, 2);
    frame(c, 0x18);
    switch (ld32(c, e + event::kind))
    {
    case event::kCall:
        c.v0 = ld32(c, e + event::fn); // jalr v0
        call(c, c.v0, a, b, ld32(c, e + event::arg), e);
        break;
    case event::kSignal:
        call(c, mod(c, stub::SignalSema), ld32(c, e + event::arg));
        break;
    case event::kWakeup:
        call(c, mod(c, stub::WakeupThread), ld32(c, e + event::fn));
        break;
    default:
        break;
    }
}
} // namespace fn_rwa_0C894_EventFire

// ===== 0C930_ChannelInit (was 0C930_ChannelInit.cpp) =====
// rwa 0xC930 int ChannelInit(Channel *ch, const uint32_t config[2], index): resets the channel's fields, sets up its
// two DMA queues (each with an idle event calling 0xCEE4), creates its two semaphores (0x1A8B0) and its stream
// (0x1A96C with ChannelStreamFn 0xD514 and config, started by 0x1A9DC). Every failure undoes what was made so far.
// Quirk kept: returns 1 in every case, failures included.
#include "rwa.h"
namespace fn_rwa_0C930_ChannelInit {
using namespace rwa;

static constexpr uint32_t DmaQueueInit = 0xC53C, SemaCreate = 0x1A8B0, StreamCreate = 0x1A96C, StreamStart = 0x1A9DC,
                          StreamDelete = 0x1AA1C, ChannelQueueIdle = 0xCEE4, ChannelStreamFn = 0xD514;

IOP_DECOMP(rwa, 0xC930, ChannelInit)
{
    const uint32_t ch = arg(c, 0), config = arg(c, 1), index = arg(c, 2);
    frame(c, 0x28);
    st32(c, ch + 0x48, 0x18C0);
    st32(c, ch + 0x40, 0);
    st32(c, ch + 0x44, 0);
    st32(c, ch + 0x38, 0);
    st32(c, ch + 0x3C, 0);
    st32(c, ch + chan::flags, 8);
    st32(c, ch + chan::index, index);
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t q = ch + chan::queues + i * chan::queueSize;
        call(c, mod(c, DmaQueueInit), q, ld32(c, ch + chan::index));
        st32(c, q + dmaq::idle + event::kind, event::kCall);
        st32(c, q + dmaq::idle + event::fn, mod(c, ChannelQueueIdle));
        st32(c, q + dmaq::idle + event::arg, 0);
    }
    if (call(c, mod(c, SemaCreate), ch + chan::sema, 0, 1) == 0)
    {
        ret(c, 1);
        return;
    }
    if (call(c, mod(c, SemaCreate), ch + chan::waitSema, 1, 1) != 0)
    {
        if (call(c, mod(c, StreamCreate), ch + chan::stream, mod(c, ChannelStreamFn), ld32(c, config),
                 ld32(c, config + 4)) != 0)
        {
            if (call(c, mod(c, StreamStart), ch + chan::stream, ch) != 0)
            {
                ret(c, 1);
                return;
            }
            call(c, mod(c, StreamDelete), ch + chan::stream);
        }
        call(c, mod(c, stub::DeleteSema), ld32(c, ch + chan::waitSema));
    }
    call(c, mod(c, stub::DeleteSema), ld32(c, ch + chan::sema));
    ret(c, 1);
}
} // namespace fn_rwa_0C930_ChannelInit

// ===== 0CA64_ChannelsOpen (was 0CA64_ChannelsOpen.cpp) =====
// rwa 0xCA64 int ChannelsOpen(): sets up the channel tick (period 0x100, calls ChannelTick 0xCFDC) and both DMA
// channels, then the SPU2 transfer interrupts (0xE9C8 for 0 and 1, 0xEC54), 0xEF68 (0, 0x1E698, 2) and registers the
// tick (0xF33C). Returns 1; on a failure what was set up is undone (interrupts by 0xEB40, channels closed) and 0
// is returned.
#include "rwa.h"
namespace fn_rwa_0CA64_ChannelsOpen {
using namespace rwa;

static constexpr uint32_t ChannelInit = 0xC930, ChannelTick = 0xCFDC, IntrOpen = 0xE9C8, IntrClose = 0xEB40,
                          IntrStart = 0xEC54, IntrSetup = 0xEF68, TickAdd = 0xF33C;
static constexpr uint32_t s_intrTable = 0x1E698;

IOP_DECOMP(rwa, 0xCA64, ChannelsOpen)
{
    frame(c, 0x20);
    const uint32_t tick = mod(c, g_channelTick);
    st32(c, tick + 0x14, 0);
    st32(c, tick + 8, 0x100);
    st32(c, tick + 0xC, event::kCall);
    st32(c, tick + 0x10, mod(c, ChannelTick));
    for (uint32_t i = 0; i < 2; ++i)
    {
        if (call(c, mod(c, ChannelInit), mod(c, g_channels) + i * chan::size, mod(c, s_channelConfig) + i * 8, i) != 0)
            continue;
        for (uint32_t j = i; j-- != 0;) // the channels already set up, newest first
            ChannelClose(c, mod(c, g_channels) + j * chan::size);
        ret(c, 0);
        return;
    }
    bool ok = false;
    if (call(c, mod(c, IntrOpen), 0) != 0)
    {
        if (call(c, mod(c, IntrOpen), 1) != 0)
        {
            if (call(c, mod(c, IntrStart)) != 0)
                ok = true;
            else
                call(c, mod(c, IntrClose), 1);
        }
        if (!ok)
            call(c, mod(c, IntrClose), 0);
    }
    if (ok)
    {
        call(c, mod(c, IntrSetup), 0, mod(c, s_intrTable), 2);
        call(c, mod(c, TickAdd), 0, mod(c, g_channelTick));
        st32(c, mod(c, g_channelsBusy), 0);
        ret(c, 1);
        return;
    }
    for (uint32_t i = 0; i < 2; ++i)
        ChannelClose(c, mod(c, g_channels) + i * chan::size);
    ret(c, 0);
}
} // namespace fn_rwa_0CA64_ChannelsOpen

// ===== 0CD14_ChannelsClose (was 0CD14_ChannelsClose.cpp) =====
// rwa 0xCD14 ChannelsClose(): removes the channel tick, closes both SPU2 transfer interrupts (0xEB40), runs 0xEE2C
// and closes both DMA channels.
#include "rwa.h"
namespace fn_rwa_0CD14_ChannelsClose {
using namespace rwa;

static constexpr uint32_t TickRemove = 0xF2E8, IntrClose = 0xEB40, IntrStop = 0xEE2C;

IOP_DECOMP(rwa, 0xCD14, ChannelsClose)
{
    frame(c, 0x20);
    call(c, mod(c, TickRemove), mod(c, g_channelTick));
    call(c, mod(c, IntrClose), 0);
    call(c, mod(c, IntrClose), 1);
    call(c, mod(c, IntrStop));
    for (uint32_t i = 0; i < 2; ++i)
        ChannelClose(c, mod(c, g_channels) + i * chan::size);
}
} // namespace fn_rwa_0CD14_ChannelsClose

// ===== 0CE24_ChannelsSetMode (was 0CE24_ChannelsSetMode.cpp) =====
// rwa 0xCE24 ChannelsSetMode(mode): with interrupts off, mode 1 or 2 resets the interrupt setup (0xF050) and sets it
// again (0xEF68 with table 0x1E698 and 2 entries for mode 1, 0x1E6B0 and 4 for mode 2) and re-registers the channel
// tick; other modes change nothing.
#include "rwa.h"
namespace fn_rwa_0CE24_ChannelsSetMode {
using namespace rwa;

static constexpr uint32_t IntrReset = 0xF050, IntrSetup = 0xEF68, TickAdd = 0xF33C;
static constexpr uint32_t s_intrTable1 = 0x1E698, s_intrTable2 = 0x1E6B0;

IOP_DECOMP(rwa, 0xCE24, ChannelsSetMode)
{
    const uint32_t mode = arg(c, 0);
    const uint32_t state = frame(c, 0x20) + 0x1C;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    if (mode != 1 && mode != 2)
    {
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
        return;
    }
    call(c, mod(c, IntrReset), 0);
    if (mode == 1)
        call(c, mod(c, IntrSetup), 0, mod(c, s_intrTable1), 2);
    else
        call(c, mod(c, IntrSetup), 0, mod(c, s_intrTable2), 4);
    call(c, mod(c, TickAdd), 0, mod(c, g_channelTick));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
} // namespace fn_rwa_0CE24_ChannelsSetMode

// ===== 0CEE4_ChannelQueueIdle (was 0CEE4_ChannelQueueIdle.cpp) =====
// rwa 0xCEE4 ChannelQueueIdle(index): a channel's DMA queue went idle. Under the channel's wait semaphore (taken
// when a transfer is waited for), it clears busy flag 4; a channel flagged 1 but not 2 drops flag 1 and, when it
// has a pending request (0x44), runs it (0xD230 with 0x68).
#include "rwa.h"
namespace fn_rwa_0CEE4_ChannelQueueIdle {
using namespace rwa;

static constexpr uint32_t ChannelRun = 0xD230;

IOP_DECOMP(rwa, 0xCEE4, ChannelQueueIdle)
{
    const uint32_t ch = mod(c, g_channels) + arg(c, 0) * chan::size;
    frame(c, 0x18);
    if (static_cast<int32_t>(call(c, mod(c, stub::PollSema), ld32(c, ch + chan::waitSema))) == KE_SEMA_ZERO &&
        ld32(c, mod(c, g_transferState)) == 2)
        call(c, mod(c, stub::WaitSema), ld32(c, ch + chan::waitSema));
    st32(c, ch + chan::flags, ld32(c, ch + chan::flags) & ~4u);
    if ((ld32(c, ch + chan::flags) & 1) != 0 && (ld32(c, ch + chan::flags) & 2) == 0)
    {
        st32(c, ch + chan::flags, ld32(c, ch + chan::flags) & ~1u);
        if (ld32(c, ch + 0x44) != 0)
            call(c, mod(c, ChannelRun), ch, ld32(c, ch + 0x68));
    }
    if (ld32(c, mod(c, g_transferState)) == 2)
        call(c, mod(c, stub::SignalSema), ld32(c, ch + chan::waitSema));
}
} // namespace fn_rwa_0CEE4_ChannelQueueIdle

// ===== 0CFDC_ChannelTick (was 0CFDC_ChannelTick.cpp) =====
// rwa 0xCFDC ChannelTick(index, a1): the channel tick, per DMA channel (not while the channel is held, flag 2).
// With no queue running, a pending request (0x44) is started (ChannelRun), else a1 is kept in 0x68 and the channel
// semaphore signalled. An idle running queue starts the pending request or is dropped. A stuck queue (state 4 or 5)
// is kicked again; when that leaves it stuck at 4 the same as for no queue happens. A running queue (3) is checked
// under the wait semaphore: the first tick only sets flag 1; on the next, a running block whose transfer reports
// done (sceSdVoiceTransStatus 1) goes back to queued and the queue becomes stuck (5) so the next tick restarts it.
#include "rwa.h"
namespace fn_rwa_0CFDC_ChannelTick {
using namespace rwa;

static constexpr uint32_t ChannelRun = 0xD230, DmaQueueKick = 0xC634;

IOP_DECOMP(rwa, 0xCFDC, ChannelTick)
{
    const uint32_t ch = mod(c, g_channels) + arg(c, 0) * chan::size, a1 = arg(c, 1);
    frame(c, 0x20);
    auto keep = [&]() {
        st32(c, ch + 0x68, a1);
        if (ld32(c, mod(c, g_transferState)) == 2)
            call(c, mod(c, stub::SignalSema), ld32(c, ch + chan::sema));
    };
    if ((ld32(c, ch + chan::flags) & 2) != 0)
        return;
    const uint32_t q = ld32(c, ch + 0x40);
    if (q == 0)
    {
        if (ld32(c, ch + 0x44) != 0)
            call(c, mod(c, ChannelRun), ch, a1);
        else
            keep();
        return;
    }
    const uint32_t state = ld32(c, q + dmaq::state);
    if (state == 1)
    {
        if (ld32(c, ch + 0x44) != 0)
            call(c, mod(c, ChannelRun), ch, a1);
        else
            st32(c, ch + 0x40, 0);
        return;
    }
    if (state == 5 || state == 4)
    {
        if (call(c, mod(c, DmaQueueKick), q) != 0 && ld32(c, ld32(c, ch + 0x40) + dmaq::state) == 4)
            keep();
        return;
    }
    if (state != 3)
        return;
    if (static_cast<int32_t>(call(c, mod(c, stub::PollSema), ld32(c, ch + chan::waitSema))) == KE_SEMA_ZERO &&
        ld32(c, mod(c, g_transferState)) == 2)
        call(c, mod(c, stub::WaitSema), ld32(c, ch + chan::waitSema));
    if ((ld32(c, ch + chan::flags) & 1) == 0)
        st32(c, ch + chan::flags, ld32(c, ch + chan::flags) | 1);
    else
    {
        const uint32_t b = ld32(c, ld32(c, ch + 0x40) + dmaq::prev) - dmaq::bNode;
        if (ld32(c, b + dmaq::bState) == 4 &&
            call(c, mod(c, stub::sceSdVoiceTransStatus), static_cast<uint32_t>(lds16(c, ch + chan::index)), 0) == 1)
        {
            st32(c, b + dmaq::bState, 3);
            st32(c, ld32(c, ch + 0x40) + dmaq::state, 5);
            st32(c, ch + chan::flags, ld32(c, ch + chan::flags) & ~1u);
        }
    }
    if (ld32(c, mod(c, g_transferState)) == 2)
        call(c, mod(c, stub::SignalSema), ld32(c, ch + chan::waitSema));
}
} // namespace fn_rwa_0CFDC_ChannelTick

// ===== 0D230_ChannelRun (was 0D230_ChannelRun.cpp) =====
// rwa 0xD230 int ChannelRun(Channel *ch, a1): makes the pending queue (0x44) the running one (0x40), marks the
// channel busy (flag 4), kicks it, keeps a1 in 0x68 and signals the channel semaphore when a transfer is waited
// for. Returns 1.
#include "rwa.h"
namespace fn_rwa_0D230_ChannelRun {
using namespace rwa;

static constexpr uint32_t DmaQueueKick = 0xC634;

IOP_DECOMP(rwa, 0xD230, ChannelRun)
{
    const uint32_t ch = arg(c, 0), a1 = arg(c, 1);
    frame(c, 0x20);
    st32(c, ch + chan::flags, ld32(c, ch + chan::flags) | 4);
    st32(c, ch + 0x40, ld32(c, ch + 0x44));
    st32(c, ch + 0x44, 0);
    call(c, mod(c, DmaQueueKick), ld32(c, ch + 0x40));
    st32(c, ch + 0x68, a1);
    if (ld32(c, mod(c, g_transferState)) == 2)
        call(c, mod(c, stub::SignalSema), ld32(c, ch + chan::sema));
    ret(c, 1);
}
} // namespace fn_rwa_0D230_ChannelRun

// ===== 0D2A8_ChannelsFlush (was 0D2A8_ChannelsFlush.cpp) =====
// rwa 0xD2A8 ChannelsFlush(): runs 0xF570, then for each DMA channel not flagged 0x10 waits for its transfer
// (sceSdVoiceTransStatus with 1) and runs 0xEA3C on it; marks the channels busy.
#include "rwa.h"
namespace fn_rwa_0D2A8_ChannelsFlush {
using namespace rwa;

static constexpr uint32_t IntrHold = 0xF570, IntrDisable = 0xEA3C;

IOP_DECOMP(rwa, 0xD2A8, ChannelsFlush)
{
    frame(c, 0x18);
    call(c, mod(c, IntrHold));
    for (uint32_t i = 0; i < 2; ++i)
        if ((ld32(c, mod(c, g_channels) + i * chan::size + chan::flags) & 0x10) == 0)
        {
            call(c, mod(c, stub::sceSdVoiceTransStatus), static_cast<uint32_t>(static_cast<int16_t>(i)), 1);
            call(c, mod(c, IntrDisable), i);
        }
    st32(c, mod(c, g_channelsBusy), 1);
}
} // namespace fn_rwa_0D2A8_ChannelsFlush

// ===== 0D334_ChannelsUnflush (was 0D334_ChannelsUnflush.cpp) =====
// rwa 0xD334 ChannelsUnflush(): the other half of ChannelsFlush: for each DMA channel not flagged 0x10 waits for
// its transfer (sceSdVoiceTransStatus with 1) and runs 0xEAB8 on it, then runs 0xF584.
#include "rwa.h"
namespace fn_rwa_0D334_ChannelsUnflush {
using namespace rwa;

static constexpr uint32_t IntrEnable = 0xEAB8, IntrRelease = 0xF584;

IOP_DECOMP(rwa, 0xD334, ChannelsUnflush)
{
    frame(c, 0x18);
    for (uint32_t i = 0; i < 2; ++i)
        if ((ld32(c, mod(c, g_channels) + i * chan::size + chan::flags) & 0x10) == 0)
        {
            call(c, mod(c, stub::sceSdVoiceTransStatus), static_cast<uint32_t>(static_cast<int16_t>(i)), 1);
            call(c, mod(c, IntrEnable), i);
        }
    call(c, mod(c, IntrRelease));
}
} // namespace fn_rwa_0D334_ChannelsUnflush

// ===== 0D3B8_ChannelHold (was 0D3B8_ChannelHold.cpp) =====
// rwa 0xD3B8 ChannelHold(index): flags the DMA channel as held (0x10, interrupts off), sleeps in steps of 5534 us
// until it has neither a pending nor a running queue, then runs 0xEA3C on it.
#include "rwa.h"
namespace fn_rwa_0D3B8_ChannelHold {
using namespace rwa;

static constexpr uint32_t IntrDisable = 0xEA3C;

IOP_DECOMP(rwa, 0xD3B8, ChannelHold)
{
    const uint32_t index = arg(c, 0);
    const uint32_t f = frame(c, 0x30);
    const uint32_t ch = mod(c, g_channels) + index * chan::size;
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x2C);
    st32(c, ch + chan::flags, ld32(c, ch + chan::flags) | 0x10);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x2C));
    while (ld32(c, ch + 0x44) != 0 || ld32(c, ch + 0x40) != 0)
        call(c, mod(c, stub::DelayThread), 0x159E);
    call(c, mod(c, IntrDisable), index);
}
} // namespace fn_rwa_0D3B8_ChannelHold

// ===== 0D474_ChannelRelease (was 0D474_ChannelRelease.cpp) =====
// rwa 0xD474 ChannelRelease(index): runs 0xEAB8 on the DMA channel and clears its held flag (0x10, interrupts off).
#include "rwa.h"
namespace fn_rwa_0D474_ChannelRelease {
using namespace rwa;

static constexpr uint32_t IntrEnable = 0xEAB8;

IOP_DECOMP(rwa, 0xD474, ChannelRelease)
{
    const uint32_t index = arg(c, 0);
    const uint32_t state = frame(c, 0x20) + 0x1C;
    call(c, mod(c, IntrEnable), index);
    call(c, mod(c, stub::CpuSuspendIntr), state);
    const uint32_t ch = mod(c, g_channels) + index * chan::size;
    st32(c, ch + chan::flags, ld32(c, ch + chan::flags) & ~0x10u);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
} // namespace fn_rwa_0D474_ChannelRelease

// ===== 0D4DC_ChannelIsFree (was 0D4DC_ChannelIsFree.cpp) =====
// rwa 0xD4DC int ChannelIsFree(index): 1 when the DMA channel is not held (flag 0x10), else 0.
#include "rwa.h"
namespace fn_rwa_0D4DC_ChannelIsFree {
using namespace rwa;

IOP_DECOMP(rwa, 0xD4DC, ChannelIsFree)
{
    const uint32_t ch = mod(c, g_channels) + arg(c, 0) * chan::size;
    ret(c, (ld32(c, ch + chan::flags) & 0x10) == 0 ? 1 : 0);
}
} // namespace fn_rwa_0D4DC_ChannelIsFree

// ===== 0D514_ChannelStreamFn (was 0D514_ChannelStreamFn.cpp) =====
// rwa 0xD514 int ChannelStreamFn(Channel *ch): the DMA channel's thread. Each round it waits for the channel
// semaphore (when transfers are waited for); while the channel is open (flag 8), not held (0x10) and has no
// pending queue, it lets the channel callback (0x38, if any: index, queue, 0x68, 0x48, argument 0x3C) fill the
// queue that is not running and, when that queue got work, makes it the pending one. Once the channel is closed it
// signals the wait semaphore and returns 0.
#include "rwa.h"
namespace fn_rwa_0D514_ChannelStreamFn {
using namespace rwa;

IOP_DECOMP(rwa, 0xD514, ChannelStreamFn)
{
    const uint32_t ch = arg(c, 0);
    const uint32_t f = frame(c, 0x30);
    auto open = [&]() { return (ld32(c, ch + chan::flags) & 8) != 0; };
    do
    {
        if (static_cast<int32_t>(call(c, mod(c, stub::PollSema), ld32(c, ch + chan::sema))) == KE_SEMA_ZERO &&
            ld32(c, mod(c, g_transferState)) == 2)
            call(c, mod(c, stub::WaitSema), ld32(c, ch + chan::sema));
        if (ld32(c, ch + 0x44) != 0 && open())
            continue;
        if (!open() || (ld32(c, ch + chan::flags) & 0x10) != 0)
            continue;
        const uint32_t q = ld32(c, ch + 0x40) == ch ? ch + chan::queueSize : ch;
        const uint32_t fn = ld32(c, ch + 0x38);
        if (fn != 0)
        {
            c.v0 = ld32(c, ch + 0x3C);
            call(c, fn, ld32(c, ch + chan::index), q, ld32(c, ch + 0x68), ld32(c, ch + 0x48), ld32(c, ch + 0x3C));
        }
        if (ld32(c, q + dmaq::state) != 1)
        {
            call(c, mod(c, stub::CpuSuspendIntr), f + 0x2C);
            st32(c, ch + 0x44, q);
            call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x2C));
        }
    } while (open());
    if (ld32(c, mod(c, g_transferState)) == 2)
        call(c, mod(c, stub::SignalSema), ld32(c, ch + chan::waitSema));
    ret(c, 0);
}
} // namespace fn_rwa_0D514_ChannelStreamFn

// ===== 0D66C_ChannelSetCallback (was 0D66C_ChannelSetCallback.cpp) =====
// rwa 0xD66C ChannelSetCallback(index, fn, argument): the callback ChannelStreamFn uses to fill the channel's
// queues. Leaf; v0 untouched.
#include "rwa.h"
namespace fn_rwa_0D66C_ChannelSetCallback {
using namespace rwa;

IOP_DECOMP(rwa, 0xD66C, ChannelSetCallback)
{
    const uint32_t ch = mod(c, g_channels) + arg(c, 0) * chan::size;
    st32(c, ch + 0x38, arg(c, 1));
    st32(c, ch + 0x3C, arg(c, 2));
}
} // namespace fn_rwa_0D66C_ChannelSetCallback

// ===== 0D6A4_StreamsInit (was 0D6A4_StreamsInit.cpp) =====
// rwa 0xD6A4 StreamsInit(): empties the three stream lists at 0x21538 and sets up both channels' stream state
// (0x1CC bytes from 0x21534, its block at +0x1C): channel callback 0xD7A4 with that block, its two lists emptied
// and its 8 requests (56 bytes each) given kind 2 with handlers 0xDA8C and 0xDAC0.
#include "rwa.h"
namespace fn_rwa_0D6A4_StreamsInit {
using namespace rwa;

static constexpr uint32_t ChannelSetCallback = 0xD66C, StreamFill = 0xD7A4, StreamStarted = 0xDA8C,
                          StreamDone = 0xDAC0, g_streams = 0x21534;

IOP_DECOMP(rwa, 0xD6A4, StreamsInit)
{
    frame(c, 0x20);
    for (uint32_t i = 0; i < 3; ++i)
    {
        const uint32_t node = mod(c, g_streams) + i * 8 + 4;
        st32(c, node, node);
        st32(c, node + 4, node);
    }
    for (uint32_t ch = 0; ch < 2; ++ch)
    {
        const uint32_t state = mod(c, g_streams) + ch * 0x1CC;
        const uint32_t s = state + 0x1C;
        c.v0 = state; // the callee leaves v0 as the original had it
        call(c, mod(c, ChannelSetCallback), ch, mod(c, StreamFill), s);
        st32(c, s, s + 4);
        st32(c, s + 0x1C4, s + 0x1C4);
        st32(c, s + 0x1C8, s + 0x1C4);
        for (uint32_t j = 0; j < 8; ++j)
        {
            const uint32_t r = s + j * 56;
            st32(c, r + 4, 2);
            st32(c, r + 0x28, mod(c, StreamStarted));
            st32(c, r + 0x34, mod(c, StreamDone));
            st32(c, r + 0x2C, 0);
            st32(c, r + 0x38, 0);
        }
    }
}
} // namespace fn_rwa_0D6A4_StreamsInit

// ===== 0D79C_Nop_D79C (was 0D79C_Nop_D79C.cpp) =====
// rwa 0xD79C: an empty function (returns at once, v0 untouched).
#include "rwa.h"
namespace fn_rwa_0D79C_Nop_D79C {
using namespace rwa;

IOP_DECOMP(rwa, 0xD79C, Nop_D79C)
{
}
} // namespace fn_rwa_0D79C_Nop_D79C

// ===== 0D7A4_StreamFill (was 0D7A4_StreamFill.cpp) =====
// rwa 0xD7A4 int StreamFill(index, DmaQueue *q, a2, uint32_t budget, a4): the channel callback ChannelStreamFn
// uses. First every filler of the channel adds blocks (its callback is called until it leaves the done flag at 1;
// each block it returns is queued and counts its bytes + 0x80 against the budget). Then, while at least 0x40 bytes
// (rounded down to 0x40, after a 0x80 overhead) of budget are left, the oldest source of the first non-empty list is
// cut: the next request of the channel's ring gets the next piece (the started event on the first piece, the done
// event and the source leaving its list on the last) and is queued. Returns 0.
#include "rwa.h"
namespace fn_rwa_0D7A4_StreamFill {
using namespace rwa;

static constexpr uint32_t DmaQueuePush = 0xC600;

IOP_DECOMP(rwa, 0xD7A4, StreamFill)
{
    const uint32_t index = arg(c, 0), q = arg(c, 1), a2 = arg(c, 2), budget = arg(c, 3);
    const uint32_t f = frame(c, 0x48);
    const uint32_t s = mod(c, stream::g_state) + index * stream::stateSize + 0x1C;
    const uint32_t fillers = s + 0x1C4;
    uint32_t used = 0;
    for (uint32_t filler = ld32(c, fillers); filler != fillers; filler = ld32(c, filler))
    {
        const uint32_t done = f + 0x44;
        st32(c, done, 1);
        do
        {
            c.v0 = ld32(c, filler + 8); // jalr v0
            const uint32_t b = call(c, c.v0, index, a2, ld32(c, filler + 0xC), done);
            if (b != 0)
            {
                call(c, mod(c, DmaQueuePush), q, b, 0);
                used += ld32(c, b + dmaq::bBytes) + 0x80;
            }
        } while (ld32(c, done) != 1);
    }
    st32(c, f + 0x3C, index * 4);
    uint32_t room = (budget - used - 0x80) & ~0x3Fu;
    while (static_cast<int32_t>(room) > 0)
    {
        uint32_t src = 0;
        for (uint32_t i = 0; i < 3; ++i)
        {
            const uint32_t list = mod(c, stream::g_lists) + i * 8;
            if (ld32(c, list) != list)
            {
                src = ld32(c, list + 4);
                break;
            }
        }
        if (src == 0)
            break;
        call(c, mod(c, stub::CpuSuspendIntr), f + 0x40);
        bool last = false;
        const uint32_t offset = ld32(c, src + stream::sCut);
        uint32_t piece = ld32(c, src + stream::sBytes) - offset;
        if (room < piece)
            piece = room;
        st32(c, src + stream::sCut, ld32(c, src + stream::sCut) + piece);
        if (ld32(c, src + stream::sCut) == ld32(c, src + stream::sBytes))
        {
            last = true;
            st32(c, ld32(c, src + 4), ld32(c, src));     // prev->next = next
            st32(c, ld32(c, src) + 4, ld32(c, src + 4)); // next->prev = prev
        }
        const uint32_t r = ld32(c, s);
        st32(c, s, r + 56);
        if (ld32(c, s) == s + 0x1C4)
            st32(c, s, s + 4);
        st32(c, src + ld32(c, f + 0x3C) + stream::sRequests, r);
        st32(c, r + dmaq::bState, 1);
        st32(c, r + dmaq::bStarted + event::arg, src);
        st32(c, r + dmaq::bDone + event::arg, src);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x40));
        st32(c, r + dmaq::bBytes, piece);
        st32(c, r + dmaq::bKind, ld32(c, src + 0xC));
        st32(c, r + dmaq::bIop, ld32(c, src + 0x10) + offset);
        st32(c, r + dmaq::bSpu, ld32(c, src + 0x14) + offset);
        const uint32_t seq = ld32(c, src + stream::sPieces);
        st32(c, src + stream::sPieces, seq + 1);
        st32(c, r + 0x1C, seq);
        if (offset == 0)
        {
            st32(c, src + stream::sState, 3);
            st32(c, r + dmaq::bStarted + event::kind, event::kCall);
        }
        else
            st32(c, r + dmaq::bStarted + event::kind, event::kNone);
        st32(c, r + dmaq::bDone + event::kind, last ? event::kCall : event::kNone);
        call(c, mod(c, DmaQueuePush), q, r, 0);
        used += piece + 0x80;
        room = (budget - used - 0x80) & ~0x3Fu;
    }
    ret(c, 0);
}
} // namespace fn_rwa_0D7A4_StreamFill

// ===== 0DA8C_StreamStarted (was 0DA8C_StreamStarted.cpp) =====
// rwa 0xDA8C StreamStarted(a0, a1, Source *src): the first piece of a source started: fires the source's started
// event (a0, src).
#include "rwa.h"
namespace fn_rwa_0DA8C_StreamStarted {
using namespace rwa;

static constexpr uint32_t EventFire = 0xC894;

IOP_DECOMP(rwa, 0xDA8C, StreamStarted)
{
    const uint32_t a0 = arg(c, 0), src = arg(c, 2);
    frame(c, 0x18);
    if (ld32(c, src + stream::sStarted + event::kind) != event::kNone)
        call(c, mod(c, EventFire), src + stream::sStarted, a0, src);
}
} // namespace fn_rwa_0DA8C_StreamStarted

// ===== 0DAC0_StreamDone (was 0DAC0_StreamDone.cpp) =====
// rwa 0xDAC0 StreamDone(Block *r, a1, Source *src): the last piece of a source is through. Its request slot for
// the block's kind is cleared; when another channel still has an unfinished piece of the source, that piece takes
// over the done event (kind 2) and nothing else happens. Otherwise the other slot is cleared too, the source is
// done (state 4) and its done event fires (r, src).
#include "rwa.h"
namespace fn_rwa_0DAC0_StreamDone {
using namespace rwa;

static constexpr uint32_t EventFire = 0xC894;

IOP_DECOMP(rwa, 0xDAC0, StreamDone)
{
    const uint32_t r = arg(c, 0), src = arg(c, 2);
    const uint32_t state = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    uint32_t other = 0;
    st32(c, src + stream::sRequests + ld32(c, r + dmaq::bKind) * 4, 0);
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t p = ld32(c, src + stream::sRequests + i * 4);
        if (p != 0 && ld32(c, p + dmaq::bDone + event::arg) == src && ld32(c, p + dmaq::bState) != 2)
        {
            st32(c, p + dmaq::bDone + event::kind, event::kCall);
            other = p;
            break;
        }
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    if (other != 0)
        return;
    st32(c, src + stream::sRequests + (ld32(c, r + dmaq::bKind) == 0 ? 1 : 0) * 4, 0);
    st32(c, src + stream::sState, 4);
    if (ld32(c, src + stream::sDone + event::kind) != event::kNone)
        call(c, mod(c, EventFire), src + stream::sDone, r, src);
}
} // namespace fn_rwa_0DAC0_StreamDone

// ===== 0DBC8_StreamAdd (was 0DBC8_StreamAdd.cpp) =====
// rwa 0xDBC8 int StreamAdd(Source *src, int priority): queues a source at the head of the list for priority 1-3
// (stream::g_lists + (priority - 1) * 8), stamping it with the next sequence number. Returns 1.
#include "rwa.h"
namespace fn_rwa_0DBC8_StreamAdd {
using namespace rwa;

IOP_DECOMP(rwa, 0xDBC8, StreamAdd)
{
    const uint32_t src = arg(c, 0), priority = arg(c, 1);
    const uint32_t state = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    const uint32_t seq = mod(c, stream::g_state);
    const uint32_t list = mod(c, stream::g_lists) + (priority - 1) * 8;
    st32(c, src + 0x40, ld32(c, seq));
    st32(c, seq, ld32(c, seq) + 1);
    st32(c, src, ld32(c, list));
    st32(c, src + 4, list);
    st32(c, ld32(c, list) + 4, src);
    st32(c, list, src);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    ret(c, 1);
}
} // namespace fn_rwa_0DBC8_StreamAdd

// ===== 0DC74_StreamAddMany (was 0DC74_StreamAddMany.cpp) =====
// rwa 0xDC74 int StreamAddMany(Source *sources, uint32_t n, int priority): StreamAdd for an array of n sources
// (0x48 bytes each), all under one interrupt lock. Returns 1.
#include "rwa.h"
namespace fn_rwa_0DC74_StreamAddMany {
using namespace rwa;

IOP_DECOMP(rwa, 0xDC74, StreamAddMany)
{
    const uint32_t sources = arg(c, 0), n = arg(c, 1), priority = arg(c, 2);
    const uint32_t state = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    const uint32_t seq = mod(c, stream::g_state);
    const uint32_t list = mod(c, stream::g_lists) + (priority - 1) * 8;
    for (uint32_t i = 0; i < n; ++i)
    {
        const uint32_t src = sources + i * 0x48;
        st32(c, src + 0x40, ld32(c, seq));
        st32(c, seq, ld32(c, seq) + 1);
        st32(c, src, ld32(c, list));
        st32(c, src + 4, list);
        st32(c, ld32(c, list) + 4, src);
        st32(c, list, src);
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    ret(c, 1);
}
} // namespace fn_rwa_0DC74_StreamAddMany

// ===== 0DD54_StreamRemove (was 0DD54_StreamRemove.cpp) =====
// rwa 0xDD54 int StreamRemove(Source *src): takes a source out of its list (unless it is already done, state 4).
// If one of its requests (of this source, not yet through) has its done event off (kind 1), that request takes
// it over (kind 2) and 0 is returned; otherwise 1. No interrupt lock.
#include "rwa.h"
namespace fn_rwa_0DD54_StreamRemove {
using namespace rwa;

IOP_DECOMP(rwa, 0xDD54, StreamRemove)
{
    const uint32_t src = arg(c, 0);
    bool waiting = false;
    if (ld32(c, src + stream::sState) != 4)
    {
        st32(c, ld32(c, src + 4), ld32(c, src));     // prev->next = next
        st32(c, ld32(c, src) + 4, ld32(c, src + 4)); // next->prev = prev
        for (uint32_t i = 0; i < 2; ++i)
        {
            const uint32_t r = ld32(c, src + stream::sRequests + i * 4);
            if (r != 0 && ld32(c, r + dmaq::bDone + event::kind) == event::kNone &&
                ld32(c, r + dmaq::bDone + event::arg) == src && ld32(c, r + dmaq::bState) != 2)
            {
                st32(c, r + dmaq::bDone + event::kind, event::kCall);
                waiting = true;
                break;
            }
        }
    }
    c.v0 = waiting ? 0 : 1;
}
} // namespace fn_rwa_0DD54_StreamRemove

// ===== 0DDFC_FillerAdd (was 0DDFC_FillerAdd.cpp) =====
// rwa 0xDDFC int FillerAdd(int index, Filler *f): appends a filler (next, prev, callback 8, arg 0xC) to the end of
// channel index's filler list, the one StreamFill asks for blocks first. Returns 1.
#include "rwa.h"
namespace fn_rwa_0DDFC_FillerAdd {
using namespace rwa;

IOP_DECOMP(rwa, 0xDDFC, FillerAdd)
{
    const uint32_t index = arg(c, 0), f = arg(c, 1);
    const uint32_t head = mod(c, stream::g_state) + index * stream::stateSize + 0x1C + 0x1C4;
    const uint32_t state = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    if (ld32(c, head) == head)
    {
        st32(c, f, head);
        st32(c, f + 4, head);
        st32(c, ld32(c, head) + 4, f);
        st32(c, head, f);
    }
    else
    {
        const uint32_t tail = ld32(c, head + 4);
        st32(c, f, ld32(c, tail));
        st32(c, f + 4, tail);
        st32(c, ld32(c, tail) + 4, f);
        st32(c, tail, f);
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    ret(c, 1);
}
} // namespace fn_rwa_0DDFC_FillerAdd

// ===== 0DEAC_FillerRemove (was 0DEAC_FillerRemove.cpp) =====
// rwa 0xDEAC int FillerRemove(Filler *f): unlinks a filler from its list. Returns 1.
#include "rwa.h"
namespace fn_rwa_0DEAC_FillerRemove {
using namespace rwa;

IOP_DECOMP(rwa, 0xDEAC, FillerRemove)
{
    const uint32_t f = arg(c, 0);
    const uint32_t state = frame(c, 0x20) + 0x1C;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    st32(c, ld32(c, f + 4), ld32(c, f));
    st32(c, ld32(c, f) + 4, ld32(c, f + 4));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    ret(c, 1);
}
} // namespace fn_rwa_0DEAC_FillerRemove

// ===== 0DF04_SpuSlotAddress (was 0DF04_SpuSlotAddress.cpp) =====
// rwa 0xDF04 uint32_t SpuSlotAddress(uint32_t slot): SPU2 RAM address of a 1 KB buffer slot. Slots 0-2 share
// 0x4000, slots 3-6 follow it (0x4000 + (slot - 3) * 0x400), slots 7 and up start at 0x800.
#include "rwa.h"
namespace fn_rwa_0DF04_SpuSlotAddress {
using namespace rwa;

IOP_DECOMP(rwa, 0xDF04, SpuSlotAddress)
{
    const uint32_t slot = arg(c, 0);
    if (slot >= 7)
        c.v0 = ((slot - 7) << 10) + 0x800;
    else if (slot >= 3)
        c.v0 = ((slot - 3) << 10) + 0x4000;
    else
        c.v0 = 0x4000;
}
} // namespace fn_rwa_0DF04_SpuSlotAddress

// ===== 0DF48_Nop_DF48 (was 0DF48_Nop_DF48.cpp) =====
// rwa 0xDF48: an empty function (returns at once, v0 untouched).
#include "rwa.h"
namespace fn_rwa_0DF48_Nop_DF48 {
using namespace rwa;

IOP_DECOMP(rwa, 0xDF48, Nop_DF48)
{
}
} // namespace fn_rwa_0DF48_Nop_DF48

// ===== 0DF50_RingFillerNext (was 0DF50_RingFillerNext.cpp) =====
// rwa 0xDF50 Block *RingFillerNext(index, uint32_t half, Ring *ring): a filler callback that hands out the blocks of
// a ring (0x38 bytes each at ring+0x24, count at 0x28, position at 0x2C) in turn. Only while the ring is on (+4 is 1)
// and the next block belongs to this half (its +0x1C is half & 1): the block is marked busy, the position moves on
// (wrapping) and the handed-out count (+0x30) goes up. When the block belongs to the other half, the miss count
// (+0x3C) goes up instead. Returns the block or 0; never changes the done flag.
#include "rwa.h"
namespace fn_rwa_0DF50_RingFillerNext {
using namespace rwa;

IOP_DECOMP(rwa, 0xDF50, RingFillerNext)
{
    const uint32_t half = arg(c, 1), ring = arg(c, 2);
    const uint32_t state = frame(c, 0x28) + 0x24;
    if (ld32(c, ring + 4) != 1)
        return ret(c, 0);
    const uint32_t b = ld32(c, ring + 0x24) + ld16(c, ring + 0x2C) * 0x38;
    if (ld32(c, b + 0x1C) != (half & 1))
    {
        st32(c, ring + 0x3C, ld32(c, ring + 0x3C) + 1);
        return ret(c, 0);
    }
    st32(c, b, 1);
    st16(c, ring + 0x2C, ld16(c, ring + 0x2C) + 1);
    if (static_cast<int32_t>(ld16(c, ring + 0x2C)) >= static_cast<int32_t>(ld16(c, ring + 0x28)))
        st16(c, ring + 0x2C, 0);
    call(c, mod(c, stub::CpuSuspendIntr), state);
    st32(c, ring + 0x30, ld32(c, ring + 0x30) + 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    ret(c, b);
}
} // namespace fn_rwa_0DF50_RingFillerNext

// ===== 0E028_BufferRingInit (was 0E028_BufferRingInit.cpp) =====
// rwa 0xE028 BufferRingInit(Ring *ring, uint32_t slot, uint32_t bytes, uint32_t oddOffset, uint32_t n, Block *blocks):
// sets up a ring of n transfer blocks (0x38 bytes each) between one shared IOP buffer and SPU2 buffer slot `slot`.
// Slots below 7 play (IOP -> SPU2, buffer g_playBuffer, kept as big as the largest ring and cleared when it grows);
// slots 7 and up record (SPU2 -> IOP, buffer g_recordBuffer, not cleared). Odd blocks use the SPU2 address plus
// oddOffset. The ring's filler (+0x14) hands its blocks out with RingFillerNext. v0 is whatever the last call left.
#include "rwa.h"
namespace fn_rwa_0E028_BufferRingInit {
using namespace rwa;

static constexpr uint32_t MemAlloc = 0x5AFC, MemFree = 0x5B74, AtomicStore = 0x1A820;
static constexpr uint32_t RingFillerNext = 0xDF50, Nop_DF48 = 0xDF48;
static constexpr uint32_t PlayStarted = 0xE7A0, PlayDone = 0xE7D0, RecordStarted = 0xE89C, RecordDone = 0xE8CC;
static constexpr uint32_t g_playBytes = 0x1E6E0, g_recordBytes = 0x1E6E4;
static constexpr uint32_t g_playBuffer = 0x1E6E8, g_recordBuffer = 0x1E6EC;

IOP_DECOMP(rwa, 0xE028, BufferRingInit)
{
    const uint32_t ring = arg(c, 0), slot = arg(c, 1), bytes = arg(c, 2), oddOffset = arg(c, 3);
    const uint32_t n = arg(c, 4), blocks = arg(c, 5);
    frame(c, 0x28);
    st32(c, ring + 0x1C, mod(c, RingFillerNext));
    st32(c, ring + 0x20, ring);
    st32(c, ring + 8, 2);
    st32(c, ring + 0xC, mod(c, Nop_DF48));
    st32(c, ring + 4, 3);
    st8(c, ring, slot < 7 ? 1 : 0);
    st16(c, ring + 0x2A, 0);
    st16(c, ring + 0x2C, 0);
    st16(c, ring + 0x34, 0);
    call(c, mod(c, AtomicStore), ring + 0x30, 0);
    st32(c, ring + 0x38, 0);
    st32(c, ring + 0x40, 0);
    st32(c, ring + 0x3C, 0);
    const bool play = ld8(c, ring) == 1;
    const uint32_t buffer = mod(c, play ? g_playBuffer : g_recordBuffer);
    const uint32_t size = mod(c, play ? g_playBytes : g_recordBytes);
    if (ld32(c, buffer) == 0 || ld32(c, size) < bytes)
    {
        if (ld32(c, buffer) != 0)
            call(c, mod(c, MemFree), ld32(c, buffer));
        st32(c, buffer, call(c, mod(c, MemAlloc), bytes, 0x3080E));
        if (play)
            call(c, mod(c, stub::memset), ld32(c, buffer), 0, bytes);
        st32(c, size, bytes);
    }
    st16(c, ring + 0x28, n);
    st32(c, ring + 0x24, blocks);
    const uint32_t spu = slot >= 7 ? ((slot - 7) << 10) + 0x800 : slot >= 3 ? ((slot - 3) << 10) + 0x4000 : 0x4000;
    for (uint32_t i = 0; i < n; ++i)
    {
        const uint32_t b = ld32(c, ring + 0x24) + i * 0x38;
        st32(c, b, 2);
        const uint32_t odd = i & 1;
        const uint32_t offset = odd ? oddOffset : 0;
        if (ld8(c, ring) == 1)
        {
            st32(c, b + 0x24, mod(c, PlayStarted));
            st32(c, b + 0x30, mod(c, PlayDone));
            st32(c, b + dmaq::bIop, ld32(c, mod(c, g_playBuffer)));
            st32(c, b + dmaq::bSpu, spu + offset);
            st32(c, b + dmaq::bKind, 1);
        }
        else
        {
            st32(c, b + 0x24, mod(c, RecordStarted));
            st32(c, b + 0x30, mod(c, RecordDone));
            st32(c, b + dmaq::bIop, spu + offset);
            st32(c, b + dmaq::bSpu, ld32(c, mod(c, g_recordBuffer)));
            st32(c, b + dmaq::bKind, 2);
        }
        st32(c, b + dmaq::bStarted + event::kind, event::kCall);
        st32(c, b + dmaq::bDone + event::kind, event::kCall);
        st32(c, b + dmaq::bStarted + event::arg, ring);
        st32(c, b + dmaq::bDone + event::arg, ring);
        st32(c, b + dmaq::bBytes, bytes);
        st32(c, b + 0x1C, odd);
    }
}
} // namespace fn_rwa_0E028_BufferRingInit

// ===== 0E304_BufferRingStart (was 0E304_BufferRingStart.cpp) =====
// rwa 0xE304 int BufferRingStart(Ring *ring): adds the ring's filler to a channel (a play ring prefers channel 0, a
// record ring channel 1; the other one is taken when only it is free) and turns the ring on (+4 = 1). Returns 1, or
// 0 when FillerAdd fails.
#include "rwa.h"
namespace fn_rwa_0E304_BufferRingStart {
using namespace rwa;

static constexpr uint32_t ChannelIsFree = 0xD4DC, FillerAdd = 0xDDFC;

IOP_DECOMP(rwa, 0xE304, BufferRingStart)
{
    const uint32_t ring = arg(c, 0);
    frame(c, 0x20);
    uint32_t index = ld8(c, ring) == 0 ? 1 : 0;
    const uint32_t other = index == 0 ? 1 : 0;
    if (call(c, mod(c, ChannelIsFree), index) == 0 && call(c, mod(c, ChannelIsFree), other) != 0)
        index = other;
    if (call(c, mod(c, FillerAdd), index, ring + 0x14) != 0)
    {
        st32(c, ring + 4, 1);
        ret(c, 1);
    }
    else
        ret(c, 0);
}
} // namespace fn_rwa_0E304_BufferRingStart

// ===== 0E394_BlockDoneWakeup (was 0E394_BlockDoneWakeup.cpp) =====
// rwa 0xE394 BlockDoneWakeup(a0, Block *b, Waiter *w): a block's done callback that first moves on to the waiter's
// own next callback (+0x48, stored as the block's started callback +0x24 and called with the same arguments), then
// wakes the waiter's thread (+0x44). v0 is WakeupThread's result.
#include "rwa.h"
namespace fn_rwa_0E394_BlockDoneWakeup {
using namespace rwa;

IOP_DECOMP(rwa, 0xE394, BlockDoneWakeup)
{
    const uint32_t a0 = arg(c, 0), b = arg(c, 1), w = arg(c, 2);
    frame(c, 0x18);
    st32(c, b + 0x24, ld32(c, w + 0x48));
    c.v0 = ld32(c, b + 0x24); // jalr v0
    call(c, c.v0, a0, b, w);
    call(c, mod(c, stub::WakeupThread), ld32(c, w + 0x44));
}
} // namespace fn_rwa_0E394_BlockDoneWakeup

// ===== 0E3D8_BufferRingStop (was 0E3D8_BufferRingStop.cpp) =====
// rwa 0xE3D8 BufferRingStop(Ring *ring): stops a ring (+4 = 2), takes its filler off the channel, then cancels its
// handed-out blocks (count at +0x30) from the read position (+0x2A) on. A block already moving (DmaBlockCancel
// returns 4) gets BlockDoneWakeup as its done callback, the ring remembering the old one (+0x48) and this thread
// (+0x44), and the thread sleeps until the transfer ends. Then the ring is off (+4 = 3). v0 is whatever the last
// call left.
#include "rwa.h"
namespace fn_rwa_0E3D8_BufferRingStop {
using namespace rwa;

static constexpr uint32_t DmaBlockCancel = 0xC55C, FillerRemove = 0xDEAC, BlockDoneWakeup = 0xE394;

IOP_DECOMP(rwa, 0xE3D8, BufferRingStop)
{
    const uint32_t ring = arg(c, 0);
    const uint32_t state = frame(c, 0x30) + 0x2C;
    st32(c, ring + 4, 2);
    call(c, mod(c, FillerRemove), ring + 0x14);
    uint32_t pos = ld16(c, ring + 0x2A);
    for (uint32_t left = ld32(c, ring + 0x30); left != 0; --left)
    {
        const uint32_t b = ld32(c, ring + 0x24) + pos * 0x38;
        call(c, mod(c, stub::CpuSuspendIntr), state);
        const uint32_t r = call(c, mod(c, DmaBlockCancel), b);
        if (r == 4)
        {
            st32(c, ring + 0x48, ld32(c, b + 0x30));
            st32(c, b + 0x30, mod(c, BlockDoneWakeup));
            st32(c, ring + 0x44, call(c, mod(c, stub::GetThreadId)));
        }
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
        if (r == 4)
            call(c, mod(c, stub::SleepThread));
        ++pos;
        if (static_cast<int32_t>(pos) >= static_cast<int32_t>(ld16(c, ring + 0x28)))
            pos = 0;
    }
    st32(c, ring + 4, 3);
}
} // namespace fn_rwa_0E3D8_BufferRingStop

// ===== 0E508_SpuSlotClear (was 0E508_SpuSlotClear.cpp) =====
// rwa 0xE508 int SpuSlotClear(uint32_t slot): queues a 1 KB copy of the play buffer (kept zeroed) into SPU2 slot
// `slot` (3 and up), using that slot's own source (stream::g_slotSources + (slot - 3) * 0x48), at priority 1.
// Returns StreamAdd's 1.
#include "rwa.h"
namespace fn_rwa_0E508_SpuSlotClear {
using namespace rwa;

static constexpr uint32_t StreamAdd = 0xDBC8, g_slotSources = 0x218E8, g_playBuffer = 0x1E6E8;

IOP_DECOMP(rwa, 0xE508, SpuSlotClear)
{
    const uint32_t slot = arg(c, 0);
    const uint32_t src = mod(c, g_slotSources) + (slot - 3) * 0x48;
    for (uint32_t i = 0; i < 2; ++i)
        st32(c, src + stream::sRequests + i * 4, 0);
    st32(c, src + stream::sState, 1);
    st32(c, src + stream::sCut, 0);
    st32(c, src + 0xC, 1);
    st32(c, src + 0x10, ld32(c, mod(c, g_playBuffer)));
    st32(c, src + 0x14, slot >= 7 ? ((slot - 7) << 10) + 0x800 : slot >= 3 ? ((slot - 3) << 10) + 0x4000 : 0x4000);
    st32(c, src + stream::sBytes, 0x400);
    st32(c, src + stream::sStarted + event::kind, event::kNone);
    st32(c, src + stream::sDone + event::kind, event::kNone);
    ret(c, call(c, mod(c, StreamAdd), src, 1, src, arg(c, 3))); // tail call
}
} // namespace fn_rwa_0E508_SpuSlotClear

// ===== 0E5B8_BufferRingSubmit (was 0E5B8_BufferRingSubmit.cpp) =====
// rwa 0xE5B8 int BufferRingSubmit(Ring *ring, uint32_t buffer): while the ring is on (+4 is 1) and has a free block
// (queued +0x34 below count +0x28), points the next free block (after the read position +0x2A, wrapping) at buffer.
// Unless buffer is the shared play buffer, that block counts as queued (+0x34, and +0x38 for the total). Returns 1,
// or 0 when the ring is off, full, or the block is still moving (state 4).
#include "rwa.h"
namespace fn_rwa_0E5B8_BufferRingSubmit {
using namespace rwa;

static constexpr uint32_t g_playBuffer = 0x1E6E8;

IOP_DECOMP(rwa, 0xE5B8, BufferRingSubmit)
{
    const uint32_t ring = arg(c, 0), buffer = arg(c, 1);
    const uint32_t state = frame(c, 0x28) + 0x24;
    uint32_t done = 0;
    if (ld32(c, ring + 4) == 1)
    {
        call(c, mod(c, stub::CpuSuspendIntr), state);
        const uint32_t n = ld16(c, ring + 0x28), queued = ld16(c, ring + 0x34);
        if (static_cast<int32_t>(queued) < static_cast<int32_t>(n))
        {
            uint32_t i = ld16(c, ring + 0x2A) + queued;
            if (i >= n)
                i -= n;
            const uint32_t b = ld32(c, ring + 0x24) + i * 0x38;
            if (ld32(c, b) != 4)
            {
                st32(c, b + dmaq::bIop, buffer);
                if (buffer != ld32(c, mod(c, g_playBuffer)))
                {
                    st16(c, ring + 0x34, ld16(c, ring + 0x34) + 1);
                    st32(c, ring + 0x38, ld32(c, ring + 0x38) + 1);
                }
                done = 1;
            }
        }
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    }
    ret(c, done);
}
} // namespace fn_rwa_0E5B8_BufferRingSubmit

// ===== 0E6AC_BufferRingSubmitRecord (was 0E6AC_BufferRingSubmitRecord.cpp) =====
// rwa 0xE6AC int BufferRingSubmitRecord(Ring *ring, uint32_t buffer): while the ring is on (+4 is 1) and has a free block
// (queued +0x34 below count +0x28), makes the next free block record into buffer (BufferRingSubmit for a record
// ring: the block's SPU2-side field +0x14 is set). Quirk kept: like BufferRingSubmit it compares buffer with the
// play buffer, not the record buffer, so submitting the record buffer itself still counts as queued. Returns 1, or 0
// when the ring is off, full, or the block is still moving (state 4).
#include "rwa.h"
namespace fn_rwa_0E6AC_BufferRingSubmitRecord {
using namespace rwa;

static constexpr uint32_t g_playBuffer = 0x1E6E8;

IOP_DECOMP(rwa, 0xE6AC, BufferRingSubmitRecord)
{
    const uint32_t ring = arg(c, 0), buffer = arg(c, 1);
    const uint32_t state = frame(c, 0x28) + 0x24;
    uint32_t done = 0;
    if (ld32(c, ring + 4) == 1)
    {
        call(c, mod(c, stub::CpuSuspendIntr), state);
        const uint32_t n = ld16(c, ring + 0x28), queued = ld16(c, ring + 0x34);
        if (static_cast<int32_t>(queued) < static_cast<int32_t>(n))
        {
            uint32_t i = ld16(c, ring + 0x2A) + queued;
            if (i >= n)
                i -= n;
            const uint32_t b = ld32(c, ring + 0x24) + i * 0x38;
            if (ld32(c, b) != 4)
            {
                st32(c, b + dmaq::bSpu, buffer);
                if (buffer != ld32(c, mod(c, g_playBuffer)))
                {
                    st16(c, ring + 0x34, ld16(c, ring + 0x34) + 1);
                    st32(c, ring + 0x38, ld32(c, ring + 0x38) + 1);
                }
                done = 1;
            }
        }
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    }
    ret(c, done);
}
} // namespace fn_rwa_0E6AC_BufferRingSubmitRecord

// ===== 0E7A0_PlayBlockStarted (was 0E7A0_PlayBlockStarted.cpp) =====
// rwa 0xE7A0 PlayBlockStarted(a0, Block *b, Ring *ring): a play block's started callback. A block that still points
// at the shared (silent) play buffer counts as an underrun (+0x40). Leaf, v0 untouched.
#include "rwa.h"
namespace fn_rwa_0E7A0_PlayBlockStarted {
using namespace rwa;

static constexpr uint32_t g_playBuffer = 0x1E6E8;

IOP_DECOMP(rwa, 0xE7A0, PlayBlockStarted)
{
    const uint32_t b = arg(c, 1), ring = arg(c, 2);
    if (ld32(c, b + dmaq::bIop) == ld32(c, mod(c, g_playBuffer)))
        st32(c, ring + 0x40, ld32(c, ring + 0x40) + 1);
}
} // namespace fn_rwa_0E7A0_PlayBlockStarted

// ===== 0E7D0_PlayBlockDone (was 0E7D0_PlayBlockDone.cpp) =====
// rwa 0xE7D0 PlayBlockDone(a0, Block *b, Ring *ring): a play block's done callback. A block of the caller's own
// (not the shared play buffer) is no longer queued (+0x34 down); the block goes back to idle on the shared buffer,
// the ring's event (+8) fires (ring, b) unless its kind is 1, the read position moves on (wrapping) and the handed-out
// count (+0x30) goes down. v0 is CpuResumeIntr's.
#include "rwa.h"
namespace fn_rwa_0E7D0_PlayBlockDone {
using namespace rwa;

static constexpr uint32_t EventFire = 0xC894, g_playBuffer = 0x1E6E8;

IOP_DECOMP(rwa, 0xE7D0, PlayBlockDone)
{
    const uint32_t b = arg(c, 1), ring = arg(c, 2);
    const uint32_t state = frame(c, 0x20) + 0x1C;
    if (ld32(c, b + dmaq::bIop) != ld32(c, mod(c, g_playBuffer)))
        st16(c, ring + 0x34, ld16(c, ring + 0x34) - 1);
    st32(c, b, 1);
    st32(c, b + dmaq::bIop, ld32(c, mod(c, g_playBuffer)));
    if (ld32(c, ring + 8) != event::kNone)
        call(c, mod(c, EventFire), ring + 8, ring, b);
    st16(c, ring + 0x2A, ld16(c, ring + 0x2A) + 1);
    if (static_cast<int32_t>(ld16(c, ring + 0x2A)) >= static_cast<int32_t>(ld16(c, ring + 0x28)))
        st16(c, ring + 0x2A, 0);
    call(c, mod(c, stub::CpuSuspendIntr), state);
    st32(c, ring + 0x30, ld32(c, ring + 0x30) - 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
} // namespace fn_rwa_0E7D0_PlayBlockDone

// ===== 0E89C_RecordBlockStarted (was 0E89C_RecordBlockStarted.cpp) =====
// rwa 0xE89C RecordBlockStarted(a0, Block *b, Ring *ring): a record block's started callback. A block that still
// points at the shared record buffer counts as an overrun (+0x40). Leaf, v0 untouched.
#include "rwa.h"
namespace fn_rwa_0E89C_RecordBlockStarted {
using namespace rwa;

static constexpr uint32_t g_recordBuffer = 0x1E6EC;

IOP_DECOMP(rwa, 0xE89C, RecordBlockStarted)
{
    const uint32_t b = arg(c, 1), ring = arg(c, 2);
    if (ld32(c, b + dmaq::bSpu) == ld32(c, mod(c, g_recordBuffer)))
        st32(c, ring + 0x40, ld32(c, ring + 0x40) + 1);
}
} // namespace fn_rwa_0E89C_RecordBlockStarted

// ===== 0E8CC_RecordBlockDone (was 0E8CC_RecordBlockDone.cpp) =====
// rwa 0xE8CC RecordBlockDone(a0, Block *b, Ring *ring): a record block's done callback, like PlayBlockDone on the
// record buffer (field +0x14), except that the ring's event (+8) always fires (ring, b). v0 is CpuResumeIntr's.
#include "rwa.h"
namespace fn_rwa_0E8CC_RecordBlockDone {
using namespace rwa;

static constexpr uint32_t EventFire = 0xC894, g_recordBuffer = 0x1E6EC;

IOP_DECOMP(rwa, 0xE8CC, RecordBlockDone)
{
    const uint32_t b = arg(c, 1), ring = arg(c, 2);
    const uint32_t state = frame(c, 0x20) + 0x1C;
    if (ld32(c, b + dmaq::bSpu) != ld32(c, mod(c, g_recordBuffer)))
        st16(c, ring + 0x34, ld16(c, ring + 0x34) - 1);
    st32(c, b, 1);
    st32(c, b + dmaq::bSpu, ld32(c, mod(c, g_recordBuffer)));
    call(c, mod(c, EventFire), ring + 8, ring, b);
    st16(c, ring + 0x2A, ld16(c, ring + 0x2A) + 1);
    if (static_cast<int32_t>(ld16(c, ring + 0x2A)) >= static_cast<int32_t>(ld16(c, ring + 0x28)))
        st16(c, ring + 0x2A, 0);
    call(c, mod(c, stub::CpuSuspendIntr), state);
    st32(c, ring + 0x30, ld32(c, ring + 0x30) - 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
} // namespace fn_rwa_0E8CC_RecordBlockDone

// ===== 0E984_CoreWaitWake (was 0E984_CoreWaitWake.cpp) =====
// rwa 0xE984 int CoreWaitWake(uint32_t result, int core): an interrupt-side callback: stores result in the core's
// wait slot (g_coreWaits + core * 32) and wakes the thread waiting there (+0xC). Returns 1.
#include "rwa.h"
namespace fn_rwa_0E984_CoreWaitWake {
using namespace rwa;

static constexpr uint32_t g_coreWaits = 0x21A38;

IOP_DECOMP(rwa, 0xE984, CoreWaitWake)
{
    const uint32_t result = arg(c, 0), core = arg(c, 1);
    frame(c, 0x18);
    const uint32_t w = mod(c, g_coreWaits) + core * 32;
    st32(c, w, result);
    call(c, mod(c, stub::iWakeupThread), ld32(c, w + 0xC));
    ret(c, 1);
}
} // namespace fn_rwa_0E984_CoreWaitWake

// ===== 0E9C8_DmaCoreOpen (was 0E9C8_DmaCoreOpen.cpp) =====
// rwa 0xE9C8 int DmaCoreOpen(int core): sets up the core's transfer queue (g_coreQueues + core * 32, block-done
// callback DmaQueueBlockDone, 9) and, when that works, marks the core open and puts rwa's transfer interrupt handler
// in. Returns 1, or 0 when the queue could not be set up.
#include "rwa.h"
namespace fn_rwa_0E9C8_DmaCoreOpen {
using namespace rwa;

static constexpr uint32_t DmaQueueBlockDone = 0xC710, DmaCoreHookHandler = 0xEAB8, QueueSetup = 0xF598;
static constexpr uint32_t g_coreQueues = 0x21A2C, g_dmaCoreOpen = 0x21A14;

IOP_DECOMP(rwa, 0xE9C8, DmaCoreOpen)
{
    const uint32_t core = arg(c, 0);
    frame(c, 0x18);
    if (call(c, mod(c, QueueSetup), mod(c, g_coreQueues) + core * 32, mod(c, DmaQueueBlockDone), 9) == 0)
        return ret(c, 0);
    st32(c, mod(c, g_dmaCoreOpen) + core * 4, 1);
    call(c, mod(c, DmaCoreHookHandler), core, 1);
    ret(c, 1);
}
} // namespace fn_rwa_0E9C8_DmaCoreOpen

// ===== 0EA3C_DmaCoreRestoreHandler (was 0EA3C_DmaCoreRestoreHandler.cpp) =====
// rwa 0xEA3C DmaCoreRestoreHandler(int core): puts back the transfer interrupt handler and argument that were in
// place before DmaCoreHookHandler, and marks the core's handler as not ours (g_coreHandlerFree = 1). v0 is
// CpuResumeIntr's.
#include "rwa.h"
namespace fn_rwa_0EA3C_DmaCoreRestoreHandler {
using namespace rwa;

static constexpr uint32_t g_savedHandler = 0x21A6C, g_savedArgument = 0x21A74, g_coreHandlerFree = 0x1E6F4;

IOP_DECOMP(rwa, 0xEA3C, DmaCoreRestoreHandler)
{
    const uint32_t core = arg(c, 0);
    const uint32_t state = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::sceSdSetTransIntrHandler), core, ld32(c, mod(c, g_savedHandler) + core * 4),
         ld32(c, mod(c, g_savedArgument) + core * 4));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    st32(c, mod(c, g_coreHandlerFree) + core * 4, 1);
}
} // namespace fn_rwa_0EA3C_DmaCoreRestoreHandler

// ===== 0EAB8_DmaCoreHookHandler (was 0EAB8_DmaCoreHookHandler.cpp) =====
// rwa 0xEAB8 DmaCoreHookHandler(int core): saves the core's current transfer interrupt handler and argument and puts
// CoreWaitWake in (argument: the core). v0 is CpuResumeIntr's.
#include "rwa.h"
namespace fn_rwa_0EAB8_DmaCoreHookHandler {
using namespace rwa;

static constexpr uint32_t CoreWaitWake = 0xE984;
static constexpr uint32_t g_savedHandler = 0x21A6C, g_savedArgument = 0x21A74, g_coreHandlerFree = 0x1E6F4;

IOP_DECOMP(rwa, 0xEAB8, DmaCoreHookHandler)
{
    const uint32_t core = arg(c, 0);
    const uint32_t state = frame(c, 0x28) + 0x24;
    st32(c, mod(c, g_savedArgument) + core * 4, call(c, mod(c, stub::sceSdGetTransIntrHandlerArgument), core));
    call(c, mod(c, stub::CpuSuspendIntr), state);
    st32(c, mod(c, g_savedHandler) + core * 4,
         call(c, mod(c, stub::sceSdSetTransIntrHandler), core, mod(c, CoreWaitWake), core));
    st32(c, mod(c, g_coreHandlerFree) + core * 4, 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
} // namespace fn_rwa_0EAB8_DmaCoreHookHandler

// ===== 0EB40_DmaCoreClose (was 0EB40_DmaCoreClose.cpp) =====
// rwa 0xEB40 DmaCoreClose(int core): puts the saved transfer interrupt handler back (as DmaCoreRestoreHandler),
// tears down the core's transfer queue and marks the core closed. v0 is the queue teardown's.
#include "rwa.h"
namespace fn_rwa_0EB40_DmaCoreClose {
using namespace rwa;

static constexpr uint32_t QueueTeardown = 0xF6A8;
static constexpr uint32_t g_coreQueues = 0x21A2C, g_dmaCoreOpen = 0x21A14;
static constexpr uint32_t g_savedHandler = 0x21A6C, g_savedArgument = 0x21A74, g_coreHandlerFree = 0x1E6F4;

IOP_DECOMP(rwa, 0xEB40, DmaCoreClose)
{
    const uint32_t core = arg(c, 0);
    const uint32_t state = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::sceSdSetTransIntrHandler), core, ld32(c, mod(c, g_savedHandler) + core * 4),
         ld32(c, mod(c, g_savedArgument) + core * 4));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    st32(c, mod(c, g_coreHandlerFree) + core * 4, 1);
    call(c, mod(c, QueueTeardown), mod(c, g_coreQueues) + core * 32);
    st32(c, mod(c, g_dmaCoreOpen) + core * 4, 0);
}
} // namespace fn_rwa_0EB40_DmaCoreClose

// ===== 0EBE0_Spu2Irq (was 0EBE0_Spu2Irq.cpp) =====
// rwa 0xEBE0 int Spu2Irq(uint32_t cores, void *arg): rwa's SPU2 interrupt handler. Passes the interrupt on
// (0x1737C), remembers which cores fired and the argument, counts core 1 interrupts, and wakes the thread that waits
// for them. Returns 1.
#include "rwa.h"
namespace fn_rwa_0EBE0_Spu2Irq {
using namespace rwa;

static constexpr uint32_t IrqForward = 0x1737C, g_irqCount1 = 0x21A08, g_irqCores = 0x21A88, g_irqArg = 0x21A8C;
static constexpr uint32_t g_irqThread = 0x21A94;

IOP_DECOMP(rwa, 0xEBE0, Spu2Irq)
{
    const uint32_t cores = arg(c, 0), a = arg(c, 1);
    frame(c, 0x20);
    call(c, mod(c, IrqForward), cores, a, arg(c, 2), arg(c, 3));
    st32(c, mod(c, g_irqArg), a);
    st32(c, mod(c, g_irqCores), cores);
    if (cores & 2)
        st32(c, mod(c, g_irqCount1), ld32(c, mod(c, g_irqCount1)) + 1);
    call(c, mod(c, stub::iWakeupThread), ld32(c, mod(c, g_irqThread)));
    ret(c, 1);
}
} // namespace fn_rwa_0EBE0_Spu2Irq

// ===== 0EC54_IrqQueueOpen (was 0EC54_IrqQueueOpen.cpp) =====
// rwa 0xEC54 int IrqQueueOpen(): sets up the SPU2 interrupt queue (g_irqQueue, callback IrqQueueBlockDone 0xEEFC,
// 9) and, when that works, marks it open and puts rwa's SPU2 interrupt handler in. Returns 1, or 0 on failure.
#include "rwa.h"
namespace fn_rwa_0EC54_IrqQueueOpen {
using namespace rwa;

static constexpr uint32_t QueueSetup = 0xF598, IrqQueueBlockDone = 0xEEFC, Spu2IrqHook = 0xED64;
static constexpr uint32_t g_irqQueue = 0x21A7C, g_irqQueueOpen = 0x21A10;

IOP_DECOMP(rwa, 0xEC54, IrqQueueOpen)
{
    frame(c, 0x18);
    if (call(c, mod(c, QueueSetup), mod(c, g_irqQueue), mod(c, IrqQueueBlockDone), 9) == 0)
        return ret(c, 0);
    st32(c, mod(c, g_irqQueueOpen), 1);
    call(c, mod(c, Spu2IrqHook));
    ret(c, 1);
}
} // namespace fn_rwa_0EC54_IrqQueueOpen

// ===== 0ECA8_Spu2IrqRestore (was 0ECA8_Spu2IrqRestore.cpp) =====
// rwa 0xECA8 Spu2IrqRestore(): puts back the SPU2 interrupt handler that was in place before Spu2IrqHook. For both
// cores it saves the IRQ enable attribute and IRQ address (so Spu2IrqHook can set them again), then turns both cores'
// IRQ off and marks the handler as not ours (g_irqHandlerFree = 1). v0 is CpuResumeIntr's.
#include "rwa.h"
namespace fn_rwa_0ECA8_Spu2IrqRestore {
using namespace rwa;

static constexpr uint32_t g_savedIrqHandler = 0x21A9C, g_savedIrqArgument = 0x21AA0;
static constexpr uint32_t g_savedIrqAddr = 0x21A20, g_savedIrqEnable = 0x21A28, g_irqHandlerFree = 0x1E6F0;

IOP_DECOMP(rwa, 0xECA8, Spu2IrqRestore)
{
    const uint32_t state = frame(c, 0x20) + 0x1C;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::sceSdSetSpu2IntrHandler), ld32(c, mod(c, g_savedIrqHandler)),
         ld32(c, mod(c, g_savedIrqArgument)));
    for (uint32_t core = 0; core < 2; ++core)
    {
        st16(c, mod(c, g_savedIrqEnable) + core * 2, call(c, mod(c, stub::sceSdGetCoreAttr), (core | 4) & 0xFFFF));
        st32(c, mod(c, g_savedIrqAddr) + core * 4, call(c, mod(c, stub::sceSdGetAddr), (core | 0x1F00) & 0xFFFF));
    }
    call(c, mod(c, stub::sceSdSetCoreAttr), 4, 0); // core 0 IRQ off
    call(c, mod(c, stub::sceSdSetCoreAttr), 5, 0); // core 1 IRQ off
    st32(c, mod(c, g_irqHandlerFree), 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
} // namespace fn_rwa_0ECA8_Spu2IrqRestore

// ===== 0ED64_Spu2IrqHook (was 0ED64_Spu2IrqHook.cpp) =====
// rwa 0xED64 Spu2IrqHook(): saves the current SPU2 interrupt handler and argument and puts Spu2Irq in (argument
// g_irqInfo 0x21AA4). For both cores the IRQ is turned off, its address set back to the saved one and its enable
// attribute restored. Marks the handler as ours (g_irqHandlerFree = 0). v0 is CpuResumeIntr's.
#include "rwa.h"
namespace fn_rwa_0ED64_Spu2IrqHook {
using namespace rwa;

static constexpr uint32_t Spu2Irq = 0xEBE0, g_irqInfo = 0x21AA4;
static constexpr uint32_t g_savedIrqHandler = 0x21A9C, g_savedIrqArgument = 0x21AA0;
static constexpr uint32_t g_savedIrqAddr = 0x21A20, g_savedIrqEnable = 0x21A28, g_irqHandlerFree = 0x1E6F0;

IOP_DECOMP(rwa, 0xED64, Spu2IrqHook)
{
    const uint32_t state = frame(c, 0x28) + 0x24;
    st32(c, mod(c, g_savedIrqArgument), call(c, mod(c, stub::sceSdGetSpu2IntrHandlerArgument)));
    call(c, mod(c, stub::CpuSuspendIntr), state);
    st32(c, mod(c, g_savedIrqHandler),
         call(c, mod(c, stub::sceSdSetSpu2IntrHandler), mod(c, Spu2Irq), mod(c, g_irqInfo)));
    for (uint32_t core = 0; core < 2; ++core)
    {
        call(c, mod(c, stub::sceSdSetCoreAttr), (core | 4) & 0xFFFF, 0);
        call(c, mod(c, stub::sceSdSetAddr), (core | 0x1F00) & 0xFFFF, ld32(c, mod(c, g_savedIrqAddr) + core * 4));
        call(c, mod(c, stub::sceSdSetCoreAttr), (core | 4) & 0xFFFF, ld16(c, mod(c, g_savedIrqEnable) + core * 2));
    }
    st32(c, mod(c, g_irqHandlerFree), 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
} // namespace fn_rwa_0ED64_Spu2IrqHook

// ===== 0EE2C_IrqQueueClose (was 0EE2C_IrqQueueClose.cpp) =====
// rwa 0xEE2C IrqQueueClose(): puts back the SPU2 interrupt handler that was in place before Spu2IrqHook. For both
// cores it saves the IRQ enable attribute and IRQ address (so Spu2IrqHook can set them again), then turns both cores'
// IRQ off and marks the handler as not ours (g_irqHandlerFree = 1): Spu2IrqRestore. Then tears down the SPU2
// interrupt queue and marks it closed. v0 is the queue teardown's.
#include "rwa.h"
namespace fn_rwa_0EE2C_IrqQueueClose {
using namespace rwa;

static constexpr uint32_t QueueTeardown = 0xF6A8, g_irqQueue = 0x21A7C, g_irqQueueOpen = 0x21A10;
static constexpr uint32_t g_savedIrqHandler = 0x21A9C, g_savedIrqArgument = 0x21AA0;
static constexpr uint32_t g_savedIrqAddr = 0x21A20, g_savedIrqEnable = 0x21A28, g_irqHandlerFree = 0x1E6F0;

IOP_DECOMP(rwa, 0xEE2C, IrqQueueClose)
{
    const uint32_t state = frame(c, 0x20) + 0x1C;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::sceSdSetSpu2IntrHandler), ld32(c, mod(c, g_savedIrqHandler)),
         ld32(c, mod(c, g_savedIrqArgument)));
    for (uint32_t core = 0; core < 2; ++core)
    {
        st16(c, mod(c, g_savedIrqEnable) + core * 2, call(c, mod(c, stub::sceSdGetCoreAttr), (core | 4) & 0xFFFF));
        st32(c, mod(c, g_savedIrqAddr) + core * 4, call(c, mod(c, stub::sceSdGetAddr), (core | 0x1F00) & 0xFFFF));
    }
    call(c, mod(c, stub::sceSdSetCoreAttr), 4, 0); // core 0 IRQ off
    call(c, mod(c, stub::sceSdSetCoreAttr), 5, 0); // core 1 IRQ off
    st32(c, mod(c, g_irqHandlerFree), 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    call(c, mod(c, QueueTeardown), mod(c, g_irqQueue));
    st32(c, mod(c, g_irqQueueOpen), 0);
}
} // namespace fn_rwa_0EE2C_IrqQueueClose

// ===== 0EEFC_IrqDispatch (was 0EEFC_IrqDispatch.cpp) =====
// rwa 0xEEFC int IrqDispatch(uint32_t cores, IrqInfo *info): calls each fired core's handler from info (core 0:
// fn +0, arg +4; core 1: fn +8, arg +0xC) as fn(core, arg). Returns 1.
#include "rwa.h"
namespace fn_rwa_0EEFC_IrqDispatch {
using namespace rwa;

IOP_DECOMP(rwa, 0xEEFC, IrqDispatch)
{
    const uint32_t cores = arg(c, 0), info = arg(c, 1);
    frame(c, 0x20);
    for (uint32_t core = 0; core < 2; ++core)
        if (cores & (1u << core))
        {
            c.v0 = ld32(c, info + core * 8); // jalr v0
            call(c, c.v0, core, ld32(c, info + core * 8 + 4), arg(c, 2), arg(c, 3));
        }
    ret(c, 1);
}
} // namespace fn_rwa_0EEFC_IrqDispatch
