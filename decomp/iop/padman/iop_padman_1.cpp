// IOP module padman, part 1 of 3 (71 functions), in offset order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   00000_PadTakeActRequest
//   0006C_WaitEvent
//   000E4_VblankThreadsAlive
//   00164_VblankDelete
//   001A8_PadThreadsDone
//   002D8_PadDeleteThreads
//   00340_DmaDone
//   00360_SendPadStates
//   008B4_ShiftReply
//   00910_VblankStart
//   00924_VblankEnd
//   00A10_TransferThread
//   00A54_MainThread
//   00D98_PadPoll
//   00F74_PadReadId
//   01140_PadEnterConfig
//   012AC_PadExitConfig
//   01414_PadSetMainMode
//   0159C_PadSetActAlign
//   0172C_PadQueryModel
//   01910_PadQueryAct
//   01AC4_PadQueryComb
//   01C78_PadQueryMode
//   01E1C_PadSetButtonInfo
//   01FA0_PadQueryButtonMask
//   0214C_PadSetButtonMask
//   022DC_ActPowerOthers
//   02448_ActLimitPower
//   02574_PadReadyThread
//   02704_PadSetupThread
//   02C54_MainModeThread
//   02D8C_ActAlignThread
//   02EC4_ButtonInfoThread
//   03068_ButtonInfoOnlyThread
//   031BC_TimerStart
//   032BC_ParseArgs
//   03448_start
//   03590_PadEnd2
//   035B0_PadInit
//   03858_PadEnd
//   039CC_PadPortOpen
//   03C78_PadPortClose
//   03D48_PadGetState
//   04114_PadGetType
//   04158_PadInfoAct
//   04258_PadInfoComb
//   04344_PadInfoMode
//   0447C_PadSetActDirect
//   0453C_PadRequestMainMode
//   045EC_PadRequestActAlign
//   046A0_PadRequestButtonInfo
//   04768_PadRequestMode
//   0484C_PadModeInfo
//   048F0_PadPortMax
//   048F8_PadSlotMax
//   04918_PadModVersion
//   04928_PadSetDebug
//   04938_PadSetUseSifCmd
//   04950_PadPortMask
//   04968_TdsInit
//   049D8_TdSetId
//   04A18_TdSetActive
//   04A64_TdActive
//   04AA4_TdSetMode
//   04AF0_TdMode
//   04B30_TdQueue
//   04C4C_TdResult
//   04DF8_TransferSlot
//   050B0_SelectSlot
//   05194_TransferAll
//   05250_TdSetCtrl1

// ===== 00000_PadTakeActRequest (was 00000_PadTakeActRequest.cpp) =====
// padman 0x0000 PadTakeActRequest(): the pad's two actuator request slots (+0x80 and +0xA0, 0x20 bytes each: +0 counter, +4 pending, +0xC
// the six bytes): takes the one with the larger counter (+0xA0 unless +0x80's is larger or equal) and, when it is
// pending, hands its bytes to PadSetActDirect and clears it. Returns which slot (0 or 1).
#include "padman.h"
namespace fn_padman_00000_PadTakeActRequest {
using namespace padman;

IOP_DECOMP(padman, 0x0000, PadTakeActRequest)
{
    frame(c, 0x20);
    const uint32_t p = arg(c, 0);
    const uint32_t which = ld32(c, p + 0x80) < ld32(c, p + 0xA0) ? 1 : 0;
    const uint32_t r = p + 0x80 + which * 0x20;
    if (ld32(c, r + 0x4) != 0)
    {
        call(c, mod(c, 0x0447C), ld16(c, p + 0x1AC), ld16(c, p + 0x1AE), r + 0xC); // PadSetActDirect
        st32(c, r + 0x4, 0);
    }
    ret(c, which);
}
} // namespace fn_padman_00000_PadTakeActRequest

// ===== 0006C_WaitEvent (was 0006C_WaitEvent.cpp) =====
// padman 0x006C WaitEvent(): waits for any of `bits` on an event flag (or bit 0x1000, "exit": then the thread sets 0x1000
// again for whoever waits next and exits), then clears the bits it waited for. The mode and result arguments the
// callers pass are not used.
#include "padman.h"
namespace fn_padman_0006C_WaitEvent {
using namespace padman;

IOP_DECOMP(padman, 0x006C, WaitEvent)
{
    const uint32_t f = frame(c, 0x70);
    saveRa(c, 0x68); // next to the result word WaitEventFlag is given
    const uint32_t ef = arg(c, 0), bits = arg(c, 1);
    const uint32_t result = f + 0x58;
    call(c, mod(c, stub::WaitEventFlag), ef, bits | 0x1000, 1, result); // 1 = WEF_OR
    if (ld32(c, result) & 0x1000)
    {
        call(c, mod(c, stub::ReferThreadStatus), 0, f + 0x10);
        call(c, mod(c, stub::SetEventFlag), ef, 0x1000);
        call(c, mod(c, stub::ExitThread));
    }
    call(c, mod(c, stub::ClearEventFlag), ef, ~bits);
}
} // namespace fn_padman_0006C_WaitEvent

// ===== 000E4_VblankThreadsAlive (was 000E4_VblankThreadsAlive.cpp) =====
// padman 0x00E4 VblankThreadsAlive(): how many of the vblank block's two threads (+0x10, +0x14) exist and are not dormant (interrupt
// context).
#include "padman.h"
namespace fn_padman_000E4_VblankThreadsAlive {
using namespace padman;

IOP_DECOMP(padman, 0x00E4, VblankThreadsAlive)
{
    const uint32_t f = frame(c, 0x68);
    const uint32_t v = arg(c, 0);
    const uint32_t status = f + 0x10; // iop_thread_info_t; +8 = status
    uint32_t n = 0;
    if (call(c, mod(c, stub::iReferThreadStatus), ld32(c, v + 0x10), status) == 0)
        n = (ld32(c, status + 0x8) & 0x10) == 0 ? 1 : 0;
    if (call(c, mod(c, stub::iReferThreadStatus), ld32(c, v + 0x14), status) != 0)
        return ret(c, n);
    if (ld32(c, status + 0x8) & 0x10)
        return ret(c, n);
    ret(c, n + 1);
}
} // namespace fn_padman_000E4_VblankThreadsAlive

// ===== 00164_VblankDelete (was 00164_VblankDelete.cpp) =====
// padman 0x0164 VblankDelete(): deletes the vblank block's two threads and its event flag.
#include "padman.h"
namespace fn_padman_00164_VblankDelete {
using namespace padman;

IOP_DECOMP(padman, 0x0164, VblankDelete)
{
    frame(c, 0x18);
    const uint32_t v = arg(c, 0);
    call(c, mod(c, stub::DeleteThread), ld32(c, v + 0x10));
    call(c, mod(c, stub::DeleteThread), ld32(c, v + 0x14));
    call(c, mod(c, stub::DeleteEventFlag), ld32(c, v + 0x4));
}
} // namespace fn_padman_00164_VblankDelete

// ===== 001A8_PadThreadsDone (was 001A8_PadThreadsDone.cpp) =====
// padman 0x01A8 PadThreadsDone(): 1 when none of the pad's six command threads (+0x18C, +0x190, +0x198..+0x1A4) exists in a
// non-dormant state.
#include "padman.h"
namespace fn_padman_001A8_PadThreadsDone {
using namespace padman;

IOP_DECOMP(padman, 0x01A8, PadThreadsDone)
{
    const uint32_t f = frame(c, 0x68);
    const uint32_t p = arg(c, 0);
    const uint32_t status = f + 0x10;
    int32_t n = 0;
    if (call(c, mod(c, stub::ReferThreadStatus), ld32(c, p + 0x18C), status) == 0)
        n = (ld32(c, status + 0x8) & 0x10) == 0 ? 1 : 0;
    static const uint32_t others[] = {0x190, 0x198, 0x19C, 0x1A0, 0x1A4};
    for (uint32_t o : others)
        if (call(c, mod(c, stub::ReferThreadStatus), ld32(c, p + o), status) == 0 && !(ld32(c, status + 0x8) & 0x10))
            ++n;
    ret(c, n < 1 ? 1 : 0);
}
} // namespace fn_padman_001A8_PadThreadsDone

// ===== 002D8_PadDeleteThreads (was 002D8_PadDeleteThreads.cpp) =====
// padman 0x02D8 PadDeleteThreads(): deletes the pad's six command threads.
#include "padman.h"
namespace fn_padman_002D8_PadDeleteThreads {
using namespace padman;

IOP_DECOMP(padman, 0x02D8, PadDeleteThreads)
{
    frame(c, 0x18);
    const uint32_t p = arg(c, 0);
    static const uint32_t threads[] = {0x18C, 0x190, 0x198, 0x19C, 0x1A0, 0x1A4};
    for (uint32_t o : threads)
        call(c, mod(c, stub::DeleteThread), ld32(c, p + o));
}
} // namespace fn_padman_002D8_PadDeleteThreads

// ===== 00340_DmaDone (was 00340_DmaDone.cpp) =====
// padman 0x0340 DmaDone(): the end interrupt of the pad-state DMA and SIF command: signals the semaphore it is given.
#include "padman.h"
namespace fn_padman_00340_DmaDone {
using namespace padman;

IOP_DECOMP(padman, 0x0340, DmaDone)
{
    frame(c, 0x18);
    call(c, mod(c, stub::iSignalSema), arg(c, 0));
}
} // namespace fn_padman_00340_DmaDone

// ===== 00360_SendPadStates (was 00360_SendPadStates.cpp) =====
// padman 0x0360 SendPadStates(): once per main-thread round: for every open pad, fills the first 0x80 bytes of its block with the
// state the EE reads (frame counter, ids, modes, the 32 data bytes, actuator and mode info, ...) and queues a DMA of
// it to the EE buffer the EE gave (+0x80 on odd frames: the EE keeps two). Then sends the list, by plain SIF DMA or
// (g_useSifCmd) with an end interrupt followed by a SIF command 0x80000019 carrying the vblank counter. Skips it
// all while the previous DMA is still running (printing "DMA Busy" every 240 vblanks when debugging).
#include "padman.h"
namespace fn_padman_00360_SendPadStates {
using namespace padman;

IOP_DECOMP(padman, 0x0360, SendPadStates)
{
    const uint32_t f = frame(c, 0x68);
    const uint32_t intrState = f + 0x20;
    st32(c, intrState, 0);
    const uint32_t dmaId = mod(c, g_dmaId), debug = mod(c, g_debug), sema = mod(c, g_dmaSema);
    if (ld32(c, dmaId) != 0)
    {
        const int32_t stat = static_cast<int32_t>(call(c, mod(c, stub::sceSifDmaStat), ld32(c, dmaId)));
        if (stat >= 0)
        {
            if (ld32(c, debug) == 0)
                return ret(c, 0x88880000u); // the high half of the /240 constant, loaded in the branch delay slot
            const int32_t frameNo = static_cast<int32_t>(ld32(c, mod(c, g_frame)));
            const int32_t whole = frameNo / 240 * 240;
            if (frameNo != whole)
                return ret(c, static_cast<uint32_t>(whole));
            call(c, mod(c, stub::Kprintf), mod(c, 0x07FFC), ld32(c, dmaId), stat); // "padman: DMA Busy ID = %08x ret = %d\n"
            call(c, mod(c, stub::Kprintf), mod(c, 0x08024), ld32(c, 0xBD000040));   // "        SB_STAT = %08x\n"
            return;
        }
    }

    // spills the original keeps in its frame (CpuSuspendIntr below sees them)
    const uint32_t spillMask = f + 0x24, spillOfs = f + 0x28, spillPort = f + 0x30, portOfs = f + 0x38;
    uint32_t n = 0;
    st32(c, portOfs, 0);
    for (uint32_t port = 0; port < 2; ++port)
    {
        const uint32_t mask = mod(c, g_openMask) + port * 4;
        st32(c, spillMask, mask);
        st32(c, spillOfs, ld32(c, portOfs));
        for (uint32_t slot = 0; slot < 4; ++slot)
        {
            if (((ld32(c, mask) >> slot) & 1) == 0)
                continue;
            const uint32_t p = mod(c, g_pads) + ld32(c, spillOfs) + slot * 0x1C4;
            const uint32_t frameNo = ld32(c, p + 0x180);
            st32(c, p + 0x58, frameNo);
            st32(c, p + 0x180, frameNo + 1);
            st32(c, p + 0x5C, ld32(c, p + 0x188));
            static const uint16_t bytes[][2] = {{0x64, 0xC0}, {0x65, 0xC1}, {0x66, 0xC2}, {0x67, 0x168}, {0x68, 0xC3},
                                                {0x69, 0xC4}, {0x6A, 0xC5}, {0x6B, 0xC6}, {0x6C, 0x106}, {0x6D, 0x16A},
                                                {0x6E, 0x16B}, {0x6F, 0x174}, {0x70, 0x17C}, {0x71, 0x17E}, {0x72, 0x1B0},
                                                {0x73, 0x1B2}};
            for (const auto &b : bytes)
                st8(c, p + b[0], ld8(c, p + b[1]));
            st32(c, p + 0x20, ld32(c, p + 0x16C));
            st32(c, p + 0x24, ld32(c, p + 0x170));
            // PS2RECOMP-QUIRK: the original copies the 8 bytes at p+0x176 with lwl/lwr pairs. PS2Recomp's IOP core
            // gives lwr the register as it was before the lwl (its load delay has no lwl->lwr forwarding), so the
            // upper half of each word keeps what the register held: bytes 0x16E/0x16F and 0x172/0x173 (the words
            // just copied to +0x20/+0x24). The real IOP copies 0x176..0x17D straight.
            static const uint16_t actCopy[8] = {0x176, 0x177, 0x16E, 0x16F, 0x17A, 0x17B, 0x172, 0x173};
            for (uint32_t i = 0; i < 8; ++i)
                st8(c, p + 0x28 + i, ld8(c, p + actCopy[i]));
            for (uint32_t i = 0; i < 0x28; i += 4)
                st32(c, p + 0x30 + i, ld32(c, p + 0xC8 + i));
            for (uint32_t i = 0; i < 8; ++i)
                st8(c, p + 0x75 + i, ld8(c, p + 0xF0 + i));
            st8(c, p + 0x74, ld8(c, p + 0x1B8));
            if (ld16(c, p + 0x168) == 1)
            {
                st32(c, spillPort, port);
                st32(c, p + 0x60, call(c, mod(c, fn::PadState3D48), port, slot, p));
            }
            else
                st32(c, p + 0x60, 0);
            const uint32_t e = mod(c, g_dmaList) + n * 16;
            uint32_t dest = ld32(c, p + 0x184);
            if (frameNo & 1)
                dest += 0x80;
            st32(c, e + 0x4, dest);
            st32(c, e + 0x0, p);
            st32(c, e + 0x8, 0x80);
            st32(c, e + 0xC, 0);
            ++n;
        }
        st32(c, portOfs, ld32(c, portOfs) + 0x710);
    }
    if (n == 0)
        return ret(c, 1);

    if (ld32(c, mod(c, g_useSifCmd)) == 1)
    {
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        uint32_t id = call(c, mod(c, stub::sceSifSetDmaIntr), mod(c, g_dmaList), n, mod(c, fn::DmaDone), ld32(c, sema));
        st32(c, dmaId, id);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
        if (id == 0)
            goto dmaFailed;
        call(c, mod(c, stub::WaitSema), ld32(c, sema));
        if (static_cast<int32_t>(call(c, mod(c, stub::sceSifDmaStat), id)) >= 0 && static_cast<int32_t>(ld32(c, debug)) >= 2)
            call(c, mod(c, stub::Kprintf), mod(c, 0x08054)); // "padman: SIFDMA PANIC!\n"
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        const uint32_t packet = mod(c, g_sifCmd);
        st32(c, packet + 0xC, ld32(c, mod(c, g_frame)));
        id = call(c, mod(c, stub::sceSifSendCmdIntr), 0x80000019u, packet, 0x10, 0, 0, 0, mod(c, fn::DmaDone), ld32(c, sema));
        st32(c, dmaId, id);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
        if (id == 0)
        {
            if (static_cast<int32_t>(ld32(c, debug)) < 2)
                return ret(c, 1);
            call(c, mod(c, stub::Kprintf), mod(c, 0x0806C)); // "padman: SIFCMD faild\n"
            return;
        }
        call(c, mod(c, stub::WaitSema), ld32(c, sema));
        if (static_cast<int32_t>(call(c, mod(c, stub::sceSifDmaStat), id)) < 0)
            return;
        if (static_cast<int32_t>(ld32(c, debug)) < 2)
            return ret(c, 1);
        call(c, mod(c, stub::Kprintf), mod(c, 0x08084)); // "padman: SIFCMD PANIC!\n"
        return;
    }
    {
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        const uint32_t id = call(c, mod(c, stub::sceSifSetDma), mod(c, g_dmaList), n);
        st32(c, dmaId, id);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
        if (id != 0)
            return;
    }
dmaFailed:
    if (static_cast<int32_t>(ld32(c, debug)) < 2)
        return ret(c, 1);
    call(c, mod(c, stub::Kprintf), mod(c, 0x0803C)); // "padman: SIFDMA faild\n"
}
} // namespace fn_padman_00360_SendPadStates

// ===== 008B4_ShiftReply (was 008B4_ShiftReply.cpp) =====
// padman 0x08B4 ShiftReply(): moves a 32-byte reply one byte up (the last byte drops off) and puts 0xFF in front: used when the
// pad's SIO2 mode delivers it one byte early.
#include "padman.h"
namespace fn_padman_008B4_ShiftReply {
using namespace padman;

IOP_DECOMP(padman, 0x08B4, ShiftReply)
{
    const uint32_t f = frame(c, 0x20);
    const uint32_t buf = arg(c, 0);
    for (uint32_t i = 0; i < 0x20; ++i)
        st8(c, f + i, ld8(c, buf + i));
    st8(c, buf, 0xFF);
    for (uint32_t i = 1; i < 0x20; ++i)
        st8(c, buf + i, ld8(c, f + i - 1));
    ret(c, 0);
}
} // namespace fn_padman_008B4_ShiftReply

// ===== 00910_VblankStart (was 00910_VblankStart.cpp) =====
// padman 0x0910 VblankStart(): the vblank-start handler: marks the vblank busy. Returns 1 (keep the handler).
#include "padman.h"
namespace fn_padman_00910_VblankStart {
using namespace padman;

IOP_DECOMP(padman, 0x0910, VblankStart)
{
    st32(c, mod(c, g_vblankBusy), 1);
    ret(c, 1);
}
} // namespace fn_padman_00910_VblankStart

// ===== 00924_VblankEnd (was 00924_VblankEnd.cpp) =====
// padman 0x0924 VblankEnd(): the vblank-end handler (v = the vblank block): counts the vblank and wakes the main thread (bit 1)
// unless it is still busy with the last one; after 300 vblanks without it catching up it prints "VBLANK OVERLAP"
// (when debugging) and starts counting again. In mode 1, once neither vblank thread is alive, sets bit 8. Returns 1.
#include "padman.h"
namespace fn_padman_00924_VblankEnd {
using namespace padman;

IOP_DECOMP(padman, 0x0924, VblankEnd)
{
    frame(c, 0x18);
    const uint32_t v = arg(c, 0);
    st32(c, mod(c, g_vblankBusy), 0);
    st32(c, mod(c, g_frame), ld32(c, mod(c, g_frame)) + 1);
    const uint32_t behind = ld32(c, mod(c, g_overlap)) + 1;
    st32(c, mod(c, g_overlap), behind);
    if (ld32(c, v + 0x8) != 0)
    {
        if (ld32(c, v + 0xC) == 0)
        {
            st32(c, v + 0xC, 1);
            call(c, mod(c, stub::iSetEventFlag), ld32(c, v + 0x4), 1);
        }
        else if (behind >= 300)
        {
            if (ld32(c, mod(c, g_debug)) != 0)
                call(c, mod(c, stub::Kprintf), mod(c, 0x0809C)); // "padman: *** VBLANK OVERLAP ***\n"
            st32(c, mod(c, g_overlap), 0);
        }
    }
    if (ld32(c, v + 0x0) == 1 && call(c, mod(c, fn::VblankThreadsAlive), v) == 0)
        call(c, mod(c, stub::iSetEventFlag), ld32(c, v + 0x4), 8);
    ret(c, 1);
}
} // namespace fn_padman_00924_VblankEnd

// ===== 00A10_TransferThread (was 00A10_TransferThread.cpp) =====
// padman 0x0A10 TransferThread(): the SIO2 thread: on each wake-up (bit 1 of the main event flag) runs every queued exchange, then
// tells the main thread (bit 4). Never returns.
#include "padman.h"
namespace fn_padman_00A10_TransferThread {
using namespace padman;

IOP_DECOMP(padman, 0x0A10, TransferThread)
{
    frame(c, 0x18);
    for (;;)
    {
        call(c, mod(c, fn::WaitEvent), ld32(c, mod(c, g_mainEvent)), 1, 0x10, 0);
        call(c, mod(c, fn::TransferAll));
        call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_mainEvent)), 4);
    }
}
} // namespace fn_padman_00A10_TransferThread

// ===== 00A54_MainThread (was 00A54_MainThread.cpp) =====
// padman 0x0A54 MainThread(): the main pad thread. Each round: every third round updates the multitap slots; then for every port and
// slot it takes the pad's exchange out of the queue, and for an open pad takes a pending request (3 = close, or the
// thread to start in +0x1B4) and wakes the pad's thread for its state (+0x1B0: flags 1, 2, 8, 0x10, 0x20, 0x40;
// state 3 closes it once its threads are gone) and waits until it has queued its command (0x80). Then lets the
// SIO2 thread run every queued exchange, tells the pads it is done (0x100) and waits for them (0x200), and sends
// the states to the EE. Never returns.
#include "padman.h"
namespace fn_padman_00A54_MainThread {
using namespace padman;

IOP_DECOMP(padman, 0x0A54, MainThread)
{
    frame(c, 0x38);
    for (;;)
    {
        const uint32_t tick = ld32(c, mod(c, g_mtapTick)) + 1;
        st32(c, mod(c, g_mtapTick), tick);
        if (static_cast<int32_t>(tick) % 3 == 0)
            call(c, mod(c, stub::sio2_mtap_update_slots));
        for (uint32_t port = 0; port < 2; ++port)
        {
            const uint32_t mask = mod(c, g_openMask) + port * 4;
            for (uint32_t slot = 0; slot < 4; ++slot)
            {
                call(c, mod(c, fn::TdSetActive), port, slot, 0);
                if (((ld32(c, mask) >> slot) & 1) == 0)
                    continue;
                const uint32_t p = padAt(c, port, slot);
                st32(c, p + 0x1B8, call(c, mod(c, fn::TdMode), port, slot));
                const uint32_t request = ld16(c, p + 0x1B2);
                if (request != 0)
                {
                    if (request == 3)
                    {
                        st16(c, p + 0x1B0, request);
                        st16(c, p + 0x1B2, 0);
                        st16(c, p + 0x17E, 2);
                        call(c, mod(c, stub::SetEventFlag), ld32(c, p + 0x1A8), 0x1000);
                    }
                    else if (ld16(c, p + 0x1B0) == 1)
                    {
                        call(c, mod(c, stub::StartThread), ld32(c, p + 0x1B4), 0);
                        const uint32_t next = ld16(c, p + 0x1B2);
                        st16(c, p + 0x1B2, 0);
                        st16(c, p + 0x17E, 2);
                        st16(c, p + 0x1B0, next);
                    }
                    else
                    {
                        st16(c, p + 0x1B2, 0);
                        st16(c, p + 0x17E, 1);
                    }
                }
                uint32_t bit;
                switch (ld16(c, p + 0x1B0)) // jump table at 0x80C0
                {
                case 1:
                    call(c, mod(c, stub::SetEventFlag), ld32(c, p + 0x1A8), 1); // (+0x168 kept)
                    goto queued;
                case 2: bit = 2; break;
                case 3:
                    st16(c, p + 0x168, 0);
                    if (call(c, mod(c, fn::PadThreadsDone), p) != 1)
                        continue;
                    st16(c, p + 0x1B0, 0);
                    st16(c, p + 0x17E, 0);
                    st32(c, mask, ld32(c, mask) ^ (1u << slot));
                    call(c, mod(c, fn::PadDeleteThreads), p);
                    if (ld32(c, p + 0x1C0) != 0)
                        call(c, mod(c, stub::SetEventFlag), ld32(c, p + 0x1A8), 0x400);
                    else
                    {
                        call(c, mod(c, stub::DeleteEventFlag), ld32(c, p + 0x1A8));
                        st32(c, p + 0x1A8, 0);
                    }
                    continue;
                case 4: bit = 8; break;
                case 5: bit = 0x10; break;
                case 6: bit = 0x20; break;
                case 7: bit = 0x40; break;
                default: continue;
                }
                st16(c, p + 0x168, 0);
                call(c, mod(c, stub::SetEventFlag), ld32(c, p + 0x1A8), bit);
            queued:
                call(c, mod(c, stub::WaitEventFlag), ld32(c, p + 0x1A8), 0x80, 0x10, 0);
                call(c, mod(c, fn::TdSetActive), port, slot, 1);
            }
        }
        st32(c, mod(c, g_mainBusy), 0);
        call(c, mod(c, fn::WaitEvent), ld32(c, mod(c, g_mainEvent)), 4, 0x10, 0);
        if (ld32(c, mod(c, g_openMask)) != 0 || ld32(c, mod(c, g_openMask) + 4) != 0)
        {
            for (uint32_t port = 0; port < 2; ++port)
                for (uint32_t slot = 0; slot < 4; ++slot)
                {
                    const uint32_t p = padAt(c, port, slot);
                    if (call(c, mod(c, fn::TdActive), port, slot) != 1)
                        continue;
                    call(c, mod(c, stub::SetEventFlag), ld32(c, p + 0x1A8), 0x100);
                    call(c, mod(c, stub::WaitEventFlag), ld32(c, p + 0x1A8), 0x200, 0x10, 0);
                }
        }
        call(c, mod(c, fn::SendPadStates));
    }
}
} // namespace fn_padman_00A54_MainThread

// ===== 00D98_PadPoll (was 00D98_PadPoll.cpp) =====
// padman 0x0D98 PadPoll(): one normal read of the pad (its own id as the command): sends the actuator values (+0x16C, by the
// alignment at +0x176; 0xFF = none) after the 3 command bytes. 1 when the exchange went through.
#include "padman.h"
namespace fn_padman_00D98_PadPoll {
using namespace padman;

IOP_DECOMP(padman, 0x0D98, PadPoll)
{
    frame(c, 0x28);
    const uint32_t p = arg(c, 0);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, -1);
    for (uint32_t i = 0; i < 0x20; ++i)
    {
        st8(c, p + 0x108 + i, 0);
        st8(c, p + 0x128 + i, 0);
    }
    call(c, mod(c, fn::DriverBuildCmd), ld8(c, p + 0xC1), p + 0x108);
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(ld16(c, p + 0x174)); ++i)
    {
        const uint32_t a = ld8(c, p + 0x176 + i);
        st8(c, p + 0x108 + 3 + i, a == 0xFF ? 0 : ld8(c, p + 0x16C + i));
    }
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
        r = 1;
    exchangeDone(c, p);
    ret(c, r);
}
} // namespace fn_padman_00D98_PadPoll

// ===== 00F74_PadReadId (was 00F74_PadReadId.cpp) =====
// padman 0x0F74 PadReadId(): reads the pad's id (command of id 0). When the reply's id byte is one a driver knows (checked twice, the
// second time re-read), stores it in +0xC1 and in the exchange; then 1.
#include "padman.h"
namespace fn_padman_00F74_PadReadId {
using namespace padman;

IOP_DECOMP(padman, 0x0F74, PadReadId)
{
    frame(c, 0x30);
    const uint32_t p = arg(c, 0);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0);
    call(c, mod(c, fn::DriverBuildCmd), 0, p + 0x108);
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
    {
        const uint32_t first = ld8(c, p + 0x129);
        if (first != 0 && call(c, mod(c, fn::DriverKnown), first) == 1)
        {
            const uint32_t id = ld8(c, p + 0x129);
            if (id != 0 && call(c, mod(c, fn::DriverKnown), id) == 1)
            {
                r = 1;
                st8(c, p + 0xC1, id);
                call(c, mod(c, fn::TdSetId), port, slot, id & 0xFF);
            }
        }
    }
    exchangeDone(c, p);
    ret(c, r);
}
} // namespace fn_padman_00F74_PadReadId

// ===== 01140_PadEnterConfig (was 01140_PadEnterConfig.cpp) =====
// padman 0x1140 PadEnterConfig(): the "enter config mode" command the driver of pad id `cmd` builds (driver word +0x1C). 1 when the exchange
// went through.
#include "padman.h"
namespace fn_padman_01140_PadEnterConfig {
using namespace padman;

IOP_DECOMP(padman, 0x1140, PadEnterConfig)
{
    frame(c, 0x28);
    const uint32_t cmd = arg(c, 0) & 0xFF, p = arg(c, 1);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, static_cast<int32_t>(cmd));
    call(c, mod(c, 0x05DB4), cmd, p + 0x108); // driver word +0x1C
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
        r = 1;
    exchangeDone(c, p);
    ret(c, r);
}
} // namespace fn_padman_01140_PadEnterConfig

// ===== 012AC_PadExitConfig (was 012AC_PadExitConfig.cpp) =====
// padman 0x12AC PadExitConfig(): the "exit config mode" command (driver word +0x20, sent as id 0xF3). 1 when the exchange went
// through.
#include "padman.h"
namespace fn_padman_012AC_PadExitConfig {
using namespace padman;

IOP_DECOMP(padman, 0x12AC, PadExitConfig)
{
    frame(c, 0x28);
    const uint32_t p = arg(c, 0);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0xF3);
    call(c, mod(c, 0x05E48), 0xF3, p + 0x108); // driver word +0x20
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
        r = 1;
    exchangeDone(c, p);
    ret(c, r);
}
} // namespace fn_padman_012AC_PadExitConfig

// ===== 01414_PadSetMainMode (was 01414_PadSetMainMode.cpp) =====
// padman 0x1414 PadSetMainMode(): sets the main mode: +0x16A (mode) and +0x16B (lock) as command bytes 3 and 4 (driver word +0x40).
// 1 when the reply came back in config mode (0xF3).
#include "padman.h"
namespace fn_padman_01414_PadSetMainMode {
using namespace padman;

IOP_DECOMP(padman, 0x1414, PadSetMainMode)
{
    frame(c, 0x28);
    const uint32_t p = arg(c, 0);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0xF3);
    call(c, mod(c, 0x062E8), 0xF3, p + 0x108); // driver word +0x40
    st8(c, p + 0x10B, ld8(c, p + 0x16A));
    st8(c, p + 0x10C, ld8(c, p + 0x16B));
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
    {
        if (ld8(c, p + 0x129) == 0xF3)
            r = 1;
    }
    exchangeDone(c, p);
    ret(c, r);
}
} // namespace fn_padman_01414_PadSetMainMode

// ===== 0159C_PadSetActAlign (was 0159C_PadSetActAlign.cpp) =====
// padman 0x159C PadSetActAlign(): sends the actuator alignment (+0x176, 6 bytes) as command bytes 3..8 (driver word +0x44). 1 when
// the reply came back in config mode (0xF3).
#include "padman.h"
namespace fn_padman_0159C_PadSetActAlign {
using namespace padman;

IOP_DECOMP(padman, 0x159C, PadSetActAlign)
{
    frame(c, 0x28);
    const uint32_t p = arg(c, 0);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0xF3);
    call(c, mod(c, 0x0637C), 0xF3, p + 0x108); // driver word +0x44
    for (uint32_t i = 0; i < 6; ++i)
        st8(c, p + 0x10B + i, ld8(c, p + 0x176 + i));
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
    {
        if (ld8(c, p + 0x129) == 0xF3)
            r = 1;
    }
    exchangeDone(c, p);
    ret(c, r);
}
} // namespace fn_padman_0159C_PadSetActAlign

// ===== 0172C_PadQueryModel (was 0172C_PadQueryModel.cpp) =====
// padman 0x172C PadQueryModel(): asks the pad for its model info (driver word +0x24) and keeps it at +0xC2..+0xC6 (+0xC3 mode count,
// +0xC5 actuator count, +0xC6 combination count, each at most 4). 1 when the reply was in config mode.
#include "padman.h"
namespace fn_padman_0172C_PadQueryModel {
using namespace padman;

IOP_DECOMP(padman, 0x172C, PadQueryModel)
{
    frame(c, 0x28);
    const uint32_t p = arg(c, 0);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0xF3);
    call(c, mod(c, 0x05EDC), 0xF3, p + 0x108); // driver word +0x24
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
    {
        if (ld8(c, p + 0x129) == 0xF3)
        {
            const uint32_t acts = ld8(c, p + 0x12E);
            st8(c, p + 0xC5, acts);
            st8(c, p + 0xC2, ld8(c, p + 0x12B));
            st8(c, p + 0xC3, ld8(c, p + 0x12C));
            st8(c, p + 0xC4, ld8(c, p + 0x12D));
            st8(c, p + 0xC6, ld8(c, p + 0x12F));
            if ((acts & 0xFF) >= 4)
                st8(c, p + 0xC5, 4);
            if (ld8(c, p + 0xC6) >= 4)
                st8(c, p + 0xC6, 4);
            r = 1;
            if (ld8(c, p + 0xC3) >= 4)
                st8(c, p + 0xC3, 4);
        }
    }
    exchangeDone(c, p);
    ret(c, r);
}
} // namespace fn_padman_0172C_PadQueryModel

// ===== 01910_PadQueryAct (was 01910_PadQueryAct.cpp) =====
// padman 0x1910 PadQueryAct(): asks for actuator `i`'s info (driver word +0x28) and keeps its 4 bytes at +0xC8 + i*4. 1 when the
// reply was in config mode.
#include "padman.h"
namespace fn_padman_01910_PadQueryAct {
using namespace padman;

IOP_DECOMP(padman, 0x1910, PadQueryAct)
{
    frame(c, 0x30);
    const uint32_t i = arg(c, 0), p = arg(c, 1);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0xF3);
    call(c, mod(c, 0x05F70), 0xF3, p + 0x108); // driver word +0x28
    st8(c, p + 0x10B, i);
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
    {
        if (ld8(c, p + 0x129) == 0xF3)
        {
            const uint32_t q = p + i * 4;
            for (uint32_t k = 0; k < 4; ++k)
                st8(c, q + 0xC8 + k, ld8(c, p + 0x12D + k));
            r = 1;
        }
    }
    exchangeDone(c, p);
    ret(c, r);
}
} // namespace fn_padman_01910_PadQueryAct

// ===== 01AC4_PadQueryComb (was 01AC4_PadQueryComb.cpp) =====
// padman 0x1AC4 PadQueryComb(): asks for actuator combination `i` (driver word +0x2C) and keeps its 4 bytes at +0xD8 + i*4. 1 when
// the reply was in config mode.
#include "padman.h"
namespace fn_padman_01AC4_PadQueryComb {
using namespace padman;

IOP_DECOMP(padman, 0x1AC4, PadQueryComb)
{
    frame(c, 0x30);
    const uint32_t i = arg(c, 0), p = arg(c, 1);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0xF3);
    call(c, mod(c, 0x06004), 0xF3, p + 0x108); // driver word +0x2C
    st8(c, p + 0x10B, i);
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
    {
        if (ld8(c, p + 0x129) == 0xF3)
        {
            const uint32_t q = p + i * 4;
            for (uint32_t k = 0; k < 4; ++k)
                st8(c, q + 0xD8 + k, ld8(c, p + 0x12D + k));
            r = 1;
        }
    }
    exchangeDone(c, p);
    ret(c, r);
}
} // namespace fn_padman_01AC4_PadQueryComb

// ===== 01C78_PadQueryMode (was 01C78_PadQueryMode.cpp) =====
// padman 0x1C78 PadQueryMode(): asks for mode `i` (driver word +0x30) and keeps its id (reply bytes 5 and 6, big end first) at
// +0xE8 + i*2. 1 when the reply was in config mode.
#include "padman.h"
namespace fn_padman_01C78_PadQueryMode {
using namespace padman;

IOP_DECOMP(padman, 0x1C78, PadQueryMode)
{
    frame(c, 0x30);
    const uint32_t i = arg(c, 0), p = arg(c, 1);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0xF3);
    call(c, mod(c, 0x06098), 0xF3, p + 0x108); // driver word +0x30
    st8(c, p + 0x10B, i);
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
    {
        if (ld8(c, p + 0x129) == 0xF3)
        {
            r = 1;
            st16(c, p + (i << 1) + 0xE8, ld8(c, p + 0x12E) + (ld8(c, p + 0x12D) << 8));
        }
    }
    exchangeDone(c, p);
    ret(c, r);
}
} // namespace fn_padman_01C78_PadQueryMode

// ===== 01E1C_PadSetButtonInfo (was 01E1C_PadSetButtonInfo.cpp) =====
// padman 0x1E1C PadSetButtonInfo(): sends button-info entry `i` (+0xF8 + i) as command bytes 3 and 4 (i, value; driver word +0x3C).
// 1 when the reply was in config mode.
#include "padman.h"
namespace fn_padman_01E1C_PadSetButtonInfo {
using namespace padman;

IOP_DECOMP(padman, 0x1E1C, PadSetButtonInfo)
{
    frame(c, 0x30);
    const uint32_t i = arg(c, 0), p = arg(c, 1);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0xF3);
    call(c, mod(c, 0x06254), 0xF3, p + 0x108); // driver word +0x3C
    st8(c, p + 0x10B, i);
    st8(c, p + 0x10C, ld8(c, p + 0xF8 + i));
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
    {
        if (ld8(c, p + 0x129) == 0xF3)
            r = 1;
    }
    exchangeDone(c, p);
    ret(c, r);
}
} // namespace fn_padman_01E1C_PadSetButtonInfo

// ===== 01FA0_PadQueryButtonMask (was 01FA0_PadQueryButtonMask.cpp) =====
// padman 0x1FA0 PadQueryButtonMask(): asks for the button mask (driver word +0x34): +0xF4..+0xF7 = reply bytes 3..6 when the last
// reply byte is 0x5A, else 0. 1 whenever the exchange went through.
#include "padman.h"
namespace fn_padman_01FA0_PadQueryButtonMask {
using namespace padman;

IOP_DECOMP(padman, 0x1FA0, PadQueryButtonMask)
{
    frame(c, 0x28);
    const uint32_t p = arg(c, 0);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0xF3);
    call(c, mod(c, 0x0612C), 0xF3, p + 0x108); // driver word +0x34
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
    {
        if (ld8(c, p + 0x130) == 0x5A)
        {
            for (uint32_t k = 0; k < 4; ++k)
                st8(c, p + 0xF4 + k, ld8(c, p + 0x12B + k));
        }
        else
        {
            for (uint32_t k = 0; k < 4; ++k)
                st8(c, p + 0xF4 + k, 0);
        }
        r = 1;
    }
    exchangeDone(c, p);
    ret(c, r);
}
} // namespace fn_padman_01FA0_PadQueryButtonMask

// ===== 0214C_PadSetButtonMask (was 0214C_PadSetButtonMask.cpp) =====
// padman 0x214C PadSetButtonMask(): sends the button mask (+0xF0, 4 bytes) as command bytes 3..6 (driver word +0x38). 1 when the reply
// was in config mode.
#include "padman.h"
namespace fn_padman_0214C_PadSetButtonMask {
using namespace padman;

IOP_DECOMP(padman, 0x214C, PadSetButtonMask)
{
    frame(c, 0x28);
    const uint32_t p = arg(c, 0);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0xF3);
    call(c, mod(c, 0x061C0), 0xF3, p + 0x108); // driver word +0x38
    for (uint32_t i = 0; i < 4; ++i)
        st8(c, p + 0x10B + i, ld8(c, p + 0xF0 + i));
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
    {
        if (ld8(c, p + 0x129) == 0xF3)
            r = 1;
    }
    exchangeDone(c, p);
    ret(c, r);
}
} // namespace fn_padman_0214C_PadSetButtonMask

// ===== 022DC_ActPowerOthers (was 022DC_ActPowerOthers.cpp) =====
// padman 0x22DC ActPowerOthers(): the actuator power the other open pads use now: for every open pad (except port, slot) that has an id,
// sums the power (+0xCB of the actuator's info) of each aligned actuator whose value is not 0.
#include "padman.h"
namespace fn_padman_022DC_ActPowerOthers {
using namespace padman;

IOP_DECOMP(padman, 0x22DC, ActPowerOthers)
{
    frame(c, 0x38);
    const uint32_t myPort = arg(c, 0), mySlot = arg(c, 1);
    uint32_t sum = 0;
    for (int32_t port = 0; port < static_cast<int32_t>(call(c, mod(c, fn::PadPortMax))); ++port)
    {
        const uint32_t mask = mod(c, g_openMask) + port * 4;
        for (int32_t slot = 0; slot < static_cast<int32_t>(call(c, mod(c, fn::PadSlotMax), port)); ++slot)
        {
            if (static_cast<uint32_t>(port) == myPort && static_cast<uint32_t>(slot) == mySlot)
                continue;
            if (((ld32(c, mask) >> slot) & 1) == 0)
                continue;
            const uint32_t p = padAt(c, port, slot);
            if (ld8(c, p + 0xC1) == 0)
                continue;
            const int32_t n = static_cast<int32_t>(ld16(c, p + 0x174));
            for (int32_t i = 0; i < n; ++i)
            {
                const uint32_t a = ld8(c, p + 0x176 + i);
                if (a != 0xFF && ld8(c, p + 0x16C + a) != 0)
                    sum += ld8(c, p + a * 4 + 0xCB);
            }
        }
    }
    ret(c, sum);
}
} // namespace fn_padman_022DC_ActPowerOthers

// ===== 02448_ActLimitPower (was 02448_ActLimitPower.cpp) =====
// padman 0x2448 ActLimitPower(): keeps the total actuator power under 0x3D: adds the power of each actuator `data` turns on (by the
// pad's alignment) to what the other pads use, and turns off (0 in data) any that would go over (printing a note
// when debugging). Returns 1.
#include "padman.h"
namespace fn_padman_02448_ActLimitPower {
using namespace padman;

IOP_DECOMP(padman, 0x2448, ActLimitPower)
{
    frame(c, 0x38);
    const uint32_t port = arg(c, 0), slot = arg(c, 1), data = arg(c, 2);
    int32_t sum = static_cast<int32_t>(call(c, mod(c, fn::ActPowerOthers), port, slot));
    const uint32_t p = padAt(c, port, slot);
    for (uint32_t i = 0; i < 6; ++i)
    {
        const uint32_t a = ld8(c, p + 0x176 + i);
        if (a == 0xFF || ld8(c, data + a) == 0)
            continue;
        const int32_t t = sum + static_cast<int32_t>(ld8(c, p + a * 4 + 0xCB));
        if (t < 0x3D)
        {
            sum = t;
            continue;
        }
        if (ld32(c, mod(c, g_debug)) != 0)
            call(c, mod(c, stub::Kprintf), mod(c, 0x080DC), port, slot); // actuator power note
        st8(c, data + a, 0);
    }
    ret(c, 1);
}
} // namespace fn_padman_02448_ActLimitPower

// ===== 02574_PadReadyThread (was 02574_PadReadyThread.cpp) =====
// padman 0x2574 PadReadyThread(): the thread of a ready pad (its pad is the thread's option word): on each wake-up (flag 1) takes an
// actuator request and reads the pad. A good reply (0x5A, same id, not config mode) is kept at +0x148 and marks
// the pad valid (+0x17C = 2, or 6 for a pad with config mode) and ends a finished request; a reply that is not
// the pad's restarts the setup thread (+0x190, state 2). Failed reads count up (by TdError) and restart it at 10.
// Never returns.
#include "padman.h"
namespace fn_padman_02574_PadReadyThread {
using namespace padman;

IOP_DECOMP(padman, 0x2574, PadReadyThread)
{
    const uint32_t f = frame(c, 0x78);
    call(c, mod(c, stub::ReferThreadStatus), 0, f + 0x10);
    const uint32_t p = ld32(c, f + 0x14); // the thread's option word
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    uint32_t errors = 0;
    for (;;)
    {
        call(c, mod(c, fn::WaitEvent), ld32(c, p + 0x1A8), 1, 0x10, 0);
        call(c, mod(c, fn::PadTakeActRequest), p);
        if (call(c, mod(c, fn::PadPoll), p) == 1)
        {
            errors = 0;
            const uint32_t id = ld8(c, p + 0x129);
            if (ld8(c, p + 0x12A) != 0x5A || id != ld8(c, p + 0xC1) || id == 0xF3)
            {
                st16(c, p + 0x168, 0);
                st16(c, p + 0x17C, 5);
            }
            else
            {
                for (uint32_t i = 0; i < 0x20; ++i)
                    st8(c, p + 0x148 + i, ld8(c, p + 0x128 + i));
                st16(c, p + 0x168, 1);
                st16(c, p + 0x17C, ld8(c, p + 0xC0) == 1 ? 2 : 6);
                if (ld16(c, p + 0x17E) == 2 && ld16(c, p + 0x1B2) == 0)
                    st16(c, p + 0x17E, 0);
                continue;
            }
        }
        else
        {
            st16(c, p + 0x168, 0);
            st16(c, p + 0x17C, 7);
            st32(c, p + 0x188, ld32(c, p + 0x188) + 1);
            errors += call(c, mod(c, fn::TdError), port, slot);
            if (static_cast<int32_t>(errors) < 10)
                continue;
            errors = 0;
        }
        st16(c, p + 0x1B0, 2);
        call(c, mod(c, stub::StartThread), ld32(c, p + 0x190), errors);
    }
}
} // namespace fn_padman_02574_PadReadyThread

// ===== 02704_PadSetupThread (was 02704_PadSetupThread.cpp) =====
// padman 0x2704 PadSetupThread(): the setup thread of a pad (its pad is the thread's option word), one step per wake-up (flag 2): clears
// what is known, reads the id until it changes, enters config mode (or, after 10 tries, takes the pad as a plain
// one) and queries model, actuators, combinations and modes, sets the main mode and the actuator alignment, the
// button mask on a pressure pad, exits config mode and reads the id again; then marks the pad ready (+0x1B0 = 1)
// and ends. A step that fails 10 times in a row ends the thread with the pad back at state 1.
#include "padman.h"
namespace fn_padman_02704_PadSetupThread {
using namespace padman;

IOP_DECOMP(padman, 0x2704, PadSetupThread)
{
    const uint32_t f = frame(c, 0x70);
    call(c, mod(c, stub::ReferThreadStatus), 0, f + 0x10);
    const uint32_t p = ld32(c, f + 0x14); // the thread's option word
    // waits for the next step and runs it until it works; from the 10th failure on, onFail() and ExitThread
    auto retry = [&](auto step, auto onFail)
    {
        uint32_t tries = 0;
        for (;;)
        {
            call(c, mod(c, fn::WaitEvent), ld32(c, p + 0x1A8), 2, 0x10, 0);
            const bool ok = step() == 1;
            ++tries;
            if (ok)
                return;
            if (static_cast<int32_t>(tries) >= 10)
            {
                onFail();
                call(c, mod(c, stub::ExitThread));
            }
        }
    };
    auto dropId = [&] { st8(c, p + 0xC1, 0); st16(c, p + 0x1B0, 1); };
    auto requestDone = [&] { st16(c, p + 0x17E, 1); st16(c, p + 0x1B0, 1); };

    static const uint16_t cleared[] = {0xC1, 0xC0, 0xC2, 0xC3, 0xC5, 0xC6};
    for (uint32_t b : cleared)
        st8(c, p + b, 0);
    st16(c, p + 0x168, 0);
    st16(c, p + 0x174, 0);
    st32(c, p + 0x188, 0);
    for (uint32_t i = 0; i < 4; ++i)
    {
        st8(c, p + 0xF0 + i, 0);
        st8(c, p + 0xF4 + i, 0);
    }
    st8(c, p + 0x176, 0);
    st8(c, p + 0x177, 1);
    for (uint32_t i = 2; i < 6; ++i)
        st8(c, p + 0x176 + i, 0xFF);
    for (int32_t i = 5; i >= 0; --i)
        st8(c, p + 0x16C + i, 0);
    st8(c, p + 0xC1, 0);

    // the id, until it reads as something new
    uint32_t id = 0xFF;
    for (;;)
    {
        call(c, mod(c, fn::WaitEvent), ld32(c, p + 0x1A8), 2, 0x10, 0);
        if (call(c, mod(c, fn::PadReadId), p) == 1 && ld8(c, p + 0xC1) != id)
        {
            id = ld8(c, p + 0xC1);
            st8(c, p + 0xC1, 0);
            st16(c, p + 0x17C, 5);
            break;
        }
        st16(c, p + 0x17C, 0);
        st8(c, p + 0xC7, 1);
    }
    if (ld8(c, p + 0xC7) != 0)
        for (int32_t i = 5; i >= 0; --i)
            st8(c, p + 0x176 + i, 0xFF);

    // config mode; a pad that never answers is a plain one
    for (uint32_t tries = 0;;)
    {
        call(c, mod(c, fn::WaitEvent), ld32(c, p + 0x1A8), 2, 0x10, 0);
        const bool ok = call(c, mod(c, fn::PadEnterConfig), id, p) == 1;
        ++tries;
        if (ok)
        {
            st8(c, p + 0xC0, 2);
            break;
        }
        if (static_cast<int32_t>(tries) >= 10)
        {
            st8(c, p + 0xC0, 1);
            st8(c, p + 0xC1, id);
            st16(c, p + 0x1B0, 1);
            call(c, mod(c, stub::ExitThread));
            break;
        }
    }

    retry([&] { return call(c, mod(c, fn::PadQueryModel), p); }, dropId);
    if (ld8(c, p + 0xC7) == 1)
    {
        if (ld8(c, p + 0xC4) != 0)
        {
            st8(c, p + 0x16A, 0);
            st8(c, p + 0x16B, 0);
            retry([&] { return call(c, mod(c, fn::PadSetMainMode), p); }, requestDone);
            st8(c, p + 0xC1, 0);
            st16(c, p + 0x1B0, 1);
            st8(c, p + 0xC7, 0);
            call(c, mod(c, stub::ExitThread));
        }
    }
    // per actuator, combination and mode: its info
    const struct { uint32_t count, query; } lists[] = {
        {0xC5, fn::PadQueryAct}, {0xC6, fn::PadQueryComb}, {0xC3, fn::PadQueryMode}};
    for (const auto &l : lists)
    {
        if (ld8(c, p + l.count) == 0)
            continue;
        uint32_t i = 0;
        do
            retry([&] { return call(c, mod(c, l.query), i & 0xFF, p); }, dropId);
        while ((++i & 0xFF) < ld8(c, p + l.count));
    }
    retry([&] { return call(c, mod(c, fn::PadSetActAlign), p); }, requestDone);
    if ((ld32(c, p + 0xC0) & 0x200FF) == 0x20002) // config mode and model bit 1 (+0xC2): a pressure pad
        retry([&] { return call(c, mod(c, fn::PadQueryButtonMask), p); }, dropId);
    retry([&] { return call(c, mod(c, fn::PadExitConfig), p); }, dropId);
    retry([&] { return call(c, mod(c, fn::PadReadId), p); }, dropId);

    const uint32_t done = ld8(c, p + 0xC1);
    st16(c, p + 0x17C, 5);
    st8(c, p + 0xC1, 0);
    st16(c, p + 0x1B0, 1);
    st8(c, p + 0xC7, 0);
    st8(c, p + 0xC1, done);
    call(c, mod(c, stub::ExitThread));
}
} // namespace fn_padman_02704_PadSetupThread

// ===== 02C54_MainModeThread (was 02C54_MainModeThread.cpp) =====
// padman 0x2C54 MainModeThread(): the thread for a main-mode request (state 4, flag 8): enters config mode, sets the main mode
// (+0x16A, +0x16B), exits config mode, then ends with the pad ready again.
#include "padman.h"
namespace fn_padman_02C54_MainModeThread {
using namespace padman;

IOP_DECOMP(padman, 0x2C54, MainModeThread)
{
    const uint32_t f = frame(c, 0x68);
    call(c, mod(c, stub::ReferThreadStatus), 0, f + 0x10);
    const uint32_t p = ld32(c, f + 0x14); // the thread's option word
    // waits for the next step (flag 0x8) and runs it until it works; from the 10th failure on, the request
    // ends (+0x17E = 1, state 1) and the thread exits
    auto retry = [&](auto step)
    {
        uint32_t tries = 0;
        for (;;)
        {
            call(c, mod(c, fn::WaitEvent), ld32(c, p + 0x1A8), 0x8, 0x10, 0);
            const bool ok = step() == 1;
            ++tries;
            if (ok)
                return;
            if (static_cast<int32_t>(tries) >= 10)
            {
                st16(c, p + 0x17E, 1);
                st16(c, p + 0x1B0, 1);
                call(c, mod(c, stub::ExitThread));
            }
        }
    };
    st16(c, p + 0x168, 0);
    st16(c, p + 0x17C, 5);
    retry([&] { return call(c, mod(c, fn::PadEnterConfig), ld8(c, p + 0xC1), p); });
    retry([&] { return call(c, mod(c, fn::PadSetMainMode), p); });
    retry([&] { return call(c, mod(c, fn::PadExitConfig), p); });
    st16(c, p + 0x1B0, 1);
    call(c, mod(c, stub::ExitThread));
}
} // namespace fn_padman_02C54_MainModeThread

// ===== 02D8C_ActAlignThread (was 02D8C_ActAlignThread.cpp) =====
// padman 0x2D8C ActAlignThread(): the thread for an actuator-alignment request (state 5, flag 0x10): enters config mode, sends the
// alignment (+0x176), exits config mode, then ends with the pad ready again.
#include "padman.h"
namespace fn_padman_02D8C_ActAlignThread {
using namespace padman;

IOP_DECOMP(padman, 0x2D8C, ActAlignThread)
{
    const uint32_t f = frame(c, 0x68);
    call(c, mod(c, stub::ReferThreadStatus), 0, f + 0x10);
    const uint32_t p = ld32(c, f + 0x14); // the thread's option word
    // waits for the next step (flag 0x10) and runs it until it works; from the 10th failure on, the request
    // ends (+0x17E = 1, state 1) and the thread exits
    auto retry = [&](auto step)
    {
        uint32_t tries = 0;
        for (;;)
        {
            call(c, mod(c, fn::WaitEvent), ld32(c, p + 0x1A8), 0x10, 0x10, 0);
            const bool ok = step() == 1;
            ++tries;
            if (ok)
                return;
            if (static_cast<int32_t>(tries) >= 10)
            {
                st16(c, p + 0x17E, 1);
                st16(c, p + 0x1B0, 1);
                call(c, mod(c, stub::ExitThread));
            }
        }
    };
    st16(c, p + 0x168, 0);
    st16(c, p + 0x17C, 5);
    retry([&] { return call(c, mod(c, fn::PadEnterConfig), ld8(c, p + 0xC1), p); });
    retry([&] { return call(c, mod(c, fn::PadSetActAlign), p); });
    retry([&] { return call(c, mod(c, fn::PadExitConfig), p); });
    st16(c, p + 0x1B0, 1);
    call(c, mod(c, stub::ExitThread));
}
} // namespace fn_padman_02D8C_ActAlignThread

// ===== 02EC4_ButtonInfoThread (was 02EC4_ButtonInfoThread.cpp) =====
// padman 0x2EC4 ButtonInfoThread(): the thread for a button-info request (state 6, flag 0x20): enters config mode, sends the button mask
// and the 12 button-info entries, exits config mode, marks the pressure info as set (+0x106 = 1) and ends with the
// pad ready again.
#include "padman.h"
namespace fn_padman_02EC4_ButtonInfoThread {
using namespace padman;

IOP_DECOMP(padman, 0x2EC4, ButtonInfoThread)
{
    const uint32_t f = frame(c, 0x70);
    call(c, mod(c, stub::ReferThreadStatus), 0, f + 0x10);
    const uint32_t p = ld32(c, f + 0x14); // the thread's option word
    // waits for the next step (flag 0x20) and runs it until it works; from the 10th failure on, the request
    // ends (+0x17E = 1, state 1) and the thread exits
    auto retry = [&](auto step)
    {
        uint32_t tries = 0;
        for (;;)
        {
            call(c, mod(c, fn::WaitEvent), ld32(c, p + 0x1A8), 0x20, 0x10, 0);
            const bool ok = step() == 1;
            ++tries;
            if (ok)
                return;
            if (static_cast<int32_t>(tries) >= 10)
            {
                st16(c, p + 0x17E, 1);
                st16(c, p + 0x1B0, 1);
                call(c, mod(c, stub::ExitThread));
            }
        }
    };
    st16(c, p + 0x168, 0);
    st16(c, p + 0x17C, 5);
    retry([&] { return call(c, mod(c, fn::PadEnterConfig), ld8(c, p + 0xC1), p); });
    retry([&] { return call(c, mod(c, fn::PadSetButtonMask), p); });
    for (uint32_t i = 0; i < 12; ++i)
        retry([&] { return call(c, mod(c, fn::PadSetButtonInfo), i, p); });
    retry([&] { return call(c, mod(c, fn::PadExitConfig), p); });
    st16(c, p + 0x106, 1);
    st16(c, p + 0x1B0, 1);
    call(c, mod(c, stub::ExitThread));
}
} // namespace fn_padman_02EC4_ButtonInfoThread

// ===== 03068_ButtonInfoOnlyThread (was 03068_ButtonInfoOnlyThread.cpp) =====
// padman 0x3068 ButtonInfoOnlyThread(): the thread for state 7 (flag 0x40): enters config mode, sends the 12 button-info entries
// (+0xF8), exits config mode and ends with the pad ready again.
#include "padman.h"
namespace fn_padman_03068_ButtonInfoOnlyThread {
using namespace padman;

IOP_DECOMP(padman, 0x3068, ButtonInfoOnlyThread)
{
    const uint32_t f = frame(c, 0x70);
    call(c, mod(c, stub::ReferThreadStatus), 0, f + 0x10);
    const uint32_t p = ld32(c, f + 0x14); // the thread's option word
    // waits for the next step (flag 0x40) and runs it until it works; from the 10th failure on, the request
    // ends (+0x17E = 1, state 1) and the thread exits
    auto retry = [&](auto step)
    {
        uint32_t tries = 0;
        for (;;)
        {
            call(c, mod(c, fn::WaitEvent), ld32(c, p + 0x1A8), 0x40, 0x10, 0);
            const bool ok = step() == 1;
            ++tries;
            if (ok)
                return;
            if (static_cast<int32_t>(tries) >= 10)
            {
                st16(c, p + 0x17E, 1);
                st16(c, p + 0x1B0, 1);
                call(c, mod(c, stub::ExitThread));
            }
        }
    };
    st16(c, p + 0x168, 0);
    st16(c, p + 0x17C, 5);
    retry([&] { return call(c, mod(c, fn::PadEnterConfig), ld8(c, p + 0xC1), p); });
    for (uint32_t i = 0; i < 12; ++i)
        retry([&] { return call(c, mod(c, fn::PadSetButtonInfo), i, p); });
    retry([&] { return call(c, mod(c, fn::PadExitConfig), p); });
    st16(c, p + 0x1B0, 1);
    call(c, mod(c, stub::ExitThread));
}
} // namespace fn_padman_03068_ButtonInfoOnlyThread

// ===== 031BC_TimerStart (was 031BC_TimerStart.cpp) =====
// padman 0x31BC TimerStart(): runs the main thread from a hardware timer instead of vblank: allocates a timer (two tries; "Timer
// alloc faild" when both fail), hooks VblankEnd to its interrupt, sets `compare` and starts it in `mode`; keeps the
// timer and its interrupt code at g_vblank+0x18/+0x1C.
#include "padman.h"
namespace fn_padman_031BC_TimerStart {
using namespace padman;

IOP_DECOMP(padman, 0x31BC, TimerStart)
{
    frame(c, 0x28);
    const uint32_t mode = arg(c, 0), compare = arg(c, 1);
    int32_t timer = static_cast<int32_t>(call(c, mod(c, stub::AllocHardTimer), 4, 0x20, 1));
    if (timer < 0)
    {
        timer = static_cast<int32_t>(call(c, mod(c, stub::AllocHardTimer), 4, 0x20, 1));
        if (timer < 0)
        {
            call(c, mod(c, stub::Kprintf), mod(c, 0x08100)); // "Timer alloc faild\n"
            return;
        }
    }
    const uint32_t t = static_cast<uint32_t>(timer);
    const uint32_t intr = call(c, mod(c, stub::GetHardTimerIntrCode), t);
    call(c, mod(c, stub::RegisterIntrHandler), intr, 1, mod(c, fn::VblankEnd), mod(c, g_vblank));
    call(c, mod(c, stub::SetTimerMode), t, 0);
    call(c, mod(c, stub::SetTimerCompare), t, compare);
    call(c, mod(c, stub::SetTimerCounter), t, 0);
    call(c, mod(c, stub::SetTimerMode), t, mode);
    call(c, mod(c, stub::EnableIntr), intr);
    st32(c, mod(c, g_vblank) + 0x18, t);
    st32(c, mod(c, g_vblank) + 0x1C, intr);
}
} // namespace fn_padman_031BC_TimerStart

// ===== 032BC_ParseArgs (was 032BC_ParseArgs.cpp) =====
// padman 0x32BC ParseArgs(): reads "thpri=HIGH[,LOW]" from the module arguments (argv[1..]): each must be 9..0x7B (else a message
// and 0); LOW is raised to HIGH when below it (with a message). Keeps them in g_threadPrio[0..1]; 1.
#include "padman.h"
namespace fn_padman_032BC_ParseArgs {
using namespace padman;

IOP_DECOMP(padman, 0x32BC, ParseArgs)
{
    frame(c, 0x30);
    const int32_t argc = static_cast<int32_t>(arg(c, 0));
    uint32_t argp = arg(c, 1) + 4;
    int32_t high = 0x14, low = 0x2E;
    for (int32_t i = 1; i < argc; ++i, argp += 4)
    {
        if (call(c, mod(c, stub::strncmp), mod(c, 0x08114), ld32(c, argp), 6) != 0) // "thpri="
            continue;
        uint32_t s = ld32(c, argp) + 6;
        auto isDigit = [&](uint32_t at)
        { return (call(c, mod(c, stub::look_ctype_table), static_cast<uint32_t>(static_cast<int32_t>(lds8(c, at)))) & 4) != 0; };
        if (isDigit(s))
        {
            high = static_cast<int32_t>(call(c, mod(c, stub::strtol), s, 0, 10));
            if (static_cast<uint32_t>(high - 9) >= 0x73)
            {
                call(c, mod(c, stub::printf), mod(c, 0x0811C), static_cast<uint32_t>(high)); // "PADMAN : invalid priority %d\n"
                return ret(c, 0);
            }
        }
        while (isDigit(s))
            ++s;
        if (lds8(c, s) == ',' && isDigit(s + 1))
        {
            low = static_cast<int32_t>(call(c, mod(c, stub::strtol), s + 1, 0, 10));
            if (static_cast<uint32_t>(low - 9) >= 0x73)
            {
                call(c, mod(c, stub::printf), mod(c, 0x0813C), static_cast<uint32_t>(low)); // " SDR driver error: invalid priority %d\n"
                return ret(c, 0);
            }
        }
        if (low < high)
        {
            call(c, mod(c, stub::printf), mod(c, 0x08164)); // "PADMAN : high prio thread must be higher than low prio thread\n"
            low = high;
        }
    }
    st32(c, mod(c, g_threadPrio), static_cast<uint32_t>(high));
    st32(c, mod(c, g_threadPrio) + 4, static_cast<uint32_t>(low));
    ret(c, 1);
}
} // namespace fn_padman_032BC_ParseArgs

// ===== 03448_start (was 03448_start.cpp) =====
// padman 0x3448 start(): the module entry: resets the state, reads the thread priorities from the arguments (printing them when
// not the default and debugging), registers the "padman" library (and keeps it over a reboot) and initialises the
// SIF (0x7B80). 0 (stay resident) when all that worked, else 1.
#include "padman.h"
namespace fn_padman_03448_start {
using namespace padman;

IOP_DECOMP(padman, 0x3448, start)
{
    frame(c, 0x20);
    const int32_t argc = static_cast<int32_t>(arg(c, 0));
    const uint32_t g = mod(c, g_inited);
    st32(c, mod(c, g_vblankBusy), 0);
    st32(c, g + 0x00, 0);
    st32(c, g + 0x1C, 0);   // g_dmaId
    st32(c, g + 0x18, 0);   // g_timerRate
    st32(c, g + 0x0C, 0x14); // g_threadPrio[0]
    st32(c, g + 0x10, 0x2E); // g_threadPrio[1]
    if (argc >= 2)
        call(c, mod(c, fn::ParseArgs), arg(c, 0), arg(c, 1));
    if ((ld32(c, g + 0x0C) != 0x14 || ld32(c, g + 0x10) != 0x2E) && ld32(c, mod(c, g_debug)) != 0)
        call(c, mod(c, stub::Kprintf), mod(c, 0x081A4), ld32(c, g + 0x0C), ld32(c, g + 0x10)); // "padman: thread priority: high=%d, low=%d\n"
    const uint32_t lib = mod(c, 0x07C50);
    if (call(c, mod(c, stub::RegisterLibraryEntries), lib) != 0)
    {
        if (ld32(c, mod(c, g_debug)) != 0)
            call(c, mod(c, stub::Kprintf), mod(c, 0x081D0)); // "padman: RegisterLibraryEntries Faild\n"
        return ret(c, 1);
    }
    if (call(c, mod(c, stub::SetRebootTimeLibraryHandlingMode), lib, 2) != 0)
        return ret(c, 1);
    if (call(c, mod(c, fn::SifInit), ld32(c, g + 0x10)) != 0)
        return ret(c, 0);
    if (ld32(c, mod(c, g_debug)) != 0)
        call(c, mod(c, stub::Kprintf), mod(c, 0x081F8)); // "padman: sif_init Faild\n"
    ret(c, 1);
}
} // namespace fn_padman_03448_start

// ===== 03590_PadEnd2 (was 03590_PadEnd2.cpp) =====
// padman 0x3590 PadEnd2(): the second export of padEnd: just calls PadEnd.
#include "padman.h"
namespace fn_padman_03590_PadEnd2 {
using namespace padman;

IOP_DECOMP(padman, 0x3590, PadEnd2)
{
    frame(c, 0x18);
    call(c, mod(c, fn::PadEnd));
}
} // namespace fn_padman_03590_PadEnd2

// ===== 035B0_PadInit (was 035B0_PadInit.cpp) =====
// padman 0x35B0 PadInit(): padInit: (after a PadEnd when already running) resets the state, registers the built-in drivers,
// clears the exchanges and open masks, creates the main event flag, the SIO2 thread (high priority) and the main thread (low) and
// the DMA semaphore, and hooks the main thread to vblank, or to a hardware timer at `rate` (0x4123..0x1046B) when
// rate > 0. 1 when done, 0 when something could not be created.
#include "padman.h"
namespace fn_padman_035B0_PadInit {
using namespace padman;

IOP_DECOMP(padman, 0x35B0, PadInit)
{
    const uint32_t f = frame(c, 0x70);
    saveRa(c, 0x68); // next to the buffers given to CreateSema and CpuSuspendIntr
    const uint32_t mode = arg(c, 0), rate = arg(c, 1);
    const uint32_t g = mod(c, g_inited), v = mod(c, g_vblank);
    if (ld32(c, g) == 1)
        call(c, mod(c, fn::PadEnd));
    st32(c, g + 0x04, 0);
    st32(c, mod(c, g_debug), 1);
    st32(c, v + 0x08, 0);
    st32(c, mod(c, g_mainBusy), 1);
    st32(c, v + 0x00, 0);
    st32(c, mod(c, g_useSifCmd), 0);
    st32(c, g + 0x18, rate); // g_timerRate
    st32(c, mod(c, g_dmaSema), static_cast<uint32_t>(-1));
    st32(c, g + 0x08, mode);
    call(c, mod(c, fn::DriversInit));
    static const uint16_t builtIn[] = {0x64C4, 0x6620, 0x6AA0, 0x6D64, 0x6770, 0x6C10, 0x6ED0, 0x6948, 0x7060, 0x73C0};
    for (uint32_t d : builtIn)
        call(c, mod(c, d)); // DriverAdd*
    call(c, mod(c, fn::TdsInit));
    st32(c, mod(c, g_openMask), 0);
    st32(c, mod(c, g_openMask) + 4, 0);

    const uint32_t efParam = f + 0x10;
    st32(c, efParam + 0x0, 2);
    st32(c, efParam + 0x8, 0);
    st32(c, mod(c, g_mainEvent), call(c, mod(c, stub::CreateEventFlag), efParam));
    if (ld32(c, mod(c, g_mainEvent)) == 0)
        return ret(c, 0);
    const uint32_t th = f + 0x20; // {attr, option, entry, stack size, priority}
    st32(c, th + 0x00, 0x2000000);
    st32(c, th + 0x08, mod(c, fn::TransferThread));
    st32(c, th + 0x04, 0);
    st32(c, th + 0x0C, 0x800);
    st32(c, th + 0x10, ld32(c, mod(c, g_threadPrio)));
    uint32_t id = call(c, mod(c, stub::CreateThread), th);
    st32(c, v + 0x14, id);
    if (id == 0)
        return ret(c, 0);
    call(c, mod(c, stub::StartThread), id, 0);
    st32(c, th + 0x00, 0x2000000);
    st32(c, th + 0x08, mod(c, fn::MainThread));
    st32(c, th + 0x04, 1);
    st32(c, th + 0x0C, 0x1000);
    st32(c, th + 0x10, ld32(c, mod(c, g_threadPrio) + 4));
    id = call(c, mod(c, stub::CreateThread), th);
    st32(c, v + 0x10, id);
    if (id == 0)
        return ret(c, 0);
    call(c, mod(c, stub::StartThread), id, 0);
    const uint32_t sema = f + 0x38; // {attr, option, initial, max}
    st32(c, sema + 0x0, 0);
    st32(c, sema + 0x8, 0);
    st32(c, sema + 0xC, 0x10);
    const int32_t s = static_cast<int32_t>(call(c, mod(c, stub::CreateSema), sema));
    st32(c, mod(c, g_dmaSema), static_cast<uint32_t>(s));
    if (s < 0)
        return ret(c, 0);
    const uint32_t intrState = f + 0x48;
    if (static_cast<int32_t>(rate) > 0)
    {
        if (rate - 0x4123 > 0xC348)
            return ret(c, 0);
        // timer ticks for `rate`: rate * 15734 / 1000000
        const int32_t ticks = static_cast<int32_t>(rate * 15734u) / 1000000;
        st32(c, g + 0x18, static_cast<uint32_t>(ticks));
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        call(c, mod(c, fn::TimerStart), 0x15A, ld32(c, g + 0x18));
    }
    else
    {
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        call(c, mod(c, stub::RegisterVblankHandler), 0, 0x10, mod(c, fn::VblankEnd), v);
        call(c, mod(c, stub::RegisterVblankHandler), 1, 0x10, mod(c, fn::VblankStart), v);
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    st32(c, v + 0x08, 1);
    st32(c, g, 1);
    ret(c, 1);
}
} // namespace fn_padman_035B0_PadInit

// ===== 03858_PadEnd (was 03858_PadEnd.cpp) =====
// padman 0x3858 PadEnd(): padEnd: when running, closes every open pad (waiting for each), stops the main thread (exit bit, then
// waits for its "stopped" bit 8), deletes the vblank threads, unhooks the timer or the vblank handlers (retrying
// until they let go) and deletes the DMA semaphore. 1.
#include "padman.h"
namespace fn_padman_03858_PadEnd {
using namespace padman;

IOP_DECOMP(padman, 0x3858, PadEnd)
{
    frame(c, 0x20);
    if (ld32(c, mod(c, g_inited)) == 0)
        return ret(c, 1);
    for (uint32_t port = 0; port < 2; ++port)
        for (uint32_t slot = 0; slot < 4; ++slot)
            if ((ld32(c, mod(c, g_openMask) + port * 4) >> slot) & 1)
                call(c, mod(c, fn::PadPortClose), port, slot, 1);
    const uint32_t v = mod(c, g_vblank);
    call(c, mod(c, stub::SetEventFlag), ld32(c, v + 4), 0x1000);
    st32(c, v + 0, 1);
    call(c, mod(c, stub::WaitEventFlag), ld32(c, v + 4), 8, 0x11, 0);
    call(c, mod(c, fn::VblankDelete), v);
    if (static_cast<int32_t>(ld32(c, v + 0x38)) > 0) // g_timerRate: running from a timer
    {
        while (call(c, mod(c, stub::ReleaseIntrHandler), ld32(c, v + 0x1C)) != 0)
            ;
        call(c, mod(c, stub::FreeHardTimer), ld32(c, v + 0x18));
    }
    else
    {
        while (call(c, mod(c, stub::ReleaseVblankHandler), 0, mod(c, fn::VblankEnd)) != 0)
            ;
        while (call(c, mod(c, stub::ReleaseVblankHandler), 1, mod(c, fn::VblankStart)) != 0)
            ;
    }
    const uint32_t sema = mod(c, g_dmaSema);
    if (static_cast<int32_t>(ld32(c, sema)) >= 0)
    {
        call(c, mod(c, stub::DeleteSema), ld32(c, sema));
        st32(c, sema, static_cast<uint32_t>(-1));
    }
    st32(c, mod(c, g_inited), 0);
    st32(c, mod(c, g_useSifCmd), 0);
    ret(c, 1);
}
} // namespace fn_padman_03858_PadEnd

// ===== 039CC_PadPortOpen (was 039CC_PadPortOpen.cpp) =====
// padman 0x39CC PadPortOpen(): padPortOpen(port, slot, addr, out): *out = the pad's state block (+0x80, its first words cleared). When
// the pad is not open yet: marks it open, resets its state (EE buffer = addr), creates its event flag and its six
// threads (ready, setup, main mode, actuator alignment, button info x2; low priority) and starts the ready thread.
// 1 when opened; 0 for a bad port/slot, a pad already open, or anything that could not be created.
#include "padman.h"
namespace fn_padman_039CC_PadPortOpen {
using namespace padman;

IOP_DECOMP(padman, 0x39CC, PadPortOpen)
{
    const uint32_t f = frame(c, 0x58);
    saveRa(c, 0x50); // next to the thread parameters given to CreateThread
    const uint32_t port = arg(c, 0), slot = arg(c, 1), addr = arg(c, 2), out = arg(c, 3);
    if (port >= 2 || slot >= 4)
        return ret(c, 0);
    const uint32_t p = padAt(c, port, slot);
    st32(c, out, p + 0x80);
    const uint32_t mask = mod(c, g_openMask) + port * 4;
    for (uint32_t i = 0; i < 0xC; i += 4)
    {
        st32(c, p + 0x80 + i, 0);
        st32(c, p + 0xA0 + i, 0);
    }
    if ((ld32(c, mask) >> slot) & 1)
        return ret(c, 0);
    st16(c, p + 0x1AC, port);
    st16(c, p + 0x1AE, slot);
    st32(c, mask, ld32(c, mask) | (1u << slot));
    st16(c, p + 0x17C, 5);
    st8(c, p + 0xC1, 0);
    st16(c, p + 0x17E, 0);
    st32(c, p + 0x180, 0);
    st32(c, p + 0x184, addr);
    st16(c, p + 0x168, 0);
    st16(c, p + 0x174, 0);
    st16(c, p + 0x106, 0);
    st16(c, p + 0x1B0, 0);
    st16(c, p + 0x1B2, 0);
    st32(c, p + 0x1BC, 0);
    st8(c, p + 0xC7, 1);
    st32(c, p + 0x1B8, 0);
    const uint32_t efParam = f + 0x10;
    st32(c, efParam + 0x0, 2);
    st32(c, efParam + 0x8, 0);
    const uint32_t ef = call(c, mod(c, stub::CreateEventFlag), efParam);
    st32(c, p + 0x1A8, ef);
    if (ef == 0)
        return ret(c, 0);
    const uint32_t th = f + 0x20; // {attr, option, entry, stack size, priority}
    const struct { uint32_t entry, stack, slot; } threads[] = {
        {fn::PadReadyThread, 0x600, 0x18C}, {fn::PadSetupThread, 0x600, 0x190}, {fn::MainModeThread, 0x400, 0x198},
        {fn::ActAlignThread, 0x400, 0x19C}, {fn::ButtonInfoThread, 0x400, 0x1A0}, {fn::ButtonInfoOnlyThread, 0x400, 0x1A4}};
    for (const auto &t : threads)
    {
        st32(c, th + 0x04, p);
        st32(c, th + 0x00, 0x2000000);
        st32(c, th + 0x08, mod(c, t.entry));
        st32(c, th + 0x0C, t.stack);
        st32(c, th + 0x10, ld32(c, mod(c, g_threadPrio) + 4));
        const uint32_t id = call(c, mod(c, stub::CreateThread), th);
        st32(c, p + t.slot, id);
        if (id == 0)
            return ret(c, 0);
    }
    if (ld16(c, p + 0x1B0) >= 2)
        return ret(c, 0);
    st16(c, p + 0x1B0, 1);
    call(c, mod(c, stub::StartThread), ld32(c, p + 0x18C), 0);
    ret(c, 1);
}
} // namespace fn_padman_039CC_PadPortOpen

// ===== 03C78_PadPortClose (was 03C78_PadPortClose.cpp) =====
// padman 0x3C78 PadPortClose(): padPortClose(port, slot, wait): asks an open pad's main-thread loop to close it (request 3) unless a
// request is running; with `wait`, waits until it is closed (flag 0x400) and deletes its event flag. 1 when
// asked.
#include "padman.h"
namespace fn_padman_03C78_PadPortClose {
using namespace padman;

IOP_DECOMP(padman, 0x3C78, PadPortClose)
{
    const uint32_t f = frame(c, 0x20);
    saveRa(c, 0x1C); // next to the result word given to WaitEventFlag
    const uint32_t port = arg(c, 0), slot = arg(c, 1), wait = arg(c, 2);
    const uint32_t result = f + 0x10;
    st32(c, result, 0);
    const uint32_t p = padAt(c, port, slot);
    if (((ld32(c, mod(c, g_openMask) + port * 4) >> slot) & 1) == 0)
        return ret(c, 0);
    if (ld16(c, p + 0x17E) == 2)
        return ret(c, 0);
    st16(c, p + 0x1B2, 3);
    st32(c, p + 0x1B4, 0);
    st16(c, p + 0x17E, 2);
    st32(c, p + 0x1C0, wait);
    if (wait != 0)
    {
        call(c, mod(c, stub::WaitEventFlag), ld32(c, p + 0x1A8), 0x400, 0x10, result);
        call(c, mod(c, stub::DeleteEventFlag), ld32(c, p + 0x1A8));
        st32(c, p + 0x1A8, 0);
    }
    ret(c, 1);
}
} // namespace fn_padman_03C78_PadPortClose

// ===== 03D48_PadGetState (was 03D48_PadGetState.cpp) =====
// padman 0x3D48 PadGetState(): copies the pad's last reply to out (32 bytes) when it is valid (+0x168 == 1): byte 0 = 0, byte 1 = id,
// 2..30 from the reply, 31 = reply byte 2. Id 0x12 gets "no buttons, centre" filled in; id 0x79 (pressure pad) gets
// each pressure byte 8..0x13 forced to 1 when its button is down and it read 0, or to 0 when the button is up.
// Returns 0x20. Not valid: byte 0 = 0xFF, the rest 0, returns 0.
#include "padman.h"
namespace fn_padman_03D48_PadGetState {
using namespace padman;

IOP_DECOMP(padman, 0x3D48, PadGetState)
{
    const uint32_t p = padAt(c, arg(c, 0), arg(c, 1)), out = arg(c, 2);
    if (ld16(c, p + 0x168) != 1)
    {
        st8(c, out, 0xFF);
        for (uint32_t i = 1; i < 0x20; ++i)
            st8(c, out + i, 0);
        return ret(c, 0);
    }
    st8(c, out + 0x00, 0);
    st8(c, out + 0x01, ld8(c, p + 0xC1));
    st8(c, out + 0x1F, ld8(c, p + 0x14A));
    for (uint32_t i = 2; i < 0x1F; ++i)
        st8(c, out + i, ld8(c, p + 0x149 + i));
    if (ld8(c, p + 0xC1) == 0x12)
    {
        st8(c, out + 2, 0xFF);
        st8(c, out + 3, 0xFF);
        st8(c, out + 4, 0);
        st8(c, out + 5, 0);
    }
    if (ld8(c, p + 0xC1) != 0x79)
        return ret(c, 0x20);
    const uint32_t down = ~((ld8(c, out + 2) << 8) | ld8(c, out + 3));
    static const uint16_t map[][2] = {{0x2000, 0x08}, {0x8000, 0x09}, {0x1000, 0x0A}, {0x4000, 0x0B},
                                      {0x0010, 0x0C}, {0x0020, 0x0D}, {0x0040, 0x0E}, {0x0080, 0x0F},
                                      {0x0004, 0x10}, {0x0008, 0x11}, {0x0001, 0x12}, {0x0002, 0x13}};
    for (const auto &m : map)
    {
        const uint32_t b = out + m[1];
        if (down & m[0])
        {
            if (ld8(c, b) == 0)
                st8(c, b, 1);
        }
        else if (ld8(c, b) != 0)
            st8(c, b, 0);
    }
    ret(c, 0x20);
}
} // namespace fn_padman_03D48_PadGetState

// ===== 04114_PadGetType (was 04114_PadGetType.cpp) =====
// padman 0x4114 PadGetType(): the pad's type byte (+0xC0: 1 = plain, 2 = has config mode).
#include "padman.h"
namespace fn_padman_04114_PadGetType {
using namespace padman;

IOP_DECOMP(padman, 0x4114, PadGetType)
{
    ret(c, ld8(c, padAt(c, arg(c, 0), arg(c, 1)) + 0xC0));
}
} // namespace fn_padman_04114_PadGetType

// ===== 04158_PadInfoAct (was 04158_PadInfoAct.cpp) =====
// padman 0x4158 PadInfoAct(): padInfoAct(port, slot, act, which): act -1 = the actuator count; else byte which-1 (which 1..4) of
// actuator act's info (+0xC8 + act*4), or -1. 0 when the pad is not ready or has no config mode.
#include "padman.h"
namespace fn_padman_04158_PadInfoAct {
using namespace padman;

IOP_DECOMP(padman, 0x4158, PadInfoAct)
{
    const uint32_t p = padAt(c, arg(c, 0), arg(c, 1));
    const int32_t act = static_cast<int32_t>(arg(c, 2)), which = static_cast<int32_t>(arg(c, 3));
    if (ld16(c, p + 0x1B0) != 1 || ld8(c, p + 0xC0) < 2)
        return ret(c, 0);
    if (act == -1)
        return ret(c, ld8(c, p + 0xC5));
    if (!(act < static_cast<int32_t>(ld8(c, p + 0xC5))) || which < 1 || which > 4)
        return ret(c, static_cast<uint32_t>(-1));
    ret(c, ld8(c, p + 0xC8 + act * 4 + (which - 1)));
}
} // namespace fn_padman_04158_PadInfoAct

// ===== 04258_PadInfoComb (was 04258_PadInfoComb.cpp) =====
// padman 0x4258 PadInfoComb(): padInfoComb(port, slot, comb, which): comb -1 = the combination count; else byte which+1 (which
// -1..2) of combination comb (+0xD8 + comb*4), or -1. 0 when the pad is not ready, -1 when it has no config
// mode.
#include "padman.h"
namespace fn_padman_04258_PadInfoComb {
using namespace padman;

IOP_DECOMP(padman, 0x4258, PadInfoComb)
{
    const uint32_t p = padAt(c, arg(c, 0), arg(c, 1));
    const int32_t comb = static_cast<int32_t>(arg(c, 2)), which = static_cast<int32_t>(arg(c, 3));
    if (ld16(c, p + 0x1B0) != 1)
        return ret(c, 0);
    if (ld8(c, p + 0xC0) < 2)
        return ret(c, static_cast<uint32_t>(-1));
    if (comb == -1)
        return ret(c, ld8(c, p + 0xC6));
    if (!(comb < static_cast<int32_t>(ld8(c, p + 0xC6))) || which < -1 || which > 2)
        return ret(c, static_cast<uint32_t>(-1));
    ret(c, ld8(c, p + 0xD8 + comb * 4 + (which + 1)));
}
} // namespace fn_padman_04258_PadInfoComb

// ===== 04344_PadInfoMode (was 04344_PadInfoMode.cpp) =====
// padman 0x4344 PadInfoMode(): padInfoMode(port, slot, term, index), for a ready pad with no request running (else 0): term 1 = the id's
// type (high nibble; 0 in config mode), 2 = the current mode's id, 3 = the current mode's index, 4 = the mode count
// (index -1) or mode index's id; terms 2-4 are 0 for a plain pad. -1 for other terms.
#include "padman.h"
namespace fn_padman_04344_PadInfoMode {
using namespace padman;

IOP_DECOMP(padman, 0x4344, PadInfoMode)
{
    const uint32_t p = padAt(c, arg(c, 0), arg(c, 1));
    const int32_t term = static_cast<int32_t>(arg(c, 2)), index = static_cast<int32_t>(arg(c, 3));
    if (ld16(c, p + 0x1B0) != 1 || ld16(c, p + 0x17E) == 2)
        return ret(c, 0);
    switch (term)
    {
    case 1:
    {
        const uint32_t id = ld8(c, p + 0xC1);
        return ret(c, id == 0xF3 ? 0 : id >> 4);
    }
    case 2:
        if (ld8(c, p + 0xC0) == 1)
            return ret(c, 0);
        return ret(c, ld16(c, p + 0xE8 + ld8(c, p + 0xC4) * 2));
    case 3:
        if (ld8(c, p + 0xC0) == 1)
            return ret(c, 0);
        return ret(c, ld8(c, p + 0xC4));
    case 4:
        if (ld8(c, p + 0xC0) == 1)
            return ret(c, 0);
        if (index == -1)
            return ret(c, ld8(c, p + 0xC3));
        if (index < static_cast<int32_t>(ld8(c, p + 0xC3)))
            return ret(c, ld16(c, p + 0xE8 + index * 2));
        return ret(c, 0);
    default:
        return ret(c, static_cast<uint32_t>(-1));
    }
}
} // namespace fn_padman_04344_PadInfoMode

// ===== 0447C_PadSetActDirect (was 0447C_PadSetActDirect.cpp) =====
// padman 0x447C PadSetActDirect(): sets the actuator values (6 bytes) of the pad at port, slot when it is not a plain pad (+0xC0 != 1) but is
// ready (+0x1B0 == 1), after limiting the power. 1 when set.
#include "padman.h"
namespace fn_padman_0447C_PadSetActDirect {
using namespace padman;

IOP_DECOMP(padman, 0x447C, PadSetActDirect)
{
    frame(c, 0x20);
    const uint32_t port = arg(c, 0), slot = arg(c, 1), data = arg(c, 2);
    const uint32_t p = padAt(c, port, slot);
    if (ld8(c, p + 0xC0) == 1 || ld16(c, p + 0x1B0) != 1)
        return ret(c, 0);
    call(c, mod(c, fn::ActLimitPower), port, slot, data);
    for (uint32_t i = 0; i < 6; ++i)
        st8(c, p + 0x16C + i, ld8(c, data + i));
    st16(c, p + 0x174, 6);
    ret(c, 1);
}
} // namespace fn_padman_0447C_PadSetActDirect

// ===== 0453C_PadRequestMainMode (was 0453C_PadRequestMainMode.cpp) =====
// padman 0x453C PadRequestMainMode(): asks the pad's thread to set main mode `mode` (with `lock`): only when the pad is ready, has config
// mode (+0xC0 >= 2), has that mode (< +0xC3) and no request is running. 1 when asked.
#include "padman.h"
namespace fn_padman_0453C_PadRequestMainMode {
using namespace padman;

IOP_DECOMP(padman, 0x453C, PadRequestMainMode)
{
    const uint32_t p = padAt(c, arg(c, 0), arg(c, 1));
    const uint32_t mode = arg(c, 2), lock = arg(c, 3);
    if (ld16(c, p + 0x1B0) != 1 || ld8(c, p + 0xC0) < 2 ||
        !(static_cast<int32_t>(mode) < static_cast<int32_t>(ld8(c, p + 0xC3))) || ld16(c, p + 0x17E) == 2)
        return ret(c, 0);
    st8(c, p + 0x16A, mode);
    st8(c, p + 0x16B, lock);
    st16(c, p + 0x1B2, 4);
    st16(c, p + 0x17E, 2);
    st32(c, p + 0x1B4, ld32(c, p + 0x198));
    ret(c, 1);
}
} // namespace fn_padman_0453C_PadRequestMainMode

// ===== 045EC_PadRequestActAlign (was 045EC_PadRequestActAlign.cpp) =====
// padman 0x45EC PadRequestActAlign(): asks the pad's thread to send a new actuator alignment (6 bytes from data): only when the pad is
// ready, has config mode and no request is running. 1 when asked.
#include "padman.h"
namespace fn_padman_045EC_PadRequestActAlign {
using namespace padman;

IOP_DECOMP(padman, 0x45EC, PadRequestActAlign)
{
    const uint32_t p = padAt(c, arg(c, 0), arg(c, 1)), data = arg(c, 2);
    if (ld16(c, p + 0x1B0) != 1 || ld8(c, p + 0xC0) < 2 || ld16(c, p + 0x17E) == 2)
        return ret(c, 0);
    for (uint32_t i = 0; i < 6; ++i)
        st8(c, p + 0x176 + i, ld8(c, data + i));
    st16(c, p + 0x17E, 2);
    st16(c, p + 0x1B2, 5);
    st32(c, p + 0x1B4, ld32(c, p + 0x19C));
    ret(c, 1);
}
} // namespace fn_padman_045EC_PadRequestActAlign

// ===== 046A0_PadRequestButtonInfo (was 046A0_PadRequestButtonInfo.cpp) =====
// padman 0x46A0 PadRequestButtonInfo(): asks the pad's thread to send new button info (12 bytes from data): only when the pad is ready,
// has config mode, a model of at least 2 (+0xC2) and no request is running. 1 when asked.
#include "padman.h"
namespace fn_padman_046A0_PadRequestButtonInfo {
using namespace padman;

IOP_DECOMP(padman, 0x46A0, PadRequestButtonInfo)
{
    const uint32_t p = padAt(c, arg(c, 0), arg(c, 1)), data = arg(c, 2);
    if (ld16(c, p + 0x1B0) != 1 || ld8(c, p + 0xC0) < 2 || ld8(c, p + 0xC2) < 2 || ld16(c, p + 0x17E) == 2)
        return ret(c, 0);
    for (uint32_t i = 0; i < 12; ++i)
        st8(c, p + 0xF8 + i, ld8(c, data + i));
    st16(c, p + 0x1B2, 7);
    st16(c, p + 0x17E, 2);
    st32(c, p + 0x1B4, ld32(c, p + 0x1A4));
    ret(c, 1);
}
} // namespace fn_padman_046A0_PadRequestButtonInfo

// ===== 04768_PadRequestMode (was 04768_PadRequestMode.cpp) =====
// padman 0x4768 PadRequestMode(): library entry: asks the pad thread of an open, configurable pad (state 1, at least 2 modes, actuator
// info bit 2) to switch modes: the request word (mode << 6 | 0x3F) goes to +0xF0 and twelve 2s to +0xF8, request 6.
// Returns 1, or 0 when the pad cannot take it now (or a request is already running).
#include "padman.h"
namespace fn_padman_04768_PadRequestMode {
using namespace padman;

IOP_DECOMP(padman, 0x4768, PadRequestMode)
{
    const uint32_t p = padAt(c, arg(c, 0), arg(c, 1));
    const uint32_t mode = arg(c, 2);
    if (ld16(c, p + 0x1B0) != 1 || ld8(c, p + 0xC0) < 2 || !(ld8(c, p + 0xC2) & 2) || ld16(c, p + 0x17E) == 2)
        return ret(c, 0);
    const uint32_t w = (mode << 6) | 0x3F;
    st8(c, p + 0xF1, w >> 8);
    st8(c, p + 0xF2, w >> 16);
    st8(c, p + 0xF0, w);
    st8(c, p + 0xF3, w >> 24);
    for (int32_t i = 11; i >= 0; --i)
        st8(c, p + 0xF8 + i, 2);
    st16(c, p + 0x1B2, 6);
    st16(c, p + 0x17E, 2);
    st32(c, p + 0x1B4, ld32(c, p + 0x1A0));
    ret(c, 1);
}
} // namespace fn_padman_04768_PadRequestMode

// ===== 0484C_PadModeInfo (was 0484C_PadModeInfo.cpp) =====
// padman 0x484C PadModeInfo(): library entry: the word at +0xF4..+0xF7 (built from bytes) of an open pad that has at least two modes
// and actuator info of at least 2, else 0.
#include "padman.h"
namespace fn_padman_0484C_PadModeInfo {
using namespace padman;

IOP_DECOMP(padman, 0x484C, PadModeInfo)
{
    const uint32_t p = padAt(c, arg(c, 0), arg(c, 1));
    if (ld16(c, p + 0x1B0) != 1 || ld8(c, p + 0xC0) < 2 || ld8(c, p + 0xC2) < 2)
        return ret(c, 0);
    ret(c, ld8(c, p + 0xF4) + (ld8(c, p + 0xF5) << 8) + (ld8(c, p + 0xF6) << 16) + (ld8(c, p + 0xF7) << 24));
}
} // namespace fn_padman_0484C_PadModeInfo

// ===== 048F0_PadPortMax (was 048F0_PadPortMax.cpp) =====
// padman 0x48F0 PadPortMax(): library entry: the number of ports (2).
#include "padman.h"
namespace fn_padman_048F0_PadPortMax {
using namespace padman;

IOP_DECOMP(padman, 0x48F0, PadPortMax)
{
    ret(c, 2);
}
} // namespace fn_padman_048F0_PadPortMax

// ===== 048F8_PadSlotMax (was 048F8_PadSlotMax.cpp) =====
// padman 0x48F8 PadSlotMax(): library entry: how many slots a port has (sio2man's multitap answer).
#include "padman.h"
namespace fn_padman_048F8_PadSlotMax {
using namespace padman;

IOP_DECOMP(padman, 0x48F8, PadSlotMax)
{
    frame(c, 0x18);
    call(c, mod(c, stub::sio2_mtap_get_slot_max), arg(c, 0));
}
} // namespace fn_padman_048F8_PadSlotMax

// ===== 04918_PadModVersion (was 04918_PadModVersion.cpp) =====
// padman 0x4918 PadModVersion(): library entry: the module version (u16 at g_version).
#include "padman.h"
namespace fn_padman_04918_PadModVersion {
using namespace padman;

IOP_DECOMP(padman, 0x4918, PadModVersion)
{
    ret(c, ld16(c, mod(c, g_version)));
}
} // namespace fn_padman_04918_PadModVersion

// ===== 04928_PadSetDebug (was 04928_PadSetDebug.cpp) =====
// padman 0x4928 PadSetDebug(): library entry: sets the debug print level. Returns 1.
#include "padman.h"
namespace fn_padman_04928_PadSetDebug {
using namespace padman;

IOP_DECOMP(padman, 0x4928, PadSetDebug)
{
    st32(c, mod(c, g_debug), arg(c, 0));
    ret(c, 1);
}
} // namespace fn_padman_04928_PadSetDebug

// ===== 04938_PadSetUseSifCmd (was 04938_PadSetUseSifCmd.cpp) =====
// padman 0x4938 PadSetUseSifCmd(): library entry: 1 = send the pad states with an end interrupt and a SIF command. Returns 1.
#include "padman.h"
namespace fn_padman_04938_PadSetUseSifCmd {
using namespace padman;

IOP_DECOMP(padman, 0x4938, PadSetUseSifCmd)
{
    st32(c, mod(c, g_useSifCmd), arg(c, 0));
    ret(c, 1);
}
} // namespace fn_padman_04938_PadSetUseSifCmd

// ===== 04950_PadPortMask (was 04950_PadPortMask.cpp) =====
// padman 0x4950 PadPortMask(): 1 when bit (16 + n) is set in *word (the SIO2 status word: that port's "no device" bit).
#include "padman.h"
namespace fn_padman_04950_PadPortMask {
using namespace padman;

IOP_DECOMP(padman, 0x4950, PadPortMask)
{
    ret(c, (ld32(c, arg(c, 1)) & (0x10000u << arg(c, 0))) != 0 ? 1 : 0);
}
} // namespace fn_padman_04950_PadPortMask

// ===== 04968_TdsInit (was 04968_TdsInit.cpp) =====
// padman 0x4968 TdsInit(): marks every queued exchange idle and points the SIO2 transfer at the module's send and receive
// buffers.
#include "padman.h"
namespace fn_padman_04968_TdsInit {
using namespace padman;

IOP_DECOMP(padman, 0x4968, TdsInit)
{
    for (uint32_t port = 0; port < 2; ++port)
    {
        for (int32_t slot = 3; slot >= 0; --slot)
            st32(c, tdAt(c, port, slot) + td::active, 0);
        // The original clears +0x0C one port further on (port 0: port 1 slot 0's mode; port 1: the word after
        // the table, inside g_sio2), copied as is.
        st32(c, tdAt(c, port + 1, 0) + td::mode, 0);
    }
    const uint32_t s = mod(c, g_sio2);
    st32(c, s + sio2td::in, mod(c, g_dmaIn));
    st32(c, s + sio2td::out, mod(c, g_dmaOut));
    ret(c, s + sio2td::in); // left in v0
}
} // namespace fn_padman_04968_TdsInit

// ===== 049D8_TdSetId (was 049D8_TdSetId.cpp) =====
// padman 0x49D8 TdSetId(): stores the pad id of port, slot (v0 is left as port * 0x1A0).
#include "padman.h"
namespace fn_padman_049D8_TdSetId {
using namespace padman;

IOP_DECOMP(padman, 0x49D8, TdSetId)
{
    const uint32_t port = arg(c, 0), slot = arg(c, 1);
    st32(c, tdAt(c, port, slot) + td::id, arg(c, 2));
    ret(c, port * 0x1A0);
}
} // namespace fn_padman_049D8_TdSetId

// ===== 04A18_TdSetActive (was 04A18_TdSetActive.cpp) =====
// padman 0x4A18 TdSetActive(): marks the exchange of port, slot active or idle and returns the old value.
#include "padman.h"
namespace fn_padman_04A18_TdSetActive {
using namespace padman;

IOP_DECOMP(padman, 0x4A18, TdSetActive)
{
    const uint32_t t = tdAt(c, arg(c, 0), arg(c, 1));
    const uint32_t old = ld32(c, t + td::active);
    st32(c, t + td::active, arg(c, 2));
    ret(c, old);
}
} // namespace fn_padman_04A18_TdSetActive

// ===== 04A64_TdActive (was 04A64_TdActive.cpp) =====
// padman 0x4A64 TdActive(): 1 when the exchange of port, slot is active.
#include "padman.h"
namespace fn_padman_04A64_TdActive {
using namespace padman;

IOP_DECOMP(padman, 0x4A64, TdActive)
{
    ret(c, ld32(c, tdAt(c, arg(c, 0), arg(c, 1)) + td::active));
}
} // namespace fn_padman_04A64_TdActive

// ===== 04AA4_TdSetMode (was 04AA4_TdSetMode.cpp) =====
// padman 0x4AA4 TdSetMode(): stores the mode word of port, slot (from the SIO2 status) and returns the old value.
#include "padman.h"
namespace fn_padman_04AA4_TdSetMode {
using namespace padman;

IOP_DECOMP(padman, 0x4AA4, TdSetMode)
{
    const uint32_t t = tdAt(c, arg(c, 0), arg(c, 1));
    const uint32_t old = ld32(c, t + td::mode);
    st32(c, t + td::mode, arg(c, 2));
    ret(c, old);
}
} // namespace fn_padman_04AA4_TdSetMode

// ===== 04AF0_TdMode (was 04AF0_TdMode.cpp) =====
// padman 0x4AF0 TdMode(): the mode word of port, slot.
#include "padman.h"
namespace fn_padman_04AF0_TdMode {
using namespace padman;

IOP_DECOMP(padman, 0x4AF0, TdMode)
{
    ret(c, ld32(c, tdAt(c, arg(c, 0), arg(c, 1)) + td::mode));
}
} // namespace fn_padman_04AF0_TdMode

// ===== 04B30_TdQueue (was 04B30_TdQueue.cpp) =====
// padman 0x4B30 TdQueue(): appends the exchange of port, slot to the SIO2 transfer as command n: its send bytes go after the
// others, the in/out sizes grow, the port's control words are set and regdata[n] = its ctrl3 with the port in the low
// bits (regdata[n + 1] = 0 ends the list). Returns n + 1.
#include "padman.h"
namespace fn_padman_04B30_TdQueue {
using namespace padman;

IOP_DECOMP(padman, 0x4B30, TdQueue)
{
    const uint32_t n = arg(c, 0), port = arg(c, 1), slot = arg(c, 2);
    frame(c, 0x20);
    const uint32_t t = tdAt(c, port, slot);
    const uint32_t s = mod(c, g_sio2);
    call(c, mod(c, stub::memcpy), ld32(c, s + sio2td::in) + ld32(c, s + sio2td::in_size), t + td::send, ld32(c, t + td::sendSize));
    st32(c, s + sio2td::in_size, ld32(c, s + sio2td::in_size) + ld32(c, t + td::sendSize));
    st32(c, s + sio2td::out_size, ld32(c, s + sio2td::out_size) + ld32(c, t + td::recvSize));
    st32(c, s + sio2td::port_ctrl1 + port * 4, ld32(c, t + td::ctrl1));
    st32(c, s + sio2td::port_ctrl2 + port * 4, ld32(c, t + td::ctrl2));
    st32(c, s + sio2td::regdata + n * 4, (ld32(c, t + td::ctrl3) & ~3u) | (port & 3));
    st32(c, s + sio2td::regdata + (n + 1) * 4, 0);
    ret(c, n + 1);
}
} // namespace fn_padman_04B30_TdQueue

// ===== 04C4C_TdResult (was 04C4C_TdResult.cpp) =====
// padman 0x4C4C TdResult(): after a transfer, takes the reply of port, slot out of the receive buffer (out_size is the running
// read offset). The result is 1 when the SIO2 status says the transfer failed (bit 13) or nothing answered (bit
// 16 + statBit); then 0 is returned. Else the result is 0, the reply is copied and 1 is returned.
#include "padman.h"
namespace fn_padman_04C4C_TdResult {
using namespace padman;

IOP_DECOMP(padman, 0x4C4C, TdResult)
{
    const uint32_t statBit = arg(c, 0), port = arg(c, 1), slot = arg(c, 2);
    frame(c, 0x28);
    const uint32_t s = mod(c, g_sio2);
    const uint32_t t = tdAt(c, port, slot);
    if (((ld32(c, s + sio2td::stat6c) >> 13) & 1) == 1)
    {
        st32(c, t + td::result, 1);
        return ret(c, 0);
    }
    const uint32_t r = call(c, mod(c, fn::PadPortMask), statBit, s + sio2td::stat6c);
    if (r == 1)
    {
        st32(c, t + td::result, r);
        return ret(c, 0);
    }
    st32(c, t + td::result, 0);
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, t + td::recvSize)); ++i)
    {
        const uint32_t at = ld32(c, s + sio2td::out_size);
        st8(c, t + td::recv + i, ld8(c, ld32(c, s + sio2td::out) + at));
        st32(c, s + sio2td::out_size, at + 1);
    }
    ret(c, 1);
}
} // namespace fn_padman_04C4C_TdResult

// ===== 04DF8_TransferSlot (was 04DF8_TransferSlot.cpp) =====
// padman 0x4DF8 TransferSlot(): runs the exchanges of one multitap slot on both ports in one SIO2 transfer (port 1 first when its pad
// id is 0x63), and stores each port's status bits as its mode. A slot above 0 on a port that cannot use it gets result
// 10. Returns 1, or 0 when there was nothing to send.
#include "padman.h"
namespace fn_padman_04DF8_TransferSlot {
using namespace padman;

IOP_DECOMP(padman, 0x4DF8, TransferSlot)
{
    const uint32_t slot = arg(c, 0);
    const uint32_t f = frame(c, 0x48);
    const uint32_t s = mod(c, g_sio2);
    st32(c, s + sio2td::in_size, 0);
    st32(c, s + sio2td::out_size, 0);
    st32(c, s + sio2td::out_dma, 0);
    st32(c, s + sio2td::in_dma, 0);
    const uint32_t queued = f + 0x10, at = f + 0x18; // per port: queued?, its command number
    st32(c, queued + 4, 0);
    st32(c, queued + 0, 0);
    st32(c, at + 4, 0);
    st32(c, at + 0, 0);
    const uint32_t first = ld32(c, tdAt(c, 1, slot) + td::id) == 0x63 ? 1 : 0;
    uint32_t n = 0;
    uint32_t port = first;
    for (int i = 0; i < 2; ++i, port ^= 1)
    {
        if (ld32(c, tdAt(c, port, slot) + td::active) == 0)
            continue;
        const uint32_t usable = ld32(c, mod(c, g_portUsable) + port * 4);
        if (usable != 1)
            continue;
        st32(c, queued + port * 4, usable);
        st32(c, at + port * 4, n);
        n = call(c, mod(c, fn::TdQueue), n, port, slot);
    }
    if (slot != 0)
    {
        if (ld32(c, tdAt(c, 0, slot) + td::active) == 1 && ld32(c, mod(c, g_portUsable) + 0) != 1)
            st32(c, tdAt(c, 0, slot) + td::result, 10);
        if (ld32(c, tdAt(c, 1, slot) + td::active) == 1 && ld32(c, mod(c, g_portUsable) + 4) != 1)
            st32(c, tdAt(c, 1, slot) + td::result, 10);
    }
    if (n == 0)
        return ret(c, 0);
    call(c, mod(c, stub::sio2_transfer2), s);
    st32(c, s + sio2td::out_size, 0);
    port = first;
    for (int i = 0; i < 2; ++i, port ^= 1)
    {
        if (ld32(c, queued + port * 4) != 1)
            continue;
        call(c, mod(c, fn::TdResult), ld32(c, at + port * 4), port, slot);
        st32(c, s + sio2td::out_size, ld32(c, tdAt(c, port, slot) + td::recvSize));
    }
    const uint32_t stat = call(c, mod(c, stub::sio2_stat70_get));
    call(c, mod(c, fn::TdSetMode), 0, slot, (stat >> 4) & 1);
    call(c, mod(c, fn::TdSetMode), 1, slot, (stat >> 5) & 1);
    ret(c, 1);
}
} // namespace fn_padman_04DF8_TransferSlot

// ===== 050B0_SelectSlot (was 050B0_SelectSlot.cpp) =====
// padman 0x50B0 SelectSlot(): points the multitaps of the ports with an active exchange in `slot` at that slot. Returns 1, or 0
// when neither port has one (nothing is changed then).
#include "padman.h"
namespace fn_padman_050B0_SelectSlot {
using namespace padman;

IOP_DECOMP(padman, 0x50B0, SelectSlot)
{
    frame(c, 0x18);
    const uint32_t slot = arg(c, 0);
    const uint32_t m = mod(c, g_mtapSlots);
    for (int i = 0; i < 4; ++i)
        st32(c, m + i * 4, static_cast<uint32_t>(-1));
    if (ld32(c, tdAt(c, 0, slot) + td::active) == 0 && ld32(c, tdAt(c, 1, slot) + td::active) == 0)
        return ret(c, 0);
    if (ld32(c, tdAt(c, 0, slot) + td::active) == 1)
        st32(c, m + 0, slot);
    if (ld32(c, tdAt(c, 1, slot) + td::active) == 1)
        st32(c, m + 4, slot);
    call(c, mod(c, stub::sio2_mtap_change_slot), m);
    ret(c, 1);
}
} // namespace fn_padman_050B0_SelectSlot

// ===== 05194_TransferAll (was 05194_TransferAll.cpp) =====
// padman 0x5194 TransferAll(): one vblank's SIO2 work: takes the pad lock, runs each slot that has an active exchange on either port
// (selecting slots 1-3 on the multitaps first), selects slot 0 again and gives the lock back. Returns 1.
#include "padman.h"
namespace fn_padman_05194_TransferAll {
using namespace padman;

IOP_DECOMP(padman, 0x5194, TransferAll)
{
    frame(c, 0x20);
    call(c, mod(c, stub::sio2_pad_transfer_init2));
    st32(c, mod(c, g_transferTick), ld32(c, mod(c, g_transferTick)) + 1);
    for (int32_t slot = 0; slot < 4; ++slot)
    {
        if (ld32(c, tdAt(c, 0, slot) + td::active) != 1 && ld32(c, tdAt(c, 1, slot) + td::active) != 1)
            continue;
        if (slot > 0)
            call(c, mod(c, fn::SelectSlot), slot);
        call(c, mod(c, fn::TransferSlot), slot);
    }
    call(c, mod(c, fn::SelectSlot), 0);
    call(c, mod(c, stub::sio2_transfer_reset2));
    ret(c, 1);
}
} // namespace fn_padman_05194_TransferAll

// ===== 05250_TdSetCtrl1 (was 05250_TdSetCtrl1.cpp) =====
// padman 0x5250 TdSetCtrl1(): stores the port control word 1 of port, slot. Returns 1, or 0 for a port above 1.
#include "padman.h"
namespace fn_padman_05250_TdSetCtrl1 {
using namespace padman;

IOP_DECOMP(padman, 0x5250, TdSetCtrl1)
{
    const uint32_t port = arg(c, 0);
    if (port >= 2)
        return ret(c, 0);
    st32(c, tdAt(c, port, arg(c, 1)) + td::ctrl1, arg(c, 2));
    ret(c, 1);
}
} // namespace fn_padman_05250_TdSetCtrl1
