// IOP module mc2_d, part 2 of 2 (38 functions), in offset order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   015D8_Cmd25
//   0162C_SetCmd25
//   0166C_GetTerminator
//   016CC_GetTerminatorOnce
//   01738_SetGetTerminator
//   01778_SetRwEnd
//   017B4_SetEraseCmd
//   017F4_CmdBF
//   01848_SetCmdBF
//   0188C_Checksum
//   018B8_SecrCommandHandler
//   018F0_SecrDevIdHandler
//   01900_DevInit
//   01978_DevExit
//   019C8_DevGet
//   01A24_DevReset
//   01A70_DriverProbe
//   01B14_DriverAttach
//   01BF0_DepRegister
//   01CF8_DepUnregister
//   01D40_DepConnect
//   01DC8_DepDisconnect
//   01DFC_DepReply
//   01E3C_DepSend
//   01E5C_DepOpNop1
//   01E64_DepOpNop2
//   01E6C_DepOpNop3
//   01E74_DepOpTrue
//   01E7C_DepOpRequest
//   01F14_DepOpRequest2
//   01F94_Mc2Request
//   02B1C_EccMake
//   02BB8_EccCheck
//   02D50_BackupCheck
//   02EAC_BackupRestore
//   02F54_BackupRecover
//   02FB8_CopyBlock
//   031B0_FindPort

// ===== 015D8_Cmd25 (was 015D8_Cmd25.cpp) =====
// mc2_d 0x15D8 Cmd25(): (port, slot): sends SetCmd25 alone; 1 when the transfer went through and answer byte 0x3 is 0x55.
#include "mc2_d.h"
namespace fn_mc2_d_015D8_Cmd25 {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x15D8, Cmd25)
{
    frame(c, 0x18);
    call(c, mod(c, fn::SetCmd25), arg(c, 0), arg(c, 1), 0);
    call(c, mod(c, fn::SetCmdCount), 1);
    if (call(c, mod(c, fn::Transfer)) == 0)
        return ret(c, 0);
    ret(c, ld8(c, mod(c, g_reply + 0x3)) == 0x55);
}
} // namespace fn_mc2_d_015D8_Cmd25

// ===== 0162C_SetCmd25 (was 0162C_SetCmd25.cpp) =====
// mc2_d 0x162C SetCmd25(): (port, slot, i): puts {0x81, 0x25} in the transfer as command i.
// Command 0x25.
#include "mc2_d.h"
namespace fn_mc2_d_0162C_SetCmd25 {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x162C, SetCmd25)
{
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x19, 0x25);
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, 2, arg(c, 2), 0x4);
}
} // namespace fn_mc2_d_0162C_SetCmd25

// ===== 0166C_GetTerminator (was 0166C_GetTerminator.cpp) =====
// mc2_d 0x166C GetTerminator(): (port, slot): GetTerminatorOnce up to three times, until it gives something above 0. Returns its last result.
#include "mc2_d.h"
namespace fn_mc2_d_0166C_GetTerminator {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x166C, GetTerminator)
{
    frame(c, 0x20);
    uint32_t r = 0;
    for (int i = 0; i < 3; ++i)
    {
        r = call(c, mod(c, fn::GetTerminatorOnce), arg(c, 0), arg(c, 1));
        if (static_cast<int32_t>(r) > 0)
            break;
    }
    ret(c, r);
}
} // namespace fn_mc2_d_0166C_GetTerminator

// ===== 016CC_GetTerminatorOnce (was 016CC_GetTerminatorOnce.cpp) =====
// mc2_d 0x16CC GetTerminatorOnce(): (port, slot): the terminator query. 0 when the transfer failed; 1 when answer bytes 3 and 4
// are both 0x55; else 2.
#include "mc2_d.h"
namespace fn_mc2_d_016CC_GetTerminatorOnce {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x16CC, GetTerminatorOnce)
{
    frame(c, 0x18);
    call(c, mod(c, fn::SetGetTerminator), arg(c, 0), arg(c, 1), 0);
    call(c, mod(c, fn::SetCmdCount), 1);
    if (call(c, mod(c, fn::Transfer)) == 0)
        return ret(c, 0);
    const uint32_t r = mod(c, g_reply);
    if (ld8(c, r + 3) != 0x55)
        return ret(c, 2);
    ret(c, ld8(c, r + 4) == 0x55 ? 1 : 2);
}
} // namespace fn_mc2_d_016CC_GetTerminatorOnce

// ===== 01738_SetGetTerminator (was 01738_SetGetTerminator.cpp) =====
// mc2_d 0x1738 SetGetTerminator(): (port, slot, i): puts {0x81, 0x28} in the transfer as command i.
// The "get terminator" query (0x28).
#include "mc2_d.h"
namespace fn_mc2_d_01738_SetGetTerminator {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1738, SetGetTerminator)
{
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x19, 0x28);
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, 2, arg(c, 2), 0x5);
}
} // namespace fn_mc2_d_01738_SetGetTerminator

// ===== 01778_SetRwEnd (was 01778_SetRwEnd.cpp) =====
// mc2_d 0x1778 SetRwEnd(): (port, slot, i): puts {0x81, 0x81} in the transfer as command i.
// The end of a read or write (0x81).
#include "mc2_d.h"
namespace fn_mc2_d_01778_SetRwEnd {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1778, SetRwEnd)
{
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x19, 0x81);
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, 2, arg(c, 2), 0x4);
}
} // namespace fn_mc2_d_01778_SetRwEnd

// ===== 017B4_SetEraseCmd (was 017B4_SetEraseCmd.cpp) =====
// mc2_d 0x17B4 SetEraseCmd(): (port, slot, i): puts {0x81, 0x82} in the transfer as command i.
// The erase command (0x82, after SetEraseAddr).
#include "mc2_d.h"
namespace fn_mc2_d_017B4_SetEraseCmd {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x17B4, SetEraseCmd)
{
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x19, 0x82);
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, 2, arg(c, 2), 0x4);
}
} // namespace fn_mc2_d_017B4_SetEraseCmd

// ===== 017F4_CmdBF (was 017F4_CmdBF.cpp) =====
// mc2_d 0x17F4 CmdBF(): (port, slot, value): sends SetCmdBF alone; 1 when the transfer went through and answer byte 0x4 is 0x55.
#include "mc2_d.h"
namespace fn_mc2_d_017F4_CmdBF {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x17F4, CmdBF)
{
    frame(c, 0x18);
    call(c, mod(c, fn::SetCmdBF), arg(c, 0), arg(c, 1), arg(c, 2), 0);
    call(c, mod(c, fn::SetCmdCount), 1);
    if (call(c, mod(c, fn::Transfer)) == 0)
        return ret(c, 0);
    ret(c, ld8(c, mod(c, g_reply + 0x4)) == 0x55);
}
} // namespace fn_mc2_d_017F4_CmdBF

// ===== 01848_SetCmdBF (was 01848_SetCmdBF.cpp) =====
// mc2_d 0x1848 SetCmdBF(): (port, slot, value, i): puts {0x81, 0xBF, value} in the transfer as command i.
// Command 0xBF.
#include "mc2_d.h"
namespace fn_mc2_d_01848_SetCmdBF {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1848, SetCmdBF)
{
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x19, 0xBF);
    st8(c, f + 0x1A, arg(c, 2));
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, 3, arg(c, 3), 0x5);
}
} // namespace fn_mc2_d_01848_SetCmdBF

// ===== 0188C_Checksum (was 0188C_Checksum.cpp) =====
// mc2_d 0x188C Checksum(): (bytes, n): the xor of n bytes.
#include "mc2_d.h"
namespace fn_mc2_d_0188C_Checksum {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x188C, Checksum)
{
    uint32_t p = arg(c, 0), x = 0;
    for (uint32_t n = arg(c, 1); n != 0; --n)
        x ^= ld8(c, p++);
    ret(c, x & 0xFF);
}
} // namespace fn_mc2_d_0188C_Checksum

// ===== 018B8_SecrCommandHandler (was 018B8_SecrCommandHandler.cpp) =====
// mc2_d 0x18B8 SecrCommandHandler(): (port, slot, transfer): secrman's way to talk to the card while it authenticates it:
// runs the transfer through sio2man. Returns sio2_transfer2's result.
#include "mc2_d.h"
namespace fn_mc2_d_018B8_SecrCommandHandler {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x18B8, SecrCommandHandler)
{
    frame(c, 0x18);
    call(c, mod(c, stub::sio2_mc2_transfer_init));
    const uint32_t r = call(c, mod(c, stub::sio2_transfer2), arg(c, 2));
    call(c, mod(c, stub::sio2_transfer_reset3));
    ret(c, r);
}
} // namespace fn_mc2_d_018B8_SecrCommandHandler

// ===== 018F0_SecrDevIdHandler (was 018F0_SecrDevIdHandler.cpp) =====
// mc2_d 0x18F0 SecrDevIdHandler(): (port, slot): the card's number for secrman: (port & 1) * 8 + slot.
#include "mc2_d.h"
namespace fn_mc2_d_018F0_SecrDevIdHandler {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x18F0, SecrDevIdHandler)
{
    ret(c, ((arg(c, 0) & 1) << 3) + arg(c, 1));
}
} // namespace fn_mc2_d_018F0_SecrDevIdHandler

// ===== 01900_DevInit (was 01900_DevInit.cpp) =====
// mc2_d 0x1900 DevInit(): (port, slot, thread): clears the port's device entry and keeps its thread; for port 3 (the
// second, so both are ready) registers the driver with sio2d. A port other than 2/3 is only printed.
#include "mc2_d.h"
namespace fn_mc2_d_01900_DevInit {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1900, DevInit)
{
    frame(c, 0x18);
    const uint32_t port = arg(c, 0), i = port - 2;
    if (i >= 2)
    {
        call(c, mod(c, stub::Kprintf), mod(c, s_badPortNum), i);
        return;
    }
    const uint32_t d = mod(c, g_devs) + i * dev::size;
    st32(c, d + dev::device, 0);
    st8(c, d + dev::type, 0);
    st8(c, d + dev::attached, 0);
    st32(c, d + dev::thread, arg(c, 2));
    ret(c, 3); // v0 still holds the 3 it compared the port with
    if (port == 3)
        call(c, mod(c, stub::Sio2dRegisterDriver), mod(c, g_driver));
}
} // namespace fn_mc2_d_01900_DevInit

// ===== 01978_DevExit (was 01978_DevExit.cpp) =====
// mc2_d 0x1978 DevExit(): (port, slot): for port 3, takes the driver back from sio2d. A port other than 2/3 is only printed.
#include "mc2_d.h"
namespace fn_mc2_d_01978_DevExit {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1978, DevExit)
{
    frame(c, 0x18);
    const uint32_t port = arg(c, 0), i = port - 2;
    if (i >= 2)
    {
        call(c, mod(c, stub::Kprintf), mod(c, s_badPortNum), i);
        return;
    }
    ret(c, 3); // v0 still holds the 3 it compared the port with
    if (port == 3)
        call(c, mod(c, stub::Sio2dUnregisterDriver), mod(c, g_driver));
}
} // namespace fn_mc2_d_01978_DevExit

// ===== 019C8_DevGet (was 019C8_DevGet.cpp) =====
// mc2_d 0x19C8 DevGet(): (type, port, slot, attached): *attached = whether *port's device entry has a card; when it
// does (1), *type, *port and *slot become the device's.
#include "mc2_d.h"
namespace fn_mc2_d_019C8_DevGet {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x19C8, DevGet)
{
    const uint32_t typeOut = arg(c, 0), portIo = arg(c, 1), slotOut = arg(c, 2);
    const uint32_t d = mod(c, g_devs) + (ld32(c, portIo) - 2) * dev::size;
    const uint32_t attached = ld8(c, d + dev::attached);
    st32(c, arg(c, 3), attached);
    if (attached != 1)
        return ret(c, 1);
    st8(c, typeOut, ld8(c, d + dev::type));
    st32(c, portIo, ld32(c, d + dev::port));
    const uint32_t slot = ld32(c, d + dev::slot);
    st32(c, slotOut, slot);
    ret(c, slot);
}
} // namespace fn_mc2_d_019C8_DevGet

// ===== 01A24_DevReset (was 01A24_DevReset.cpp) =====
// mc2_d 0x1A24 DevReset(): (port): resets the port's device in sio2d and marks the entry empty.
#include "mc2_d.h"
namespace fn_mc2_d_01A24_DevReset {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1A24, DevReset)
{
    frame(c, 0x18);
    const uint32_t d = mod(c, g_devs) + (arg(c, 0) - 2) * dev::size;
    call(c, mod(c, stub::Sio2dDevReset), ld32(c, d + dev::device));
    st8(c, d + dev::attached, 0);
}
} // namespace fn_mc2_d_01A24_DevReset

// ===== 01A70_DriverProbe (was 01A70_DriverProbe.cpp) =====
// mc2_d 0x1A70 DriverProbe(): (device): sio2d's "is this yours?": 1 for a device of a type above 0 in port 2 or 3
// whose entry is empty. A port below 2 is printed.
#include "mc2_d.h"
namespace fn_mc2_d_01A70_DriverProbe {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1A70, DriverProbe)
{
    frame(c, 0x20);
    const uint32_t d = arg(c, 0);
    const uint32_t port = call(c, mod(c, stub::Sio2dGetDevInfo), d, 1);
    call(c, mod(c, stub::Sio2dGetDevInfo), d, 2);
    const uint32_t type = call(c, mod(c, stub::Sio2dGetDevInfo), d, 0);
    const int32_t i = static_cast<int32_t>(port - 2);
    if (i < 0)
    {
        call(c, mod(c, stub::Kprintf), mod(c, s_badPortNo), i);
        return ret(c, 0);
    }
    if (i >= 2 || ld8(c, mod(c, g_devs) + i * dev::size + dev::attached) != 0)
        return ret(c, 0);
    ret(c, static_cast<int32_t>(type) > 0);
}
} // namespace fn_mc2_d_01A70_DriverProbe

// ===== 01B14_DriverAttach (was 01B14_DriverAttach.cpp) =====
// mc2_d 0x1B14 DriverAttach(): (device): sio2d hands over a card: fills the port's device entry, checks the card
// (Mc2CardCheck); when it answers, marks the entry in use and starts the port's thread. 1 then, else 0.
#include "mc2_d.h"
namespace fn_mc2_d_01B14_DriverAttach {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1B14, DriverAttach)
{
    frame(c, 0x28);
    const uint32_t d = arg(c, 0);
    const uint32_t port = call(c, mod(c, stub::Sio2dGetDevInfo), d, 1);
    const uint32_t i = port - 2, e = mod(c, g_devs) + i * dev::size;
    st32(c, e + dev::device, d);
    st8(c, e + dev::type, call(c, mod(c, stub::Sio2dGetDevInfo), d, 0));
    st32(c, e + dev::port, port);
    st32(c, e + dev::slot, call(c, mod(c, stub::Sio2dGetDevInfo), d, 2));
    if (call(c, mod(c, fn::Mc2CardCheck), i) == 0)
        return ret(c, 0);
    st8(c, e + dev::attached, 1);
    call(c, mod(c, stub::StartThread), ld32(c, e + dev::thread), i);
    ret(c, 1);
}
} // namespace fn_mc2_d_01B14_DriverAttach

// ===== 01BF0_DepRegister (was 01BF0_DepRegister.cpp) =====
// mc2_d 0x1BF0 DepRegister(): (port): fills the dep's function table (three that do nothing, one that says yes, and the two
// request entries), makes the port's dep {2, 0, table} and registers it with dbcman, keeping the id it gives.
// 1 when that worked (id >= 0).
#include "mc2_d.h"
namespace fn_mc2_d_01BF0_DepRegister {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1BF0, DepRegister)
{
    frame(c, 0x18);
    const uint32_t port = arg(c, 0), ops = mod(c, g_depOps);
    for (int32_t k = 15; k >= 0; --k)
        st32(c, ops + k * 4, 0);
    st32(c, ops + 0x00, mod(c, fn::DepOpNop1));
    st32(c, ops + 0x04, mod(c, fn::DepOpNop2));
    st32(c, ops + 0x08, mod(c, fn::DepOpNop3));
    st32(c, ops + 0x0C, mod(c, fn::DepOpTrue));
    st32(c, ops + 0x10, mod(c, fn::DepOpRequest));
    st32(c, ops + 0x14, mod(c, fn::DepOpRequest2));
    const uint32_t i = port - 2, dep = mod(c, g_deps) + i * 0xC;
    st32(c, dep + 0x8, ops);
    st32(c, dep + 0x0, 2);
    st32(c, dep + 0x4, 0);
    st32(c, mod(c, g_answer), 0);
    const uint32_t id = call(c, mod(c, stub::DbcRegisterDep), dep, port);
    st32(c, mod(c, g_depIds) + (i << 2), id);
    ret(c, ~id >> 31);
}
} // namespace fn_mc2_d_01BF0_DepRegister

// ===== 01CF8_DepUnregister (was 01CF8_DepUnregister.cpp) =====
// mc2_d 0x1CF8 DepUnregister(): (port): unregisters the port's dep from dbcman and forgets its id (-1).
#include "mc2_d.h"
namespace fn_mc2_d_01CF8_DepUnregister {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1CF8, DepUnregister)
{
    frame(c, 0x18);
    const uint32_t id = mod(c, g_depIds) + ((arg(c, 0) - 2) << 2);
    call(c, mod(c, stub::DbcUnregisterDep), ld32(c, id));
    st32(c, id, 0xFFFFFFFF);
}
} // namespace fn_mc2_d_01CF8_DepUnregister

// ===== 01D40_DepConnect (was 01D40_DepConnect.cpp) =====
// mc2_d 0x1D40 DepConnect(): (port): tells dbcman the port's card is there (DbcConnect with {port, 0, 0}). 1, or
// dbcman's negative result.
#include "mc2_d.h"
namespace fn_mc2_d_01D40_DepConnect {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1D40, DepConnect)
{
    frame(c, 0x18);
    const uint32_t port = arg(c, 0), i = port - 2;
    const uint32_t l = mod(c, g_links) + i * 0x18;
    st32(c, l + 0x0, port);
    st32(c, l + 0x4, 0);
    st8(c, l + 0x8, 0);
    const uint32_t r = call(c, mod(c, stub::DbcConnect), ld32(c, mod(c, g_depIds) + (i << 2)), l);
    if (static_cast<int32_t>(r) >= 0)
        ret(c, 1);
}
} // namespace fn_mc2_d_01D40_DepConnect

// ===== 01DC8_DepDisconnect (was 01DC8_DepDisconnect.cpp) =====
// mc2_d 0x1DC8 DepDisconnect(): (port): tells dbcman the port's card is gone.
#include "mc2_d.h"
namespace fn_mc2_d_01DC8_DepDisconnect {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1DC8, DepDisconnect)
{
    frame(c, 0x18);
    call(c, mod(c, stub::DbcDisconnect), ld32(c, mod(c, g_depIds) + ((arg(c, 0) - 2) << 2)));
}
} // namespace fn_mc2_d_01DC8_DepDisconnect

// ===== 01DFC_DepReply (was 01DFC_DepReply.cpp) =====
// mc2_d 0x1DFC DepReply(): (id, data, size): sends the EE an answer (DbcSignalData with the alternating 0/1 word),
// then flips the word.
#include "mc2_d.h"
namespace fn_mc2_d_01DFC_DepReply {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1DFC, DepReply)
{
    frame(c, 0x18);
    const uint32_t flip = mod(c, g_signalFlip);
    call(c, mod(c, stub::DbcSignalData), arg(c, 0), ld32(c, flip), arg(c, 1), arg(c, 2));
    st32(c, flip, ld32(c, flip) == 0);
}
} // namespace fn_mc2_d_01DFC_DepReply

// ===== 01E3C_DepSend (was 01E3C_DepSend.cpp) =====
// mc2_d 0x1E3C DepSend(): (id, offset, data, size): DbcSignalData2: sends data to the EE's buffer.
#include "mc2_d.h"
namespace fn_mc2_d_01E3C_DepSend {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1E3C, DepSend)
{
    frame(c, 0x18);
    call(c, mod(c, stub::DbcSignalData2), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3));
}
} // namespace fn_mc2_d_01E3C_DepSend

// ===== 01E5C_DepOpNop1 (was 01E5C_DepOpNop1.cpp) =====
// mc2_d 0x1E5C DepOpNop1(): a dep function that does nothing.
#include "mc2_d.h"
namespace fn_mc2_d_01E5C_DepOpNop1 {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1E5C, DepOpNop1)
{
}
} // namespace fn_mc2_d_01E5C_DepOpNop1

// ===== 01E64_DepOpNop2 (was 01E64_DepOpNop2.cpp) =====
// mc2_d 0x1E64 DepOpNop2(): a dep function that does nothing.
#include "mc2_d.h"
namespace fn_mc2_d_01E64_DepOpNop2 {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1E64, DepOpNop2)
{
}
} // namespace fn_mc2_d_01E64_DepOpNop2

// ===== 01E6C_DepOpNop3 (was 01E6C_DepOpNop3.cpp) =====
// mc2_d 0x1E6C DepOpNop3(): a dep function that does nothing.
#include "mc2_d.h"
namespace fn_mc2_d_01E6C_DepOpNop3 {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1E6C, DepOpNop3)
{
}
} // namespace fn_mc2_d_01E6C_DepOpNop3

// ===== 01E74_DepOpTrue (was 01E74_DepOpTrue.cpp) =====
// mc2_d 0x1E74 DepOpTrue(): a dep function that returns 1.
#include "mc2_d.h"
namespace fn_mc2_d_01E74_DepOpTrue {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1E74, DepOpTrue)
{
    ret(c, 1);
}
} // namespace fn_mc2_d_01E74_DepOpTrue

// ===== 01E7C_DepOpRequest (was 01E7C_DepOpRequest.cpp) =====
// mc2_d 0x1E7C DepOpRequest(): (id, request, out, data, a4, a5): the dep's request entry: Mc2Request under the semaphore.
#include "mc2_d.h"
namespace fn_mc2_d_01E7C_DepOpRequest {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1E7C, DepOpRequest)
{
    frame(c, 0x38);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
    const uint32_t r = call(c, mod(c, fn::Mc2Request), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3), arg(c, 4), arg(c, 5));
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    ret(c, r);
}
} // namespace fn_mc2_d_01E7C_DepOpRequest

// ===== 01F14_DepOpRequest2 (was 01F14_DepOpRequest2.cpp) =====
// mc2_d 0x1F14 DepOpRequest2(): (id, request, out, data): the same with no fifth and sixth argument (0, 0).
#include "mc2_d.h"
namespace fn_mc2_d_01F14_DepOpRequest2 {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1F14, DepOpRequest2)
{
    frame(c, 0x30);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
    const uint32_t r = call(c, mod(c, fn::Mc2Request), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3), 0, 0);
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    ret(c, r);
}
} // namespace fn_mc2_d_01F14_DepOpRequest2

// ===== 01F94_Mc2Request (was 01F94_Mc2Request.cpp) =====
// mc2_d 0x1F94 Mc2Request(): (id, cmd, out, request): runs one EE request on the card whose dep has this id (0 when
// none). A new card answers 2 to everything but 4 and 13. The answer (g_answer: a sequence number, the id, the
// status, data) goes back with DepReply, or with DepSend after the pages for a read. *out = 0x2080. Commands:
// 1 read pages (with ECC check) / 8 read raw pages, 2 write pages (through the backup block when the erase block
// is shared with other data), 3 card spec, 4 is the card there, 5 backup state, 6 finish a cut-off rewrite,
// 7 copy a block, 9 erase a block, 10 the clock, 11 write raw pages, 12 probe, 13 clear the "new card" mark.
// Returns the status.
#include "mc2_d.h"
namespace fn_mc2_d_01F94_Mc2Request {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1F94, Mc2Request)
{
    const uint32_t f = frame(c, 0x58);
    saveRa(c, 0x54); // next to the clock buffer given to sceCdReadClock
    const uint32_t cmd = arg(c, 1), out = arg(c, 2);
    st32(c, c.sp, arg(c, 0)); // the id is kept in the caller's argument slot and read back from there
    const uint32_t portp = f + 0x20, slotp = f + 0x24;
    const uint32_t status = mod(c, g_status), answer = mod(c, g_answer), page = mod(c, g_page);
    const uint32_t pageSize = mod(c, g_pageSize), eccSize = mod(c, g_eccSize), request = mod(c, g_request);
    auto port = [&] { return ld32(c, portp); };
    auto slot = [&] { return ld32(c, slotp); };
    auto rq = [&] { return ld32(c, request); };
    auto reply = [&] {
        call(c, mod(c, fn::DepReply), ld32(c, c.sp), answer, 0x80);
        ret(c, ld32(c, status));
    };
    auto fail = [&] {
        st32(c, status, 0);
        reply();
    };

    const uint32_t found = call(c, mod(c, fn::FindPort), arg(c, 0), portp, slotp);
    st32(c, status, found);
    if (found == 0)
        return ret(c, 0);
    const uint32_t flag = call(c, mod(c, fn::Mc2GetFlag), port(), slot());
    if (flag == 2 && cmd != 4 && cmd != 0xD)
    {
        st32(c, status, flag);
        return reply();
    }
    call(c, mod(c, stub::memset), answer + 0xC, 0, 0x74);
    st32(c, request, arg(c, 3));
    st32(c, out, 0x2080);
    st32(c, answer + 8, 1);
    st32(c, answer + 4, ld32(c, c.sp));
    st32(c, answer + 0, ld32(c, answer) + 1);
    if (ld32(c, rq() + req::ecc) != 0 || cmd == 8)
        st32(c, eccSize, static_cast<int32_t>(ld32(c, rq() + req::pageSize)) / 128 * 3);
    else
        st32(c, eccSize, 0);
    st32(c, pageSize, ld32(c, rq() + req::pageSize) + ld32(c, eccSize));
    if (cmd == 1 || cmd == 8 || cmd == 2 || cmd == 5 || cmd == 6 || cmd == 0xB)
    {
        const uint32_t q = rq();
        const int32_t cardSize = static_cast<int32_t>(ld32(c, q + req::cardSize));
        const uint32_t pages = ld32(c, q + req::blockSize);
        if (cardSize < static_cast<int32_t>(ld32(c, q + req::page) + ld32(c, q + req::count)) ||
            cardSize < static_cast<int32_t>((ld32(c, q + req::backupBlock) + 1) * pages) ||
            cardSize < static_cast<int32_t>((ld32(c, q + req::backupBlock2) + 1) * pages))
            return fail();
    }
    switch (cmd)
    {
    case 1: // read pages
    case 8:
    {
        if (cmd == 8)
            st32(c, rq() + req::count, 1);
        uint32_t at = 0x80; // where the next page goes in the EE's buffer (after the answer)
        for (uint32_t k = 0; static_cast<int32_t>(k) < static_cast<int32_t>(ld32(c, rq() + req::count)); ++k)
        {
            uint32_t r = call(c, mod(c, fn::ReadPage), port(), slot(), ld32(c, rq() + req::page) + k, ld32(c, pageSize), page);
            if (cmd == 1 && r != 0)
                r = call(c, mod(c, fn::EccCheck), page, ld32(c, rq() + req::pageSize), ld32(c, eccSize));
            if (r == 0)
                st32(c, status, 0);
            if (cmd == 1)
            {
                call(c, mod(c, fn::DepSend), ld32(c, c.sp), at, page, ld32(c, rq() + req::pageSize));
                at += ld32(c, rq() + req::pageSize);
            }
            else
                call(c, mod(c, fn::DepSend), ld32(c, c.sp), at, page,
                     static_cast<uint32_t>(static_cast<int32_t>(ld32(c, pageSize)) / 128 + 1) << 7);
        }
        call(c, mod(c, fn::DepSend), ld32(c, c.sp), 0, answer, 0x80);
        return ret(c, ld32(c, status));
    }
    case 2: // write pages
    {
        uint32_t from = 0; // offset of the next page in the request's data
        int32_t pg = static_cast<int32_t>(ld32(c, rq() + req::page));
        for (;;)
        {
            uint32_t q = rq();
            const int32_t pages = static_cast<int32_t>(ld32(c, q + req::blockSize));
            const uint32_t start = pg - smod(c, pg, pages); // the erase block's first page
            // a block shared with pages the request doesn't write goes through the backup block
            bool backup = start != ld32(c, q + req::backupBlock) * pages && start != ld32(c, q + req::backupBlock2) * pages;
            if (ld32(c, rq() + req::backupBlock2) == 0)
                backup = false;
            if (backup)
            {
                uint32_t r = call(c, mod(c, fn::BackupRecover), port(), slot());
                st32(c, status, r);
                if (r == 0)
                    return reply();
                q = rq();
                st32(c, page, sdiv(c, start, ld32(c, q + req::blockSize))); // the backup names the block
                call(c, mod(c, fn::EccMake), page, ld32(c, q + req::pageSize), ld32(c, eccSize));
                q = rq();
                r = call(c, mod(c, fn::WritePage), port(), slot(), ld32(c, q + req::backupBlock2) * ld32(c, q + req::blockSize),
                         page, ld32(c, pageSize));
                st32(c, status, r);
                if (r == 0)
                    return reply();
                q = rq();
                r = call(c, mod(c, fn::CopyBlock), port(), slot(), ld32(c, q + req::backupBlock),
                         sdiv(c, start, ld32(c, q + req::blockSize)), 0);
                st32(c, status, r);
                if (r == 0)
                    return reply();
                q = rq();
                st32(c, page, sdiv(c, start, ld32(c, q + req::blockSize)));
                call(c, mod(c, fn::EccMake), page, ld32(c, q + req::pageSize), ld32(c, eccSize));
                q = rq();
                r = call(c, mod(c, fn::WritePage), port(), slot(),
                         ld32(c, q + req::backupBlock2) * ld32(c, q + req::blockSize) + 1, page, ld32(c, pageSize));
                st32(c, status, r);
                if (r == 0)
                    return reply();
            }
            const uint32_t r = call(c, mod(c, fn::EraseBlock), port(), slot(), start);
            st32(c, status, r);
            if (r == 0)
                return reply();
            for (uint32_t k = 0; static_cast<int32_t>(k) < static_cast<int32_t>(ld32(c, rq() + req::blockSize)); ++k)
            {
                q = rq();
                const int32_t inBlock = smod(c, pg, static_cast<int32_t>(ld32(c, q + req::blockSize)));
                if (static_cast<int32_t>(k) == inBlock &&
                    pg < static_cast<int32_t>(ld32(c, q + req::page) + ld32(c, q + req::count)))
                {
                    // one of the request's pages
                    call(c, mod(c, stub::memcpy), page, q + from + req::data, ld32(c, q + req::pageSize));
                    call(c, mod(c, fn::EccMake), page, ld32(c, rq() + req::pageSize), ld32(c, eccSize));
                    if (call(c, mod(c, fn::WritePage), port(), slot(), pg, page, ld32(c, pageSize)) == 0 ||
                        call(c, mod(c, fn::ReadPage), port(), slot(), pg, ld32(c, pageSize), page) == 0 ||
                        call(c, mod(c, fn::EccCheck), page, ld32(c, rq() + req::pageSize), ld32(c, eccSize)) == 0)
                        st32(c, status, 0);
                    ++pg;
                    from += ld32(c, rq() + req::pageSize);
                }
                else if (backup)
                {
                    // a page the request doesn't write: back from the backup copy, then compared
                    q = rq();
                    if (call(c, mod(c, fn::ReadPage), port(), slot(), ld32(c, q + req::backupBlock) * ld32(c, q + req::blockSize) + k,
                             ld32(c, pageSize), page) == 0)
                        return fail();
                    if (call(c, mod(c, fn::WritePage), port(), slot(), start + k, page, ld32(c, pageSize)) == 0)
                        return fail();
                    if (call(c, mod(c, fn::ReadPage), port(), slot(), start + k, ld32(c, pageSize), mod(c, g_verify)) == 0)
                        return fail();
                    st32(c, status, call(c, mod(c, stub::memcmp), page, mod(c, g_verify), ld32(c, pageSize)) == 0 ? 1 : 0);
                    continue;
                }
                if (ld32(c, status) == 0)
                    return reply();
            }
            if (backup)
            {
                q = rq();
                if (call(c, mod(c, fn::EraseBlock), port(), slot(), ld32(c, q + req::backupBlock2) * ld32(c, q + req::blockSize)) == 0)
                    return fail();
            }
            q = rq();
            if (!(pg < static_cast<int32_t>(ld32(c, q + req::page) + ld32(c, q + req::count))))
                return reply();
        }
    }
    case 3: // card spec
    {
        const uint32_t r = call(c, mod(c, fn::GetSpec), port(), slot(), page);
        st32(c, status, r);
        if (r == 0)
            return reply();
        st32(c, answer + 0xC, ld32(c, page));
        st32(c, answer + 0x10, ld32(c, page + 4));
        return reply();
    }
    case 4: // is the card there (and new?)
        if (call(c, mod(c, fn::GetTerminator), port(), slot()) == 0)
            return fail();
        st32(c, status, call(c, mod(c, fn::Mc2GetFlag), port(), slot()) == 2 ? 2 : 1);
        return reply();
    case 13: // the EE has seen the new card
        st32(c, status, 1);
        call(c, mod(c, fn::Mc2SetFlag), port(), slot(), 0);
        return reply();
    case 6:
        st32(c, status, call(c, mod(c, fn::BackupRecover), port(), slot()));
        return reply();
    case 5:
    {
        const uint32_t r = call(c, mod(c, fn::BackupCheck), port(), slot(), f + 0x28);
        const uint32_t block = ld32(c, f + 0x28);
        st32(c, status, r);
        st32(c, status + 4, block);
        return reply();
    }
    case 7:
        st32(c, status, call(c, mod(c, fn::CopyBlock), port(), slot(), ld32(c, rq() + req::to), ld32(c, rq() + req::from), 0));
        return reply();
    case 9:
        st32(c, status, call(c, mod(c, fn::EraseBlock), port(), slot(), ld32(c, rq() + req::to) * ld32(c, rq() + req::blockSize)));
        return reply();
    case 10: // the clock
    {
        const uint32_t r = call(c, mod(c, stub::sceCdReadClock), f + 0x18);
        st32(c, status, r);
        const uint32_t lo = ld32(c, f + 0x18), hi = ld32(c, f + 0x1C);
        st32(c, status + 4, lo);
        st32(c, status + 8, hi);
        return reply();
    }
    case 11: // write raw pages (erasing each 16-page block as it is reached), all from the request's first page
    {
        if (static_cast<int32_t>(ld32(c, rq() + req::count)) <= 0)
            return reply();
        for (uint32_t k = 0;;)
        {
            const uint32_t pg = ld32(c, rq() + req::page) + k;
            if ((pg & 0xF) == 0)
            {
                const uint32_t r = call(c, mod(c, fn::EraseBlock), port(), slot(), pg);
                st32(c, status, r);
                if (r == 0)
                    return reply();
            }
            const uint32_t q = rq();
            call(c, mod(c, stub::memcpy), page, q + req::data, ld32(c, q + req::pageSize));
            call(c, mod(c, fn::EccMake), page, ld32(c, rq() + req::pageSize), ld32(c, eccSize));
            const uint32_t r = call(c, mod(c, fn::WritePage), port(), slot(), ld32(c, rq() + req::page) + k, page, ld32(c, pageSize));
            st32(c, status, r);
            ++k;
            if (r == 0 || !(static_cast<int32_t>(k) < static_cast<int32_t>(ld32(c, rq() + req::count))))
                return reply();
        }
    }
    case 12:
        st32(c, status, call(c, mod(c, fn::Mc2Probe), port(), slot()));
        return reply();
    default:
        return reply();
    }
}
} // namespace fn_mc2_d_01F94_Mc2Request

// ===== 02B1C_EccMake (was 02B1C_EccMake.cpp) =====
// mc2_d 0x2B1C EccMake(): (data, size, on): when on is nonzero, writes the ECC of each 128 bytes after the data: 3 bytes
// (column parity, then the line parity as two 7-bit halves).
#include "mc2_d.h"
namespace fn_mc2_d_02B1C_EccMake {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x2B1C, EccMake)
{
    uint32_t p = arg(c, 0);
    int32_t size = static_cast<int32_t>(arg(c, 1));
    if (arg(c, 2) == 0 || size <= 0)
        return;
    uint32_t out = p + size;
    do
    {
        uint32_t col = 0, lineA = 0, lineB = 0;
        for (uint32_t i = 0; i < 0x80; ++i)
        {
            const uint32_t v = ld8(c, mod(c, g_eccTable) + ld8(c, p++));
            col ^= v;
            if (v & 0x80)
            {
                lineA ^= ~i;
                lineB ^= i;
            }
        }
        st8(c, out++, ~col & 0x77);
        st8(c, out++, ~lineA & 0x7F);
        const uint32_t last = ~lineB & 0x7F;
        st8(c, out++, last);
        ret(c, last);
        size -= 0x80;
    } while (size > 0);
}
} // namespace fn_mc2_d_02B1C_EccMake

// ===== 02BB8_EccCheck (was 02BB8_EccCheck.cpp) =====
// mc2_d 0x2BB8 EccCheck(): (data, size, eccBytes): checks (and mends) the data against the ECC stored after it: keeps
// the stored ECC, computes it again in its place, and compares the two per 128 bytes. A one-bit error is flipped
// back. 1 when all is well or mended (or there is no ECC, or the stored ECC is blank: all 0xFF), 0 when a piece
// has more than one bad bit.
#include "mc2_d.h"
namespace fn_mc2_d_02BB8_EccCheck {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x2BB8, EccCheck)
{
    const uint32_t f = frame(c, 0x38);
    saveRa(c, 0x34); // next to the stored ECC given to memcpy
    const uint32_t data = arg(c, 0), eccBytes = arg(c, 2);
    const int32_t size = static_cast<int32_t>(arg(c, 1));
    if (eccBytes == 0)
        return ret(c, 1);
    const uint32_t stored = f + 0x10;
    uint32_t fresh = data + size, old = stored;
    call(c, mod(c, stub::memcpy), stored, fresh, eccBytes);
    call(c, mod(c, fn::EccMake), data, size, eccBytes);
    if (ld32(c, stored) == 0xFFFFFFFF && ld32(c, stored + 4) == 0xFFFFFFFF && ld32(c, stored + 8) == 0xFFFFFFFF)
        return ret(c, 1);
    for (int32_t done = 0; size - done > 0; done += 0x80)
    {
        const uint32_t col = ld8(c, old) ^ ld8(c, fresh);
        const uint32_t lineA = ld8(c, old + 1) ^ ld8(c, fresh + 1);
        const uint32_t lineB = ld8(c, old + 2) ^ ld8(c, fresh + 2);
        fresh += 3;
        old += 3;
        if (lineB == 0 && lineA == 0 && col == 0)
            continue;
        if ((lineB ^ lineA) == 0x7F && ((col & 0xF) ^ (col >> 4)) == 7)
        {
            const uint32_t at = data + done + lineB; // one bit: byte lineB, bit col >> 4
            st8(c, at, ld8(c, at) ^ (1u << (col >> 4)));
            continue;
        }
        return ret(c, 0);
    }
    ret(c, 1);
}
} // namespace fn_mc2_d_02BB8_EccCheck

// ===== 02D50_BackupCheck (was 02D50_BackupCheck.cpp) =====
// mc2_d 0x2D50 BackupCheck(): (port, slot, out): looks at the backup block's first two pages, which hold the number of
// the block being rewritten (-1 when none). *out = -1; 2 (and *out = that block) when both pages hold the same
// valid block number; 1 when the backup is empty, or half written (it is then erased); 0 when a read fails or the
// number is past the card.
#include "mc2_d.h"
namespace fn_mc2_d_02D50_BackupCheck {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x2D50, BackupCheck)
{
    frame(c, 0x38);
    const uint32_t port = arg(c, 0), slot = arg(c, 1), out = arg(c, 2), page = mod(c, g_page);
    st32(c, out, 0xFFFFFFFF);
    uint32_t q = ld32(c, mod(c, g_request));
    if (call(c, mod(c, fn::ReadPage), port, slot, ld32(c, q + req::backupBlock2) * ld32(c, q + req::blockSize),
             ld32(c, mod(c, g_pageSize)), page) == 0)
        return ret(c, 0);
    const uint32_t block = ld32(c, page);
    if (block == 0xFFFFFFFF)
        return ret(c, 1);
    q = ld32(c, mod(c, g_request));
    const uint32_t pages = ld32(c, q + req::blockSize);
    if (static_cast<int32_t>(ld32(c, q + req::cardSize)) < static_cast<int32_t>((block + 1) * pages))
        return ret(c, 0);
    if (call(c, mod(c, fn::ReadPage), port, slot, ld32(c, q + req::backupBlock2) * pages + 1,
             ld32(c, mod(c, g_pageSize)), page) == 0)
        return ret(c, 0);
    const uint32_t again = ld32(c, page);
    if (again != 0xFFFFFFFF && block == again)
    {
        st32(c, out, block);
        return ret(c, 2);
    }
    q = ld32(c, mod(c, g_request));
    call(c, mod(c, fn::EraseBlock), port, slot, ld32(c, q + req::backupBlock2) * ld32(c, q + req::blockSize));
    ret(c, 1);
}
} // namespace fn_mc2_d_02D50_BackupCheck

// ===== 02EAC_BackupRestore (was 02EAC_BackupRestore.cpp) =====
// mc2_d 0x2EAC BackupRestore(): (port, slot, block): copies the backup copy back over the block, then erases the backup's
// first block. 0 when the block is past the card or the copy fails, else the erase's result.
#include "mc2_d.h"
namespace fn_mc2_d_02EAC_BackupRestore {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x2EAC, BackupRestore)
{
    frame(c, 0x28);
    const uint32_t port = arg(c, 0), slot = arg(c, 1), block = arg(c, 2);
    uint32_t q = ld32(c, mod(c, g_request));
    if (static_cast<int32_t>(ld32(c, q + req::cardSize)) < static_cast<int32_t>((block + 1) * ld32(c, q + req::blockSize)))
        return ret(c, 0);
    if (static_cast<int32_t>(block) < 0)
        return ret(c, 0);
    if (call(c, mod(c, fn::CopyBlock), port, slot, block, ld32(c, q + req::backupBlock), 1) == 0)
        return ret(c, 0);
    q = ld32(c, mod(c, g_request));
    call(c, mod(c, fn::EraseBlock), port, slot, ld32(c, q + req::backupBlock2) * ld32(c, q + req::blockSize));
}
} // namespace fn_mc2_d_02EAC_BackupRestore

// ===== 02F54_BackupRecover (was 02F54_BackupRecover.cpp) =====
// mc2_d 0x2F54 BackupRecover(): (port, slot): finishes a rewrite that was cut off: when the backup names a block
// (BackupCheck 2), restores it: 2 when that worked, else 0. Otherwise BackupCheck's result.
#include "mc2_d.h"
namespace fn_mc2_d_02F54_BackupRecover {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x2F54, BackupRecover)
{
    const uint32_t f = frame(c, 0x28);
    const uint32_t port = arg(c, 0), slot = arg(c, 1);
    const uint32_t r = call(c, mod(c, fn::BackupCheck), port, slot, f + 0x10);
    if (r != 2)
        return ret(c, r);
    ret(c, call(c, mod(c, fn::BackupRestore), port, slot, ld32(c, f + 0x10)) != 0 ? 2 : 0);
}
} // namespace fn_mc2_d_02F54_BackupRecover

// ===== 02FB8_CopyBlock (was 02FB8_CopyBlock.cpp) =====
// mc2_d 0x2FB8 CopyBlock(): (port, slot, to, from, unused): erases block `to` and copies block `from` into it page by
// page, reading each page back to compare. 0 when a block is past the card or a step fails or differs.
#include "mc2_d.h"
namespace fn_mc2_d_02FB8_CopyBlock {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x2FB8, CopyBlock)
{
    frame(c, 0x40);
    const uint32_t port = arg(c, 0), slot = arg(c, 1), to = arg(c, 2), from = arg(c, 3);
    const uint32_t page = mod(c, g_page), verify = mod(c, g_verify), pageSize = mod(c, g_pageSize);
    uint32_t q = ld32(c, mod(c, g_request));
    const uint32_t pages = ld32(c, q + req::blockSize);
    const int32_t cardSize = static_cast<int32_t>(ld32(c, q + req::cardSize));
    if (cardSize < static_cast<int32_t>((to + 1) * pages) || static_cast<int32_t>(to) < 0)
        return ret(c, 0);
    if (cardSize < static_cast<int32_t>((from + 1) * pages) || static_cast<int32_t>(from) < 0)
        return ret(c, 0);
    if (call(c, mod(c, fn::EraseBlock), port, slot, to * pages) == 0)
        return ret(c, 0);
    uint32_t r = 1;
    q = ld32(c, mod(c, g_request));
    for (uint32_t k = 0; static_cast<int32_t>(k) < static_cast<int32_t>(ld32(c, q + req::blockSize));)
    {
        r = call(c, mod(c, fn::ReadPage), port, slot, from * ld32(c, q + req::blockSize) + k, ld32(c, pageSize), page);
        if (r == 0)
            break;
        r = call(c, mod(c, fn::WritePage), port, slot, to * ld32(c, ld32(c, mod(c, g_request)) + req::blockSize) + k,
                 page, ld32(c, pageSize));
        if (r == 0)
            break;
        r = call(c, mod(c, fn::ReadPage), port, slot, to * ld32(c, ld32(c, mod(c, g_request)) + req::blockSize) + k,
                 ld32(c, pageSize), verify);
        if (r == 0)
            break;
        ++k;
        if (call(c, mod(c, stub::memcmp), page, verify, ld32(c, pageSize)) != 0)
            return ret(c, 0);
        q = ld32(c, mod(c, g_request));
    }
    ret(c, r);
}
} // namespace fn_mc2_d_02FB8_CopyBlock

// ===== 031B0_FindPort (was 031B0_FindPort.cpp) =====
// mc2_d 0x31B0 FindPort(): (id, port, slot): the port whose dep has this dbcman id: *port = 2 or 3, *slot = 0, 1. 0 when
// neither has it.
#include "mc2_d.h"
namespace fn_mc2_d_031B0_FindPort {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x31B0, FindPort)
{
    for (uint32_t i = 0; i < 2; ++i)
        if (arg(c, 0) == ld32(c, mod(c, g_depIds) + i * 4))
        {
            st32(c, arg(c, 1), i + 2);
            st32(c, arg(c, 2), 0);
            return ret(c, 1);
        }
    ret(c, 0);
}
} // namespace fn_mc2_d_031B0_FindPort
