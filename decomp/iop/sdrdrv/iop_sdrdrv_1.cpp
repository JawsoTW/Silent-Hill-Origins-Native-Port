// IOP module sdrdrv, part 1 of 1 (13 functions), in offset order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   00000_SdrStart
//   00284_SdrUnload
//   003A0_SdrModuleEntry
//   003D4_sceSdrChangeThreadPriority
//   004E0_SdrMainThread
//   00588_SdrRpcDispatch
//   00DC8_sceSdrSetUserCommandFunction
//   00E10_SdrCallbackLoop
//   00F2C_SdrTrans0Handler
//   00F6C_SdrTrans1Handler
//   00FAC_SdrSpu2IrqHandler
//   00FF0_SdrCallbackThread
//   010B0_ExportNop

// ===== 00000_SdrStart (was 00000_SdrStart.cpp) =====
// sdrdrv 0x0000 SdrStart(argc, argv): loading the module. Registers the export table (returns 1, "don't stay",
// when that fails), reads the "thpri=MAIN[,CALLBACK]" argument (each 9 to 0x7B, else 0x18 with a message; a
// callback priority numerically below the main one is raised to it) and starts the RPC server thread. Returns 2
// (stay resident, removable), or 1 when CreateThread failed.
#include "sdrdrv.h"
namespace fn_sdrdrv_00000_SdrStart {
using namespace sdrdrv;

// strtol(text, 0, 10) as a thread priority: an invalid one is reported and replaced by 0x18
static uint32_t ReadPriority(Ctx &c, uint32_t text)
{
    uint32_t priority = call(c, mod(c, stub::strtol), text, 0, 10);
    if (!validPriority(priority))
    {
        call(c, mod(c, stub::Kprintf), mod(c, s_badPriority), priority);
        priority = 0x18;
    }
    return priority;
}

static bool IsDigit(Ctx &c, uint32_t at)
{
    return (call(c, mod(c, stub::look_ctype_table), static_cast<int32_t>(lds8(c, at))) & 4) != 0;
}

IOP_DECOMP(sdrdrv, 0x0000, SdrStart)
{
    const int32_t argc = static_cast<int32_t>(arg(c, 0));
    const uint32_t argv = arg(c, 1);
    const uint32_t f = frame(c, 0x48);
    saveRa(c, 0x40);
    const uint32_t intrState = f + 0x28;

    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    const uint32_t registered = call(c, mod(c, stub::RegisterLibraryEntries), mod(c, g_exports));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    if (registered != 0)
    {
        ret(c, 1);
        return;
    }

    call(c, mod(c, stub::Kprintf), mod(c, s_version));
    st32(c, mod(c, g_mainPriority), 0x18);
    st32(c, mod(c, g_callbackPriority), 0x18);
    st32(c, mod(c, g_mainThread), 0);
    st32(c, mod(c, g_callbackThread), 0);

    for (int32_t i = 1; i < argc; ++i)
    {
        const uint32_t argument = ld32(c, argv + 4u * i);
        if (call(c, mod(c, stub::strncmp), mod(c, s_thpri), argument, 6) != 0)
            continue;
        uint32_t p = ld32(c, argv + 4u * i) + 6;
        if (IsDigit(c, p))
            st32(c, mod(c, g_mainPriority), ReadPriority(c, p));
        while (IsDigit(c, p))
            ++p;
        if (lds8(c, p) == ',' && IsDigit(c, p + 1))
            st32(c, mod(c, g_callbackPriority), ReadPriority(c, p + 1));
        if (static_cast<int32_t>(ld32(c, mod(c, g_callbackPriority))) <
            static_cast<int32_t>(ld32(c, mod(c, g_mainPriority))))
        {
            call(c, mod(c, stub::Kprintf), mod(c, s_error));
            call(c, mod(c, stub::Kprintf), mod(c, s_cbHigher));
            st32(c, mod(c, g_callbackPriority), ld32(c, mod(c, g_mainPriority)));
        }
        call(c, mod(c, stub::Kprintf), mod(c, s_priorities), ld32(c, mod(c, g_mainPriority)),
             ld32(c, mod(c, g_callbackPriority)));
    }

    const uint32_t t = f + 0x10; // iop_thread_t
    st32(c, t + thread::attr, TH_C);
    st32(c, t + thread::entry, mod(c, fn_SdrMainThread));
    st32(c, t + thread::stackSize, 0x800);
    st32(c, t + thread::option, 0);
    st32(c, t + thread::priority, ld32(c, mod(c, g_mainPriority)));
    st32(c, mod(c, g_mainThread), call(c, mod(c, stub::CreateThread), t));
    if (static_cast<int32_t>(ld32(c, mod(c, g_mainThread))) <= 0)
    {
        ret(c, 1);
        return;
    }
    call(c, mod(c, stub::StartThread), ld32(c, mod(c, g_mainThread)), 0);
    call(c, mod(c, stub::Kprintf), mod(c, s_exitMain));
    ret(c, 2);
}
} // namespace fn_sdrdrv_00000_SdrStart

// ===== 00284_SdrUnload (was 00284_SdrUnload.cpp) =====
// sdrdrv 0x0284 SdrUnload(): unloading the module (start with a negative argc). Releases the export table
// (returns 2, "stay", when that fails), removes libsd's DMA and SPU2 interrupt handlers, stops the callback
// thread, removes the RPC server and stops its thread. Returns 1.
#include "sdrdrv.h"
namespace fn_sdrdrv_00284_SdrUnload {
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x0284, SdrUnload)
{
    const uint32_t intrState = frame(c, 0x20) + 0x10;
    saveRa(c, 0x1C);
    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    const uint32_t released = call(c, mod(c, stub::ReleaseLibraryEntries), mod(c, g_exports));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    if (released != 0)
    {
        ret(c, 2);
        return;
    }
    call(c, mod(c, stub::sceSdSetTransIntrHandler), 0, 0, 0);
    call(c, mod(c, stub::sceSdSetTransIntrHandler), 1, 0, 0);
    call(c, mod(c, stub::sceSdSetSpu2IntrHandler), 0, 0);
    if (static_cast<int32_t>(ld32(c, mod(c, g_callbackThread))) > 0)
    {
        call(c, mod(c, stub::TerminateThread), ld32(c, mod(c, g_callbackThread)));
        call(c, mod(c, stub::DeleteThread), ld32(c, mod(c, g_callbackThread)));
        st32(c, mod(c, g_callbackThread), 0);
    }
    if (static_cast<int32_t>(ld32(c, mod(c, g_mainThread))) > 0)
    {
        call(c, mod(c, stub::sceSifRemoveRpc), mod(c, g_rpcServer), mod(c, g_rpcQueue));
        call(c, mod(c, stub::sceSifRemoveRpcQueue), mod(c, g_rpcQueue));
        call(c, mod(c, stub::TerminateThread), ld32(c, mod(c, g_mainThread)));
        call(c, mod(c, stub::DeleteThread), ld32(c, mod(c, g_mainThread)));
        st32(c, mod(c, g_mainThread), 0);
    }
    call(c, mod(c, stub::Kprintf), mod(c, s_unloaded));
    ret(c, 1);
}
} // namespace fn_sdrdrv_00284_SdrUnload

// ===== 003A0_SdrModuleEntry (was 003A0_SdrModuleEntry.cpp) =====
// sdrdrv 0x03A0 SdrModuleEntry(argc, argv): the module's entry point (export 0). A negative argc means "unload"
// (SdrUnload, given -argc); otherwise SdrStart. Returns what they return.
#include "sdrdrv.h"
namespace fn_sdrdrv_003A0_SdrModuleEntry {
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x03A0, SdrModuleEntry)
{
    const int32_t argc = static_cast<int32_t>(arg(c, 0));
    frame(c, 0x18);
    if (argc < 0)
        call(c, mod(c, fn_SdrUnload), -argc, arg(c, 1), arg(c, 2), arg(c, 3));
    else
        call(c, mod(c, fn_SdrStart), argc, arg(c, 1), arg(c, 2), arg(c, 3));
}
} // namespace fn_sdrdrv_003A0_SdrModuleEntry

// ===== 003D4_sceSdrChangeThreadPriority (was 003D4_sceSdrChangeThreadPriority.cpp) =====
// sdrdrv 0x03D4 sceSdrChangeThreadPriority(main, callback) (export 4, also RPC 0x8F10): moves the RPC server
// thread to priority main and the callback thread to callback (raised to main when numerically below it, with a
// message). Both must be 9 to 0x7B, else returns -403 (0xFFFFFE6D). The calling thread runs at priority 8 meanwhile
// and is put back to the priority ReferThreadStatus reported. Returns 0, or ChangeThreadPriority's negative result
// (the caller's priority is then left at 8).
// Quirks kept: g_mainPriority is never updated, and g_callbackPriority only when there is no callback thread.
#include "sdrdrv.h"
namespace fn_sdrdrv_003D4_sceSdrChangeThreadPriority {
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x03D4, sceSdrChangeThreadPriority)
{
    const uint32_t mainPriority = arg(c, 0);
    uint32_t callbackPriority = arg(c, 1);
    const uint32_t status = frame(c, 0x68) + 0x10; // iop_thread_info_t
    saveRa(c, 0x60);
    if (!validPriority(mainPriority) || !validPriority(callbackPriority))
    {
        ret(c, static_cast<uint32_t>(-403));
        return;
    }
    if (static_cast<int32_t>(callbackPriority) < static_cast<int32_t>(mainPriority))
    {
        call(c, mod(c, stub::Kprintf), mod(c, s_error));
        callbackPriority = mainPriority;
        call(c, mod(c, stub::Kprintf), mod(c, s_cbHigher));
    }
    call(c, mod(c, stub::ReferThreadStatus), 0, status);
    call(c, mod(c, stub::ChangeThreadPriority), 0, 8);
    if (static_cast<int32_t>(ld32(c, mod(c, g_mainThread))) > 0)
    {
        if (static_cast<int32_t>(call(c, mod(c, stub::ChangeThreadPriority), ld32(c, mod(c, g_mainThread)),
                                      mainPriority)) < 0)
            return; // v0: the error
    }
    if (static_cast<int32_t>(ld32(c, mod(c, g_callbackThread))) > 0)
    {
        if (static_cast<int32_t>(call(c, mod(c, stub::ChangeThreadPriority), ld32(c, mod(c, g_callbackThread)),
                                      callbackPriority)) < 0)
            return;
    }
    else
        st32(c, mod(c, g_callbackPriority), callbackPriority);
    call(c, mod(c, stub::ChangeThreadPriority), 0, ld32(c, status + 0x20)); // its current priority
    ret(c, 0);
}
} // namespace fn_sdrdrv_003D4_sceSdrChangeThreadPriority

// ===== 004E0_SdrMainThread (was 004E0_SdrMainThread.cpp) =====
// sdrdrv 0x04E0 SdrMainThread(): the RPC server thread. Registers server 0x80000701 (SdrRpcDispatch, 0x40-byte
// buffer g_rpcBuffer) on its own queue, clears the 16 user command functions and serves calls forever
// (sceSifRpcLoop does not return). Returns 0.
#include "sdrdrv.h"
namespace fn_sdrdrv_004E0_SdrMainThread {
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x04E0, SdrMainThread)
{
    frame(c, 0x28);
    call(c, mod(c, stub::sceSifInitRpc), 0);
    const uint32_t self = call(c, mod(c, stub::GetThreadId));
    call(c, mod(c, stub::sceSifSetRpcQueue), mod(c, g_rpcQueue), self);
    call(c, mod(c, stub::sceSifRegisterRpc), mod(c, g_rpcServer), 0x80000701u, mod(c, fn_SdrRpcDispatch),
         mod(c, g_rpcBuffer), 0, 0, mod(c, g_rpcQueue));
    for (uint32_t i = 0; i < 16; ++i)
        st32(c, mod(c, g_userCommands) + 4 * i, 0);
    call(c, mod(c, stub::sceSifRpcLoop), mod(c, g_rpcQueue));
    ret(c, 0);
}
} // namespace fn_sdrdrv_004E0_SdrMainThread

// ===== 00588_SdrRpcDispatch (was 00588_SdrRpcDispatch.cpp) =====
// sdrdrv 0x0588 SdrRpcDispatch(command, data, size): the RPC server's function. The command's low 4 bits are a
// small argument (the core, for the effect calls); the rest picks the libsd call, made with the words of data
// (data[1], data[2], ... at +4, +8, ...). Returns the reply: g_result (set to the call's result, 0 otherwise), or
// for 0x8140 the effect attributes and for 0x81C0/0x81D0 the batch result followed by the batch's values.
//   0x8000 Init           0x8010 SetParam      0x8020 GetParam      0x8030 SetSwitch    0x8040 GetSwitch
//   0x8050 SetAddr        0x8060 GetAddr       0x8070 SetCoreAttr   0x8080 GetCoreAttr  0x8090 Note2Pitch
//   0x80A0 Pitch2Note     0x80B0 ProcBatch     0x80C0 ProcBatchEx   0x80D0 VoiceTrans   0x80E0 BlockTrans
//   0x80F0 VoiceTransStatus 0x8100 BlockTransStatus 0x8130 SetEffectAttr 0x8140 GetEffectAttr
//   0x8150 ClearEffectWorkArea 0x8160 SetTransIntrHandler 0x8170 SetSpu2IntrHandler 0x8180 StopTrans
//   0x8190 CleanEffectWorkArea 0x81A0 SetEffectMode 0x81B0 SetEffectModeParams 0x81C0/0x81D0 ProcBatch(Ex) with the
//   batch in the request, 0x8F10 sceSdrChangeThreadPriority, 0x9000-0x90F0 user commands, 0xE620/0xE630 start/stop
//   the callback thread. Anything else prints "unknown command".
#include "sdrdrv.h"
namespace fn_sdrdrv_00588_SdrRpcDispatch {
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x0588, SdrRpcDispatch)
{
    const uint32_t command = arg(c, 0);
    const uint32_t data = arg(c, 1);
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x38);
    const uint32_t result = mod(c, g_result);
    auto w = [&](uint32_t i) { return ld32(c, data + 4 * i); };
    auto h = [&](uint32_t i) { return static_cast<uint32_t>(ld16(c, data + 4 * i)); };
    auto sh = [&](uint32_t i) { return static_cast<uint32_t>(static_cast<int32_t>(lds16(c, data + 4 * i))); };

    st32(c, result, 0);
    switch (command & 0xFFF0)
    {
    case 0x8000: st32(c, result, call(c, mod(c, stub::sceSdInit), w(1))); break;
    case 0x8010: call(c, mod(c, stub::sceSdSetParam), h(1), h(2)); break;
    case 0x8020: st32(c, result, call(c, mod(c, stub::sceSdGetParam), h(1)) & 0xFFFF); break;
    case 0x8030: call(c, mod(c, stub::sceSdSetSwitch), h(1), w(2)); break;
    case 0x8040: st32(c, result, call(c, mod(c, stub::sceSdGetSwitch), h(1))); break;
    case 0x8050: call(c, mod(c, stub::sceSdSetAddr), h(1), w(2)); break;
    case 0x8060: st32(c, result, call(c, mod(c, stub::sceSdGetAddr), h(1))); break;
    case 0x8070: call(c, mod(c, stub::sceSdSetCoreAttr), h(1), h(2)); break;
    case 0x8080: st32(c, result, call(c, mod(c, stub::sceSdGetCoreAttr), h(1)) & 0xFFFF); break;
    case 0x8090:
        st32(c, result, call(c, mod(c, stub::sceSdNote2Pitch), h(1), h(2), h(3), sh(4)) & 0xFFFF);
        break;
    case 0x80A0: st32(c, result, call(c, mod(c, stub::sceSdPitch2Note), h(1), h(2), h(3)) & 0xFFFF); break;
    case 0x80B0: st32(c, result, call(c, mod(c, stub::sceSdProcBatch), w(1), w(2), w(3))); break;
    case 0x80C0: st32(c, result, call(c, mod(c, stub::sceSdProcBatchEx), w(1), w(2), w(3), w(4))); break;
    case 0x80D0: st32(c, result, call(c, mod(c, stub::sceSdVoiceTrans), sh(1), h(2), w(3), w(4), w(5))); break;
    case 0x80E0: st32(c, result, call(c, mod(c, stub::sceSdBlockTrans), sh(1), h(2), w(3), w(4), w(5))); break;
    case 0x80F0: st32(c, result, call(c, mod(c, stub::sceSdVoiceTransStatus), sh(1), sh(2))); break;
    case 0x8100: st32(c, result, call(c, mod(c, stub::sceSdBlockTransStatus), sh(1), sh(2))); break;
    case 0x8180: st32(c, result, call(c, mod(c, stub::sceSdStopTrans), w(1))); break;
    case 0x8160:
    {
        // data[1]: the DMA channel (0, anything else = 1); data[2]: install (non-zero) or remove the handler
        const uint32_t channel = w(1) != 0 ? 1 : 0;
        const uint32_t handler = w(2) == 0 ? 0 : mod(c, channel ? fn_SdrTrans1Handler : fn_SdrTrans0Handler);
        st32(c, result, call(c, mod(c, stub::sceSdSetTransIntrHandler), channel, handler, 0));
        break;
    }
    case 0x8170:
        st32(c, result, call(c, mod(c, stub::sceSdSetSpu2IntrHandler), w(1) != 0 ? mod(c, fn_SdrSpu2IrqHandler) : 0, 0));
        break;
    case 0x8130: st32(c, result, call(c, mod(c, stub::sceSdSetEffectAttr), command & 0xF, data)); break;
    case 0x8140: call(c, mod(c, stub::sceSdGetEffectAttr), command & 0xF, mod(c, g_effectAttr)); break;
    case 0x81A0: st32(c, result, call(c, mod(c, stub::sceSdSetEffectMode), command & 0xF, data)); break;
    case 0x81B0: st32(c, result, call(c, mod(c, stub::sceSdSetEffectModeParams), command & 0xF, data)); break;
    case 0x8150: st32(c, result, call(c, mod(c, stub::sceSdClearEffectWorkArea), w(1), w(2), w(3))); break;
    case 0x8190: st32(c, result, call(c, mod(c, stub::sceSdCleanEffectWorkArea), w(1), w(2), w(3))); break;
    case 0x81C0:
    case 0x81D0:
    {
        // the batch (sceSdBatch entries) is in the request from data+8; its count is data's second halfword
        const uint32_t v = (command & 0xFFF0) == 0x81C0
                               ? call(c, mod(c, stub::sceSdProcBatch), data + 8, mod(c, g_batchResults), ld16(c, data + 2))
                               : call(c, mod(c, stub::sceSdProcBatchEx), data + 8, mod(c, g_batchResults),
                                      ld16(c, data + 2), w(1));
        st32(c, result, v);
        st32(c, mod(c, g_batchCount), v);
        break;
    }
    case 0x8F10: st32(c, result, call(c, mod(c, fn_sceSdrChangeThreadPriority), w(1), w(2))); break;
    case 0x9000: case 0x9010: case 0x9020: case 0x9030: case 0x9040: case 0x9050: case 0x9060: case 0x9070:
    case 0x9080: case 0x9090: case 0x90A0: case 0x90B0: case 0x90C0: case 0x90D0: case 0x90E0: case 0x90F0:
    {
        const uint32_t slot = mod(c, g_userCommands) + ((command & 0xF0) >> 2);
        if (ld32(c, slot) != 0)
        {
            c.v0 = ld32(c, slot); // jalr v0: a function that sets no v0 hands back its own address
            st32(c, result, call(c, c.v0, command, data));
        }
        break;
    }
    case 0xE620:
    {
        const uint32_t t = f + 0x18; // iop_thread_t
        st32(c, t + thread::attr, TH_C);
        st32(c, t + thread::entry, mod(c, fn_SdrCallbackThread));
        st32(c, t + thread::stackSize, 0x800);
        st32(c, t + thread::option, 0);
        st32(c, t + thread::priority, ld32(c, mod(c, g_callbackPriority)));
        st32(c, mod(c, g_callbackThread), call(c, mod(c, stub::CreateThread), t));
        call(c, mod(c, stub::StartThread), ld32(c, mod(c, g_callbackThread)), 0);
        call(c, mod(c, stub::Kprintf), mod(c, s_cbCreated));
        break;
    }
    case 0xE630:
        if (static_cast<int32_t>(ld32(c, mod(c, g_callbackThread))) > 0)
        {
            call(c, mod(c, stub::TerminateThread), ld32(c, mod(c, g_callbackThread)));
            call(c, mod(c, stub::DeleteThread), ld32(c, mod(c, g_callbackThread)));
            st32(c, mod(c, g_callbackThread), 0);
            call(c, mod(c, stub::Kprintf), mod(c, s_cbDeleted));
        }
        break;
    default:
        call(c, mod(c, stub::Kprintf), mod(c, s_unknownCmd), command & 0xFFF0);
        break;
    }

    switch (command & 0xFFF0)
    {
    case 0x81C0:
    case 0x81D0: ret(c, mod(c, g_batchCount)); break;
    case 0x8140: ret(c, mod(c, g_effectAttr)); break;
    default: ret(c, result); break;
    }
}
} // namespace fn_sdrdrv_00588_SdrRpcDispatch

// ===== 00DC8_sceSdrSetUserCommandFunction (was 00DC8_sceSdrSetUserCommandFunction.cpp) =====
// sdrdrv 0x0DC8 sceSdrSetUserCommandFunction(command, function) (export 5): installs the function RPC command
// 0x9000-0x90F0 runs (slot (command & 0xF0) >> 4) and returns the one it replaces. Any other command returns -1
// (the original branches to a shared `jr ra; li v0, -1` at 0x0E04, which is part of this function).
// The check is command - 0x9000 < 0xF1 (0x9000-0x90F0 inclusive); the low 4 bits are ignored (0x9005 is slot 0).
#include "sdrdrv.h"
namespace fn_sdrdrv_00DC8_sceSdrSetUserCommandFunction {
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x0DC8, sceSdrSetUserCommandFunction)
{
    const uint32_t command = arg(c, 0), function = arg(c, 1);
    if (command - 0x9000u >= 0xF1u)
    {
        ret(c, 0xFFFFFFFFu);
        return;
    }
    const uint32_t slot = mod(c, g_userCommands) + ((command & 0xF0) >> 2);
    const uint32_t old = ld32(c, slot);
    st32(c, slot, function);
    ret(c, old);
}
} // namespace fn_sdrdrv_00DC8_sceSdrSetUserCommandFunction

// ===== 00E10_SdrCallbackLoop (was 00E10_SdrCallbackLoop.cpp) =====
// sdrdrv 0x0E10 SdrCallbackLoop(): the callback thread's work, forever. While g_eventFlags has bits set it sends
// a copy of the 0x40-byte g_events to the EE (sceSifCallRpc function 0 on g_eeClient, blocking, no reply) and
// clears the bits it sent; bits that arrived meanwhile are sent next time round. When nothing is left it cancels
// pending wakeups (clearing the flags) and sleeps until an interrupt handler wakes it.
#include "sdrdrv.h"
namespace fn_sdrdrv_00E10_SdrCallbackLoop {
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x0E10, SdrCallbackLoop)
{
    const uint32_t intrState = frame(c, 0x40) + 0x28;
    saveRa(c, 0x3C);
    const uint32_t flags = mod(c, g_eventFlags), sent = mod(c, g_eventsSent);
    for (;;)
    {
        if (ld32(c, flags) != 0)
        {
            for (;;)
            {
                call(c, mod(c, stub::CpuSuspendIntr), intrState);
                for (uint32_t i = 0; i < 0x40; i += 4)
                    st32(c, sent + i, ld32(c, mod(c, g_events) + i));
                call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
                call(c, mod(c, stub::sceSifCallRpc), mod(c, g_eeClient), 0, 0, sent, 0x40, 0, 0, 0, 0);
                call(c, mod(c, stub::CpuSuspendIntr), intrState);
                if (ld32(c, flags) == ld32(c, sent))
                    break;
                const uint32_t state = ld32(c, intrState);
                st32(c, flags, ld32(c, flags) & ~ld32(c, sent));
                call(c, mod(c, stub::CpuResumeIntr), state);
            }
            st32(c, flags, 0);
            call(c, mod(c, stub::iCancelWakeupThread), 0);
            call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
        }
        call(c, mod(c, stub::SleepThread));
    }
}
} // namespace fn_sdrdrv_00E10_SdrCallbackLoop

// ===== 00F2C_SdrTrans0Handler (was 00F2C_SdrTrans0Handler.cpp) =====
// sdrdrv 0x0F2C SdrTrans0Handler(): libsd's handler for DMA channel 0's transfer-done interrupt: sets 0x100 in g_eventFlags and wakes the
// callback thread. Returns 0.
#include "sdrdrv.h"
namespace fn_sdrdrv_00F2C_SdrTrans0Handler {
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x0F2C, SdrTrans0Handler)
{
    frame(c, 0x18);
    st32(c, mod(c, g_eventFlags), ld32(c, mod(c, g_eventFlags)) | 0x100);
    call(c, mod(c, stub::iWakeupThread), ld32(c, mod(c, g_callbackThread)));
    ret(c, 0);
}
} // namespace fn_sdrdrv_00F2C_SdrTrans0Handler

// ===== 00F6C_SdrTrans1Handler (was 00F6C_SdrTrans1Handler.cpp) =====
// sdrdrv 0x0F6C SdrTrans1Handler(): libsd's handler for DMA channel 1's transfer-done interrupt: sets 0x200 in g_eventFlags and wakes the
// callback thread. Returns 0.
#include "sdrdrv.h"
namespace fn_sdrdrv_00F6C_SdrTrans1Handler {
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x0F6C, SdrTrans1Handler)
{
    frame(c, 0x18);
    st32(c, mod(c, g_eventFlags), ld32(c, mod(c, g_eventFlags)) | 0x200);
    call(c, mod(c, stub::iWakeupThread), ld32(c, mod(c, g_callbackThread)));
    ret(c, 0);
}
} // namespace fn_sdrdrv_00F6C_SdrTrans1Handler

// ===== 00FAC_SdrSpu2IrqHandler (was 00FAC_SdrSpu2IrqHandler.cpp) =====
// sdrdrv 0x0FAC SdrSpu2IrqHandler(argument): libsd's SPU2 interrupt handler: sets 0x400 in g_eventFlags, keeps
// the argument (which cores raised it) for the EE and wakes the callback thread. Returns 0.
#include "sdrdrv.h"
namespace fn_sdrdrv_00FAC_SdrSpu2IrqHandler {
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x0FAC, SdrSpu2IrqHandler)
{
    frame(c, 0x18);
    st32(c, mod(c, g_eventFlags), ld32(c, mod(c, g_eventFlags)) | 0x400);
    st32(c, mod(c, g_eventIrqArg), arg(c, 0));
    call(c, mod(c, stub::iWakeupThread), ld32(c, mod(c, g_callbackThread)));
    ret(c, 0);
}
} // namespace fn_sdrdrv_00FAC_SdrSpu2IrqHandler

// ===== 00FF0_SdrCallbackThread (was 00FF0_SdrCallbackThread.cpp) =====
// sdrdrv 0x0FF0 SdrCallbackThread(): the callback thread (started by RPC 0xE620). Clears g_eventFlags, binds
// g_eeClient to the EE's server 0x80000704 (retrying after a short busy wait until the EE has it), then runs
// SdrCallbackLoop. When sceSifBindRpc fails it prints "error" and hangs (the original jumps to itself).
#include "sdrdrv.h"
namespace fn_sdrdrv_00FF0_SdrCallbackThread {
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x0FF0, SdrCallbackThread)
{
    frame(c, 0x18);
    st32(c, mod(c, g_eventFlags), 0);
    do
    {
        if (static_cast<int32_t>(call(c, mod(c, stub::sceSifBindRpc), mod(c, g_eeClient), 0x80000704u, 0)) < 0)
        {
            call(c, mod(c, stub::Kprintf), mod(c, s_bindError));
            for (;;)
                c.m.r32(mod(c, g_eeClientServer)); // the original spins here for ever (j to itself)
        }
        // the original counts a register down from 0x270F to -1 here (a delay with no other effect)
    } while (ld32(c, mod(c, g_eeClientServer)) == 0);
    call(c, mod(c, fn_SdrCallbackLoop));
    ret(c, 0);
}
} // namespace fn_sdrdrv_00FF0_SdrCallbackThread

// ===== 010B0_ExportNop (was 010B0_ExportNop.cpp) =====
// sdrdrv 0x10B0 ExportNop(): returns at once (v0 untouched). Exports 1-3 of the "sdrdrv" library point here (the
// usual reserved slots).
#include "sdrdrv.h"
namespace fn_sdrdrv_010B0_ExportNop {
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x10B0, ExportNop)
{
}
} // namespace fn_sdrdrv_010B0_ExportNop
