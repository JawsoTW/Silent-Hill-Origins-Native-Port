// IOP module sio2d, part 1 of 1 (26 functions), in offset order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   00000_Sio2dGetPortSlot
//   00070_Sio2dGetDevInfo
//   0014C_Sio2dDevReset
//   00198_Sio2dProbeAttach
//   003AC_Sio2dRegisterDriver
//   006C8_Sio2dUnregisterDriver
//   007B4_Sio2dDriversInit
//   00834_Sio2dHasDriverType
//   008FC_Sio2dPadCommand
//   00978_Sio2dPadProbe
//   00A1C_Sio2dMcProbe
//   00AE4_Sio2dThread
//   00E14_start
//   00E7C_Sio2dInit
//   0108C_Sio2dStop
//   010D4_Sio2dReturn1
//   010F8_Sio2dSecrAuthCard
//   01170_Sio2dInitTransfers
//   01284_Sio2dSetPadCtrl
//   01350_Sio2dPadSetup
//   014D8_Sio2dPadTransfer
//   01518_Sio2dPadResult
//   0161C_Sio2dMcSetup
//   017F8_Sio2dMcResult
//   01880_Sio2dMcTransfer
//   0198C_ExportNop

// ===== 00000_Sio2dGetPortSlot (was 00000_Sio2dGetPortSlot.cpp) =====
// sio2d 0x0000 Sio2dGetPortSlot(device, out) (export 8): out[0] = the device's port, out[1] = its slot (bytes).
// Returns 1.
#include "sio2d.h"
namespace fn_sio2d_00000_Sio2dGetPortSlot {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x0000, Sio2dGetPortSlot)
{
    homeArgs(c, 2);
    const uint32_t d = arg(c, 0), out = arg(c, 1);
    st8(c, out, ld8(c, d + dev::port));
    st8(c, out + 1, ld8(c, d + dev::slot));
    ret(c, 1);
}
} // namespace fn_sio2d_00000_Sio2dGetPortSlot

// ===== 00070_Sio2dGetDevInfo (was 00070_Sio2dGetDevInfo.cpp) =====
// sio2d 0x0070 Sio2dGetDevInfo(device, which) (export 9): which 0 = the device's type, 1 = its port, 2 = its slot.
// Anything else prints "invalid type" and gives 0.
#include "sio2d.h"
namespace fn_sio2d_00070_Sio2dGetDevInfo {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x0070, Sio2dGetDevInfo)
{
    homeArgs(c, 2);
    frame(c, 0x20);
    const uint32_t d = arg(c, 0);
    switch (static_cast<int32_t>(arg(c, 1)))
    {
    case 0: return ret(c, ld32(c, d + dev::type));
    case 1: return ret(c, ld32(c, d + dev::port));
    case 2: return ret(c, ld32(c, d + dev::slot));
    default:
        call(c, mod(c, stub::Kprintf), mod(c, s_invalidType));
        ret(c, 0);
    }
}
} // namespace fn_sio2d_00070_Sio2dGetDevInfo

// ===== 0014C_Sio2dDevReset (was 0014C_Sio2dDevReset.cpp) =====
// sio2d 0x014C Sio2dDevReset(device) (export 10): forgets the device's driver and marks it not attached. Returns 1.
#include "sio2d.h"
namespace fn_sio2d_0014C_Sio2dDevReset {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x014C, Sio2dDevReset)
{
    homeArgs(c, 1);
    const uint32_t d = arg(c, 0);
    st32(c, d + dev::driver, 0);
    st32(c, d + dev::attached, 0);
    ret(c, 1);
}
} // namespace fn_sio2d_0014C_Sio2dDevReset

// ===== 00198_Sio2dProbeAttach (was 00198_Sio2dProbeAttach.cpp) =====
// sio2d 0x0198 Sio2dProbeAttach(device, type): offers a newly found device to the registered drivers of that type,
// in order. The first whose probe and attach both return 1 gets it (device->driver, unless one is already set,
// which only prints "sio2ProbAttach error"). Returns 1 when a driver took it, 0 when none did.
#include "sio2d.h"
namespace fn_sio2d_00198_Sio2dProbeAttach {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x0198, Sio2dProbeAttach)
{
    homeArgs(c, 2);
    frame(c, 0x20);
    const uint32_t d = arg(c, 0), type = arg(c, 1);
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_driverCount))); ++i)
    {
        if (ld32(c, driverSlot(c, i)) == 0)
            continue;
        if (ld32(c, ld32(c, driverSlot(c, i)) + drv::type) != type)
            continue;
        if (ld32(c, ld32(c, driverSlot(c, i)) + drv::probe) == 0)
            continue;
        c.v0 = ld32(c, ld32(c, driverSlot(c, i)) + drv::probe); // jalr v0
        if (call(c, c.v0, d) != 1)
            continue;
        if (ld32(c, ld32(c, driverSlot(c, i)) + drv::attach) == 0)
            continue;
        c.v0 = ld32(c, ld32(c, driverSlot(c, i)) + drv::attach); // jalr v0
        if (call(c, c.v0, d) != 1)
            continue;
        if (ld32(c, d + dev::driver) == 0)
            st32(c, d + dev::driver, ld32(c, driverSlot(c, i)));
        else
            call(c, mod(c, stub::Kprintf), mod(c, s_attachError));
        return ret(c, 1);
    }
    ret(c, 0);
}
} // namespace fn_sio2d_00198_Sio2dProbeAttach

// ===== 003AC_Sio2dRegisterDriver (was 003AC_Sio2dRegisterDriver.cpp) =====
// sio2d 0x03AC Sio2dRegisterDriver(driver) (export 6): puts the driver in the first free slot of g_drivers (none
// free: returns 0), then offers it what is already plugged in: for a pad driver the first port (0, then 1) with an
// unattached device that answers the pad probe and that a driver takes; for a memory-card driver every port 2-3 whose
// device answers the card probe. Returns 1.
#include "sio2d.h"
namespace fn_sio2d_003AC_Sio2dRegisterDriver {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x03AC, Sio2dRegisterDriver)
{
    homeArgs(c, 1);
    const uint32_t f = frame(c, 0x50);
    const uint32_t driver = arg(c, 0);
    const uint32_t answer = f + 0x28; // the pad probe's reply (byte 1 is the device type)
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
    bool registered = false;
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_driverCount))); ++i)
        if (ld32(c, driverSlot(c, i)) == 0)
        {
            st32(c, driverSlot(c, i), driver);
            registered = true;
            break;
        }
    if (!registered)
    {
        call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
        return ret(c, 0);
    }
    if (ld32(c, driver + drv::type) == TYPE_PAD)
        for (int32_t port = 0; port < 2; ++port)
        {
            const uint32_t d = device(c, port, 0);
            if (ld32(c, d + dev::attached) != 0)
                continue;
            if (static_cast<int32_t>(call(c, mod(c, fn::Sio2dPadProbe), port, 0, answer)) <= 0)
                continue;
            st32(c, d + dev::type, ld8(c, answer + 1));
            if (call(c, mod(c, fn::Sio2dProbeAttach), d, TYPE_PAD) == 1)
            {
                st32(c, d + dev::attached, 1);
                break;
            }
        }
    if (ld32(c, driver + drv::type) == TYPE_MC)
        for (int32_t port = 2; port < 4; ++port)
        {
            const uint32_t d = device(c, port, 0);
            if (ld32(c, d + dev::attached) != 0)
                continue;
            if (call(c, mod(c, fn::Sio2dMcProbe), port, 0) == 0)
                continue;
            st32(c, d + dev::type, TYPE_MC);
            if (call(c, mod(c, fn::Sio2dProbeAttach), d, TYPE_MC) == 1)
                st32(c, d + dev::attached, 1);
        }
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    ret(c, 1);
}
} // namespace fn_sio2d_003AC_Sio2dRegisterDriver

// ===== 006C8_Sio2dUnregisterDriver (was 006C8_Sio2dUnregisterDriver.cpp) =====
// sio2d 0x06C8 Sio2dUnregisterDriver(driver) (export 7): takes the driver out of g_drivers. Returns 1, or 0 when
// it was not registered.
#include "sio2d.h"
namespace fn_sio2d_006C8_Sio2dUnregisterDriver {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x06C8, Sio2dUnregisterDriver)
{
    homeArgs(c, 1);
    frame(c, 0x20);
    const uint32_t driver = arg(c, 0);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_driverCount))); ++i)
        if (ld32(c, driverSlot(c, i)) == driver)
        {
            st32(c, driverSlot(c, i), 0);
            call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
            return ret(c, 1);
        }
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    ret(c, 0);
}
} // namespace fn_sio2d_006C8_Sio2dUnregisterDriver

// ===== 007B4_Sio2dDriversInit (was 007B4_Sio2dDriversInit.cpp) =====
// sio2d 0x07B4 Sio2dDriversInit(): 16 empty driver slots.
#include "sio2d.h"
namespace fn_sio2d_007B4_Sio2dDriversInit {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x07B4, Sio2dDriversInit)
{
    st32(c, mod(c, g_driverCount), 16);
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_driverCount))); ++i)
        st32(c, driverSlot(c, i), 0);
    ret(c, 0); // v0 is the loop test that ended it
}
} // namespace fn_sio2d_007B4_Sio2dDriversInit

// ===== 00834_Sio2dHasDriverType (was 00834_Sio2dHasDriverType.cpp) =====
// sio2d 0x0834 Sio2dHasDriverType(type): 1 when a driver of that type is registered, else 0.
#include "sio2d.h"
namespace fn_sio2d_00834_Sio2dHasDriverType {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x0834, Sio2dHasDriverType)
{
    homeArgs(c, 1);
    const uint32_t type = arg(c, 0);
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_driverCount))); ++i)
        if (ld32(c, driverSlot(c, i)) != 0 && ld32(c, ld32(c, driverSlot(c, i)) + drv::type) == type)
            return ret(c, 1);
    ret(c, 0);
}
} // namespace fn_sio2d_00834_Sio2dHasDriverType

// ===== 008FC_Sio2dPadCommand (was 008FC_Sio2dPadCommand.cpp) =====
// sio2d 0x08FC Sio2dPadCommand(port, slot, command, reply, length) (not exported, unused here): sends a pad command
// of length bytes and copies the reply. Returns what Sio2dPadResult gives (the reply length, or 0 on no answer).
#include "sio2d.h"
namespace fn_sio2d_008FC_Sio2dPadCommand {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x08FC, Sio2dPadCommand)
{
    homeArgs(c, 4);
    frame(c, 0x20);
    const uint32_t port = arg(c, 0), slot = arg(c, 1), command = arg(c, 2), reply = arg(c, 3);
    call(c, mod(c, fn::Sio2dPadSetup), port, slot, command, arg(c, 4));
    call(c, mod(c, fn::Sio2dPadTransfer));
    call(c, mod(c, fn::Sio2dPadResult), port, slot, reply);
}
} // namespace fn_sio2d_008FC_Sio2dPadCommand

// ===== 00978_Sio2dPadProbe (was 00978_Sio2dPadProbe.cpp) =====
// sio2d 0x0978 Sio2dPadProbe(port, slot, reply): sends the pad "read data" command (01 42 00 00 00) and copies the
// 5-byte reply (byte 1 is the controller's type). Returns the reply length, or 0 when nothing answered.
#include "sio2d.h"
namespace fn_sio2d_00978_Sio2dPadProbe {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x0978, Sio2dPadProbe)
{
    homeArgs(c, 3);
    const uint32_t f = frame(c, 0x28);
    const uint32_t port = arg(c, 0), slot = arg(c, 1), reply = arg(c, 2);
    const uint32_t command = f + 0x18; // a copy of the 8-byte constant
    for (uint32_t i = 0; i < 8; ++i)
        st8(c, command + i, ld8(c, mod(c, k_padProbeCmd) + i));
    call(c, mod(c, fn::Sio2dPadSetup), port, slot, command, 5);
    call(c, mod(c, fn::Sio2dPadTransfer));
    call(c, mod(c, fn::Sio2dPadResult), port, slot, reply);
}
} // namespace fn_sio2d_00978_Sio2dPadProbe

// ===== 00A1C_Sio2dMcProbe (was 00A1C_Sio2dMcProbe.cpp) =====
// sio2d 0x0A1C Sio2dMcProbe(port, slot): sends the memory-card probe (81 F3) and checks the reply. Returns 1 when
// a card answered (reply byte 3 is 0x2B), else 0.
#include "sio2d.h"
namespace fn_sio2d_00A1C_Sio2dMcProbe {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x0A1C, Sio2dMcProbe)
{
    homeArgs(c, 2);
    const uint32_t f = frame(c, 0x48);
    const uint32_t port = arg(c, 0), slot = arg(c, 1);
    const uint32_t command = f + 0x18, reply = f + 0x20;
    const uint32_t length = 2, replyLength = 5;
    st8(c, command + 0, 0x81);
    st8(c, command + 1, 0xF3);
    call(c, mod(c, fn::Sio2dMcSetup), port, slot, command, length, replyLength);
    call(c, mod(c, fn::Sio2dMcTransfer), port, slot, command, length, replyLength); // result not used
    call(c, mod(c, fn::Sio2dMcResult), port, slot, reply, replyLength);
}
} // namespace fn_sio2d_00A1C_Sio2dMcProbe

// ===== 00AE4_Sio2dThread (was 00AE4_Sio2dThread.cpp) =====
// sio2d 0x0AE4 Sio2dThread(): once per vblank, under g_sema, looks at one port: on tick % 60 == 0, 30 it probes
// ports 0 and 1 for a controller, on 15, 45 ports 2 and 3 for a memory card (only while a driver of that kind is
// registered and the device is not attached yet), and offers what answers to the drivers. Never returns.
//
// The port and slot it works on are locals in its frame (f+0x14, f+0x18) that it reads back each round: the port
// is only set on the four probing ticks (on the others it keeps the last round's value), and the slot is never
// set at all, so it is whatever the stack held (0 in practice). Both are kept in the frame here too.
#include "sio2d.h"
namespace fn_sio2d_00AE4_Sio2dThread {
using namespace sio2d;

static int32_t TickPhase(Ctx &c)
{
    return static_cast<int32_t>(ld32(c, mod(c, g_tick))) % 60; // signed, as the original's division
}

IOP_DECOMP(sio2d, 0x0AE4, Sio2dThread)
{
    const uint32_t f = frame(c, 0x48);
    const uint32_t result = f + 0x10, portVar = f + 0x14, slotVar = f + 0x18, deviceVar = f + 0x1C;
    const uint32_t answer = f + 0x20;
    for (;;)
    {
        call(c, mod(c, stub::WaitVblankEnd));
        call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
        switch (TickPhase(c))
        {
        case 0: st32(c, portVar, 0); break;
        case 15: st32(c, portVar, 2); break;
        case 30: st32(c, portVar, 1); break;
        case 45: st32(c, portVar, 3); break;
        default: break;
        }
        st32(c, deviceVar, device(c, ld32(c, portVar), ld32(c, slotVar)));
        switch (TickPhase(c))
        {
        case 0:
        case 30:
            if (call(c, mod(c, fn::Sio2dHasDriverType), TYPE_PAD) == 0)
                break;
            if (ld32(c, ld32(c, deviceVar) + dev::attached) != 0)
                break;
            st32(c, result, call(c, mod(c, fn::Sio2dPadProbe), ld32(c, portVar), ld32(c, slotVar), answer));
            if (static_cast<int32_t>(ld32(c, result)) <= 0)
                break;
            st32(c, ld32(c, deviceVar) + dev::type, ld8(c, answer + 1));
            if (call(c, mod(c, fn::Sio2dProbeAttach), ld32(c, deviceVar), TYPE_PAD) == 1)
                st32(c, ld32(c, deviceVar) + dev::attached, 1);
            break;
        case 15:
        case 45:
            if (call(c, mod(c, fn::Sio2dHasDriverType), TYPE_MC) == 0)
                break;
            if (ld32(c, ld32(c, deviceVar) + dev::attached) != 0)
                break;
            st32(c, result, call(c, mod(c, fn::Sio2dMcProbe), ld32(c, portVar), ld32(c, slotVar)));
            if (ld32(c, result) == 0)
                break;
            st32(c, ld32(c, deviceVar) + dev::type, TYPE_MC);
            if (call(c, mod(c, fn::Sio2dProbeAttach), ld32(c, deviceVar), TYPE_MC) == 1)
                st32(c, ld32(c, deviceVar) + dev::attached, 1);
            break;
        default:
            break;
        }
        st32(c, mod(c, g_tick), ld32(c, mod(c, g_tick)) + 1);
        call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    }
}
} // namespace fn_sio2d_00AE4_Sio2dThread

// ===== 00E14_start (was 00E14_start.cpp) =====
// sio2d 0x0E14 _start(): module entry. Registers the sio2d library (failure: prints and returns 1, don't stay)
// and sets everything up with Sio2dInit. Returns 0 (stay resident).
#include "sio2d.h"
namespace fn_sio2d_00E14_start {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x0E14, start)
{
    frame(c, 0x18);
    st32(c, mod(c, g_running), 0);
    if (call(c, mod(c, stub::RegisterLibraryEntries), mod(c, g_exports)) != 0)
    {
        call(c, mod(c, stub::printf), mod(c, s_registerFailed));
        return ret(c, 1);
    }
    call(c, mod(c, fn::Sio2dInit));
    ret(c, 0);
}
} // namespace fn_sio2d_00E14_start

// ===== 00E7C_Sio2dInit (was 00E7C_Sio2dInit.cpp) =====
// sio2d 0x0E7C Sio2dInit() (export 4, also the EE's "refresh"): when already running, prints "Refresh request" and
// stops first. Clears the driver slots, sets up the two transfers, numbers the 16 devices (port, slot; no driver,
// not attached), makes the two locks and starts the thread (priority 0x2E, 1.5 KB stack). Returns 1, or 0 when the
// thread could not be made.
#include "sio2d.h"
namespace fn_sio2d_00E7C_Sio2dInit {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x0E7C, Sio2dInit)
{
    const uint32_t f = frame(c, 0x50);
    saveRa(c, 0x4C); // inside the 64 bytes the kit compares after the semaphore/thread parameters
    if (ld32(c, mod(c, g_running)) == 1)
    {
        call(c, mod(c, stub::printf), mod(c, s_refresh));
        call(c, mod(c, fn::Sio2dStop));
    }
    call(c, mod(c, fn::Sio2dDriversInit));
    call(c, mod(c, fn::Sio2dInitTransfers));
    for (int32_t port = 0; port < 4; ++port)
        for (int32_t slot = 0; slot < 4; ++slot)
        {
            const uint32_t d = device(c, port, slot);
            st32(c, d + dev::port, port);
            st32(c, d + dev::slot, slot);
            st32(c, d + dev::driver, 0);
            st32(c, d + dev::attached, 0);
        }
    const uint32_t sema = f + 0x20; // iop_sema_t: attr 0, option (left unset), initial 1, max 0x40
    st32(c, sema + 0x0, 0);
    st32(c, sema + 0x8, 1);
    st32(c, sema + 0xC, 0x40);
    st32(c, mod(c, g_sema), call(c, mod(c, stub::CreateSema), sema));
    st32(c, sema + 0x0, 0);
    st32(c, sema + 0x8, 1);
    st32(c, sema + 0xC, 0x40);
    st32(c, mod(c, g_secrSema), call(c, mod(c, stub::CreateSema), sema));
    const uint32_t thread = f + 0x30; // iop_thread_t: attr, option (left unset), entry, stack size, priority
    st32(c, thread + 0x0, 0x02000000); // TH_C
    st32(c, thread + 0x8, mod(c, fn::Sio2dThread));
    st32(c, thread + 0x10, 0x2E);
    st32(c, thread + 0xC, 0x600);
    st32(c, mod(c, g_threadId), call(c, mod(c, stub::CreateThread), thread));
    if (ld32(c, mod(c, g_threadId)) == 0)
        return ret(c, 0);
    call(c, mod(c, stub::StartThread), ld32(c, mod(c, g_threadId)), 0);
    st32(c, mod(c, g_running), 1);
    ret(c, 1);
}
} // namespace fn_sio2d_00E7C_Sio2dInit

// ===== 0108C_Sio2dStop (was 0108C_Sio2dStop.cpp) =====
// sio2d 0x108C Sio2dStop() (export 5): clears g_running (the thread itself keeps going). Returns 1.
#include "sio2d.h"
namespace fn_sio2d_0108C_Sio2dStop {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x108C, Sio2dStop)
{
    if (ld32(c, mod(c, g_running)) != 0)
        st32(c, mod(c, g_running), 0);
    ret(c, 1);
}
} // namespace fn_sio2d_0108C_Sio2dStop

// ===== 010D4_Sio2dReturn1 (was 010D4_Sio2dReturn1.cpp) =====
// sio2d 0x10D4 Sio2dReturn1() (export 3): does nothing, returns 1.
#include "sio2d.h"
namespace fn_sio2d_010D4_Sio2dReturn1 {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x10D4, Sio2dReturn1)
{
    ret(c, 1);
}
} // namespace fn_sio2d_010D4_Sio2dReturn1

// ===== 010F8_Sio2dSecrAuthCard (was 010F8_Sio2dSecrAuthCard.cpp) =====
// sio2d 0x10F8 Sio2dSecrAuthCard(port, slot, cnum) (export 12): secrman's SecrAuthCard (memory-card
// authentication) under g_secrSema. Returns its result.
#include "sio2d.h"
namespace fn_sio2d_010F8_Sio2dSecrAuthCard {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x10F8, Sio2dSecrAuthCard)
{
    homeArgs(c, 3);
    frame(c, 0x20);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_secrSema)));
    const uint32_t result = call(c, mod(c, stub::SecrAuthCard), arg(c, 0), arg(c, 1), arg(c, 2));
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_secrSema)));
    ret(c, result);
}
} // namespace fn_sio2d_010F8_Sio2dSecrAuthCard

// ===== 01170_Sio2dInitTransfers (was 01170_Sio2dInitTransfers.cpp) =====
// sio2d 0x1170 Sio2dInitTransfers(): the pad transfer's buffers and empty sizes, and the default port control
// words for pads (ctrl1 bytes 05 05 C0 FF, ctrl2 0x14 | 2 << 16) and memory cards (05 04 02 FF, 0xFFFF | 5 << 16),
// with ctrl2 bits 24-25 cleared.
#include "sio2d.h"
namespace fn_sio2d_01170_Sio2dInitTransfers {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x1170, Sio2dInitTransfers)
{
    const uint32_t pad = mod(c, g_padTd);
    st32(c, pad + td::in, mod(c, g_padIn));
    st32(c, pad + td::out, mod(c, g_padOut));
    st32(c, pad + td::in_size, 0);
    st32(c, pad + td::out_size, 0);
    st8(c, mod(c, g_padCtrl1) + 0, 5);
    st8(c, mod(c, g_padCtrl1) + 1, 5);
    st8(c, mod(c, g_padCtrl1) + 2, 0xC0);
    st8(c, mod(c, g_padCtrl1) + 3, 0xFF);
    st16(c, mod(c, g_padCtrl2), 0x14);
    st8(c, mod(c, g_padCtrl2) + 2, 2);
    st32(c, mod(c, g_padCtrl2), ld32(c, mod(c, g_padCtrl2)) & 0xFCFFFFFF);
    st8(c, mod(c, g_mcCtrl1) + 0, 5);
    st8(c, mod(c, g_mcCtrl1) + 1, 4);
    st8(c, mod(c, g_mcCtrl1) + 2, 2);
    st8(c, mod(c, g_mcCtrl1) + 3, 0xFF);
    st16(c, mod(c, g_mcCtrl2), 0xFFFF);
    st8(c, mod(c, g_mcCtrl2) + 2, 5);
    const uint32_t mcCtrl2 = ld32(c, mod(c, g_mcCtrl2)) & 0xFCFFFFFF;
    st32(c, mod(c, g_mcCtrl2), mcCtrl2);
    ret(c, mcCtrl2); // v0 is left holding the last value stored
}
} // namespace fn_sio2d_01170_Sio2dInitTransfers

// ===== 01284_Sio2dSetPadCtrl (was 01284_Sio2dSetPadCtrl.cpp) =====
// sio2d 0x1284 Sio2dSetPadCtrl(ctrl1, ctrl2) (not exported, unused here): sets the pad port control words from
// bytes: ctrl1[0..1], ctrl2's low half, byte 2 and bits 24-25. Returns 1.
#include "sio2d.h"
namespace fn_sio2d_01284_Sio2dSetPadCtrl {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x1284, Sio2dSetPadCtrl)
{
    homeArgs(c, 2);
    const uint32_t ctrl1 = arg(c, 0), ctrl2 = arg(c, 1);
    st8(c, mod(c, g_padCtrl1) + 0, ld8(c, ctrl1 + 0));
    st8(c, mod(c, g_padCtrl1) + 1, ld8(c, ctrl1 + 1));
    st16(c, mod(c, g_padCtrl2), ld16(c, ctrl2));
    st8(c, mod(c, g_padCtrl2) + 2, ld8(c, ctrl2 + 2));
    const uint32_t bits = (ld32(c, ctrl2) >> 24) & 3;
    st32(c, mod(c, g_padCtrl2), (ld32(c, mod(c, g_padCtrl2)) & 0xFCFFFFFF) | bits << 24);
    ret(c, 1);
}
} // namespace fn_sio2d_01284_Sio2dSetPadCtrl

// ===== 01350_Sio2dPadSetup (was 01350_Sio2dPadSetup.cpp) =====
// sio2d 0x1350 Sio2dPadSetup(port, slot, command, length): fills the pad transfer for one command on one port: no
// DMA, the port's control words, command list entry 0 (port, 0x40, send and receive length = length) ending the
// list, and the command bytes copied to the send buffer. Returns 1.
#include "sio2d.h"
namespace fn_sio2d_01350_Sio2dPadSetup {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x1350, Sio2dPadSetup)
{
    homeArgs(c, 4);
    frame(c, 0x18);
    const uint32_t port = arg(c, 0), command = arg(c, 2), length = arg(c, 3);
    const uint32_t t = mod(c, g_padTd);
    st32(c, t + td::in_size, 0);
    st32(c, t + td::out_size, 0);
    st32(c, t + td::out_dma_addr, 0);
    st32(c, t + td::in_dma_addr, 0);
    st32(c, t + td::port_ctrl1 + port * 4, ld32(c, mod(c, g_padCtrl1)));
    st32(c, t + td::port_ctrl2 + port * 4, ld32(c, mod(c, g_padCtrl2)));
    const uint32_t reg0 = t + td::regdata;
    st32(c, reg0, (ld32(c, reg0) & ~3u) | (port & 3));
    st32(c, reg0, (ld32(c, reg0) & ~0xC0u) | 0x40);
    st32(c, reg0, (ld32(c, reg0) & 0xFFFE00FF) | (length & 0x1FF) << 8);
    st32(c, reg0, (ld32(c, reg0) & 0xF803FFFF) | (length & 0x1FF) << 18);
    st32(c, reg0 + 4, 0); // end of the list
    call(c, mod(c, stub::memcpy), ld32(c, t + td::in), command, length);
    st32(c, t + td::in_size, length);
    st32(c, t + td::out_size, length);
    ret(c, 1);
}
} // namespace fn_sio2d_01350_Sio2dPadSetup

// ===== 014D8_Sio2dPadTransfer (was 014D8_Sio2dPadTransfer.cpp) =====
// sio2d 0x14D8 Sio2dPadTransfer(): runs the pad transfer through sio2man (lock, transfer, unlock).
#include "sio2d.h"
namespace fn_sio2d_014D8_Sio2dPadTransfer {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x14D8, Sio2dPadTransfer)
{
    frame(c, 0x18);
    call(c, mod(c, stub::sio2_pad_transfer_init_lock));
    call(c, mod(c, stub::sio2_transfer), mod(c, g_padTd));
    call(c, mod(c, stub::sio2_transfer_reset_unlock));
}
} // namespace fn_sio2d_014D8_Sio2dPadTransfer

// ===== 01518_Sio2dPadResult (was 01518_Sio2dPadResult.cpp) =====
// sio2d 0x1518 Sio2dPadResult(port, slot, reply): copies the pad transfer's received bytes to reply. Returns their
// count, or 0 when the transfer reports an error (stat6c bit 13) or no answer on its first port (bit 16).
#include "sio2d.h"
namespace fn_sio2d_01518_Sio2dPadResult {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x1518, Sio2dPadResult)
{
    homeArgs(c, 3);
    const uint32_t reply = arg(c, 2);
    const uint32_t t = mod(c, g_padTd);
    const uint32_t which = 0; // a local that is always 0: the transfer's first port
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, t + td::out_size)); ++i)
        st8(c, reply + i, ld8(c, ld32(c, t + td::out) + i));
    if (((ld32(c, t + td::stat6c) >> 13) & 1) == 1)
        return ret(c, 0);
    if (((0x10000u << which) & ld32(c, t + td::stat6c)) != 0)
        return ret(c, 0);
    ret(c, ld32(c, t + td::out_size));
}
} // namespace fn_sio2d_01518_Sio2dPadResult

// ===== 0161C_Sio2dMcSetup (was 0161C_Sio2dMcSetup.cpp) =====
// sio2d 0x161C Sio2dMcSetup(port, slot, command, length, replyLength): fills the memory-card transfer for one
// command on one port. It goes by DMA: one 0x24-byte block each way. Command list entry 0 is port, 0x40, 0x10,
// 0x20 with both lengths set from replyLength, then the end of the list. Returns 1.
#include "sio2d.h"
namespace fn_sio2d_0161C_Sio2dMcSetup {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x161C, Sio2dMcSetup)
{
    homeArgs(c, 4);
    frame(c, 0x18);
    const uint32_t port = arg(c, 0), command = arg(c, 2), length = arg(c, 3), replyLength = arg(c, 4);
    const uint32_t t = mod(c, g_mcTd);
    st32(c, t + td::in_dma_addr, mod(c, g_mcIn));
    st32(c, t + td::out_dma_addr, mod(c, g_mcOut));
    st32(c, t + td::out_dma_size, 0x24);
    st32(c, t + td::in_dma_size, 0x24);
    st32(c, t + td::in_dma_count, 0);
    st32(c, t + td::port_ctrl1 + port * 4, ld32(c, mod(c, g_mcCtrl1)));
    st32(c, t + td::port_ctrl2 + port * 4, ld32(c, mod(c, g_mcCtrl2)));
    const uint32_t reg0 = t + td::regdata;
    st32(c, reg0, 0);
    st32(c, reg0, (ld32(c, reg0) & ~3u) | (port & 3));
    st32(c, reg0, (ld32(c, reg0) & ~0xC0u) | 0x40);
    st32(c, reg0, ld32(c, reg0) | 0x10);
    st32(c, reg0, ld32(c, reg0) | 0x20);
    st32(c, reg0, (ld32(c, reg0) & 0xF803FFFF) | (replyLength & 0x1FF) << 18);
    st32(c, reg0, (ld32(c, reg0) & 0xFFFE00FF) | (replyLength & 0x1FF) << 8);
    call(c, mod(c, stub::memcpy), mod(c, g_mcIn), command, length);
    st32(c, t + td::in_dma_count, 1);
    st32(c, t + td::out_dma_count, 1);
    st32(c, reg0 + 4, 0); // end of the list
    ret(c, 1);
}
} // namespace fn_sio2d_0161C_Sio2dMcSetup

// ===== 017F8_Sio2dMcResult (was 017F8_Sio2dMcResult.cpp) =====
// sio2d 0x17F8 Sio2dMcResult(port, slot, reply, length): copies length bytes of the memory-card reply. Returns 1
// when a card answered (reply byte 3 is 0x2B), else 0.
#include "sio2d.h"
namespace fn_sio2d_017F8_Sio2dMcResult {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x17F8, Sio2dMcResult)
{
    homeArgs(c, 4);
    frame(c, 0x20);
    const uint32_t reply = arg(c, 2), length = arg(c, 3);
    call(c, mod(c, stub::memcpy), reply, mod(c, g_mcOut), length);
    ret(c, ld8(c, reply + 3) == 0x2B ? 1 : 0);
}
} // namespace fn_sio2d_017F8_Sio2dMcResult

// ===== 01880_Sio2dMcTransfer (was 01880_Sio2dMcTransfer.cpp) =====
// sio2d 0x1880 Sio2dMcTransfer(port, slot, command, length, replyLength): runs the memory-card transfer through
// sio2man (lock, transfer, unlock), up to 5 times, until the status reads 0x1000 in bits 12-15. Returns 1 then,
// 0 after 5 tries. The arguments are not used.
//
// Quirk kept: the status it checks is the PAD transfer's stat6c (g_padTd), not that of the memory-card transfer it
// just ran.
#include "sio2d.h"
namespace fn_sio2d_01880_Sio2dMcTransfer {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x1880, Sio2dMcTransfer)
{
    homeArgs(c, 4);
    frame(c, 0x20);
    for (int32_t attempt = 0; attempt < 5; ++attempt)
    {
        call(c, mod(c, stub::sio2_mc_transfer_init_lock));
        call(c, mod(c, stub::sio2_transfer), mod(c, g_mcTd));
        call(c, mod(c, stub::sio2_transfer_reset_unlock));
        if ((ld32(c, mod(c, g_padTd) + td::stat6c) & 0xF000) == 0x1000)
            return ret(c, 1);
    }
    ret(c, 0);
}
} // namespace fn_sio2d_01880_Sio2dMcTransfer

// ===== 0198C_ExportNop (was 0198C_ExportNop.cpp) =====
// sio2d 0x198C ExportNop(): the library's reserved entries 1, 2 and 11; does nothing.
#include "sio2d.h"
namespace fn_sio2d_0198C_ExportNop {
using namespace sio2d;

IOP_DECOMP(sio2d, 0x198C, ExportNop)
{
}
} // namespace fn_sio2d_0198C_ExportNop
