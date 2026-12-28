// IOP module rwa, part 5 of 7 (75 functions), in offset order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0EF68_IrqWatchStart
//   0F050_IrqWatchStop
//   0F0C0_IrqWatchHandler
//   0F2E8_WatcherRemove
//   0F33C_WatcherAdd
//   0F4C4_WatchThread
//   0F570_WatchPause
//   0F584_WatchResume
//   0F598_WatchJobStart
//   0F6A8_WatchJobStop
//   0F71C_CopyJobDone
//   0F7B0_CopyJobsInit
//   0F8C8_CopyJobSetCallback
//   0F904_CopyJobStart
//   0FAD0_CopyJobWait
//   0FB68_CopyJobDoneQuiet
//   0FBA8_CopyJobCancel
//   0FE74_RingSetAdvance
//   0FFD4_RingSetStart
//   10328_RwaRpcOpen
//   105C4_RwaRpcStop
//   1067C_RwaRpcClose
//   10768_RpcCommand
//   10CAC_RpcCmdHandler
//   10D50_RpcCopyDone
//   10D9C_RpcServerThread
//   10EA0_EeRequest
//   111E8_IopToEe
//   112E8_SpuRead
//   11334_SampleStreamStart
//   114BC_SampleStreamStop
//   11540_SampleBlockRelease
//   115EC_SampleStreamDone
//   1160C_SampleStreamTick
//   11764_SampleStreamHeld
//   11770_SampleVoicesCheck
//   118D0_VoicesEndedClear
//   118E4_VoicesEndedGet
//   11920_SampleLoopPosition
//   11A10_SampleQueueNext
//   11B08_LoopAddrsApply
//   11B94_PitchesApply
//   11C00_SampleStartAddrsSet
//   11CAC_SampleVoicesKeyOn
//   11D14_SampleVoicesKeyOff
//   11D4C_SamplePitchZero
//   11D54_SamplePitchRestore
//   11D64_SampleVoicesSilent
//   11E00_SamplePitchSet
//   11E94_SpuSwitchSetBit
//   11F08_SampleVolumesSet
//   11FB8_SampleClassCreate
//   1208C_SampleClassSetup
//   12370_SampleInit
//   12978_SampleDestroy
//   12A70_SampleSuspend
//   12DFC_SampleDefaults
//   12E64_SampleSetRate
//   12EA8_SampleVoiceParam
//   1312C_SampleStop
//   1321C_SampleCmdSetRate
//   13274_SampleCmdGetRate
//   13284_SampleCmdVoiceParam
//   132B0_SampleCmdGetPosition
//   13308_SampleCmdRequest
//   13318_SampleCmdStop
//   13344_StreamClassCreate
//   13418_StreamClassSetup
//   136F8_StreamPlayerInit
//   138AC_StreamPlayerDestroy
//   13910_StreamPlayerStarted
//   139D4_StreamPlayerSuspend
//   13BD0_StreamPlayerDefaults
//   13CB4_StreamPlayerBlockDone
//   13D28_StreamPlayerNextBlock

// ===== 0EF68_IrqWatchStart (was 0EF68_IrqWatchStart.cpp) =====
// rwa 0xEF68 IrqWatchStart(int core, Point *points, int count): makes the core's SPU2 IRQ walk a list of `count`
// addresses (12 bytes each, address first). The core's watch (g_irqWatches + core * 16: an empty list, position +0xA,
// count +0xB, points +0xC) becomes the argument of its handler IrqWatchHandler in g_irqInfo, the IRQ address is set to
// the first point and the core's IRQ turned on; the core counts as watching (g_irqWatching = 1). v0 is
// CpuResumeIntr's.
#include "rwa.h"
namespace fn_rwa_0EF68_IrqWatchStart {
using namespace rwa;

static constexpr uint32_t IrqWatchHandler = 0xF0C0;
static constexpr uint32_t g_irqInfo = 0x21AA4, g_irqWatches = 0x21AB4, g_irqWatching = 0x21AD4;

IOP_DECOMP(rwa, 0xEF68, IrqWatchStart)
{
    const uint32_t core = arg(c, 0), points = arg(c, 1), count = arg(c, 2);
    const uint32_t state = frame(c, 0x28) + 0x24;
    const uint32_t w = mod(c, g_irqWatches) + core * 16, info = mod(c, g_irqInfo) + core * 8;
    st32(c, w, w);
    st32(c, w + 4, w);
    const uint32_t fn = mod(c, IrqWatchHandler);
    if (fn == 0) // never: the handler's address is not 0
    {
        st32(c, info, 0);
        st32(c, info + 4, 0);
    }
    else
    {
        st32(c, info, fn);
        st32(c, info + 4, w);
    }
    st16(c, w + 8, 0);
    st32(c, w + 0xC, points);
    st8(c, w + 0xB, count);
    st8(c, w + 0xA, 0);
    call(c, mod(c, stub::CpuSuspendIntr), state);
    const int32_t pos = static_cast<int8_t>(ld8(c, w + 0xA));
    call(c, mod(c, stub::sceSdSetAddr), (core | 0x1F00) & 0xFFFF, ld32(c, ld32(c, w + 0xC) + pos * 12));
    call(c, mod(c, stub::sceSdSetCoreAttr), (core | 4) & 0xFFFF, 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    st32(c, mod(c, g_irqWatching) + core * 4, 1);
}
} // namespace fn_rwa_0EF68_IrqWatchStart

// ===== 0F050_IrqWatchStop (was 0F050_IrqWatchStop.cpp) =====
// rwa 0xF050 IrqWatchStop(int core): turns the core's SPU2 IRQ off, clears its handler in g_irqInfo and marks it not
// watching. v0 is CpuResumeIntr's.
#include "rwa.h"
namespace fn_rwa_0F050_IrqWatchStop {
using namespace rwa;

static constexpr uint32_t g_irqInfo = 0x21AA4, g_irqWatching = 0x21AD4;

IOP_DECOMP(rwa, 0xF050, IrqWatchStop)
{
    const uint32_t core = arg(c, 0);
    const uint32_t state = frame(c, 0x20) + 0x1C;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::sceSdSetCoreAttr), (core | 4) & 0xFFFF, 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    st32(c, mod(c, g_irqInfo) + core * 8, 0);
    st32(c, mod(c, g_irqInfo) + core * 8 + 4, 0);
    st32(c, mod(c, g_irqWatching) + core * 4, 0);
}
} // namespace fn_rwa_0F050_IrqWatchStop

// ===== 0F0C0_IrqWatchHandler (was 0F0C0_IrqWatchHandler.cpp) =====
// rwa 0xF0C0 IrqWatchHandler(int core, Watch *w): the SPU2 IRQ handler for a core's watch (IrqWatchStart). The IRQ
// hit the current point (w->points + w->pos * 12: address, period, flags). For core 1 it first checks that no IRQ was
// dropped (the handler's own count against Spu2Irq's; a mismatch prints a warning). Then the watchers on w's list:
// leading ones of kind 0x100 get their event (+0xC) fired once per flag bit of the point (bit 0 as 0, bit 1 as 1).
// When the point has a period, a running bit (w+8) halves each time (back to 0x80 after reaching 0) and the following
// watchers whose kind has that bit get their event fired (core, pos), up to the first one without it. Then the next point (wrapping at the count) is
// set as the IRQ address and the core's IRQ re-armed. v0 is CpuResumeIntr's.
#include "rwa.h"
namespace fn_rwa_0F0C0_IrqWatchHandler {
using namespace rwa;

static constexpr uint32_t EventFire = 0xC894;
static constexpr uint32_t g_irqCount1 = 0x21A08, g_irqSeen1 = 0x21A0C, s_droppedIrq = 0x1E6FC;
static constexpr uint32_t g_irqWatchPoints = 0x21AC0; // g_irqWatches + 0xC: each core's points

IOP_DECOMP(rwa, 0xF0C0, IrqWatchHandler)
{
    const uint32_t core = arg(c, 0), w = arg(c, 1);
    const uint32_t state = frame(c, 0x28) + 0x24;
    uint32_t node = ld32(c, w);
    auto pos = [&] { return static_cast<int32_t>(static_cast<int8_t>(ld8(c, w + 0xA))); };
    auto point = [&] { return ld32(c, w + 0xC) + pos() * 12; };
    if (core == 1)
    {
        const uint32_t count = ld32(c, mod(c, g_irqCount1));
        const uint32_t seen = ld32(c, mod(c, g_irqSeen1)) + 1;
        st32(c, mod(c, g_irqSeen1), seen);
        if (count != seen)
            // "WARNING: Dropped access IRQ, access IRQ %d, clock access IRQ %d"
            call(c, mod(c, stub::Kprintf), mod(c, s_droppedIrq), count, seen);
    }
    for (; node != w; node = ld32(c, node))
    {
        if (ld32(c, node + 8) != 0x100)
            break;
        if (ld32(c, point() + 8) & 1)
            call(c, mod(c, EventFire), node + 0xC, 0, pos());
        if (ld32(c, point() + 8) & 2)
            call(c, mod(c, EventFire), node + 0xC, 1, pos());
    }
    if (ld32(c, point() + 4) != 0)
    {
        st16(c, w + 8, ld16(c, w + 8) >> 1);
        if (ld16(c, w + 8) == 0)
            st16(c, w + 8, 0x80);
        for (; node != w; node = ld32(c, node))
        {
            if ((ld16(c, w + 8) & ld32(c, node + 8)) == 0)
                break;
            call(c, mod(c, EventFire), node + 0xC, core, pos());
        }
    }
    st8(c, w + 0xA, pos() + 1);
    if (pos() == static_cast<int8_t>(ld8(c, w + 0xB)))
        st8(c, w + 0xA, 0);
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::sceSdSetAddr), (core | 0x1F00) & 0xFFFF,
         ld32(c, ld32(c, mod(c, g_irqWatchPoints) + core * 16) + pos() * 12));
    call(c, mod(c, stub::sceSdSetCoreAttr), (core | 4) & 0xFFFF, 0);
    call(c, mod(c, stub::sceSdSetCoreAttr), (core | 4) & 0xFFFF, 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
} // namespace fn_rwa_0F0C0_IrqWatchHandler

// ===== 0F2E8_WatcherRemove (was 0F2E8_WatcherRemove.cpp) =====
// rwa 0xF2E8 WatcherRemove(Watcher *node): unlinks a watcher from its core's watch list. v0 is CpuResumeIntr's.
#include "rwa.h"
namespace fn_rwa_0F2E8_WatcherRemove {
using namespace rwa;

IOP_DECOMP(rwa, 0xF2E8, WatcherRemove)
{
    const uint32_t node = arg(c, 0);
    const uint32_t state = frame(c, 0x20) + 0x1C;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    st32(c, ld32(c, node + 4), ld32(c, node));
    st32(c, ld32(c, node) + 4, ld32(c, node + 4));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
} // namespace fn_rwa_0F2E8_WatcherRemove

// ===== 0F33C_WatcherAdd (was 0F33C_WatcherAdd.cpp) =====
// rwa 0xF33C WatcherAdd(int core, Watcher *n): adds a watcher to the core's watch list (g_irqWatches + core * 16),
// kept in falling order of kind (+8): n goes in before the first watcher whose kind is lower. Quirk kept: with two or
// more watchers the search stops on coming back to the first watcher instead of the list head, so it walks through
// the head too (reading the watch's own +8 word as a kind) and, when nothing is lower, n goes in before the first
// watcher. v0 is CpuResumeIntr's.
#include "rwa.h"
namespace fn_rwa_0F33C_WatcherAdd {
using namespace rwa;

static constexpr uint32_t g_irqWatches = 0x21AB4;

IOP_DECOMP(rwa, 0xF33C, WatcherAdd)
{
    const uint32_t core = arg(c, 0), n = arg(c, 1);
    const uint32_t state = frame(c, 0x28) + 0x24;
    const uint32_t head = mod(c, g_irqWatches) + core * 16;
    const uint32_t first = ld32(c, head);
    auto insertAfter = [&](uint32_t at) {
        call(c, mod(c, stub::CpuSuspendIntr), state);
        st32(c, n, ld32(c, at));
        st32(c, n + 4, at);
        st32(c, ld32(c, at) + 4, n);
        st32(c, at, n);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    };
    if (first == head)
        return insertAfter(head);
    if (ld32(c, first) == head) // one watcher
    {
        if (ld32(c, first + 8) < ld32(c, n + 8))
            insertAfter(head);
        else
            insertAfter(first);
        return;
    }
    uint32_t at = first;
    do
    {
        if (ld32(c, at + 8) < ld32(c, n + 8))
            break;
        at = ld32(c, at);
    } while (at != first);
    call(c, mod(c, stub::CpuSuspendIntr), state); // insert before at
    st32(c, n + 4, ld32(c, at + 4));
    st32(c, n, at);
    st32(c, ld32(c, at + 4), n);
    st32(c, at + 4, n);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
} // namespace fn_rwa_0F33C_WatcherAdd

// ===== 0F4C4_WatchThread (was 0F4C4_WatchThread.cpp) =====
// rwa 0xF4C4 int WatchThread(WatchJob *job): a thread body. Each round it sleeps until woken, reads the job's two
// arguments (+0xC, +0x10) under the interrupt lock, waits for bit 0 of g_watchFlag, and while the job runs (+0x1C)
// calls its function (+0x14) with them. When the job stops it wakes the thread named by +0xC and returns 0.
#include "rwa.h"
namespace fn_rwa_0F4C4_WatchThread {
using namespace rwa;

static constexpr uint32_t g_watchFlag = 0x1E740;

IOP_DECOMP(rwa, 0xF4C4, WatchThread)
{
    const uint32_t job = arg(c, 0);
    const uint32_t state = frame(c, 0x28) + 0x24;
    do
    {
        call(c, mod(c, stub::SleepThread));
        call(c, mod(c, stub::CpuSuspendIntr), state);
        const uint32_t a = ld32(c, job + 0xC), b = ld32(c, job + 0x10);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
        call(c, mod(c, stub::WaitEventFlag), ld32(c, mod(c, g_watchFlag)), 1, 0, 0);
        if (ld32(c, job + 0x1C) != 0)
        {
            c.v0 = ld32(c, job + 0x14); // jalr v0
            call(c, c.v0, a, b, 0, 0);
        }
    } while (ld32(c, job + 0x1C) != 0);
    call(c, mod(c, stub::WakeupThread), ld32(c, job + 0xC));
    ret(c, 0);
}
} // namespace fn_rwa_0F4C4_WatchThread

// ===== 0F570_WatchPause (was 0F570_WatchPause.cpp) =====
// rwa 0xF570 WatchPause(): clears bit 0 of g_watchFlag, so WatchThread waits (a tail call: ClearEventFlag's result).
#include "rwa.h"
namespace fn_rwa_0F570_WatchPause {
using namespace rwa;

static constexpr uint32_t g_watchFlag = 0x1E740;

IOP_DECOMP(rwa, 0xF570, WatchPause)
{
    ret(c, call(c, mod(c, stub::ClearEventFlag), ld32(c, mod(c, g_watchFlag)), 1, arg(c, 2), arg(c, 3)));
}
} // namespace fn_rwa_0F570_WatchPause

// ===== 0F584_WatchResume (was 0F584_WatchResume.cpp) =====
// rwa 0xF584 WatchResume(): sets bit 0 of g_watchFlag, letting WatchThread run (a tail call: SetEventFlag's result).
#include "rwa.h"
namespace fn_rwa_0F584_WatchResume {
using namespace rwa;

static constexpr uint32_t g_watchFlag = 0x1E740;

IOP_DECOMP(rwa, 0xF584, WatchResume)
{
    ret(c, call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_watchFlag)), 1, arg(c, 2), arg(c, 3)));
}
} // namespace fn_rwa_0F584_WatchResume

// ===== 0F598_WatchJobStart (was 0F598_WatchJobStart.cpp) =====
// rwa 0xF598 int WatchJobStart(WatchJob *job, fn, priority): starts a WatchThread (stack 0x4000) that calls fn each
// time it is woken while g_watchFlag allows. The first job creates g_watchFlag (attr 2, bits 1); a count of users
// (g_watchUsers) keeps it. Returns 1, or 0 when the thread could not be created or started or the flag could not be
// made (the user is taken back off, the flag deleted when it was the last one, and the thread terminated).
#include "rwa.h"
namespace fn_rwa_0F598_WatchJobStart {
using namespace rwa;

static constexpr uint32_t ThreadCreate = 0x1A96C, ThreadStart = 0x1A9DC, ThreadTerminate = 0x1AA1C;
static constexpr uint32_t WatchThread = 0xF4C4, g_watchUsers = 0x21A1C, g_watchFlag = 0x1E740;

IOP_DECOMP(rwa, 0xF598, WatchJobStart)
{
    const uint32_t job = arg(c, 0), fn = arg(c, 1), priority = arg(c, 2);
    const uint32_t f = frame(c, 0x28);
    st32(c, job + 0x14, fn);
    st32(c, job + 0xC, 0);
    st32(c, job + 0x10, 0);
    st32(c, job + 0x1C, 1);
    if (call(c, mod(c, ThreadCreate), job, mod(c, WatchThread), priority, 0x4000) == 0)
        return ret(c, 0);
    st32(c, job + 0x18, ld32(c, job));
    if (ld32(c, mod(c, g_watchUsers)) == 0)
    {
        const uint32_t e = f + 0x1C; // iop_event_t
        st32(c, e, 2);
        st32(c, e + 8, 1);
        st32(c, e + 4, 0xD3A00000);
        st32(c, mod(c, g_watchFlag), call(c, mod(c, stub::CreateEventFlag), e));
    }
    st32(c, mod(c, g_watchUsers), ld32(c, mod(c, g_watchUsers)) + 1);
    if (static_cast<int32_t>(ld32(c, mod(c, g_watchFlag))) >= 0 && call(c, mod(c, ThreadStart), job, job) != 0)
        return ret(c, 1);
    st32(c, mod(c, g_watchUsers), ld32(c, mod(c, g_watchUsers)) - 1);
    if (ld32(c, mod(c, g_watchUsers)) == 0 && static_cast<int32_t>(ld32(c, mod(c, g_watchFlag))) >= 0)
        call(c, mod(c, stub::DeleteEventFlag), ld32(c, mod(c, g_watchFlag)));
    call(c, mod(c, ThreadTerminate), job);
    ret(c, 0);
}
} // namespace fn_rwa_0F598_WatchJobStart

// ===== 0F6A8_WatchJobStop (was 0F6A8_WatchJobStop.cpp) =====
// rwa 0xF6A8 WatchJobStop(WatchJob *job): stops a WatchThread: tells it to stop (+0x1C = 0) and who to wake when it
// has (this thread, +0xC), wakes it and sleeps until it is done, then terminates it. The last user deletes
// g_watchFlag. v0 is whatever the last call left.
#include "rwa.h"
namespace fn_rwa_0F6A8_WatchJobStop {
using namespace rwa;

static constexpr uint32_t ThreadTerminate = 0x1AA1C, g_watchUsers = 0x21A1C, g_watchFlag = 0x1E740;

IOP_DECOMP(rwa, 0xF6A8, WatchJobStop)
{
    const uint32_t job = arg(c, 0);
    frame(c, 0x18);
    st32(c, job + 0xC, call(c, mod(c, stub::GetThreadId)));
    st32(c, job + 0x1C, 0);
    call(c, mod(c, stub::WakeupThread), ld32(c, job + 0x18));
    call(c, mod(c, stub::SleepThread));
    call(c, mod(c, ThreadTerminate), job);
    st32(c, mod(c, g_watchUsers), ld32(c, mod(c, g_watchUsers)) - 1);
    if (ld32(c, mod(c, g_watchUsers)) == 0)
        call(c, mod(c, stub::DeleteEventFlag), ld32(c, mod(c, g_watchFlag)));
}
} // namespace fn_rwa_0F6A8_WatchJobStop

// ===== 0F71C_CopyJobDone (was 0F71C_CopyJobDone.cpp) =====
// rwa 0xF71C CopyJobDone(a0, a1, int i): the done event of copy job i (g_copyJobs + i * 0x58): marks it done (+8),
// sets bit i of g_copyFlag and calls the job's callback (+0) as fn(i, arg +4) when there is one. v0 is the
// callback's, or SetEventFlag's.
#include "rwa.h"
namespace fn_rwa_0F71C_CopyJobDone {
using namespace rwa;

static constexpr uint32_t g_copyJobs = 0x21E00, g_copyFlag = 0x21DFC;

IOP_DECOMP(rwa, 0xF71C, CopyJobDone)
{
    const uint32_t i = arg(c, 2);
    frame(c, 0x20);
    const uint32_t job = mod(c, g_copyJobs) + i * 0x58;
    st32(c, job + 8, 1);
    call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_copyFlag)), 1u << i);
    const uint32_t fn = ld32(c, job);
    if (fn != 0)
    {
        c.v0 = job + 4; // v0 still holds the address the argument was loaded from
        call(c, fn, i, ld32(c, job + 4), i, arg(c, 3)); // jalr v1
    }
}
} // namespace fn_rwa_0F71C_CopyJobDone

// ===== 0F7B0_CopyJobsInit (was 0F7B0_CopyJobsInit.cpp) =====
// rwa 0xF7B0 int CopyJobsInit(): creates g_copyFlag (attr 2, bits 3: both jobs idle) and sets up the two copy jobs
// (g_copyJobs, 0x58 bytes each: callback 0, arg 4, done 8, +0xC 3, then a stream source at +0x10 whose done event
// calls CopyJobDone with the job's index). Both start done. Returns 1, or 0 when the flag could not be made.
#include "rwa.h"
namespace fn_rwa_0F7B0_CopyJobsInit {
using namespace rwa;

static constexpr uint32_t CopyJobDone = 0xF71C, g_copyJobs = 0x21E00, g_copyFlag = 0x21DFC;

IOP_DECOMP(rwa, 0xF7B0, CopyJobsInit)
{
    const uint32_t e = frame(c, 0x28) + 0x1C; // iop_event_t
    st32(c, e, 2);
    st32(c, e + 8, 3);
    st32(c, e + 4, 0x5D000D3A);
    const uint32_t flag = call(c, mod(c, stub::CreateEventFlag), e);
    st32(c, mod(c, g_copyFlag), flag);
    if (static_cast<int32_t>(flag) <= 0)
        return ret(c, 0);
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t job = mod(c, g_copyJobs) + i * 0x58, src = job + 0x10;
        st32(c, job + 0xC, 3);
        st32(c, job + 8, 1);
        for (uint32_t k = 0; k < 2; ++k)
            st32(c, src + stream::sRequests + k * 4, 0);
        st32(c, src + stream::sState, 4);
        st32(c, src + stream::sStarted + event::kind, event::kNone);
        st32(c, src + stream::sDone + event::kind, event::kCall);
        st32(c, src + stream::sDone + event::fn, mod(c, CopyJobDone));
        st32(c, src + stream::sDone + event::arg, i);
    }
    ret(c, 1);
}
} // namespace fn_rwa_0F7B0_CopyJobsInit

// ===== 0F8C8_CopyJobSetCallback (was 0F8C8_CopyJobSetCallback.cpp) =====
// rwa 0xF8C8 CopyJobSetCallback(int i, fn, arg): sets copy job i's done callback and its argument. Returns the old
// callback.
#include "rwa.h"
namespace fn_rwa_0F8C8_CopyJobSetCallback {
using namespace rwa;

static constexpr uint32_t g_copyJobs = 0x21E00;

IOP_DECOMP(rwa, 0xF8C8, CopyJobSetCallback)
{
    const uint32_t i = arg(c, 0), fn = arg(c, 1), a = arg(c, 2);
    const uint32_t job = mod(c, g_copyJobs) + i * 0x58;
    const uint32_t old = ld32(c, job);
    st32(c, job, fn);
    st32(c, job + 4, a);
    ret(c, old);
}
} // namespace fn_rwa_0F8C8_CopyJobSetCallback

// ===== 0F904_CopyJobStart (was 0F904_CopyJobStart.cpp) =====
// rwa 0xF904 int CopyJobStart(short i, uint16_t mode, uint32_t a, uint32_t b, uint32_t bytes): starts copy job i
// (a 1-piece stream transfer of `bytes`): IOP a -> SPU2 b, or with mode bit 0 the other way (kind 2: SPU2 b -> IOP
// a). Mode bit 3 is refused (-201). The job must be idle (its bit in g_copyFlag, taken here); otherwise -210. Queued
// at the job's priority (+0xC); when StreamAdd fails the job goes back to idle and -210 is returned. Returns bytes.
#include "rwa.h"
namespace fn_rwa_0F904_CopyJobStart {
using namespace rwa;

static constexpr uint32_t StreamAdd = 0xDBC8, g_copyJobs = 0x21E00, g_copyFlag = 0x21DFC;

IOP_DECOMP(rwa, 0xF904, CopyJobStart)
{
    const int32_t i = static_cast<int16_t>(arg(c, 0));
    const uint32_t mode = arg(c, 1) & 0xFFFF, a = arg(c, 2), b = arg(c, 3), bytes = arg(c, 4);
    const uint32_t f = frame(c, 0x38);
    const uint32_t job = mod(c, g_copyJobs) + i * 0x58, src = job + 0x10;
    if (mode & 8)
        return ret(c, static_cast<uint32_t>(-201));
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x34);
    bool idle = false;
    const uint32_t bit = 1u << i;
    call(c, mod(c, stub::PollEventFlag), ld32(c, mod(c, g_copyFlag)), bit, 1, f + 0x30);
    if (ld32(c, f + 0x30) & bit)
    {
        call(c, mod(c, stub::ClearEventFlag), ld32(c, mod(c, g_copyFlag)), ~bit);
        st32(c, job + 8, 2);
        idle = true;
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x34));
    if (!idle)
        return ret(c, static_cast<uint32_t>(-210));
    st32(c, src + stream::sCut, 0);
    st32(c, src + stream::sState, 1);
    st32(c, src + stream::sBytes, bytes);
    if (mode & 1)
    {
        st32(c, src + 0xC, 2);
        st32(c, src + 0x10, b);
        st32(c, src + 0x14, a);
    }
    else
    {
        st32(c, src + 0xC, 1);
        st32(c, src + 0x10, a);
        st32(c, src + 0x14, b);
    }
    if (call(c, mod(c, StreamAdd), src, ld32(c, job + 0xC)) != 0)
        return ret(c, bytes);
    st32(c, job + 8, 1);
    call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_copyFlag)), bit);
    ret(c, static_cast<uint32_t>(-210));
}
} // namespace fn_rwa_0F904_CopyJobStart

// ===== 0FAD0_CopyJobWait (was 0FAD0_CopyJobWait.cpp) =====
// rwa 0xFAD0 int CopyJobWait(short i, short wait): without wait, returns 1 when copy job i is idle, else 0. With
// wait, waits until it is: 1, or -202 when the wait was broken off (WaitEventFlag returned -100).
#include "rwa.h"
namespace fn_rwa_0FAD0_CopyJobWait {
using namespace rwa;

static constexpr uint32_t g_copyFlag = 0x21DFC;

IOP_DECOMP(rwa, 0xFAD0, CopyJobWait)
{
    const int32_t i = static_cast<int16_t>(arg(c, 0));
    const int32_t wait = static_cast<int16_t>(arg(c, 1));
    const uint32_t f = frame(c, 0x20);
    const uint32_t bit = 1u << i;
    if (wait == 0)
    {
        call(c, mod(c, stub::PollEventFlag), ld32(c, mod(c, g_copyFlag)), bit, 1, f + 0x1C);
        return ret(c, (ld32(c, f + 0x1C) & bit) != 0 ? 1 : 0);
    }
    if (call(c, mod(c, stub::WaitEventFlag), ld32(c, mod(c, g_copyFlag)), bit, 1, f + 0x18) ==
        static_cast<uint32_t>(-100))
        ret(c, static_cast<uint32_t>(-202));
    else
        ret(c, 1);
}
} // namespace fn_rwa_0FAD0_CopyJobWait

// ===== 0FB68_CopyJobDoneQuiet (was 0FB68_CopyJobDoneQuiet.cpp) =====
// rwa 0xFB68 CopyJobDoneQuiet(a0, a1, int i): CopyJobDone without the callback: marks copy job i done and sets its
// bit in g_copyFlag (a tail call: SetEventFlag's result).
#include "rwa.h"
namespace fn_rwa_0FB68_CopyJobDoneQuiet {
using namespace rwa;

static constexpr uint32_t g_copyJobs = 0x21E00, g_copyFlag = 0x21DFC;

IOP_DECOMP(rwa, 0xFB68, CopyJobDoneQuiet)
{
    const uint32_t i = arg(c, 2);
    st32(c, mod(c, g_copyJobs) + i * 0x58 + 8, 1);
    ret(c, call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_copyFlag)), 1u << i, i, arg(c, 3)));
}
} // namespace fn_rwa_0FB68_CopyJobDoneQuiet

// ===== 0FBA8_CopyJobCancel (was 0FBA8_CopyJobCancel.cpp) =====
// rwa 0xFBA8 uint32_t CopyJobCancel(short i): stops copy job i. An idle job returns 0 at once. A job in ring mode
// (+8 is 3) stops each of its buffer rings (g_ringSets + i * 0x190: rings 0x4C apart, count at +0x18C); of the
// first two blocks after each ring (+0x98 + ring * 0x70, 0x38 apart) one still moving (state 4) gets
// CopyJobDoneQuiet as its done callback and one waiting (state 3) is taken off its queue. The result is the
// ring set's level (+0x178 minus +0x17C), with bit 24 set when it is at least half of +0x180. When a block was
// still moving it waits for the job to go idle, else marks it idle itself. A stream-mode job is taken off its stream
// list (StreamRemove): idle at once when that worked, else after waiting; then 0 is returned.
#include "rwa.h"
namespace fn_rwa_0FBA8_CopyJobCancel {
using namespace rwa;

static constexpr uint32_t StreamRemove = 0xDD54, BufferRingStop = 0xE3D8, CopyJobDoneQuiet = 0xFB68;
static constexpr uint32_t g_copyJobs = 0x21E00, g_copyFlag = 0x21DFC, g_ringSets = 0x21ADC;

IOP_DECOMP(rwa, 0xFBA8, CopyJobCancel)
{
    const int32_t i = static_cast<int16_t>(arg(c, 0));
    const uint32_t f = frame(c, 0x40);
    const uint32_t bit = 1u << i;
    const uint32_t flag = mod(c, g_copyFlag);
    call(c, mod(c, stub::PollEventFlag), ld32(c, flag), bit, 1, f + 0x3C);
    if (ld32(c, f + 0x3C) & bit)
        return ret(c, 0);
    const uint32_t job = mod(c, g_copyJobs) + i * 0x58;
    if (ld32(c, job + 8) != 3)
    {
        if (call(c, mod(c, StreamRemove), job + 0x10) != 0)
        {
            st32(c, job + 8, 1);
            call(c, mod(c, stub::SetEventFlag), ld32(c, flag), bit);
        }
        else
            call(c, mod(c, stub::WaitEventFlag), ld32(c, flag), bit, 1, f + 0x34);
        return ret(c, 0);
    }
    const uint32_t set = mod(c, g_ringSets) + i * 0x190;
    bool moving = false;
    for (uint32_t r = 0; r < ld32(c, set + 0x18C); ++r)
    {
        call(c, mod(c, BufferRingStop), set + r * 0x4C);
        for (uint32_t k = 0; k < 2; ++k)
        {
            const uint32_t b = set + r * 0x70 + k * 0x38 + 0x98;
            if (ld32(c, b) == 4)
            {
                st32(c, b + 0x30, mod(c, CopyJobDoneQuiet));
                moving = true;
            }
            else if (ld32(c, b) == 3)
            {
                st32(c, ld32(c, b + 8), ld32(c, b + 4));     // prev->next = next
                st32(c, ld32(c, b + 4) + 4, ld32(c, b + 8)); // next->prev = prev
            }
        }
    }
    uint32_t level = 0;
    if (ld32(c, job + 8) == 3)
    {
        const uint32_t fill = ld32(c, set + 0x178) - ld32(c, set + 0x17C);
        level = (fill < (ld32(c, set + 0x180) >> 1) ? 0 : 0x1000000) | fill;
    }
    if (moving)
        call(c, mod(c, stub::WaitEventFlag), ld32(c, flag), bit, 1, f + 0x38);
    else
    {
        st32(c, job + 8, 1);
        call(c, mod(c, stub::SetEventFlag), ld32(c, flag), bit);
    }
    ret(c, level);
}
} // namespace fn_rwa_0FBA8_CopyJobCancel

// ===== 0FE74_RingSetAdvance (was 0FE74_RingSetAdvance.cpp) =====
// rwa 0xFE74 RingSetAdvance(a0, int notify, int i): moves ring set i (g_ringSets + i * 0x190) on by one step: the
// position (+0x178) grows by the step (+0x184); at the end of the buffer (base +0x17C plus size +0x180) it goes back
// to the base when looping (+0x188), otherwise the copy job is cancelled. The new position is submitted to the set's
// rings (a play set: ring 0 at the position, ring 1 at position + 0x200; a record set: ring 0). With notify, the copy
// job's callback is called as fn(i, arg) when the position is back at the base or at half the buffer. v0 is whatever
// the last call left.
#include "rwa.h"
namespace fn_rwa_0FE74_RingSetAdvance {
using namespace rwa;

static constexpr uint32_t BufferRingSubmit = 0xE5B8, BufferRingSubmitRecord = 0xE6AC, CopyJobCancel = 0xFBA8;
static constexpr uint32_t g_copyJobs = 0x21E00, g_ringSets = 0x21ADC;

IOP_DECOMP(rwa, 0xFE74, RingSetAdvance)
{
    const uint32_t notify = arg(c, 1), i = arg(c, 2);
    frame(c, 0x20);
    const uint32_t set = mod(c, g_ringSets) + i * 0x190;
    st32(c, set + 0x178, ld32(c, set + 0x178) + ld32(c, set + 0x184));
    if (ld32(c, set + 0x178) >= ld32(c, set + 0x17C) + ld32(c, set + 0x180))
    {
        if (ld32(c, set + 0x188) != 0)
            st32(c, set + 0x178, ld32(c, set + 0x17C));
        else
            call(c, mod(c, CopyJobCancel), static_cast<uint32_t>(static_cast<int16_t>(i)));
    }
    if (ld8(c, set) == 1)
    {
        call(c, mod(c, BufferRingSubmit), set, ld32(c, set + 0x178));
        call(c, mod(c, BufferRingSubmit), set + 0x4C, ld32(c, set + 0x178) + 0x200);
    }
    else
        call(c, mod(c, BufferRingSubmitRecord), set, ld32(c, set + 0x178));
    if (notify == 0)
        return;
    const uint32_t fill = ld32(c, set + 0x178) - ld32(c, set + 0x17C);
    if (fill != 0 && fill != (ld32(c, set + 0x180) >> 1))
        return;
    const uint32_t job = mod(c, g_copyJobs) + i * 0x58;
    const uint32_t fn = ld32(c, job);
    if (fn != 0)
    {
        c.v0 = job + 4; // v0 still holds the address the argument was loaded from
        call(c, fn, i, ld32(c, job + 4), arg(c, 2), arg(c, 3)); // jalr v1
    }
}
} // namespace fn_rwa_0FE74_RingSetAdvance

// ===== 0FFD4_RingSetStart (was 0FFD4_RingSetStart.cpp) =====
// rwa 0xFFD4 int RingSetStart(short i, uint16_t mode, uint32_t buffer, uint32_t size): starts copy job i in ring mode
// over an IOP buffer. mode & 0xF picks the layout: 0 plays through two rings of 0x200-byte blocks (SPU2 slots 3/4,
// or 5/6 for job 1, odd blocks 0x200 further on), 1 one ring on slot s_ringSlots[(mode >> 8) & 0xF] with blocks of
// (mode >> 12) KB, 2 cancels the job instead (returning CopyJobCancel's result), 3 sets up no rings. Bit 4 loops the
// buffer. The job must be idle (-210 otherwise). Each ring gets 2 blocks, the set's position is primed with two
// RingSetAdvance steps, and the last ring's event calls RingSetAdvance(…, i) before all rings start. Returns 0.
#include "rwa.h"
namespace fn_rwa_0FFD4_RingSetStart {
using namespace rwa;

static constexpr uint32_t BufferRingInit = 0xE028, BufferRingStart = 0xE304, CopyJobCancel = 0xFBA8;
static constexpr uint32_t RingSetAdvance = 0xFE74;
static constexpr uint32_t g_copyJobs = 0x21E00, g_copyFlag = 0x21DFC, g_ringSets = 0x21ADC, s_ringSlots = 0x1E744;

IOP_DECOMP(rwa, 0xFFD4, RingSetStart)
{
    const uint32_t i0 = arg(c, 0), buffer = arg(c, 2), size = arg(c, 3);
    const int32_t i = static_cast<int16_t>(i0);
    const uint32_t mode = arg(c, 1) & 0xFFFF;
    const uint32_t f = frame(c, 0x58);
    st32(c, c.sp + 8, buffer); // the original keeps a2/a3 in its caller's argument slots
    st32(c, c.sp + 0xC, size);
    const uint32_t set = mod(c, g_ringSets) + i * 0x190;
    uint32_t slot = 0, kb = 0, blockBytes = 0, rings = 0;
    st32(c, f + 0x48, 0); // odd blocks' extra offset
    switch (mode & 0xF)
    {
    case 3:
        break;
    case 1:
        rings = 1;
        slot = ld32(c, mod(c, s_ringSlots) + ((mode & 0xF00) >> 8) * 4);
        kb = mode >> 12;
        blockBytes = kb << 10;
        break;
    case 0:
        rings = 2;
        slot = i != 0 ? 5 : 3;
        blockBytes = 0x200;
        kb = 1;
        st32(c, f + 0x48, blockBytes);
        break;
    case 2:
        call(c, mod(c, CopyJobCancel), i0);
        return;
    default:
        break;
    }
    st32(c, f + 0x44, 0);
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x50);
    const uint32_t bit = 1u << i;
    call(c, mod(c, stub::PollEventFlag), ld32(c, mod(c, g_copyFlag)), bit, 1, f + 0x4C);
    if (ld32(c, f + 0x4C) & bit)
    {
        call(c, mod(c, stub::ClearEventFlag), ld32(c, mod(c, g_copyFlag)), ~bit);
        st32(c, mod(c, g_copyJobs) + i * 0x58 + 8, 3);
        st32(c, f + 0x44, 1);
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x50));
    if (ld32(c, f + 0x44) == 0)
        return ret(c, static_cast<uint32_t>(-210));
    st32(c, set + 0x188, (mode & 0x10) ? 1 : 0);
    st32(c, set + 0x18C, rings);
    st32(c, set + 0x17C, ld32(c, c.sp + 8));
    st32(c, set + 0x178, ld32(c, c.sp + 8));
    st32(c, set + 0x180, ld32(c, c.sp + 0xC));
    st32(c, set + 0x184, kb << 10);
    for (uint32_t r = 0; r < ld32(c, set + 0x18C); ++r)
        call(c, mod(c, BufferRingInit), set + r * 0x4C, slot + r, blockBytes, ld32(c, f + 0x48), 2,
             set + r * 0x70 + 0x98);
    st32(c, set + 0x178, ld32(c, set + 0x178) - ld32(c, set + 0x184));
    const uint32_t ii = static_cast<uint32_t>(i);
    for (int k = 0; k < 2; ++k)
        call(c, mod(c, RingSetAdvance), set + 0x14, 0, ii);
    const uint32_t last = set + (ld32(c, set + 0x18C) - 1) * 0x4C;
    st32(c, last + 8 + event::kind, event::kCall);
    st32(c, last + 8 + event::fn, mod(c, RingSetAdvance));
    st32(c, last + 8 + event::arg, ii);
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x54);
    for (uint32_t r = 0; r < ld32(c, set + 0x18C); ++r)
        call(c, mod(c, BufferRingStart), set + r * 0x4C);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x54));
    ret(c, 0);
}
} // namespace fn_rwa_0FFD4_RingSetStart

// ===== 10328_RwaRpcOpen (was 10328_RwaRpcOpen.cpp) =====
// rwa 0x10328 int RwaRpcOpen(a0, a1, priority): brings rwa's EE link and sound device up. Sets up SIF commands
// (buffer g_cmdBuffer, 0x80 entries; command 0 is handled by RpcCmdHandler 0x10CAC), prints "IOP RwaRPCOpen", keeps
// a0/a1, raises this thread to priority 0x32 (the old one kept in g_oldPriority), makes the server's two semaphores
// (g_rpcWaitSema count 0, g_rpcSema count 1) and starts the server thread (RpcServerThread 0x10D9C, stack 0x800),
// takes a 32 KB work buffer and runs sceSdInit, then opens the DMA channels, streams and copy jobs. Returns 1, or
// 0 when a step failed (what was set up so far is taken down again).
#include "rwa.h"
namespace fn_rwa_10328_RwaRpcOpen {
using namespace rwa;

static constexpr uint32_t MemAlloc = 0x5AFC, MemFree = 0x5B74, ChannelsOpen = 0xCA64, ChannelsClose = 0xCD14;
static constexpr uint32_t StreamsInit = 0xD6A4, Nop_D79C = 0xD79C, CopyJobsInit = 0xF7B0, RwaRpcStop = 0x105C4;
static constexpr uint32_t RwaRpcCloseAll = 0x1067C, RpcCmdHandler = 0x10CAC, RpcServerThread = 0x10D9C;
static constexpr uint32_t SemaphoreCreate = 0x1A8B0, ThreadCreate = 0x1A96C, ThreadStart = 0x1A9DC,
                          ThreadTerminate = 0x1AA1C;
static constexpr uint32_t g_cmdBuffer = 0x26F30, s_rpcOpen = 0x1E780, g_rpcArg0 = 0x21EB4, g_rpcArg1 = 0x21EBC;
static constexpr uint32_t g_oldPriority = 0x1E77C, g_rpcA = 0x21EC4, g_rpcB = 0x21EC8, g_rpcBuffer = 0x21EC0;
static constexpr uint32_t g_rpcSema = 0x26F10, g_rpcWaitSema = 0x26F14, g_rpcThread = 0x26F20, g_rpcOpen = 0x21EB0;

IOP_DECOMP(rwa, 0x10328, RwaRpcOpen)
{
    const uint32_t a0 = arg(c, 0), a1 = arg(c, 1), priority = arg(c, 2);
    const uint32_t state = frame(c, 0x28) + 0x24;
    auto deleteSemas = [&] {
        call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_rpcSema)));
        call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_rpcWaitSema)));
    };
    call(c, mod(c, stub::sceSifInitCmd));
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::sceSifSetCmdBuffer), mod(c, g_cmdBuffer), 0x80);
    call(c, mod(c, stub::sceSifAddCmdHandler), 0, mod(c, RpcCmdHandler), 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    call(c, mod(c, stub::Kprintf), mod(c, s_rpcOpen)); // "IOP RwaRPCOpen"
    st32(c, mod(c, g_rpcArg0), a0);
    st32(c, mod(c, g_rpcArg1), a1);
    st32(c, mod(c, g_oldPriority),
         call(c, mod(c, stub::ChangeThreadPriority), call(c, mod(c, stub::GetThreadId)), 0x32));
    st32(c, mod(c, g_rpcA), 0);
    st32(c, mod(c, g_rpcB), 0);
    if (call(c, mod(c, SemaphoreCreate), mod(c, g_rpcWaitSema), 0, 0x80) == 0)
        return ret(c, 0);
    if (call(c, mod(c, SemaphoreCreate), mod(c, g_rpcSema), 1, 0x80) == 0)
    {
        call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_rpcWaitSema)));
        return ret(c, 0);
    }
    if (call(c, mod(c, ThreadCreate), mod(c, g_rpcThread), mod(c, RpcServerThread), priority, 0x800) == 0)
    {
        deleteSemas();
        return ret(c, 0);
    }
    if (call(c, mod(c, ThreadStart), mod(c, g_rpcThread), 0) == 0)
    {
        call(c, mod(c, ThreadTerminate), mod(c, g_rpcThread));
        deleteSemas();
        return ret(c, 0);
    }
    st32(c, mod(c, g_rpcBuffer), call(c, mod(c, MemAlloc), 0x8000, 0x4080B));
    if (ld32(c, mod(c, g_rpcBuffer)) == 0)
    {
        call(c, mod(c, RwaRpcStop));
        deleteSemas();
        return ret(c, 0);
    }
    if (static_cast<int32_t>(call(c, mod(c, stub::sceSdInit), 0)) == -301)
    {
        call(c, mod(c, MemFree), ld32(c, mod(c, g_rpcBuffer)));
        call(c, mod(c, RwaRpcStop));
        deleteSemas();
        return ret(c, 0);
    }
    if (call(c, mod(c, ChannelsOpen)) != 0)
    {
        call(c, mod(c, StreamsInit));
        if (call(c, mod(c, CopyJobsInit)) != 0)
        {
            st32(c, mod(c, g_rpcOpen), 1);
            return ret(c, 1);
        }
        call(c, mod(c, Nop_D79C));
        call(c, mod(c, ChannelsClose));
    }
    call(c, mod(c, RwaRpcCloseAll));
    ret(c, 0);
}
} // namespace fn_rwa_10328_RwaRpcOpen

// ===== 105C4_RwaRpcStop (was 105C4_RwaRpcStop.cpp) =====
// rwa 0x105C4 RwaRpcStop(): takes the SIF command handler away and stops the RPC server thread: clears g_rpcRun,
// wakes the server (in kernel mode 2), waits for it when its semaphore can't be taken at once, then terminates it and
// deletes both semaphores. v0 is DeleteSema's.
#include "rwa.h"
namespace fn_rwa_105C4_RwaRpcStop {
using namespace rwa;

static constexpr uint32_t ThreadTerminate = 0x1AA1C, g_rpcRun = 0x26F1C;
static constexpr uint32_t g_rpcSema = 0x26F10, g_rpcWaitSema = 0x26F14, g_rpcThread = 0x26F20;

IOP_DECOMP(rwa, 0x105C4, RwaRpcStop)
{
    frame(c, 0x18);
    call(c, mod(c, stub::sceSifRemoveCmdHandler), 0);
    st32(c, mod(c, g_rpcRun), 0);
    if (ld32(c, mod(c, g_transferState)) == 2)
        call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_rpcWaitSema)));
    if (static_cast<int32_t>(call(c, mod(c, stub::PollSema), ld32(c, mod(c, g_rpcWaitSema)))) == KE_SEMA_ZERO &&
        ld32(c, mod(c, g_transferState)) == 2)
        call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_rpcWaitSema)));
    call(c, mod(c, ThreadTerminate), mod(c, g_rpcThread));
    call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_rpcWaitSema)));
    call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_rpcSema)));
}
} // namespace fn_rwa_105C4_RwaRpcStop

// ===== 1067C_RwaRpcClose (was 1067C_RwaRpcClose.cpp) =====
// rwa 0x1067C RwaRpcClose(): takes everything RwaRpcOpen set up down again: frees the work buffer (if any), closes
// the DMA channels, removes the SIF command handler and stops the RPC server (RwaRpcStop, written out again), and
// marks rwa closed. v0 is DeleteSema's.
#include "rwa.h"
namespace fn_rwa_1067C_RwaRpcClose {
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74, ChannelsClose = 0xCD14, Nop_D79C = 0xD79C, ThreadTerminate = 0x1AA1C;
static constexpr uint32_t g_rpcBuffer = 0x21EC0, g_rpcRun = 0x26F1C, g_rpcOpen = 0x21EB0;
static constexpr uint32_t g_rpcSema = 0x26F10, g_rpcWaitSema = 0x26F14, g_rpcThread = 0x26F20;

IOP_DECOMP(rwa, 0x1067C, RwaRpcClose)
{
    frame(c, 0x18);
    if (ld32(c, mod(c, g_rpcBuffer)) != 0)
        call(c, mod(c, MemFree), ld32(c, mod(c, g_rpcBuffer)));
    call(c, mod(c, ChannelsClose));
    call(c, mod(c, Nop_D79C));
    call(c, mod(c, stub::sceSifRemoveCmdHandler), 0);
    st32(c, mod(c, g_rpcRun), 0);
    if (ld32(c, mod(c, g_kernelMode)) == 2)
        call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_rpcWaitSema)));
    if (static_cast<int32_t>(call(c, mod(c, stub::PollSema), ld32(c, mod(c, g_rpcWaitSema)))) == KE_SEMA_ZERO &&
        ld32(c, mod(c, g_kernelMode)) == 2)
        call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_rpcWaitSema)));
    call(c, mod(c, ThreadTerminate), mod(c, g_rpcThread));
    call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_rpcWaitSema)));
    call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_rpcSema)));
    st32(c, mod(c, g_rpcOpen), 0);
}
} // namespace fn_rwa_1067C_RwaRpcClose

// ===== 10768_RpcCommand (was 10768_RpcCommand.cpp) =====
// rwa 0x10768 int RpcCommand(RpcCmd *cmd): runs one command from the EE (kind at +0x10, values +0x14 to +0x2C).
//   0 and 9+: passed to the game's handler (g_rpcHandler, if set) as fn(g_rpcHandlerArg, kind, +0x24, +0x28, +0x14)
//   1: answer 9 with 0x116            2: answer 0xA with the work buffer's address
//   3: answer 3 echoing the command   4: answer 0xC (only on the last piece, +0x2C)
//   5: on the last piece prints "EE  - rwaRPCDMAIOPTOSRAM - ** ERROR ** Not implemented yet" and answers 0xD
//   6: SPU2 transfer (+0x1C, +0x18, +0x20), answering 0xE on the last piece
//   7: copies up to 32 KB of SPU2 memory into the work buffer with copy job 1 (the rest is left in the command for
//      the next piece, which RpcCopyDone 0x10D50 sends with the saved copy g_rpcPending); prints "IOP : RwaRPC DMA
//      failure ..." when the job can't start
//   8: moves the whole block SPU2 -> work buffer -> EE in 32 KB pieces, then answers 0x10
// Afterwards, on a last piece, the next queued answer (g_answers, 64 bytes each, a ring of 128 between g_answerHead
// and g_answerTail) is sent to the EE when no SIF DMA is still running (kind 7 holds the queue: g_answersHeld).
// Returns 1.
#include "rwa.h"
namespace fn_rwa_10768_RpcCommand {
using namespace rwa;

static constexpr uint32_t CopyJobSetCallback = 0xF8C8, CopyJobStart = 0xF904, CopyJobWait = 0xFAD0;
static constexpr uint32_t RpcCopyDone = 0x10D50, EeRequest = 0x10EA0, IopToEe = 0x111E8, SpuTransfer = 0x112E8;
static constexpr uint32_t s_jumpTable = 0x1DA20, s_notImplemented = 0x1E790, s_dmaFailure = 0x1E7CC;
static constexpr uint32_t g_rpcHandler = 0x21EB4, g_rpcHandlerArg = 0x21EBC, g_rpcBuffer = 0x21EC0;
static constexpr uint32_t g_answersHeld = 0x21EB8, g_answerHead = 0x21ED0, g_answerTail = 0x21ED4,
                          g_answers = 0x21EE0, g_answerDma = 0x26F18, g_rpcPending = 0x26EE0;

IOP_DECOMP(rwa, 0x10768, RpcCommand)
{
    const uint32_t cmd = arg(c, 0);
    const uint32_t f = frame(c, 0x38);
    auto answer = [&](uint32_t kind) {
        call(c, mod(c, EeRequest), 0, 0, 0, kind, 0, ld32(c, cmd + 0x14), ld32(c, cmd + 0x24), ld32(c, cmd + 0x28));
    };
    auto piece = [&] {
        const int32_t n = static_cast<int32_t>(ld32(c, cmd + 0x20));
        return static_cast<uint32_t>(n < 0x8000 ? n : 0x8000);
    };
    const uint32_t kind = ld32(c, cmd + 0x10);
    c.v0 = kind < 9 ? ld32(c, mod(c, s_jumpTable) + kind * 4) : kind; // jr v0 through the jump table
    switch (kind < 9 ? kind : 0)
    {
    case 1:
        call(c, mod(c, EeRequest), 0, 0, 0, 9, 0, 0, 0x116, 0);
        break;
    case 2:
        call(c, mod(c, EeRequest), 0, 0, 0, 0xA, 0, 0, ld32(c, mod(c, g_rpcBuffer)), 0);
        break;
    case 4:
        if (ld32(c, cmd + 0x2C) != 0)
            answer(0xC);
        break;
    case 3:
        call(c, mod(c, EeRequest), ld32(c, cmd + 0x1C), ld32(c, cmd + 0x18), ld32(c, cmd + 0x20), 3, 0,
             ld32(c, cmd + 0x14), ld32(c, cmd + 0x24), ld32(c, cmd + 0x28));
        break;
    case 5:
        if (ld32(c, cmd + 0x2C) != 0)
        {
            call(c, mod(c, stub::printf), mod(c, s_notImplemented));
            answer(0xD);
        }
        break;
    case 6:
        call(c, mod(c, SpuTransfer), ld32(c, cmd + 0x1C), ld32(c, cmd + 0x18), ld32(c, cmd + 0x20), 1);
        if (ld32(c, cmd + 0x2C) != 0)
            answer(0xE);
        break;
    case 7:
    {
        const uint32_t n = piece(), spu = ld32(c, cmd + 0x1C);
        st32(c, cmd + 0x10, 0xF);
        st32(c, cmd + 0x20, ld32(c, cmd + 0x20) - n);
        st32(c, cmd + 0x1C, ld32(c, cmd + 0x1C) + n);
        st32(c, cmd + 0x18, ld32(c, cmd + 0x18) + n);
        st32(c, cmd + 0x2C, ld32(c, cmd + 0x20) == 0 ? 1 : 0);
        call(c, mod(c, stub::memcpy), mod(c, g_rpcPending), cmd, 0x30);
        call(c, mod(c, CopyJobWait), 1, 1);
        call(c, mod(c, CopyJobSetCallback), 1, mod(c, RpcCopyDone), mod(c, g_rpcPending));
        if (static_cast<int32_t>(call(c, mod(c, CopyJobStart), 1, 0, ld32(c, mod(c, g_rpcBuffer)), spu, n)) < 0)
            // "IOP : RwaRPC DMA failure rwaRPCDMAEETOSRAM 0x%08x 0x%08x %d"
            call(c, mod(c, stub::printf), mod(c, s_dmaFailure), ld32(c, mod(c, g_rpcBuffer)), spu, n);
        break;
    }
    case 8:
        call(c, mod(c, stub::memcpy), mod(c, g_rpcPending), cmd, 0x30);
        call(c, mod(c, CopyJobSetCallback), 1, mod(c, RpcCopyDone), mod(c, g_rpcPending));
        do
        {
            const uint32_t n = piece();
            call(c, mod(c, SpuTransfer), ld32(c, mod(c, g_rpcBuffer)), ld32(c, cmd + 0x18), n, 1);
            call(c, mod(c, IopToEe), ld32(c, cmd + 0x1C), ld32(c, mod(c, g_rpcBuffer)), n, 1);
            st32(c, cmd + 0x1C, ld32(c, cmd + 0x1C) + n);
            st32(c, cmd + 0x18, ld32(c, cmd + 0x18) + n);
            st32(c, cmd + 0x20, ld32(c, cmd + 0x20) - n);
        } while (ld32(c, cmd + 0x20) != 0);
        answer(0x10);
        break;
    default: // 0, and kinds past the table
    {
        const uint32_t handler = ld32(c, mod(c, g_rpcHandler));
        if (handler != 0)
            call(c, handler, ld32(c, mod(c, g_rpcHandlerArg)), ld32(c, cmd + 0x10), ld32(c, cmd + 0x24),
                 ld32(c, cmd + 0x28), ld32(c, cmd + 0x14)); // jalr v1
        break;
    }
    }
    if (ld32(c, cmd + 0x2C) == 0 || ld32(c, mod(c, g_answersHeld)) != 0 ||
        ld32(c, mod(c, g_answerHead)) >= ld32(c, mod(c, g_answerTail)))
        return ret(c, 1);
    const uint32_t a = mod(c, g_answers) + (ld32(c, mod(c, g_answerHead)) & 0x7F) * 64;
    if (ld32(c, a + 0x10) == 7)
        st32(c, mod(c, g_answersHeld), 1);
    if (ld32(c, mod(c, g_answerDma)) != 0)
    {
        call(c, mod(c, stub::CpuSuspendIntr), f + 0x34);
        const uint32_t stat = call(c, mod(c, stub::sceSifDmaStat), ld32(c, mod(c, g_answerDma)));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x34));
        if (static_cast<int32_t>(stat) >= 0)
            return ret(c, 1);
    }
    st32(c, mod(c, g_answerDma),
         call(c, mod(c, stub::sceSifSendCmd), 1, a, 0x30, ld32(c, a + 0x30), ld32(c, a + 0x34), ld32(c, a + 0x38)));
    st32(c, mod(c, g_answerHead), ld32(c, mod(c, g_answerHead)) + 1);
    ret(c, 1);
}
} // namespace fn_rwa_10768_RpcCommand

// ===== 10CAC_RpcCmdHandler (was 10CAC_RpcCmdHandler.cpp) =====
// rwa 0x10CAC RpcCmdHandler(void *packet): the SIF command handler (interrupt side). Copies the EE's 0x30-byte
// command into the next slot of the command ring (g_commands, 128 slots, filled at g_cmdTail, served from
// g_cmdHead) and wakes the RPC server thread. A full ring drops the command. v0 untouched.
#include "rwa.h"
namespace fn_rwa_10CAC_RpcCmdHandler {
using namespace rwa;

static constexpr uint32_t g_cmdHead = 0x21EC4, g_cmdTail = 0x21EC8, g_commands = 0x256E0, g_rpcWaitSema = 0x26F14;

IOP_DECOMP(rwa, 0x10CAC, RpcCmdHandler)
{
    const uint32_t packet = arg(c, 0);
    frame(c, 0x18);
    if (static_cast<int32_t>(ld32(c, mod(c, g_cmdTail))) >= static_cast<int32_t>(ld32(c, mod(c, g_cmdHead)) + 0x80))
        return;
    const int32_t slot = static_cast<int32_t>(ld32(c, mod(c, g_cmdTail))) % 128;
    st32(c, mod(c, g_cmdTail), ld32(c, mod(c, g_cmdTail)) + 1);
    call(c, mod(c, stub::memcpy), mod(c, g_commands) + slot * 48, packet, 0x30);
    call(c, mod(c, stub::iSignalSema), ld32(c, mod(c, g_rpcWaitSema)));
}
} // namespace fn_rwa_10CAC_RpcCmdHandler

// ===== 10D50_RpcCopyDone (was 10D50_RpcCopyDone.cpp) =====
// rwa 0x10D50 int RpcCopyDone(): copy job 1's callback for RpcCommand kind 7: when the saved command (g_rpcPending)
// still has a piece left (kind 0xF), it is sent back to the EE as SIF command 1 so the EE asks for the next one.
// Returns 1.
#include "rwa.h"
namespace fn_rwa_10D50_RpcCopyDone {
using namespace rwa;

static constexpr uint32_t g_rpcPending = 0x26EE0;

IOP_DECOMP(rwa, 0x10D50, RpcCopyDone)
{
    frame(c, 0x20);
    if (ld32(c, mod(c, g_rpcPending) + 0x10) == 0xF)
        call(c, mod(c, stub::isceSifSendCmd), 1, mod(c, g_rpcPending), 0x30, 0, 0, 0);
    ret(c, 1);
}
} // namespace fn_rwa_10D50_RpcCopyDone

// ===== 10D9C_RpcServerThread (was 10D9C_RpcServerThread.cpp) =====
// rwa 0x10D9C RpcServerThread(): the RPC server thread body. While g_rpcRun is set it waits for a command
// (SemaphoreWait on g_rpcWaitSema) and runs the oldest one in the ring with RpcCommand, whose result becomes the new
// g_rpcRun. Returns the address of g_rpcWaitSema (left over in v0).
#include "rwa.h"
namespace fn_rwa_10D9C_RpcServerThread {
using namespace rwa;

static constexpr uint32_t RpcCommand = 0x10768;
static constexpr uint32_t g_cmdHead = 0x21EC4, g_commands = 0x256E0, g_rpcWaitSema = 0x26F14, g_rpcRun = 0x26F1C;

IOP_DECOMP(rwa, 0x10D9C, RpcServerThread)
{
    frame(c, 0x18);
    st32(c, mod(c, g_rpcRun), 1);
    while (ld32(c, mod(c, g_rpcRun)) != 0)
    {
        SemaphoreWait(c, mod(c, g_rpcWaitSema));
        if (ld32(c, mod(c, g_rpcRun)) != 0)
        {
            const int32_t slot = static_cast<int32_t>(ld32(c, mod(c, g_cmdHead))) % 128;
            st32(c, mod(c, g_rpcRun), call(c, mod(c, RpcCommand), mod(c, g_commands) + slot * 48));
            st32(c, mod(c, g_cmdHead), ld32(c, mod(c, g_cmdHead)) + 1);
        }
    }
    ret(c, mod(c, g_rpcWaitSema));
}
} // namespace fn_rwa_10D9C_RpcServerThread

// ===== 10EA0_EeRequest (was 10EA0_EeRequest.cpp) =====
// rwa 0x10EA0 EeRequest(a, b, bytes, kind, unused, v5, v6, v7): sends a request to the EE as SIF command 1 (packet
// slots g_sendPackets, 48 bytes each, 128 in a ring counted by g_sendCount), under g_rpcSema.
//   kind 5: instead copies `bytes` from IOP a to SPU2 b with copy job 1 (printing "IOP : RwaRPC DMA failure
//           rwaRPCDMAIOPTOSRAM ..." when the copy job didn't take them all); nothing is sent
//   kind 6: prints "IOP - WARNING rwaRPCDMASRAMTOIOP not implemented"; nothing is sent
//   kind 3: sent as kind 0xB with an EE DMA of `bytes` from IOP b to EE a, in pieces of at most 0xFFC00 (one packet
//           each, the last one marked +0x2C)
//   kinds 4, 7, 8, 0x19: one packet without data; any other kind: like 3 but keeping its kind
// The packet holds kind +0x10, v5 +0x14, b +0x18, a +0x1C, bytes +0x20, v6 +0x24, v7 +0x28, last +0x2C. A
// second mode that queues answers (g_answers, sent later by RpcCommand) is never chosen here, but its code is kept.
// v0 is SignalSema's.
#include "rwa.h"
namespace fn_rwa_10EA0_EeRequest {
using namespace rwa;

static constexpr uint32_t CopyJobStart = 0xF904, CopyJobWait = 0xFAD0;
static constexpr uint32_t s_iopToSramFailure = 0x1E80C, s_sramToIop = 0x1E844, s_queueFull = 0x1E878;
static constexpr uint32_t g_rpcSema = 0x26F10, g_sendCount = 0x21ECC, g_sendPackets = 0x23EE0;
static constexpr uint32_t g_answerHead = 0x21ED0, g_answerTail = 0x21ED4, g_answers = 0x21EE0;

IOP_DECOMP(rwa, 0x10EA0, EeRequest)
{
    const uint32_t a = arg(c, 0), b = arg(c, 1), bytes = arg(c, 2);
    uint32_t kind = arg(c, 3);
    const uint32_t f = frame(c, 0x50);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_rpcSema)));
    uint32_t mode = 1; // 1: send now, 2: queue as an answer, 0: nothing to send
    uint32_t iop = 0, ee = 0, left = 0;
    st32(c, f + 0x4C, 0); // largest piece
    auto withData = [&] {
        st32(c, f + 0x4C, 0xFFC00);
        iop = b;
        ee = a;
        left = bytes;
    };
    switch (kind)
    {
    case 0x19:
    case 8:
    case 7:
    case 4:
        break;
    case 6:
        call(c, mod(c, stub::printf), mod(c, s_sramToIop));
        mode = 0;
        break;
    case 5:
        mode = 0;
        call(c, mod(c, CopyJobWait), 1, 1);
        if (call(c, mod(c, CopyJobStart), 1, 0, b, a, bytes) != bytes)
            call(c, mod(c, stub::printf), mod(c, s_iopToSramFailure), b, a, bytes);
        break;
    case 3:
        withData();
        kind = 0xB;
        break;
    default:
        withData();
        break;
    }
    if (mode == 2 && ld32(c, mod(c, g_answerTail)) >= ld32(c, mod(c, g_answerHead)) + 0x80)
    {
        call(c, mod(c, stub::printf), mod(c, s_queueFull));
        st32(c, mod(c, g_answerHead), ld32(c, mod(c, g_answerHead)) + 1);
    }
    if (mode != 0)
    {
        const uint32_t counter = mod(c, mode == 2 ? g_answerTail : g_sendCount);
        st32(c, f + 0x48, counter);
        st32(c, f + 0x44, arg(c, 6));
        st32(c, f + 0x40, arg(c, 7));
        do
        {
            const uint32_t slot = ld32(c, ld32(c, f + 0x48)) & 0x7F;
            const uint32_t p = mode == 2 ? mod(c, g_answers) + slot * 64 : mod(c, g_sendPackets) + slot * 48;
            st32(c, p + 0x10, kind);
            st32(c, p + 0x18, b);
            st32(c, p + 0x1C, a);
            st32(c, p + 0x20, bytes);
            st32(c, p + 0x24, ld32(c, f + 0x44));
            st32(c, p + 0x28, ld32(c, f + 0x40));
            st32(c, p + 0x14, arg(c, 5));
            const uint32_t n = left < ld32(c, f + 0x4C) ? left : ld32(c, f + 0x4C);
            st32(c, p + 0x2C, n == left ? 1 : 0);
            if (mode != 2)
                call(c, mod(c, stub::sceSifSendCmd), 1, p, 0x30, iop, ee, n);
            else
            {
                const uint32_t q = mod(c, g_answers) + slot * 64;
                st32(c, q + 0x30, iop);
                st32(c, q + 0x34, ee);
                st32(c, q + 0x38, n);
            }
            left -= n;
            iop += n;
            ee += n;
            st32(c, ld32(c, f + 0x48), ld32(c, ld32(c, f + 0x48)) + 1);
        } while (left != 0);
    }
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_rpcSema)));
}
} // namespace fn_rwa_10EA0_EeRequest

// ===== 111E8_IopToEe (was 111E8_IopToEe.cpp) =====
// rwa 0x111E8 IopToEe(uint32_t ee, uint32_t iop, uint32_t bytes, int wait): copies IOP memory to the EE with SIF
// DMA, in pieces of at most 0xFFC00 bytes (each rounded up to whole words); with wait, waits until the last one is
// through. Quirk kept: a size that isn't a whole number of words never counts down to 0 (the rounded-up piece is
// subtracted), so the loop runs on. v0 is whatever the last call left.
#include "rwa.h"
namespace fn_rwa_111E8_IopToEe {
using namespace rwa;

IOP_DECOMP(rwa, 0x111E8, IopToEe)
{
    uint32_t ee = arg(c, 0), iop = arg(c, 1), bytes = arg(c, 2);
    const uint32_t wait = arg(c, 3);
    const uint32_t f = frame(c, 0x48);
    const uint32_t dma = f + 0x38; // SifDmaTransfer_t: src, dest, size, attr
    uint32_t id = 0;
    while (bytes != 0)
    {
        const uint32_t n = bytes < 0xFFC00 ? (bytes + 3) & ~3u : 0xFFC00;
        st32(c, dma, iop);
        st32(c, dma + 4, ee);
        st32(c, dma + 8, n);
        st32(c, dma + 0xC, 0);
        id = call(c, mod(c, stub::sceSifSetDma), dma, 1);
        bytes -= n;
        iop += n;
        ee += n;
    }
    if (id != 0 && wait != 0)
        while (static_cast<int32_t>(call(c, mod(c, stub::sceSifDmaStat), id)) >= 0)
        {
        }
}
} // namespace fn_rwa_111E8_IopToEe

// ===== 112E8_SpuRead (was 112E8_SpuRead.cpp) =====
// rwa 0x112E8 SpuRead(uint32_t iop, uint32_t spu, uint32_t bytes, int wait): reads SPU2 memory into IOP memory with
// sceSdVoiceTrans (channel 0, mode 1) and, with wait, waits for it. v0 is whatever the last call left.
#include "rwa.h"
namespace fn_rwa_112E8_SpuRead {
using namespace rwa;

IOP_DECOMP(rwa, 0x112E8, SpuRead)
{
    const uint32_t iop = arg(c, 0), spu = arg(c, 1), bytes = arg(c, 2), wait = arg(c, 3);
    frame(c, 0x20);
    call(c, mod(c, stub::sceSdVoiceTrans), 0, 1, iop, spu, bytes);
    if (wait != 0)
        call(c, mod(c, stub::sceSdVoiceTransStatus), 0, 1);
}
} // namespace fn_rwa_112E8_SpuRead

// ===== 11334_SampleStreamStart (was 11334_SampleStreamStart.cpp) =====
// rwa 0x11334 int SampleStreamStart(Obj *o): starts streaming the next sample block of an object (fields from
// s = o + 0x40). Takes the block from the object's callback (CallbackCall on o + 0x50, kept at s+0x98; 0 means none:
// returns 0), picks the position to come back to (s+0x114: the current slot s+0xF8 when the block's flag bit 3 is
// set, else s+0x88), copies the block's 16-byte header into the slot table (s+0xAC + slot * 16), and fills the
// stream source at s+0xB0: IOP data from the block, SPU2 address s+0x68 + slot * s+0x90, its size, done event
// SampleStreamDone(s). The loop-end flag (bit 0 of byte -0xF) is set at the end of each of the s+0x8C pieces of
// s+0x94 bytes. Queued at priority 1. Returns 1.
#include "rwa.h"
namespace fn_rwa_11334_SampleStreamStart {
using namespace rwa;

static constexpr uint32_t CallbackCall = 0x9BF0, StreamAdd = 0xDBC8, SampleStreamDone = 0x115EC;

IOP_DECOMP(rwa, 0x11334, SampleStreamStart)
{
    const uint32_t o = arg(c, 0), s = o + 0x40;
    frame(c, 0x18);
    st32(c, s + 0x98, call(c, mod(c, CallbackCall), o + 0x50));
    if (ld32(c, s + 0x98) == 0)
        return ret(c, 0);
    const uint32_t block = ld32(c, s + 0x98);
    st32(c, s + 0x114, (ld32(c, block) & 8) ? ld32(c, s + 0xF8) : ld32(c, s + 0x88));
    call(c, mod(c, stub::memcpy), ld32(c, s + 0xAC) + (ld32(c, s + 0xF8) << 4), ld32(c, ld32(c, s + 0x98) + 0xC), 0x10);
    const uint32_t src = s + 0xB0;
    for (uint32_t k = 0; k < 2; ++k)
        st32(c, src + stream::sRequests + k * 4, 0);
    st32(c, src + stream::sState, 1);
    st32(c, src + stream::sStarted + event::kind, event::kNone);
    st32(c, src + stream::sStarted + event::fn, 0);
    st32(c, src + stream::sStarted + event::arg, 0);
    st32(c, src + stream::sDone + event::kind, event::kCall);
    st32(c, src + stream::sDone + event::fn, mod(c, SampleStreamDone));
    st32(c, src + stream::sDone + event::arg, s);
    st32(c, src + 0xC, 1);
    st32(c, src + 0x10, ld32(c, ld32(c, s + 0x98) + 4));
    st32(c, src + stream::sCut, 0);
    st32(c, src + 0x14, ld32(c, s + 0x68) + ld32(c, s + 0xF8) * ld32(c, s + 0x90));
    st32(c, src + stream::sBytes, ld32(c, ld32(c, s + 0x98) + 8));
    for (uint32_t k = 0; k < ld32(c, s + 0x8C); ++k)
    {
        const uint32_t end = ld32(c, ld32(c, s + 0x98) + 4) + ld32(c, s + 0x94) * (k + 1);
        st8(c, end - 0xF, ld8(c, end - 0xF) | 1);
    }
    call(c, mod(c, StreamAdd), src, 1);
    ret(c, 1);
}
} // namespace fn_rwa_11334_SampleStreamStart

// ===== 114BC_SampleStreamStop (was 114BC_SampleStreamStop.cpp) =====
// rwa 0x114BC SampleStreamStop(Obj *o): takes the object's stream source (s = o + 0x40, source at s+0xB0) off its
// list when a block is out (s+0x98). When it was already being moved (StreamRemove returned 0), its done event is
// turned into a wakeup of this thread and the thread sleeps until the transfer ends. v0 is whatever the last call
// left.
#include "rwa.h"
namespace fn_rwa_114BC_SampleStreamStop {
using namespace rwa;

static constexpr uint32_t StreamRemove = 0xDD54;

IOP_DECOMP(rwa, 0x114BC, SampleStreamStop)
{
    const uint32_t s = arg(c, 0) + 0x40;
    const uint32_t state = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    uint32_t removed = 1;
    if (ld32(c, s + 0x98) != 0)
    {
        removed = call(c, mod(c, StreamRemove), s + 0xB0);
        if (removed == 0)
        {
            st32(c, s + 0xB0 + stream::sDone + event::kind, event::kWakeup);
            st32(c, s + 0xB0 + stream::sDone + event::fn, call(c, mod(c, stub::GetThreadId)));
        }
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    if (removed == 0)
        call(c, mod(c, stub::SleepThread));
}
} // namespace fn_rwa_114BC_SampleStreamStop

// ===== 11540_SampleBlockRelease (was 11540_SampleBlockRelease.cpp) =====
// rwa 0x11540 int SampleBlockRelease(Obj *o): hands the object's current block (s+0x98, s = o + 0x40) back through
// the block's release callback (block+0x10: fn, arg; called as fn(block, arg) under the interrupt lock), forgets it
// and moves the slot (s+0xF8) on, wrapping at s+0x88. Returns 1 when the block was marked last (flag bit 3), else 0.
#include "rwa.h"
namespace fn_rwa_11540_SampleBlockRelease {
using namespace rwa;

IOP_DECOMP(rwa, 0x11540, SampleBlockRelease)
{
    const uint32_t s = arg(c, 0) + 0x40;
    const uint32_t state = frame(c, 0x28) + 0x24;
    const uint32_t last = (ld32(c, ld32(c, s + 0x98)) & 8) ? 1 : 0;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    const uint32_t block = ld32(c, s + 0x98), cb = ld32(c, block + 0x10);
    c.v0 = ld32(c, cb); // jalr v0
    call(c, c.v0, block, ld32(c, cb + 4), arg(c, 2), arg(c, 3));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    st32(c, s + 0x98, 0);
    st32(c, s + 0xF8, ld32(c, s + 0xF8) + 1);
    if (ld32(c, s + 0xF8) == ld32(c, s + 0x88))
        st32(c, s + 0xF8, 0);
    ret(c, last);
}
} // namespace fn_rwa_11540_SampleBlockRelease

// ===== 115EC_SampleStreamDone (was 115EC_SampleStreamDone.cpp) =====
// rwa 0x115EC SampleStreamDone(a0, a1, State *s): the done event of a sample stream: a stream that was moving
// (s+0x108 is 1) is now through (2). Leaf, v0 untouched.
#include "rwa.h"
namespace fn_rwa_115EC_SampleStreamDone {
using namespace rwa;

IOP_DECOMP(rwa, 0x115EC, SampleStreamDone)
{
    const uint32_t s = arg(c, 2);
    if (ld32(c, s + 0x108) == 1)
        st32(c, s + 0x108, 2);
}
} // namespace fn_rwa_115EC_SampleStreamDone

// ===== 1160C_SampleStreamTick (was 1160C_SampleStreamTick.cpp) =====
// rwa 0x1160C int SampleStreamTick(Obj *o): moves an object's sample stream on (s = o + 0x40, state s+0x108), unless
// it is held (o+0x140). Idle (0): starts the next block (SampleStreamStart), moving when it did (1). Through (2):
// the block is released as SampleBlockRelease does; the stream counts as finished (s+0x100) when the block was the
// last or the slot came round to s+0xFC, and goes back to idle. Returns 1 when finished or the slot is not at s+0xFC.
#include "rwa.h"
namespace fn_rwa_1160C_SampleStreamTick {
using namespace rwa;

static constexpr uint32_t SampleStreamStart = 0x11334;

IOP_DECOMP(rwa, 0x1160C, SampleStreamTick)
{
    const uint32_t o = arg(c, 0), s = o + 0x40;
    const uint32_t state = frame(c, 0x28) + 0x24;
    if (ld32(c, o + 0x140) == 0)
    {
        switch (ld32(c, s + 0x108))
        {
        case 0:
            if (call(c, mod(c, SampleStreamStart), o) != 0)
                st32(c, s + 0x108, 1);
            break;
        case 2:
        {
            const bool last = (ld32(c, ld32(c, s + 0x98)) & 8) != 0;
            call(c, mod(c, stub::CpuSuspendIntr), state);
            const uint32_t block = ld32(c, s + 0x98), cb = ld32(c, block + 0x10);
            c.v0 = ld32(c, cb); // jalr v0
            call(c, c.v0, block, ld32(c, cb + 4), arg(c, 2), arg(c, 3));
            call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
            st32(c, s + 0x98, 0);
            st32(c, s + 0xF8, ld32(c, s + 0xF8) + 1);
            if (ld32(c, s + 0xF8) == ld32(c, s + 0x88))
                st32(c, s + 0xF8, 0);
            st32(c, s + 0x100, last ? 1 : (ld32(c, s + 0xF8) == ld32(c, s + 0xFC) ? 1 : 0));
            st32(c, s + 0x108, 0);
            break;
        }
        default:
            break;
        }
    }
    if (ld32(c, s + 0x100) != 0)
        return ret(c, 1);
    ret(c, ld32(c, s + 0xF8) != ld32(c, s + 0xFC) ? 1 : 0);
}
} // namespace fn_rwa_1160C_SampleStreamTick

// ===== 11764_SampleStreamHeld (was 11764_SampleStreamHeld.cpp) =====
// rwa 0x11764 int SampleStreamHeld(Obj *o): returns the object's hold flag (o+0x140). Leaf.
#include "rwa.h"
namespace fn_rwa_11764_SampleStreamHeld {
using namespace rwa;

IOP_DECOMP(rwa, 0x11764, SampleStreamHeld)
{
    ret(c, ld32(c, arg(c, 0) + 0x140));
}
} // namespace fn_rwa_11764_SampleStreamHeld

// ===== 11770_SampleVoicesCheck (was 11770_SampleVoicesCheck.cpp) =====
// rwa 0x11770 int SampleVoicesCheck(Obj *o): checks whether all of the object's voices (masks s+0x60/s+0x64, s = o
// + 0x40) reached their end. When they did they count as handled; if the slot played (s+0xFC) is the one to come
// back to (s+0x114), the stream is at its end: the played position is taken (SampleLoopPosition), the state becomes
// 3 and the object finished (s+0x20 = 1, s+0x10C = 0). The played slot moves on (wrapping at s+0x88); when not at the
// end the next block is queued (0x11A10). Then s+0x104 tells whether the played slot caught up with s+0xF8, s+0x100
// is cleared, and at the end the end callback (s+0x11C) is called as fn(o, s+0x120). Returns 0 at the end, else 1.
#include "rwa.h"
namespace fn_rwa_11770_SampleVoicesCheck {
using namespace rwa;

static constexpr uint32_t VoicesEndedGet = 0x118E4, SampleLoopPosition = 0x11920, SampleQueueNext = 0x11A10;
static constexpr uint32_t g_voicesHandled = 0x27540;

IOP_DECOMP(rwa, 0x11770, SampleVoicesCheck)
{
    const uint32_t o = arg(c, 0), s = o + 0x40;
    const uint32_t f = frame(c, 0x28);
    bool end = false;
    call(c, mod(c, VoicesEndedGet), f + 0x24, f + 0x20);
    st32(c, f + 0x24, ld32(c, f + 0x24) & ld32(c, s + 0x60));
    st32(c, f + 0x20, ld32(c, f + 0x20) & ld32(c, s + 0x64));
    if (ld32(c, f + 0x24) != ld32(c, s + 0x60) || ld32(c, f + 0x20) != ld32(c, s + 0x64))
        return ret(c, 1);
    st32(c, mod(c, g_voicesHandled), ld32(c, mod(c, g_voicesHandled)) | ld32(c, s + 0x60));
    st32(c, mod(c, g_voicesHandled) + 4, ld32(c, mod(c, g_voicesHandled) + 4) | ld32(c, s + 0x64));
    if (ld32(c, s + 0xFC) == ld32(c, s + 0x114))
    {
        call(c, mod(c, SampleLoopPosition), o);
        st32(c, s + 0x28, 3);
        end = true;
        st32(c, s + 0x20, 1);
        st32(c, s + 0x10C, 0);
    }
    st32(c, s + 0xFC, ld32(c, s + 0xFC) + 1);
    if (ld32(c, s + 0xFC) == ld32(c, s + 0x88))
        st32(c, s + 0xFC, 0);
    if (!end)
        call(c, mod(c, SampleQueueNext), o);
    st32(c, s + 0x104, ld32(c, s + 0xFC) == ld32(c, s + 0xF8) ? 1 : 0);
    st32(c, s + 0x100, 0);
    if (end && ld32(c, s + 0x11C) != 0)
    {
        c.v0 = ld32(c, s + 0x11C); // jalr v0
        call(c, c.v0, o, ld32(c, s + 0x120), arg(c, 2), arg(c, 3));
    }
    ret(c, end ? 0 : 1);
}
} // namespace fn_rwa_11770_SampleVoicesCheck

// ===== 118D0_VoicesEndedClear (was 118D0_VoicesEndedClear.cpp) =====
// rwa 0x118D0 VoicesEndedClear(): clears the masks of voices that reached their end (g_voicesEnded, 48 bits as two
// words). Leaf, v0 untouched.
#include "rwa.h"
namespace fn_rwa_118D0_VoicesEndedClear {
using namespace rwa;

static constexpr uint32_t g_voicesEnded = 0x2760C;

IOP_DECOMP(rwa, 0x118D0, VoicesEndedClear)
{
    st32(c, mod(c, g_voicesEnded), 0);
    st32(c, mod(c, g_voicesEnded) + 4, 0);
}
} // namespace fn_rwa_118D0_VoicesEndedClear

// ===== 118E4_VoicesEndedGet (was 118E4_VoicesEndedGet.cpp) =====
// rwa 0x118E4 VoicesEndedGet(uint32_t *low, uint32_t *high): the voices that reached their end and haven't been
// dealt with yet (g_voicesEnded without g_voicesHandled). Leaf, v0 untouched.
#include "rwa.h"
namespace fn_rwa_118E4_VoicesEndedGet {
using namespace rwa;

static constexpr uint32_t g_voicesHandled = 0x27540, g_voicesEnded = 0x2760C;

IOP_DECOMP(rwa, 0x118E4, VoicesEndedGet)
{
    st32(c, arg(c, 0), ld32(c, mod(c, g_voicesEnded)) & ~ld32(c, mod(c, g_voicesHandled)));
    st32(c, arg(c, 1), ld32(c, mod(c, g_voicesEnded) + 4) & ~ld32(c, mod(c, g_voicesHandled) + 4));
}
} // namespace fn_rwa_118E4_VoicesEndedGet

// ===== 11920_SampleLoopPosition (was 11920_SampleLoopPosition.cpp) =====
// rwa 0x11920 SampleLoopPosition(Obj *o): adds to the object's played-sample count (s+0xA4, s = o + 0x40) how far
// its voice got: the voice's next address (sceSdGetAddr SD_VA_NAX) as an offset into its slot (slots of s+0x90 bytes
// from s+0x68), in samples (28 per 16-byte ADPCM block), and takes that slot's 16-byte header into s+0x9C. When the
// address is below the slots, a whole block (s+0x94) is counted and the header of slot s+0x114 is taken.
#include "rwa.h"
namespace fn_rwa_11920_SampleLoopPosition {
using namespace rwa;

IOP_DECOMP(rwa, 0x11920, SampleLoopPosition)
{
    const uint32_t s = arg(c, 0) + 0x40;
    const uint32_t state = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    const uint32_t addr =
        call(c, mod(c, stub::sceSdGetAddr), (ld32(c, ld32(c, s + 0x44) + 0xC) | 0x2240) & 0xFFFF); // SD_VA_NAX
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    uint32_t samples, slot;
    const uint32_t base = ld32(c, s + 0x68);
    if (addr >= base)
    {
        const uint32_t size = ld32(c, s + 0x90);
        slot = divu(addr - base, size);
        samples = ((addr - (base + slot * size)) >> 4) * 28;
    }
    else
    {
        slot = ld32(c, s + 0x114);
        samples = (ld32(c, s + 0x94) >> 4) * 28;
    }
    call(c, mod(c, stub::memcpy), s + 0x9C, ld32(c, s + 0xAC) + (slot << 4), 0x10);
    st32(c, s + 0xA4, ld32(c, s + 0xA4) + samples);
}
} // namespace fn_rwa_11920_SampleLoopPosition

// ===== 11A10_SampleQueueNext (was 11A10_SampleQueueNext.cpp) =====
// rwa 0x11A10 uint32_t SampleQueueNext(Obj *o): works out the SPU2 address the object's voices loop to next and
// stores it, per voice, in the pending loop address table (g_pendingLoopAddr, applied by LoopAddrsApply). s = o +
// 0x40. When the played slot (s+0xFC) is the end slot (s+0x114) the voices loop to 0x5010 (silence) with no step
// between voices; on the last slot (s+0x88 - 1) they loop to the buffer start (s+0x68); otherwise to the start plus
// (slot + 1) * slot size (s+0x90). Voice i (index at s+0x44 entry i +0xC) gets the address plus i * s+0x94.
// Marks s+0x10C and returns the address after the last voice.
#include "rwa.h"
namespace fn_rwa_11A10_SampleQueueNext {
using namespace rwa;

static constexpr uint32_t g_pendingLoopAddr = 0x27548; // 48 words

IOP_DECOMP(rwa, 0x11A10, SampleQueueNext)
{
    const uint32_t o = arg(c, 0), s = o + 0x40;
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x1C);
    const uint32_t slot = ld32(c, o + 0x13C);
    uint32_t step = ld32(c, o + 0xD4), addr;
    if (slot == ld32(c, o + 0x154))
        addr = 0x5010, step = 0;
    else if (slot == ld32(c, s + 0x88) - 1)
        addr = ld32(c, s + 0x68);
    else
        addr = ld32(c, s + 0x68) + (slot + 1) * ld32(c, s + 0x90);
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x24);
    for (uint32_t i = 0; i < ld32(c, s + 0x8C); i++)
    {
        st32(c, mod(c, g_pendingLoopAddr) + (ld32(c, ld32(c, s + 0x44) + (i << 4) + 0xC) << 2), addr);
        addr += step;
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x24));
    st32(c, s + 0x10C, 1);
    ret(c, addr);
}
} // namespace fn_rwa_11A10_SampleQueueNext

// ===== 11B08_LoopAddrsApply (was 11B08_LoopAddrsApply.cpp) =====
// rwa 0x11B08 void LoopAddrsApply(): waits 0x11C us, then with interrupts off (state kept at 0x27608) sets every
// voice's pending loop address (g_pendingLoopAddr, nonzero only) with sceSdSetAddr(i | 0x2140) and clears the table.
#include "rwa.h"
namespace fn_rwa_11B08_LoopAddrsApply {
using namespace rwa;

static constexpr uint32_t g_pendingLoopAddr = 0x27548, g_loopIntrState = 0x27608;

IOP_DECOMP(rwa, 0x11B08, LoopAddrsApply)
{
    frame(c, 0x20);
    call(c, mod(c, stub::DelayThread), 0x11C);
    call(c, mod(c, stub::CpuSuspendIntr), mod(c, g_loopIntrState));
    for (uint32_t i = 0; i < 0x30; i++)
    {
        const uint32_t p = mod(c, g_pendingLoopAddr) + (i << 2);
        if (ld32(c, p) != 0)
            call(c, mod(c, stub::sceSdSetAddr), (i | 0x2140) & 0xFFFF, ld32(c, p));
        st32(c, p, 0);
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, mod(c, g_loopIntrState)));
}
} // namespace fn_rwa_11B08_LoopAddrsApply

// ===== 11B94_PitchesApply (was 11B94_PitchesApply.cpp) =====
// rwa 0x11B94 void PitchesApply(): sets every voice's pending pitch (g_pendingPitch, 48 halfwords, 0x8000 = none)
// with sceSdSetParam(i | 0x200) and marks it as none again.
#include "rwa.h"
namespace fn_rwa_11B94_PitchesApply {
using namespace rwa;

static constexpr uint32_t g_pendingPitch = 0x1E8C8;

IOP_DECOMP(rwa, 0x11B94, PitchesApply)
{
    frame(c, 0x20);
    for (uint32_t i = 0; i < 0x30; i++)
    {
        const uint32_t p = mod(c, g_pendingPitch) + (i << 1);
        if (ld16(c, p) != 0x8000)
        {
            call(c, mod(c, stub::sceSdSetParam), (i | 0x200) & 0xFFFF, ld16(c, p));
            st16(c, p, 0x8000);
        }
    }
}
} // namespace fn_rwa_11B94_PitchesApply

// ===== 11C00_SampleStartAddrsSet (was 11C00_SampleStartAddrsSet.cpp) =====
// rwa 0x11C00 void SampleStartAddrsSet(Obj *o): with interrupts off, sets each voice's start address
// (sceSdSetAddr(voice | 0x2040)) to the buffer start (s+0x68) plus played slot (s+0xFC) * slot size (s+0x90),
// stepping s+0x94 per voice. s = o + 0x40.
#include "rwa.h"
namespace fn_rwa_11C00_SampleStartAddrsSet {
using namespace rwa;

IOP_DECOMP(rwa, 0x11C00, SampleStartAddrsSet)
{
    const uint32_t o = arg(c, 0), s = o + 0x40;
    const uint32_t f = frame(c, 0x28);
    uint32_t addr = ld32(c, o + 0xA8) + ld32(c, o + 0x13C) * ld32(c, o + 0xD0);
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x24);
    for (uint32_t i = 0; i < ld32(c, s + 0x8C); i++)
    {
        const uint32_t voice = ld32(c, ld32(c, s + 0x44) + (i << 4) + 0xC);
        call(c, mod(c, stub::sceSdSetAddr), (voice | 0x2040) & 0xFFFF, addr);
        addr += ld32(c, s + 0x94);
    }
    ret(c, call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x24)));
}
} // namespace fn_rwa_11C00_SampleStartAddrsSet

// ===== 11CAC_SampleVoicesKeyOn (was 11CAC_SampleVoicesKeyOn.cpp) =====
// rwa 0x11CAC void SampleVoicesKeyOn(Obj *o): adds the object's voice masks (o+0xA0/o+0xA4, 48 bits as two words) to
// the key-on mask (g_keyOn) and to the handled mask (g_voicesHandled), then clears o+0x14C. Leaf, v0 untouched.
#include "rwa.h"
namespace fn_rwa_11CAC_SampleVoicesKeyOn {
using namespace rwa;

static constexpr uint32_t g_keyOn = 0x27538, g_voicesHandled = 0x27540;

IOP_DECOMP(rwa, 0x11CAC, SampleVoicesKeyOn)
{
    const uint32_t o = arg(c, 0);
    const uint32_t on0 = ld32(c, mod(c, g_keyOn)), on1 = ld32(c, mod(c, g_keyOn) + 4);
    const uint32_t h0 = ld32(c, mod(c, g_voicesHandled)), h1 = ld32(c, mod(c, g_voicesHandled) + 4);
    st32(c, mod(c, g_keyOn), on0 | ld32(c, o + 0xA0));
    st32(c, mod(c, g_keyOn) + 4, on1 | ld32(c, o + 0xA4));
    st32(c, mod(c, g_voicesHandled), h0 | ld32(c, o + 0xA0));
    st32(c, mod(c, g_voicesHandled) + 4, h1 | ld32(c, o + 0xA4));
    st32(c, o + 0x14C, 0);
}
} // namespace fn_rwa_11CAC_SampleVoicesKeyOn

// ===== 11D14_SampleVoicesKeyOff (was 11D14_SampleVoicesKeyOff.cpp) =====
// rwa 0x11D14 void SampleVoicesKeyOff(Obj *o): adds the object's voice masks (o+0xA0/o+0xA4) to the key-off mask
// (g_keyOff), then clears o+0x14C. Leaf, v0 untouched.
#include "rwa.h"
namespace fn_rwa_11D14_SampleVoicesKeyOff {
using namespace rwa;

static constexpr uint32_t g_keyOff = 0x27530;

IOP_DECOMP(rwa, 0x11D14, SampleVoicesKeyOff)
{
    const uint32_t o = arg(c, 0);
    const uint32_t off0 = ld32(c, mod(c, g_keyOff)), off1 = ld32(c, mod(c, g_keyOff) + 4);
    st32(c, mod(c, g_keyOff), off0 | ld32(c, o + 0xA0));
    st32(c, mod(c, g_keyOff) + 4, off1 | ld32(c, o + 0xA4));
    st32(c, o + 0x14C, 0);
}
} // namespace fn_rwa_11D14_SampleVoicesKeyOff

// ===== 11D4C_SamplePitchZero (was 11D4C_SamplePitchZero.cpp) =====
// rwa 0x11D4C void SamplePitchZero(Obj *o): SamplePitchSet(o, 0), which pauses the voices (tail call).
#include "rwa.h"
namespace fn_rwa_11D4C_SamplePitchZero {
using namespace rwa;

static constexpr uint32_t SamplePitchSet = 0x11E00;

IOP_DECOMP(rwa, 0x11D4C, SamplePitchZero)
{
    ret(c, call(c, mod(c, SamplePitchSet), arg(c, 0), 0, arg(c, 2), arg(c, 3)));
}
} // namespace fn_rwa_11D4C_SamplePitchZero

// ===== 11D54_SamplePitchRestore (was 11D54_SamplePitchRestore.cpp) =====
// rwa 0x11D54 void SamplePitchRestore(Obj *o): SamplePitchSet(o, o's sample rate at o+0x78) (tail call).
#include "rwa.h"
namespace fn_rwa_11D54_SamplePitchRestore {
using namespace rwa;

static constexpr uint32_t SamplePitchSet = 0x11E00;

IOP_DECOMP(rwa, 0x11D54, SamplePitchRestore)
{
    const uint32_t o = arg(c, 0);
    ret(c, call(c, mod(c, SamplePitchSet), o, ld32(c, o + 0x78), arg(c, 2), arg(c, 3)));
}
} // namespace fn_rwa_11D54_SamplePitchRestore

// ===== 11D64_SampleVoicesSilent (was 11D64_SampleVoicesSilent.cpp) =====
// rwa 0x11D64 int SampleVoicesSilent(Obj *o): with interrupts off, ORs together the envelope level
// (sceSdGetParam(voice | 0x500)) of each of the object's voices. Returns 1 when all of them are 0.
#include "rwa.h"
namespace fn_rwa_11D64_SampleVoicesSilent {
using namespace rwa;

IOP_DECOMP(rwa, 0x11D64, SampleVoicesSilent)
{
    const uint32_t s = arg(c, 0) + 0x40;
    const uint32_t f = frame(c, 0x28);
    uint32_t env = 0;
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x24);
    for (uint32_t i = 0; i < ld32(c, s + 0x8C); i++)
    {
        const uint32_t voice = ld32(c, ld32(c, s + 0x44) + (i << 4) + 0xC);
        env = (env | call(c, mod(c, stub::sceSdGetParam), (voice | 0x500) & 0xFFFF)) & 0xFFFF;
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x24));
    ret(c, env == 0 ? 1 : 0);
}
} // namespace fn_rwa_11D64_SampleVoicesSilent

// ===== 11E00_SamplePitchSet (was 11E00_SamplePitchSet.cpp) =====
// rwa 0x11E00 void SamplePitchSet(Obj *o, uint32_t rate): stores the SPU2 pitch for a sample rate ((rate << 12) /
// 48000) as each of the object's voices' pending pitch (g_pendingPitch, applied by PitchesApply), interrupts off.
#include "rwa.h"
namespace fn_rwa_11E00_SamplePitchSet {
using namespace rwa;

static constexpr uint32_t g_pendingPitch = 0x1E8C8;

IOP_DECOMP(rwa, 0x11E00, SamplePitchSet)
{
    const uint32_t s = arg(c, 0) + 0x40;
    const uint32_t pitch = divu(arg(c, 1) << 12, 0xBB80);
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x18);
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x24);
    for (uint32_t i = 0; i < ld32(c, s + 0x8C); i++)
        st16(c, mod(c, g_pendingPitch) + (ld32(c, ld32(c, s + 0x44) + (i << 4) + 0xC) << 1), pitch);
    ret(c, call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x24)));
}
} // namespace fn_rwa_11E00_SamplePitchSet

// ===== 11E94_SpuSwitchSetBit (was 11E94_SpuSwitchSetBit.cpp) =====
// rwa 0x11E94 void SpuSwitchSetBit(uint16_t sw, int on, int bit): reads an SPU2 switch register (sceSdGetSwitch),
// sets or clears one bit and writes it back (sceSdSetSwitch).
#include "rwa.h"
namespace fn_rwa_11E94_SpuSwitchSetBit {
using namespace rwa;

IOP_DECOMP(rwa, 0x11E94, SpuSwitchSetBit)
{
    const uint32_t sw = arg(c, 0), on = arg(c, 1), bit = arg(c, 2);
    frame(c, 0x20);
    uint32_t v = call(c, mod(c, stub::sceSdGetSwitch), sw & 0xFFFF);
    if (on != 0)
        v |= 1u << (bit & 31);
    else
        v &= ~(1u << (bit & 31));
    ret(c, call(c, mod(c, stub::sceSdSetSwitch), sw & 0xFFFF, v));
}
} // namespace fn_rwa_11E94_SpuSwitchSetBit

// ===== 11F08_SampleVolumesSet (was 11F08_SampleVolumesSet.cpp) =====
// rwa 0x11F08 void SampleVolumesSet(Obj *o, const uint16_t *vols): with interrupts off, sets each of the object's
// voices' left and right volume (sceSdSetParam(voice) and (voice | 0x100)) from vols, two halfwords per voice. Then
// clears s+0x110 (s = o + 0x40).
#include "rwa.h"
namespace fn_rwa_11F08_SampleVolumesSet {
using namespace rwa;

IOP_DECOMP(rwa, 0x11F08, SampleVolumesSet)
{
    const uint32_t s = arg(c, 0) + 0x40;
    uint32_t vols = arg(c, 1);
    const uint32_t f = frame(c, 0x30);
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x2C);
    for (uint32_t i = 0; i < ld32(c, s + 0x8C); i++)
    {
        call(c, mod(c, stub::sceSdSetParam), ld16(c, ld32(c, s + 0x44) + (i << 4) + 0xC), ld16(c, vols));
        vols += 2;
        const uint32_t voice = ld32(c, ld32(c, s + 0x44) + (i << 4) + 0xC);
        call(c, mod(c, stub::sceSdSetParam), (voice | 0x100) & 0xFFFF, ld16(c, vols));
        vols += 2;
    }
    const uint32_t r = call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x2C));
    st32(c, s + 0x110, 0);
    ret(c, r);
}
} // namespace fn_rwa_11F08_SampleVolumesSet

// ===== 11FB8_SampleClassCreate (was 11FB8_SampleClassCreate.cpp) =====
// rwa 0x11FB8 Class *SampleClassCreate(void): makes the SPU2 sample voice class under the class with GUID 0x1DC3C
// (ClassCreate with 12 and the statics 0x276F4 / 0x276DC / 0x276D4, hint 0x3080B), sets it up (SampleClassSetup)
// and gives it its ports (ClassSetPorts: 5 outputs at 0x1E944, 4 inputs at 0x1E9BC; on failure the class is dropped
// and 0 returned); its default port is the player port (GUID 0x1DAEC). Returns the class, or 0.
#include "rwa.h"
namespace fn_rwa_11FB8_SampleClassCreate {
using namespace rwa;

static constexpr uint32_t ClassFindByGuid = 0x4868, ClassCreate = 0x3E98, ClassSetPorts = 0x4ACC, ClassDrop = 0x426C;
static constexpr uint32_t SampleClassSetup = 0x1208C, PortFind = 0x7264, ClassSetDefaultPort = 0x4474;
static constexpr uint32_t s_parentGuid = 0x1DC3C, s_playerPortGuid = 0x1DAEC;
static constexpr uint32_t g_sampleA = 0x276F4, g_sampleB = 0x276DC, g_sampleC = 0x276D4;
static constexpr uint32_t s_sampleOutputs = 0x1E944, s_sampleInputs = 0x1E9BC;

IOP_DECOMP(rwa, 0x11FB8, SampleClassCreate)
{
    frame(c, 0x20);
    const uint32_t parent = call(c, mod(c, ClassFindByGuid), 0, mod(c, s_parentGuid), 0);
    const uint32_t cls = call(c, mod(c, ClassCreate), parent, 0xC, mod(c, g_sampleA), mod(c, g_sampleB),
                              mod(c, g_sampleC), 0x3080B);
    if (cls == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, SampleClassSetup), cls);
    if (call(c, mod(c, ClassSetPorts), cls, mod(c, s_sampleOutputs), 5, mod(c, s_sampleInputs), 4) == 0)
    {
        call(c, mod(c, ClassDrop), cls);
        ret(c, 0);
        return;
    }
    call(c, mod(c, ClassSetDefaultPort), cls, call(c, mod(c, PortFind), mod(c, s_playerPortGuid)));
    ret(c, cls);
}
} // namespace fn_rwa_11FB8_SampleClassCreate

// ===== 1208C_SampleClassSetup (was 1208C_SampleClassSetup.cpp) =====
// rwa 0x1208C SampleClassSetup(Class *cls): fills in the SPU2 sample voice class: its GUID (0x1DA44), data 0x140
// bytes aligned to 0x40, init SampleInit, suspend SampleSuspend, no resume, destroy SampleDestroy, defaults
// SampleDefaults, 0x30 bytes of settings, and +0x54 = 0x1E930. The original evaluates the inlined log2 macro with
// LowestSetBit several times over; it has no side effects, so it is called once here. v0 is left as LowestSetBit's
// result.
#include "rwa.h"
namespace fn_rwa_1208C_SampleClassSetup {
using namespace rwa;

static constexpr uint32_t IdentityInitNamed = 0x44CC;
static constexpr uint32_t SampleInit = 0x12370, SampleDestroy = 0x12978, SampleSuspend = 0x12A70,
                          SampleDefaults = 0x12DFC;
static constexpr uint32_t s_sampleGuid = 0x1DA44, s_sampleInfo = 0x1E930;

IOP_DECOMP(rwa, 0x1208C, SampleClassSetup)
{
    const uint32_t cls = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, IdentityInitNamed), cls, mod(c, s_sampleGuid), 0);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0xF0000000u);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | 0x140);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0x0FFFFFFFu);
    const uint32_t log2 = TableLog2(c, LowestBit16(c, 0x40));
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | log2 << 28);
    st32(c, cls + rwclass::init, mod(c, SampleInit));
    st32(c, cls + rwclass::destroy, mod(c, SampleDestroy));
    st32(c, cls + rwclass::suspend, mod(c, SampleSuspend));
    st32(c, cls + rwclass::resume, 0);
    st32(c, cls + rwclass::defaults, mod(c, SampleDefaults));
    st16(c, cls + rwclass::settingsSize, 0x30);
    st32(c, cls + 0x54, mod(c, s_sampleInfo));
}
} // namespace fn_rwa_1208C_SampleClassSetup

// ===== 12370_SampleInit (was 12370_SampleInit.cpp) =====
// rwa 0x12370 Object *SampleInit(Object *o, parent, const SampleSettings *s, a3, arg4): the SPU2 sample voice
// class's init. The play state (PlayerInit) first, then the state at p = o + 0x40: a binding of the player port
// (GUID 0x1DAEC) to o's class (s[0x14], s[0x18]) at o+0x70; slot count s[0xC], voices from the format s[0x1C]
// (channels), slot bytes, the allocator s[0x20] { alloc, free, param }, the end callback s[0x24] and its argument
// s[0x28]. From the allocator: a slot table (16 bytes per voice and per slot), 0xC0 bytes and the voice table (16
// bytes per voice); a failure returns 0 and keeps what was got. Then it asks the EE side for voices (fn_10EA0
// command 0x1E, then 0x1F with s[0x2C], sleeping until each answer): the answer sets the voice masks p[0x60] /
// p[0x64] (voices 0-23 / 24-47) and p[0x6C]; no voice or no p[0x6C] returns 0. Each voice in the masks gets an
// entry { voice, core, voice on its core, SPU2 voice index (core | n << 1) }. Then the voices are stopped and set to
// the buffer start, the first loop address is queued, the rate set (0xBB80) and the pitch, the ended voices
// cleared; each voice is panned with fn_12EA8 (mono: both sides; stereo: even voices left, odd voices right), its
// ADSR set (0x1BFF / 7) with interrupts held off, and the pass starts (PlayerFinished). Returns o, or 0.
#include "rwa.h"
namespace fn_rwa_12370_SampleInit {
using namespace rwa;

static constexpr uint32_t PlayerInit = 0x97FC, PlayerFinished = 0x98BC, PortFind = 0x7264, PortConnect = 0x6940;
static constexpr uint32_t EeRequest = 0x10EA0, SampleVoicesKeyOff = 0x11D14, SampleStartAddrsSet = 0x11C00;
static constexpr uint32_t SampleQueueNext = 0x11A10, SampleSetRate = 0x12E64, SamplePitchRestore = 0x11D54;
static constexpr uint32_t VoicesEndedClear = 0x118D0, SampleVoiceParam = 0x12EA8;
static constexpr uint32_t s_playerPortGuid = 0x1DAEC, g_sampleScratch = 0x27614;

IOP_DECOMP(rwa, 0x12370, SampleInit)
{
    const uint32_t o = arg(c, 0), parent = arg(c, 1), s = arg(c, 2), a3 = arg(c, 3), arg4 = arg(c, 4);
    const uint32_t f = frame(c, 0x48);
    const uint32_t p = o + 0x40;
    if (call(c, mod(c, PlayerInit), o, parent, s, a3, arg4) == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t port = call(c, mod(c, PortFind), mod(c, s_playerPortGuid));
    st32(c, o + 0x70, call(c, mod(c, PortConnect), port, ld32(c, o + 0), ld32(c, s + 0x14), ld32(c, s + 0x18)));
    st32(c, p + 0x88, ld32(c, s + 0xC));
    st32(c, p + 0x8C, ld8(c, ld32(c, ld32(c, s + 0x1C) + 0x14) + 0xD));
    st32(c, p + 0x90, ld32(c, ld32(c, s + 0x1C) + 0x20));
    st32(c, p + 0x34, ld32(c, s + 0x20));
    st32(c, p + 0x11C, ld32(c, s + 0x24));
    st32(c, p + 0x120, ld32(c, s + 0x28));
    st32(c, p + 0x94, divu(ld32(c, p + 0x90), ld32(c, p + 0x8C)));

    // the tables, from the allocator { alloc(size, param), free, param }
    const uint32_t voiceBytes = ld32(c, p + 0x8C) << 4;
    uint32_t alloc = ld32(c, p + 0x34);
    c.v0 = ld32(c, alloc + 0);
    st32(c, p + 0x3C, call(c, c.v0, voiceBytes + (ld32(c, p + 0x88) << 4), ld32(c, alloc + 8)));
    st32(c, p + 0xAC, ld32(c, p + 0x3C) + voiceBytes);
    if (ld32(c, p + 0x3C) == 0)
    {
        ret(c, 0);
        return;
    }
    alloc = ld32(c, p + 0x34);
    c.v0 = ld32(c, alloc + 0);
    st32(c, p + 0x40, call(c, c.v0, 0xC0, ld32(c, alloc + 8)));
    if (ld32(c, p + 0x40) == 0)
    {
        ret(c, 0);
        return;
    }
    alloc = ld32(c, p + 0x34);
    c.v0 = ld32(c, alloc + 0);
    st32(c, p + 0x44, call(c, c.v0, ld32(c, p + 0x8C) << 4, ld32(c, alloc + 8)));
    if (ld32(c, p + 0x44) == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, p + 0x54, ld32(c, p + 0x88) * ld32(c, p + 0x90));
    st32(c, p + 0x58, ld32(c, p + 0x8C));
    st32(c, p + 0x5C, ld32(c, s + 0x2C));
    st32(c, p + 0x4C, p + 0x48);
    st32(c, p + 0x50, call(c, mod(c, stub::GetThreadId)));
    st32(c, p + 0x60, 0);
    st32(c, p + 0x64, 0);

    // which voices: ask the EE side and sleep until it answers
    call(c, mod(c, EeRequest), 0, 0, 0, 0x1E, 0, 0, ld32(c, p + 0x4C), 0);
    call(c, mod(c, stub::SleepThread));
    call(c, mod(c, EeRequest), ld32(c, p + 0x48), ld32(c, p + 0x4C), 0x40, 0x1F, 0, 0, 0, 0);
    call(c, mod(c, stub::SleepThread));
    if ((ld32(c, p + 0x60) == 0 && ld32(c, p + 0x64) == 0) || ld32(c, p + 0x6C) == 0)
    {
        ret(c, 0);
        return;
    }
    for (uint32_t voice = 0, n = 0; voice < 0x30; voice++)
    {
        const bool mine = voice < 0x18 ? (ld32(c, p + 0x60) & (1u << voice)) != 0
                                       : (ld32(c, p + 0x64) & (1u << ((voice - 0x18) & 31))) != 0;
        if (mine)
            st32(c, ld32(c, p + 0x44) + (n++ << 4), voice);
    }
    for (uint32_t i = 0; i < ld32(c, p + 0x8C); i++)
    {
        const uint32_t e = i << 4;
        st32(c, ld32(c, p + 0x44) + e + 4, ld32(c, ld32(c, p + 0x44) + e) >= 0x18 ? 1 : 0);
        st32(c, ld32(c, p + 0x44) + e + 8, ld32(c, ld32(c, p + 0x44) + e) % 0x18);
        const uint32_t v = ld32(c, p + 0x44) + e;
        st32(c, v + 0xC, ld32(c, v + 4) | ld32(c, v + 8) << 1);
    }
    call(c, mod(c, stub::memset), mod(c, g_sampleScratch), 0, 0xC0);
    call(c, mod(c, stub::memset), ld32(c, p + 0x3C), 0, ld32(c, p + 0x8C) << 4);
    call(c, mod(c, SampleVoicesKeyOff), o);
    st32(c, p + 0xF8, 0);
    st32(c, p + 0xFC, 0);
    st32(c, p + 0x114, ld32(c, p + 0x88));
    call(c, mod(c, SampleStartAddrsSet), o);
    call(c, mod(c, SampleQueueNext), o);
    call(c, mod(c, SampleSetRate), o, 0xBB80);
    call(c, mod(c, SamplePitchRestore), o);
    call(c, mod(c, VoicesEndedClear));

    // pan each voice: param { voice +0x3C, kind +0x40, value +0x44 }; kinds 0/1 the left/right volume, 2/3 zero
    const uint32_t param = f + 0x3C;
    auto set = [&](uint32_t kind, uint32_t value) {
        st32(c, param + 4, kind);
        st32(c, param + 8, value);
        call(c, mod(c, SampleVoiceParam), o, param);
    };
    for (uint32_t i = 0; i < ld32(c, p + 0x8C); i++)
    {
        st32(c, param, i);
        if (ld32(c, p + 0x8C) < 2)
        {
            set(0, 0x1000000);
            set(1, 0x1000000);
        }
        else if ((i & 1) == 0)
        {
            set(0, 0x1000000);
            set(1, 0);
        }
        else
        {
            set(0, 0);
            set(1, 0x1000000);
        }
        set(2, 0);
        set(3, 0);
    }

    call(c, mod(c, stub::CpuSuspendIntr), f + 0x38);
    for (uint32_t i = 0; i < ld32(c, p + 0x8C); i++)
    {
        call(c, mod(c, stub::sceSdSetParam), (ld32(c, ld32(c, p + 0x44) + (i << 4) + 0xC) | 0x300) & 0xFFFF, 0x1BFF);
        call(c, mod(c, stub::sceSdSetParam), (ld32(c, ld32(c, p + 0x44) + (i << 4) + 0xC) | 0x400) & 0xFFFF, 7);
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x38));
    st32(c, p + 0x98, 0);
    st32(c, p + 0x100, 0);
    st32(c, p + 0x118, 0);
    st32(c, p + 0x104, 0);
    st32(c, p + 0x108, 0);
    st32(c, p + 0x10C, 0);
    st32(c, p + 0x110, 1);
    st32(c, p + 0xA8, 2);
    st32(c, p + 0xA4, 0);
    st32(c, p + 0xA0, 3);
    st32(c, p + 0x9C, 0);
    call(c, mod(c, PlayerFinished), o);
    ret(c, o);
}
} // namespace fn_rwa_12370_SampleInit

// ===== 12978_SampleDestroy (was 12978_SampleDestroy.cpp) =====
// rwa 0x12978 SampleDestroy(Object *o, a1, a2): the SPU2 sample voice class's destroy. Stops the stream, gives
// back a held block, frees the three tables with the allocator (p[0x34] { alloc, free, param }, p = o + 0x40),
// tells the EE side the voices are free (fn_10EA0 command 0x22, sleeping until it answers), stops the voices, then
// PlayerReleaseBinding (fn_9A20) with o, a1, a2. v0 is its result.
#include "rwa.h"
#include <initializer_list>
namespace fn_rwa_12978_SampleDestroy {
using namespace rwa;

static constexpr uint32_t SampleStreamStop = 0x114BC, SampleBlockRelease = 0x11540, EeRequest = 0x10EA0;
static constexpr uint32_t SampleVoicesKeyOff = 0x11D14, PlayerReleaseBinding = 0x9A20;

IOP_DECOMP(rwa, 0x12978, SampleDestroy)
{
    const uint32_t o = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2), p = o + 0x40;
    frame(c, 0x38);
    call(c, mod(c, SampleStreamStop), o);
    if (ld32(c, p + 0x98) != 0)
        call(c, mod(c, SampleBlockRelease), o);
    for (uint32_t table : {0x3Cu, 0x40u, 0x44u})
    {
        const uint32_t alloc = ld32(c, p + 0x34);
        c.v0 = ld32(c, alloc + 4); // jalr v0
        call(c, c.v0, ld32(c, p + table), ld32(c, alloc + 8));
    }
    call(c, mod(c, EeRequest), ld32(c, p + 0x48), ld32(c, p + 0x4C), 0x40, 0x22, 0, 0, 0, 0);
    call(c, mod(c, stub::SleepThread));
    call(c, mod(c, SampleVoicesKeyOff), o);
    ret(c, call(c, mod(c, PlayerReleaseBinding), o, a1, a2));
}
} // namespace fn_rwa_12978_SampleDestroy

// ===== 12A70_SampleSuspend (was 12A70_SampleSuspend.cpp) =====
// rwa 0x12A70 Object *SampleSuspend(Object *o): the SPU2 sample voice class's per-pass step (its suspend slot).
// Nothing happens unless o[0x64] > 0. The state o[0x68] (3-8, by a jump table at 0x1DA54) moves on by the
// request o[0x60] (1 stop, 2 play, 3 pause); p = o + 0x40:
//   3 stopped: the volumes set once (p[0x110]); unless asked to stop, becomes 4 and goes on as 4
//   4 starting: the pitch zeroed once; when the stream has data (SampleStreamTick): on pause and the stream held,
//     5; on play, the voices started (fresh: pitch, start addresses, key on) or resumed (volumes, pitch) and 6.
//     Without data p[0x104] = (played slot == filled slot). Asked to stop: 3
//   5 paused: on stop the voices are keyed off, 3 (p[0x110] cleared); on play, started or resumed as in 4, 6
//   6 playing: the next loop address queued (unless p[0x10C]); stream tick; when the voices reached their end
//     (SampleVoicesCheck): stream tick, the pitch set again when p[0x118] asked, and when the played slot caught
//     up the volumes are muted (0x27614) and 7; then on pause muted and 4, on stop keyed off and 8
//   7 starved: the pitch zeroed once; with data again and asked to play: volumes and pitch back, 6; on pause 4;
//     on stop keyed off and 8
//   8 stopping: when the voices are silent, 3
// Returns o.
#include "rwa.h"
namespace fn_rwa_12A70_SampleSuspend {
using namespace rwa;

static constexpr uint32_t SampleVolumesSet = 0x11F08, SamplePitchZero = 0x11D4C, SampleStreamTick = 0x1160C;
static constexpr uint32_t SampleStreamHeld = 0x11764, SamplePitchSet = 0x11E00, SampleStartAddrsSet = 0x11C00;
static constexpr uint32_t SampleVoicesKeyOn = 0x11CAC, SampleVoicesKeyOff = 0x11D14, SamplePitchRestore = 0x11D54;
static constexpr uint32_t SampleQueueNext = 0x11A10, SampleVoicesCheck = 0x11770, SampleVoicesSilent = 0x11D64;
static constexpr uint32_t g_mutedVolumes = 0x27614;

IOP_DECOMP(rwa, 0x12A70, SampleSuspend)
{
    const uint32_t o = arg(c, 0), p = o + 0x40;
    frame(c, 0x20);
    auto state = [&](uint32_t s) { st32(c, o + 0x68, s); };
    // start the voices fresh, or resume them (shared by states 4 and 5)
    auto startOrResume = [&]() {
        if (ld32(c, p + 0x10C) == 0)
        {
            call(c, mod(c, SamplePitchSet), o, ld32(c, p + 0x38));
            call(c, mod(c, SampleStartAddrsSet), o);
            call(c, mod(c, SampleVoicesKeyOn), o);
        }
        else
        {
            call(c, mod(c, SampleVolumesSet), o, ld32(c, p + 0x40));
            call(c, mod(c, SamplePitchRestore), o);
        }
    };
    if (static_cast<int32_t>(ld32(c, o + 0x64)) > 0)
    {
        const uint32_t request = ld32(c, o + 0x60);
        switch (ld32(c, o + 0x68))
        {
        case 3:
            if (ld32(c, p + 0x110) == 0)
            {
                call(c, mod(c, SampleVolumesSet), o, ld32(c, p + 0x40));
                st32(c, p + 0x110, 1);
            }
            if (request == 1)
                break;
            state(4);
            [[fallthrough]];
        case 4:
            if (ld32(c, p + 0x110) == 0)
            {
                call(c, mod(c, SamplePitchZero), o);
                st32(c, p + 0x110, 1);
            }
            if (call(c, mod(c, SampleStreamTick), o) != 0)
            {
                if (request == 3)
                {
                    if (call(c, mod(c, SampleStreamHeld), o) != 0)
                        state(5);
                }
                else if (request == 2)
                {
                    startOrResume();
                    state(6);
                }
            }
            else
                st32(c, p + 0x104, ld32(c, p + 0xFC) == ld32(c, p + 0xF8) ? 1 : 0);
            if (request == 1)
                state(3);
            break;
        case 5:
            if (request == 1)
            {
                call(c, mod(c, SampleVoicesKeyOff), o);
                state(3);
                st32(c, p + 0x110, 0);
            }
            else if (request == 2)
            {
                startOrResume();
                state(6);
            }
            break;
        case 6:
            if (ld32(c, p + 0x10C) == 0)
                call(c, mod(c, SampleQueueNext), o);
            call(c, mod(c, SampleStreamTick), o);
            if (call(c, mod(c, SampleVoicesCheck), o) == 0)
                break;
            call(c, mod(c, SampleStreamTick), o);
            if (ld32(c, p + 0x118) != 0)
            {
                call(c, mod(c, SamplePitchSet), o, ld32(c, p + 0x38));
                st32(c, p + 0x118, 0);
            }
            if (ld32(c, p + 0x104) != 0)
            {
                call(c, mod(c, SampleVolumesSet), o, mod(c, g_mutedVolumes));
                state(7);
            }
            if (request == 3)
            {
                call(c, mod(c, SampleVolumesSet), o, mod(c, g_mutedVolumes));
                state(4);
            }
            else if (request == 1)
            {
                call(c, mod(c, SampleVoicesKeyOff), o);
                state(8);
            }
            break;
        case 7:
            if (ld32(c, p + 0x110) == 0)
            {
                call(c, mod(c, SamplePitchZero), o);
                st32(c, p + 0x110, 1);
            }
            if (call(c, mod(c, SampleStreamTick), o) != 0 && request == 2)
            {
                call(c, mod(c, SampleVolumesSet), o, ld32(c, p + 0x40));
                call(c, mod(c, SamplePitchRestore), o);
                st32(c, p + 0x104, 0);
                state(6);
            }
            if (request == 3)
                state(4);
            if (request == 1)
            {
                call(c, mod(c, SampleVoicesKeyOff), o);
                state(8);
            }
            break;
        case 8:
            if (call(c, mod(c, SampleVoicesSilent), o) != 0)
                state(3);
            break;
        default:
            break;
        }
    }
    ret(c, o);
}
} // namespace fn_rwa_12A70_SampleSuspend

// ===== 12DFC_SampleDefaults (was 12DFC_SampleDefaults.cpp) =====
// rwa 0x12DFC Object *SampleDefaults(Object *o, SampleSettings *s): the SPU2 sample voice class's default settings:
// no end callback (s[0x24] / s[0x28]), the allocator 0x1E0A0 at s[0x20], s[0x1C] = 0, s[0x2C] = 3; then the
// player's defaults (fn_99F4) and s[0] = 1, s[4] = 0, s[0xC] = 4 (slots). Returns o.
#include "rwa.h"
namespace fn_rwa_12DFC_SampleDefaults {
using namespace rwa;

static constexpr uint32_t PlayerDefaults = 0x99F4, s_defaultAllocator = 0x1E0A0;

IOP_DECOMP(rwa, 0x12DFC, SampleDefaults)
{
    const uint32_t o = arg(c, 0), s = arg(c, 1);
    frame(c, 0x20);
    st32(c, s + 0x1C, 0);
    st32(c, s + 0x20, mod(c, s_defaultAllocator));
    st32(c, s + 0x24, 0);
    st32(c, s + 0x28, 0);
    st32(c, s + 0x2C, 3);
    call(c, mod(c, PlayerDefaults), o, s);
    st32(c, s + 4, 0);
    st32(c, s + 0, 1);
    st32(c, s + 0xC, 4);
    ret(c, o);
}
} // namespace fn_rwa_12DFC_SampleDefaults

// ===== 12E64_SampleSetRate (was 12E64_SampleSetRate.cpp) =====
// rwa 0x12E64 SampleSetRate(Object *o, uint32_t rate): keeps the sample rate (o[0x78]); while playing (state 6)
// the pitch is set at once (SamplePitchSet, its v0), otherwise p[0x118] asks for it later (v0 untouched).
#include "rwa.h"
namespace fn_rwa_12E64_SampleSetRate {
using namespace rwa;

static constexpr uint32_t SamplePitchSet = 0x11E00;

IOP_DECOMP(rwa, 0x12E64, SampleSetRate)
{
    const uint32_t o = arg(c, 0), rate = arg(c, 1);
    frame(c, 0x18);
    st32(c, o + 0x78, rate);
    if (ld32(c, o + 0x68) == 6)
        ret(c, call(c, mod(c, SamplePitchSet), o, rate, ld32(c, o + 0x68), o + 0x40));
    else
        st32(c, o + 0x40 + 0x118, 1);
}
} // namespace fn_rwa_12E64_SampleSetRate

// ===== 12EA8_SampleVoiceParam (was 12EA8_SampleVoiceParam.cpp) =====
// rwa 0x12EA8 SampleVoiceParam(Object *o, const VoiceParam *v): sets one level of a voice. v = { voice index i,
// kind (0 left dry, 1 right dry, 2 left wet, 3 right wet), level (0x1000000 = full) }; levels are kept in o[0x7C]
// (4 words per voice). For the voice's side (kind & 1) the dry level, or the wet one when there is no dry, gives
// the SPU2 volume (level >> 10, less one when not 0), kept in the volume table p[0x40] (two halfwords per voice).
// With interrupts off the voice's dry / wet mix switches for that side (VMIXL 0x1800 / VMIXEL 0x1900, or VMIXR
// 0x1A00 / VMIXER 0x1B00) are set by which levels are not 0, and unless paused (request 3) the volume is set at
// once (VOLL / VOLR). v0 is CpuResumeIntr's.
#include "rwa.h"
namespace fn_rwa_12EA8_SampleVoiceParam {
using namespace rwa;

static constexpr uint32_t SpuSwitchSetBit = 0x11E94;

IOP_DECOMP(rwa, 0x12EA8, SampleVoiceParam)
{
    const uint32_t o = arg(c, 0), v = arg(c, 1), p = o + 0x40;
    const uint32_t f = frame(c, 0x30);
    const uint32_t kind = ld32(c, v + 4), i = ld32(c, v + 0);
    st32(c, ld32(c, o + 0x7C) + ((i * 4 + kind) << 2), ld32(c, v + 8));
    const uint32_t side = ld32(c, o + 0x7C) + ((i * 4 + (kind & 1)) << 2);
    const uint32_t dry = ld32(c, side), wet = ld32(c, side + 8);
    const uint32_t dryOn = dry != 0 ? 1 : 0, wetOn = wet != 0 ? 1 : 0;
    uint32_t volume = (dry != 0 ? dry : wet) >> 10;
    if (volume != 0)
        volume--;
    st16(c, ld32(c, p + 0x40) + ((ld32(c, v + 0) * 2 + (ld32(c, v + 4) & 1)) << 1), volume);
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x2C);
    auto entry = [&]() { return ld32(c, p + 0x44) + (ld32(c, v + 0) << 4); };
    if (ld32(c, v + 4) & 1)
    {
        call(c, mod(c, SpuSwitchSetBit), ld32(c, entry() + 4) | 0x1A00, dryOn, ld32(c, entry() + 8));
        call(c, mod(c, SpuSwitchSetBit), ld32(c, entry() + 4) | 0x1B00, wetOn, ld32(c, entry() + 8));
        if (ld32(c, p + 0x20) != 3)
            call(c, mod(c, stub::sceSdSetParam), (ld32(c, entry() + 0xC) | 0x100) & 0xFFFF, volume & 0xFFFF);
    }
    else
    {
        call(c, mod(c, SpuSwitchSetBit), ld32(c, entry() + 4) | 0x1800, dryOn, ld32(c, entry() + 8));
        call(c, mod(c, SpuSwitchSetBit), ld32(c, entry() + 4) | 0x1900, wetOn, ld32(c, entry() + 8));
        if (ld32(c, p + 0x20) != 3)
            call(c, mod(c, stub::sceSdSetParam), ld16(c, entry() + 0xC), volume & 0xFFFF);
    }
    ret(c, call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x2C)));
}
} // namespace fn_rwa_12EA8_SampleVoiceParam

// ===== 1312C_SampleStop (was 1312C_SampleStop.cpp) =====
// rwa 0x1312C SampleStop(Object *o, int now): makes the stream end after the slots it holds (o[0x154] =
// o[0xC8]) and takes the "held" flag (8) off a held block. With now set it also stops at once: the voices are keyed
// off (state 6 goes to 8 to wait for silence; states 4, 5 and 7 go straight to 3; by a jump table at 0x1DA6C), the
// stream is stopped, a held block given back and the slot positions reset (p[0x110] = 1, volumes to be set).
#include "rwa.h"
namespace fn_rwa_1312C_SampleStop {
using namespace rwa;

static constexpr uint32_t SampleVoicesKeyOff = 0x11D14, SampleStreamStop = 0x114BC, SampleBlockRelease = 0x11540;

IOP_DECOMP(rwa, 0x1312C, SampleStop)
{
    const uint32_t o = arg(c, 0), now = arg(c, 1), p = o + 0x40;
    frame(c, 0x20);
    st32(c, o + 0x154, ld32(c, o + 0xC8));
    const uint32_t held = ld32(c, o + 0xD8);
    if (held != 0)
        st32(c, held, ld32(c, held) & ~8u);
    if (now == 0)
        return;
    switch (ld32(c, o + 0x68))
    {
    case 6:
        call(c, mod(c, SampleVoicesKeyOff), o);
        st32(c, o + 0x68, 8);
        break;
    case 4:
    case 5:
    case 7:
        call(c, mod(c, SampleVoicesKeyOff), o);
        st32(c, o + 0x68, 3);
        break;
    default:
        break;
    }
    call(c, mod(c, SampleStreamStop), o);
    if (ld32(c, p + 0x98) != 0)
        call(c, mod(c, SampleBlockRelease), o);
    st32(c, p + 0x108, 0);
    st32(c, p + 0xF8, 0);
    st32(c, p + 0xFC, 0);
    st32(c, p + 0x100, 0);
    st32(c, p + 0x10C, 0);
    st32(c, p + 0x110, 1);
}
} // namespace fn_rwa_1312C_SampleStop

// ===== 1321C_SampleCmdSetRate (was 1321C_SampleCmdSetRate.cpp) =====
// rwa 0x1321C Object *SampleCmdSetRate(Object *o, a1, const uint32_t *rate): the "set rate" port entry. Keeps the
// rate (o[0x78]); while playing (state 6) the pitch is set at once, otherwise p[0x118] asks for it later.
// Returns o.
#include "rwa.h"
namespace fn_rwa_1321C_SampleCmdSetRate {
using namespace rwa;

static constexpr uint32_t SamplePitchSet = 0x11E00;

IOP_DECOMP(rwa, 0x1321C, SampleCmdSetRate)
{
    const uint32_t o = arg(c, 0), rate = ld32(c, arg(c, 2));
    frame(c, 0x18);
    st32(c, o + 0x78, rate);
    if (ld32(c, o + 0x68) == 6)
        call(c, mod(c, SamplePitchSet), o, rate, o + 0x40, arg(c, 3));
    else
        st32(c, o + 0x40 + 0x118, 1);
    ret(c, o);
}
} // namespace fn_rwa_1321C_SampleCmdSetRate

// ===== 13274_SampleCmdGetRate (was 13274_SampleCmdGetRate.cpp) =====
// rwa 0x13274 Object *SampleCmdGetRate(Object *o, a1, uint32_t *rate): the "get rate" port entry: *rate =
// o[0x78]. Returns o.
#include "rwa.h"
namespace fn_rwa_13274_SampleCmdGetRate {
using namespace rwa;

IOP_DECOMP(rwa, 0x13274, SampleCmdGetRate)
{
    const uint32_t o = arg(c, 0);
    st32(c, arg(c, 2), ld32(c, o + 0x78));
    ret(c, o);
}
} // namespace fn_rwa_13274_SampleCmdGetRate

// ===== 13284_SampleCmdVoiceParam (was 13284_SampleCmdVoiceParam.cpp) =====
// rwa 0x13284 Object *SampleCmdVoiceParam(Object *o, a1, const VoiceParam *v): the "voice level" port entry:
// SampleVoiceParam(o, v). Returns o.
#include "rwa.h"
namespace fn_rwa_13284_SampleCmdVoiceParam {
using namespace rwa;

static constexpr uint32_t SampleVoiceParam = 0x12EA8;

IOP_DECOMP(rwa, 0x13284, SampleCmdVoiceParam)
{
    const uint32_t o = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, SampleVoiceParam), o, arg(c, 2), arg(c, 2), arg(c, 3));
    ret(c, o);
}
} // namespace fn_rwa_13284_SampleCmdVoiceParam

// ===== 132B0_SampleCmdGetPosition (was 132B0_SampleCmdGetPosition.cpp) =====
// rwa 0x132B0 Object *SampleCmdGetPosition(Object *o, a1, uint32_t **out): the "position" port entry. While
// playing (state 6) the played position is updated first (SampleLoopPosition); *out = &p[0x9C]. Returns o.
#include "rwa.h"
namespace fn_rwa_132B0_SampleCmdGetPosition {
using namespace rwa;

static constexpr uint32_t SampleLoopPosition = 0x11920;

IOP_DECOMP(rwa, 0x132B0, SampleCmdGetPosition)
{
    const uint32_t o = arg(c, 0), out = arg(c, 2), p = o + 0x40;
    frame(c, 0x20);
    if (ld32(c, o + 0x68) == 6)
        call(c, mod(c, SampleLoopPosition), o, arg(c, 1), out, arg(c, 3));
    st32(c, out, p + 0x9C);
    ret(c, o);
}
} // namespace fn_rwa_132B0_SampleCmdGetPosition

// ===== 13308_SampleCmdRequest (was 13308_SampleCmdRequest.cpp) =====
// rwa 0x13308 Object *SampleCmdRequest(Object *o, a1, const uint32_t *request): the "request" port entry: o[0x60]
// = *request (1 stop, 2 play, 3 pause; SampleSuspend acts on it). Returns o.
#include "rwa.h"
namespace fn_rwa_13308_SampleCmdRequest {
using namespace rwa;

IOP_DECOMP(rwa, 0x13308, SampleCmdRequest)
{
    const uint32_t o = arg(c, 0);
    st32(c, o + 0x60, ld32(c, arg(c, 2)));
    ret(c, o);
}
} // namespace fn_rwa_13308_SampleCmdRequest

// ===== 13318_SampleCmdStop (was 13318_SampleCmdStop.cpp) =====
// rwa 0x13318 Object *SampleCmdStop(Object *o, a1, const uint32_t *now): the "stop" port entry: SampleStop(o,
// *now). Returns o.
#include "rwa.h"
namespace fn_rwa_13318_SampleCmdStop {
using namespace rwa;

static constexpr uint32_t SampleStop = 0x1312C;

IOP_DECOMP(rwa, 0x13318, SampleCmdStop)
{
    const uint32_t o = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, SampleStop), o, ld32(c, arg(c, 2)), arg(c, 2), arg(c, 3));
    ret(c, o);
}
} // namespace fn_rwa_13318_SampleCmdStop

// ===== 13344_StreamClassCreate (was 13344_StreamClassCreate.cpp) =====
// rwa 0x13344 Class *StreamClassCreate(void): makes the stream player class under the root class (g_rootClass)
// (ClassCreate with 12 and the statics 0x27770 / 0x27758 / 0x27750, hint 0x3080E), sets it up
// (StreamClassSetup) and gives it its ports (ClassSetPorts: 5 outputs at 0x1EA1C, 5 inputs at 0x1EA94). Its
// default port is fn_32B0's. When the ports or the default port fail the class is dropped and 0 returned.
// Returns the class, or 0.
#include "rwa.h"
namespace fn_rwa_13344_StreamClassCreate {
using namespace rwa;

static constexpr uint32_t ClassCreate = 0x3E98, ClassSetPorts = 0x4ACC, ClassDrop = 0x426C;
static constexpr uint32_t StreamClassSetup = 0x13418, DefaultPortFn = 0x32B0, ClassSetDefaultPort = 0x4474;
static constexpr uint32_t g_streamA = 0x27770, g_streamB = 0x27758, g_streamC = 0x27750;
static constexpr uint32_t s_streamPlayerOutputs = 0x1EA1C, s_streamPlayerInputs = 0x1EA94;

IOP_DECOMP(rwa, 0x13344, StreamClassCreate)
{
    frame(c, 0x20);
    const uint32_t cls = call(c, mod(c, ClassCreate), ld32(c, mod(c, g_rootClass)), 0xC, mod(c, g_streamA),
                              mod(c, g_streamB), mod(c, g_streamC), 0x3080E);
    if (cls == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, StreamClassSetup), cls);
    if (call(c, mod(c, ClassSetPorts), cls, mod(c, s_streamPlayerOutputs), 5, mod(c, s_streamPlayerInputs), 5) == 0)
    {
        call(c, mod(c, ClassDrop), cls);
        ret(c, 0);
        return;
    }
    const uint32_t port = call(c, mod(c, DefaultPortFn));
    if (port == 0)
    {
        call(c, mod(c, ClassDrop), cls);
        ret(c, 0);
        return;
    }
    call(c, mod(c, ClassSetDefaultPort), cls, port);
    ret(c, cls);
}
} // namespace fn_rwa_13344_StreamClassCreate

// ===== 13418_StreamClassSetup (was 13418_StreamClassSetup.cpp) =====
// rwa 0x13418 StreamClassSetup(Class *cls): fills in the stream player class: its GUID (0x1DA84), data 0x200
// bytes aligned to 0x40, init StreamPlayerInit, suspend StreamPlayerSuspend, destroy StreamPlayerDestroy, defaults
// StreamPlayerDefaults, 0x58 bytes of settings, and +0x54 = 0x1EB14. Unlike the other class setups it leaves the
// resume slot (+0x30) as it was. The inlined log2 macro is evaluated once here (no side effects; see
// SampleClassSetup). v0 is left as LowestSetBit's result.
#include "rwa.h"
namespace fn_rwa_13418_StreamClassSetup {
using namespace rwa;

static constexpr uint32_t IdentityInitNamed = 0x44CC;
static constexpr uint32_t StreamPlayerInit = 0x136F8, StreamPlayerDestroy = 0x138AC, StreamPlayerSuspend = 0x139D4,
                          StreamPlayerDefaults = 0x13BD0;
static constexpr uint32_t s_streamPlayerGuid = 0x1DA84, s_streamPlayerInfo = 0x1EB14;

IOP_DECOMP(rwa, 0x13418, StreamClassSetup)
{
    const uint32_t cls = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, IdentityInitNamed), cls, mod(c, s_streamPlayerGuid), 0);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0xF0000000u);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | 0x200);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0x0FFFFFFFu);
    const uint32_t log2 = TableLog2(c, LowestBit16(c, 0x40));
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | log2 << 28);
    st32(c, cls + rwclass::init, mod(c, StreamPlayerInit));
    st32(c, cls + rwclass::destroy, mod(c, StreamPlayerDestroy));
    st32(c, cls + rwclass::suspend, mod(c, StreamPlayerSuspend));
    st32(c, cls + rwclass::defaults, mod(c, StreamPlayerDefaults));
    st16(c, cls + rwclass::settingsSize, 0x58);
    st32(c, cls + 0x54, mod(c, s_streamPlayerInfo));
}
} // namespace fn_rwa_13418_StreamClassSetup

// ===== 136F8_StreamPlayerInit (was 136F8_StreamPlayerInit.cpp) =====
// rwa 0x136F8 Object *StreamPlayerInit(Object *o, parent, const StreamPlayerSettings *s, a3, arg4): the stream
// player class's init. Builds RwsStreamCreate settings on the stack from s[0x1C..0x54] (the same words, in the same
// order) with the start callback StreamPlayerStarted and o as its argument; makes an empty block ring at o+0x210;
// takes o off the list it is on (link at +0x14); then the play state (PlayerInit), the stream at o+0x74
// (RwsStreamCreate) and a binding of the port with GUID 0x1D7D0 to o's class (s[0x14], s[0x18]) at o+0x70.
// Returns o, or 0.
#include "rwa.h"
namespace fn_rwa_136F8_StreamPlayerInit {
using namespace rwa;

static constexpr uint32_t RingInit = 0x9D44, PlayerInit = 0x97FC, RwsStreamCreate = 0x6C, PortFind = 0x7264,
                          PortConnect = 0x6940, StreamPlayerStarted = 0x13910;
static constexpr uint32_t s_streamPortGuid = 0x1D7D0;

IOP_DECOMP(rwa, 0x136F8, StreamPlayerInit)
{
    const uint32_t o = arg(c, 0), parent = arg(c, 1), s = arg(c, 2), a3 = arg(c, 3), arg4 = arg(c, 4);
    const uint32_t f = frame(c, 0x78);
    const uint32_t b = f + 0x34; // the RwsStreamCreate settings
    static const uint8_t order[][2] = {{0x00, 0x1C}, {0x18, 0x34}, {0x1C, 0x38}, {0x08, 0x24}, {0x10, 0x2C},
                                       {0x14, 0x30}, {0x0C, 0x28}, {0x04, 0x20}, {0x38, 0x54}, {0x34, 0x50},
                                       {0x30, 0x4C}, {0x20, 0x3C}};
    for (const auto &w : order)
        st32(c, b + w[0], ld32(c, s + w[1]));
    st32(c, b + 0x3C, mod(c, StreamPlayerStarted));
    st32(c, b + 0x40, o);
    st32(c, b + 0x24, ld32(c, s + 0x40));
    st32(c, b + 0x2C, ld32(c, s + 0x48));
    st32(c, b + 0x28, ld32(c, s + 0x44));
    call(c, mod(c, RingInit), o + 0x210, 0, 0);
    if (ld32(c, o + 0x14) != 0)
    {
        st32(c, ld32(c, o + 0x18), ld32(c, o + 0x14));
        st32(c, ld32(c, o + 0x14) + 4, ld32(c, o + 0x18));
        st32(c, o + 0x18, 0);
        st32(c, o + 0x14, 0);
    }
    if (call(c, mod(c, PlayerInit), o, parent, s, a3, arg4) == 0 || call(c, mod(c, RwsStreamCreate), o + 0x74, b) == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t port = call(c, mod(c, PortFind), mod(c, s_streamPortGuid));
    st32(c, o + 0x70, call(c, mod(c, PortConnect), port, ld32(c, o + 0), ld32(c, s + 0x14), ld32(c, s + 0x18)));
    ret(c, o);
}
} // namespace fn_rwa_136F8_StreamPlayerInit

// ===== 138AC_StreamPlayerDestroy (was 138AC_StreamPlayerDestroy.cpp) =====
// rwa 0x138AC StreamPlayerDestroy(Object *o, a1, a2): the stream player class's destroy. Stops the stream
// (StreamPlayerStop with 1), lets go of the port binding (PortRelease o[0x70]), destroys the stream (fn_4B8),
// then PlayerReleaseBinding with o, a1, a2. v0 is its result.
#include "rwa.h"
namespace fn_rwa_138AC_StreamPlayerDestroy {
using namespace rwa;

static constexpr uint32_t StreamPlayerStop = 0x13FC4, PortRelease = 0x6C60, RwsStreamDestroy = 0x4B8,
                          PlayerReleaseBinding = 0x9A20;

IOP_DECOMP(rwa, 0x138AC, StreamPlayerDestroy)
{
    const uint32_t o = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2);
    frame(c, 0x20);
    call(c, mod(c, StreamPlayerStop), o, 1, a2, arg(c, 3));
    call(c, mod(c, PortRelease), ld32(c, o + 0x70));
    call(c, mod(c, RwsStreamDestroy), o + 0x74);
    ret(c, call(c, mod(c, PlayerReleaseBinding), o, a1, a2));
}
} // namespace fn_rwa_138AC_StreamPlayerDestroy

// ===== 13910_StreamPlayerStarted (was 13910_StreamPlayerStarted.cpp) =====
// rwa 0x13910 StreamPlayerStarted(Stream *st, int failed, Object *o): the stream's start callback. A failed start
// sets the state to 1. Otherwise the block ring at o+0x210 is built over o[0x1D8] entries (20 bytes each
// at o[0x20C]; block records of 16 bytes at o[0x208]): each entry { 0, o, the stream's data (st[0x118] +0x20),
// its block record, the done callback o+0x218 }, each block record +4 = 3 and +0xC = 2; the done callback is
// StreamPlayerBlockDone with o. Then RingInit. Either way the pass
// ends with PlayerFinished (its v0).
#include "rwa.h"
namespace fn_rwa_13910_StreamPlayerStarted {
using namespace rwa;

static constexpr uint32_t RingInit = 0x9D44, PlayerFinished = 0x98BC, StreamPlayerBlockDone = 0x13CB4;

IOP_DECOMP(rwa, 0x13910, StreamPlayerStarted)
{
    const uint32_t st = arg(c, 0), failed = arg(c, 1), o = arg(c, 2);
    frame(c, 0x18);
    if (failed != 0)
    {
        st32(c, o + 0x68, 1);
        ret(c, call(c, mod(c, PlayerFinished), o));
        return;
    }
    const uint32_t records = ld32(c, o + 0x208), count = ld32(c, o + 0x1D8), entries = ld32(c, o + 0x20C);
    st32(c, o + 0x218, mod(c, StreamPlayerBlockDone));
    st32(c, o + 0x21C, o);
    for (uint32_t i = 0; i < count; i++)
    {
        const uint32_t e = entries + i * 20, rec = records + (i << 4);
        st32(c, e + 0x0, 0);
        st32(c, e + 0x4, o);
        st32(c, e + 0x10, o + 0x218);
        st32(c, e + 0x8, ld32(c, ld32(c, st + 0x118) + 0x20));
        st32(c, e + 0xC, rec);
        st32(c, rec + 4, 3);
        st32(c, rec + 0xC, 2);
    }
    call(c, mod(c, RingInit), o + 0x210, entries, count);
    ret(c, call(c, mod(c, PlayerFinished), o));
}
} // namespace fn_rwa_13910_StreamPlayerStarted

// ===== 139D4_StreamPlayerSuspend (was 139D4_StreamPlayerSuspend.cpp) =====
// rwa 0x139D4 Object *StreamPlayerSuspend(Object *o): the stream player class's per-pass step. By the request
// o[0x60]: 1 (stop) stops the player unless it is stopped (state 3); 2 (play) stops it first unless it plays
// (states 6, 7), then the state becomes 7 (starved) or 6: with stream flag 0x10000 by the current block's flags (1
// or 4 set: 7), otherwise 7 when the read and play positions meet on a block marked 1; 2 and 3 (pause) then step
// the stream (fn_2378): on its answer 3 or 4 a pausing player (state 4) is stopped, and on 4 a playing request
// becomes a stop; then fn_1420. Other requests do nothing. Returns o.
#include "rwa.h"
namespace fn_rwa_139D4_StreamPlayerSuspend {
using namespace rwa;

static constexpr uint32_t PlayerStop = 0x9968, StreamStep = 0x2378, StreamAfterStep = 0x1420;

IOP_DECOMP(rwa, 0x139D4, StreamPlayerSuspend)
{
    const uint32_t o = arg(c, 0), st = o + 0x74;
    frame(c, 0x20);
    const uint32_t request = ld32(c, o + 0x60);
    if (request == 1)
    {
        if (ld32(c, o + 0x68) != 3)
            call(c, mod(c, PlayerStop), o);
        ret(c, o);
        return;
    }
    if (request != 3 && request != 2)
    {
        ret(c, o);
        return;
    }
    if (request == 2)
    {
        if (ld32(c, o + 0x68) - 6 >= 2)
            call(c, mod(c, PlayerStop), o);
        bool starved = false;
        if (ld32(c, st + 0x188) & 0x10000)
        {
            const uint32_t flags = ld32(c, st + 0x16C) + 0x10;
            starved = (ld32(c, flags + ld32(c, st + 0x178) * 20) & 1) != 0 ||
                      (ld32(c, flags + ld32(c, st + 0x178) * 20) & 4) != 0;
        }
        else
        {
            const uint32_t read = ld32(c, st + 0x14C);
            if (ld32(c, st + 0x154) == read && ld32(c, read * 20 + ld32(c, st + 0x148) + 0x10) == 1)
                starved = true;
        }
        st32(c, o + 0x68, starved ? 7 : 6);
    }
    const uint32_t answer = call(c, mod(c, StreamStep), st);
    if (answer == 3 || answer == 4)
    {
        if (ld32(c, o + 0x68) == 4)
            call(c, mod(c, PlayerStop), o);
        if (answer == 4 && ld32(c, o + 0x60) == 2)
        {
            st32(c, o + 0x60, 1);
            call(c, mod(c, PlayerStop), o);
        }
    }
    call(c, mod(c, StreamAfterStep), st);
    ret(c, o);
}
} // namespace fn_rwa_139D4_StreamPlayerSuspend

// ===== 13BD0_StreamPlayerDefaults (was 13BD0_StreamPlayerDefaults.cpp) =====
// rwa 0x13BD0 Object *StreamPlayerDefaults(Object *o, StreamPlayerSettings *s): the stream player class's default
// settings: the player's defaults (PlayerDefaults), s[0] = 0, then StreamSettingsInit's defaults copied into
// s[0x1C..0x54] (every word but s[0x4C], which keeps what it had). Returns o.
#include "rwa.h"
namespace fn_rwa_13BD0_StreamPlayerDefaults {
using namespace rwa;

static constexpr uint32_t PlayerDefaults = 0x99F4, StreamSettingsInit = 0x14;

IOP_DECOMP(rwa, 0x13BD0, StreamPlayerDefaults)
{
    const uint32_t o = arg(c, 0), s = arg(c, 1);
    const uint32_t f = frame(c, 0x68);
    const uint32_t b = f + 0x24;
    call(c, mod(c, PlayerDefaults), o, s);
    st32(c, s + 0, 0);
    call(c, mod(c, StreamSettingsInit), b);
    static const uint8_t order[][2] = {{0x1C, 0x00}, {0x34, 0x18}, {0x38, 0x1C}, {0x24, 0x08}, {0x2C, 0x10},
                                       {0x30, 0x14}, {0x28, 0x0C}, {0x20, 0x04}, {0x54, 0x38}, {0x50, 0x34},
                                       {0x3C, 0x20}, {0x40, 0x24}, {0x48, 0x2C}, {0x44, 0x28}};
    for (const auto &w : order)
        st32(c, s + w[0], ld32(c, b + w[1]));
    ret(c, o);
}
} // namespace fn_rwa_13BD0_StreamPlayerDefaults

// ===== 13CB4_StreamPlayerBlockDone (was 13CB4_StreamPlayerBlockDone.cpp) =====
// rwa 0x13CB4 StreamPlayerBlockDone(RingEntry *e, Object *o): a block of the ring finished playing. When the entry
// is marked as the stream's last (flag 8) the mark is taken off and the player is set to mode 1 (stop,
// PlayerSetMode). Then the stream frees the block's data (fn_21D8 with e[4]) and the entry leaves the ring
// (RingPop, its v0).
#include "rwa.h"
namespace fn_rwa_13CB4_StreamPlayerBlockDone {
using namespace rwa;

static constexpr uint32_t PlayerSetMode = 0x9A74, StreamBlockFree = 0x21D8, RingPop = 0x9DC4;

IOP_DECOMP(rwa, 0x13CB4, StreamPlayerBlockDone)
{
    const uint32_t e = arg(c, 0), o = arg(c, 1);
    const uint32_t f = frame(c, 0x28);
    if (ld32(c, e) & 8)
    {
        st32(c, e, ld32(c, e) & ~8u);
        st32(c, f + 0x24, 1);
        call(c, mod(c, PlayerSetMode), o, 0, f + 0x24);
    }
    call(c, mod(c, StreamBlockFree), o + 0x74, ld32(c, e + 4));
    ret(c, call(c, mod(c, RingPop), o + 0x210, e));
}
} // namespace fn_rwa_13CB4_StreamPlayerBlockDone

// ===== 13D28_StreamPlayerNextBlock (was 13D28_StreamPlayerNextBlock.cpp) =====
// rwa 0x13D28 RingEntry *StreamPlayerNextBlock(Object *o): takes the stream's next block for the ring. Returns 0
// when the ring is full (count byte o+0x211 == size byte o+0x213) or the stream has no block ready (fn_1EE0).
// Otherwise the ring's next entry (RingPush) gets the block (e[4]); its block record: kind 2 (+0xC), the block
// number (the block's address less the stream's data start st[0x118] +0x10, / 32) and the block's bytes
// (fn_2E4C). When the stream is at its end (st[0xFC] == 0) and not looping (flag 0x4000 off at st[0x188]) the
// entry is marked as the last (flag 8). Returns the entry.
// (The original first tests state == 3 and then, inside that, state == 8, which can never both hold.)
#include "rwa.h"
namespace fn_rwa_13D28_StreamPlayerNextBlock {
using namespace rwa;

static constexpr uint32_t StreamNextBlock = 0x1EE0, RingPush = 0x9D5C, StreamBlockBytes = 0x2E4C;

IOP_DECOMP(rwa, 0x13D28, StreamPlayerNextBlock)
{
    const uint32_t o = arg(c, 0), st = o + 0x74;
    const uint32_t f = frame(c, 0x28);
    if (ld8(c, o + 0x211) == ld8(c, o + 0x213))
    {
        ret(c, 0);
        return;
    }
    const uint32_t block = call(c, mod(c, StreamNextBlock), st, f + 0x24);
    if (block == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t e = call(c, mod(c, RingPush), o + 0x210);
    st32(c, e + 4, block);
    st32(c, ld32(c, e + 0xC) + 0xC, 2);
    st32(c, ld32(c, e + 0xC), (ld32(c, ld32(c, f + 0x24)) - ld32(c, ld32(c, st + 0x118) + 0x10)) >> 5);
    st32(c, ld32(c, e + 0xC) + 8, call(c, mod(c, StreamBlockBytes), st, ld32(c, f + 0x24), 0));
    if (ld32(c, st + 0xFC) == 0 && (ld32(c, st + 0x188) & 0x4000) == 0)
        st32(c, e, ld32(c, e) | 8);
    ret(c, e);
}
} // namespace fn_rwa_13D28_StreamPlayerNextBlock
