// IOP module dbcman, part 1 of 1 (75 functions), in offset order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   00000_DbcmanStart
//   0009C_DbcmanNop
//   000A4_SendLinkTable
//   00158_DbcRegisterDep
//   00188_DbcUnregisterDep
//   001BC_DbcConnect
//   00280_DbcDisconnect
//   002F4_DmaDone
//   0031C_DbcSignalData
//   00428_DbcSignalData2
//   0054C_CreateSocket
//   005A4_DeleteSocket
//   005F4_GetDepOfSocket
//   00624_FindSocketDep
//   00670_InitDevice
//   006C4_EndDevice
//   00718_GetStatus
//   00740_SendData
//   007D0_SendData2
//   00850_SetWorkData
//   008D0_SetEeLinkAddr
//   008F8_GetModVersion
//   00930_DebugPrint
//   00950_DepsInit
//   00978_DepAlloc
//   00A1C_DepFree
//   00A84_DepAttach
//   00B68_DepDetach
//   00C00_DepFindFree
//   00D24_DepFind
//   00E48_DepSetLinked
//   00E88_DepSetUnlinked
//   00ECC_DepFunc
//   00F20_SocketsInit
//   00F48_SocketAlloc
//   01080_SocketBuffer
//   010E0_SocketFree
//   01148_SocketFindFree
//   01270_SocketSetLinked
//   012B0_SocketSetUnlinked
//   012F4_SocketValid
//   01324_DebugPrint2
//   01340_PrintLinkTable
//   013C0_LinksInit
//   013FC_LinkDep
//   014CC_UnlinkDep
//   0154C_LinkSocket
//   01618_UnlinkSocket
//   01698_DepOfSocket
//   016E0_SocketOfDep
//   01730_DepInit
//   01768_DepEnd
//   017A0_DepFunc2
//   017D8_DepSetWork
//   01848_DepSendData
//   018CC_DepSendData2
//   01940_RpcCreateSocket
//   01978_RpcDeleteSocket
//   019AC_RpcGetDep
//   019E0_RpcInitDevice
//   01A14_RpcEndDevice
//   01A48_RpcGetStatus
//   01A7C_RpcFindSocketDep
//   01AAC_RpcSendData
//   01AF8_RpcSendData2
//   01B34_RpcSetWorkData
//   01B70_RpcSendData2Big
//   01BCC_RpcSendData3
//   01C28_RpcSetEeLinkAddr
//   01C5C_RpcGetModVersion
//   01C88_RpcDispatch
//   01D94_RpcThread
//   01E2C_RpcThread2
//   01EC4_RpcThread3
//   01F98_StartThreads

// ===== 00000_DbcmanStart (was 00000_DbcmanStart.cpp) =====
// dbcman 0x0000 DbcmanStart(): module entry: registers the dbcman library, makes the DMA lock (a semaphore with count 1), clears the
// EE link table, starts the RPC threads and empties the dep, socket and link tables. Returns 0 (stay resident), or 1
// when the library could not be registered.
#include "dbcman.h"
namespace fn_dbcman_00000_DbcmanStart {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0000, DbcmanStart)
{
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20); // next to the semaphore parameters CreateSema is given
    if (call(c, mod(c, stub::RegisterLibraryEntries), mod(c, g_exports)) != 0)
        return ret(c, 1);
    const uint32_t sp = f + 0x10; // iop_sema_t {attr, option, initial, max}
    st32(c, sp + 0x0, 0);
    st32(c, sp + 0x8, 1);
    st32(c, sp + 0xC, 0x40);
    st32(c, mod(c, g_sema), call(c, mod(c, stub::CreateSema), sp));
    for (int32_t i = COUNT - 1; i >= 0; --i)
        st32(c, eeLink(c, i), 0);
    st32(c, mod(c, g_eeLinkAddr), 0);
    call(c, mod(c, fn::StartThreads));
    call(c, mod(c, fn::DepsInit));
    call(c, mod(c, fn::SocketsInit));
    call(c, mod(c, fn::LinksInit));
    ret(c, 0);
}
} // namespace fn_dbcman_00000_DbcmanStart

// ===== 0009C_DbcmanNop (was 0009C_DbcmanNop.cpp) =====
// dbcman 0x009C DbcmanNop(): an empty library entry (does nothing; v0 is left as it was).
#include "dbcman.h"
namespace fn_dbcman_0009C_DbcmanNop {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x009C, DbcmanNop)
{
}
} // namespace fn_dbcman_0009C_DbcmanNop

// ===== 000A4_SendLinkTable (was 000A4_SendLinkTable.cpp) =====
// dbcman 0x00A4 SendLinkTable(): copies the 16-word link table (1 = that socket is linked to a device) to the EE address the EE gave
// with SetEeLinkAddr, by SIF DMA, and waits for the copy to finish. Returns 1, or 0 (after a debug print that is
// compiled out) when the EE has not said where its table is yet.
#include "dbcman.h"
namespace fn_dbcman_000A4_SendLinkTable {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x00A4, SendLinkTable)
{
    const uint32_t f = frame(c, 0xA0);
    saveRa(c, 0x9C); // next to the interrupt state CpuSuspendIntr is given
    const uint32_t intrState = f + 0x90;
    st32(c, intrState, 0);
    const uint32_t eeAddr = ld32(c, mod(c, g_eeLinkAddr));
    if (eeAddr == 0)
    {
        call(c, mod(c, fn::DebugPrint), mod(c, s_dmaFailedCommon));
        return ret(c, 0);
    }
    const uint32_t dma = f + 0x10; // SifDmaTransfer {src, dest, size, attr}
    st32(c, dma + 0x4, eeAddr);
    st32(c, dma + 0x0, mod(c, g_eeLinks));
    st32(c, dma + 0x8, 0x80);
    st32(c, dma + 0xC, 0);
    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    const uint32_t id = call(c, mod(c, stub::sceSifSetDma), dma, 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    if (id == 0)
        call(c, mod(c, stub::Kprintf), mod(c, s_dmaFailed));
    while (static_cast<int32_t>(call(c, mod(c, stub::sceSifDmaStat), id)) >= 0)
        call(c, mod(c, stub::DelayThread), 100);
    ret(c, 1);
}
} // namespace fn_dbcman_000A4_SendLinkTable

// ===== 00158_DbcRegisterDep (was 00158_DbcRegisterDep.cpp) =====
// dbcman 0x0158 DbcRegisterDep(): library entry: a driver registers a dep (info = {id1, id2, function table}). Returns its number,
// or -11 when all 16 are taken.
#include "dbcman.h"
namespace fn_dbcman_00158_DbcRegisterDep {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0158, DbcRegisterDep)
{
    frame(c, 0x18);
    const int32_t r = static_cast<int32_t>(call(c, mod(c, fn::DepAlloc), arg(c, 0)));
    ret(c, r < 0 ? static_cast<uint32_t>(-11) : static_cast<uint32_t>(r));
}
} // namespace fn_dbcman_00158_DbcRegisterDep

// ===== 00188_DbcUnregisterDep (was 00188_DbcUnregisterDep.cpp) =====
// dbcman 0x0188 DbcUnregisterDep(): library entry: a driver gives its dep back (unlinking it first if a socket uses it). Returns 1,
// or -12 when the dep was not registered.
#include "dbcman.h"
namespace fn_dbcman_00188_DbcUnregisterDep {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0188, DbcUnregisterDep)
{
    frame(c, 0x18);
    ret(c, call(c, mod(c, fn::DepFree), arg(c, 0)) == 1 ? 1 : static_cast<uint32_t>(-12));
}
} // namespace fn_dbcman_00188_DbcUnregisterDep

// ===== 001BC_DbcConnect (was 001BC_DbcConnect.cpp) =====
// dbcman 0x01BC DbcConnect(): library entry: the driver says a device is now there for dep depNo (info = {port, slot, ?, name[16]}).
// The dep is attached and linked to a waiting socket that wants it, if there is one; then the EE's link table is
// sent again. Returns 1, or -99 ("PANIC") when the dep was not registered or already attached.
#include "dbcman.h"
namespace fn_dbcman_001BC_DbcConnect {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x01BC, DbcConnect)
{
    frame(c, 0x20);
    const uint32_t depNo = arg(c, 0), info = arg(c, 1);
    call(c, mod(c, fn::DebugPrint), mod(c, s_connect), depNo);
    const uint32_t r = call(c, mod(c, fn::DepAttach), depNo, info);
    if (r != 1)
    {
        call(c, mod(c, fn::DebugPrint), mod(c, s_panic));
        return ret(c, static_cast<uint32_t>(-99));
    }
    const int32_t s = static_cast<int32_t>(call(c, mod(c, fn::SocketOfDep), depNo));
    if (s < 0)
    {
        call(c, mod(c, fn::DebugPrint), mod(c, s_connectNoLink));
        return ret(c, 1);
    }
    call(c, mod(c, fn::DebugPrint), mod(c, s_connectLink));
    st32(c, eeLink(c, s), r);
    call(c, mod(c, fn::SendLinkTable));
    ret(c, 1);
}
} // namespace fn_dbcman_001BC_DbcConnect

// ===== 00280_DbcDisconnect (was 00280_DbcDisconnect.cpp) =====
// dbcman 0x0280 DbcDisconnect(): library entry: the device of dep depNo went away. Its socket (if any) is marked unlinked for the
// EE, and the dep goes back to registered. Returns 1, or -12 when the dep was not attached.
#include "dbcman.h"
namespace fn_dbcman_00280_DbcDisconnect {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0280, DbcDisconnect)
{
    frame(c, 0x18);
    const uint32_t depNo = arg(c, 0);
    call(c, mod(c, fn::DebugPrint), mod(c, s_disconnect), depNo);
    const int32_t s = static_cast<int32_t>(call(c, mod(c, fn::SocketOfDep), depNo));
    if (s >= 0)
    {
        st32(c, eeLink(c, s), 0);
        call(c, mod(c, fn::SendLinkTable));
    }
    ret(c, call(c, mod(c, fn::DepDetach), depNo) == 1 ? 1 : static_cast<uint32_t>(-12));
}
} // namespace fn_dbcman_00280_DbcDisconnect

// ===== 002F4_DmaDone (was 002F4_DmaDone.cpp) =====
// dbcman 0x02F4 DmaDone(): the SIF DMA end interrupt handler: gives the DMA lock back.
#include "dbcman.h"
namespace fn_dbcman_002F4_DmaDone {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x02F4, DmaDone)
{
    frame(c, 0x18);
    call(c, mod(c, stub::iSignalSema), ld32(c, mod(c, g_sema)));
}
} // namespace fn_dbcman_002F4_DmaDone

// ===== 0031C_DbcSignalData (was 0031C_DbcSignalData.cpp) =====
// dbcman 0x031C DbcSignalData(): library entry dbcSignalData(depNo, which, src, size): the driver sends size bytes (a multiple of
// 128) to EE buffer `which` (0 or 1) of the socket linked to its dep, by SIF DMA; the DMA lock is held until the
// copy ends (DmaDone). Returns 1 (also when the dep has no socket, or the DMA could not be queued) or 0 when the size
// is not a multiple of 128.
#include "dbcman.h"
namespace fn_dbcman_0031C_DbcSignalData {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x031C, DbcSignalData)
{
    const uint32_t f = frame(c, 0x30);
    saveRa(c, 0x28); // next to the interrupt state CpuSuspendIntr is given
    const uint32_t intrState = f + 0x10;
    const uint32_t which = arg(c, 1), src = arg(c, 2), size = arg(c, 3);
    st32(c, intrState, 0);
    const int32_t s = static_cast<int32_t>(call(c, mod(c, fn::SocketOfDep), arg(c, 0)));
    if (s < 0)
        return ret(c, 1);
    if (size & 0x7F)
    {
        call(c, mod(c, stub::Kprintf), mod(c, s_badSize), size);
        return ret(c, 0);
    }
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
    const uint32_t dest = call(c, mod(c, fn::SocketBuffer), s, which);
    const uint32_t dma = mod(c, g_dma1);
    st32(c, dma + 0x4, dest);
    st32(c, dma + 0x0, src);
    st32(c, dma + 0x8, size);
    st32(c, dma + 0xC, 0);
    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    const uint32_t id = call(c, mod(c, stub::sceSifSetDmaIntr), dma, 1, mod(c, fn::DmaDone), 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    if (id == 0)
    {
        call(c, mod(c, stub::Kprintf), mod(c, s_setDmaFailed));
        call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    }
    ret(c, 1);
}
} // namespace fn_dbcman_0031C_DbcSignalData

// ===== 00428_DbcSignalData2 (was 00428_DbcSignalData2.cpp) =====
// dbcman 0x0428 DbcSignalData2(): library entry dbcSignalData2(depNo, ofs, src, size): like dbcSignalData, into EE buffer 0 at byte
// offset ofs (a multiple of 64). Returns 1, or 0 when the size or the offset is not aligned.
#include "dbcman.h"
namespace fn_dbcman_00428_DbcSignalData2 {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0428, DbcSignalData2)
{
    const uint32_t f = frame(c, 0x30);
    saveRa(c, 0x28); // next to the interrupt state CpuSuspendIntr is given
    const uint32_t intrState = f + 0x10;
    const uint32_t ofs = arg(c, 1), src = arg(c, 2), size = arg(c, 3);
    st32(c, intrState, 0);
    const int32_t s = static_cast<int32_t>(call(c, mod(c, fn::SocketOfDep), arg(c, 0)));
    if (s < 0)
        return ret(c, 1);
    if (size & 0x7F)
    {
        call(c, mod(c, stub::Kprintf), mod(c, s_badSize2), size);
        return ret(c, 0);
    }
    if (ofs & 0x3F)
    {
        call(c, mod(c, stub::Kprintf), mod(c, s_badOffset2), ofs);
        return ret(c, 0);
    }
    const uint32_t buffer = call(c, mod(c, fn::SocketBuffer), s, 0);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
    const uint32_t dma = mod(c, g_dma2);
    st32(c, dma + 0x4, buffer + ofs);
    st32(c, dma + 0x0, src);
    st32(c, dma + 0x8, size);
    st32(c, dma + 0xC, 0);
    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    const uint32_t id = call(c, mod(c, stub::sceSifSetDmaIntr), dma, 1, mod(c, fn::DmaDone), 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    if (id == 0)
    {
        call(c, mod(c, stub::Kprintf), mod(c, s_setDmaFailed));
        call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    }
    ret(c, 1);
}
} // namespace fn_dbcman_00428_DbcSignalData2

// ===== 0054C_CreateSocket (was 0054C_CreateSocket.cpp) =====
// dbcman 0x054C CreateSocket(): (RPC 0x80001301) opens a socket for the EE (info = the wish list, buf0/buf1 = its EE buffers). If
// a matching device is already there it is linked at once and the EE's link table is sent. Returns the socket
// number, or -21 when all 16 are open.
#include "dbcman.h"
namespace fn_dbcman_0054C_CreateSocket {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x054C, CreateSocket)
{
    frame(c, 0x18);
    const int32_t s = static_cast<int32_t>(call(c, mod(c, fn::SocketAlloc), c.a[0], c.a[1], c.a[2], c.a[3]));
    if (s < 0)
        return ret(c, static_cast<uint32_t>(-21));
    if (static_cast<int32_t>(call(c, mod(c, fn::DepOfSocket), s)) >= 0)
    {
        st32(c, eeLink(c, s), 1);
        call(c, mod(c, fn::SendLinkTable));
    }
    ret(c, s);
}
} // namespace fn_dbcman_0054C_CreateSocket

// ===== 005A4_DeleteSocket (was 005A4_DeleteSocket.cpp) =====
// dbcman 0x05A4 DeleteSocket(): (RPC 0x80001302) closes socket s (unlinking it) and sends the EE's link table. Returns 1, or -22
// when the socket was not open.
#include "dbcman.h"
namespace fn_dbcman_005A4_DeleteSocket {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x05A4, DeleteSocket)
{
    frame(c, 0x18);
    const uint32_t s = arg(c, 0);
    if (call(c, mod(c, fn::SocketFree), s) != 1)
        return ret(c, static_cast<uint32_t>(-22));
    st32(c, eeLink(c, s), 0);
    call(c, mod(c, fn::SendLinkTable));
    ret(c, 1);
}
} // namespace fn_dbcman_005A4_DeleteSocket

// ===== 005F4_GetDepOfSocket (was 005F4_GetDepOfSocket.cpp) =====
// dbcman 0x05F4 GetDepOfSocket(): (RPC 0x80001303) the dep linked to socket s, or -12.
#include "dbcman.h"
namespace fn_dbcman_005F4_GetDepOfSocket {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x05F4, GetDepOfSocket)
{
    frame(c, 0x18);
    const int32_t d = static_cast<int32_t>(call(c, mod(c, fn::DepOfSocket), arg(c, 0)));
    ret(c, d < 0 ? static_cast<uint32_t>(-12) : static_cast<uint32_t>(d));
}
} // namespace fn_dbcman_005F4_GetDepOfSocket

// ===== 00624_FindSocketDep (was 00624_FindSocketDep.cpp) =====
// dbcman 0x0624 FindSocketDep(): (RPC 0x8000131D) which socket uses the device on a port and slot: the wish list is set to "match
// port and slot" (flags = 2) and the first attached dep that matches is looked up. Returns its socket number, -12 when
// no device is there, or -22 when no socket is linked to it.
#include "dbcman.h"
namespace fn_dbcman_00624_FindSocketDep {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0624, FindSocketDep)
{
    frame(c, 0x18);
    const uint32_t wish = arg(c, 0);
    st32(c, wish, 2);
    const int32_t d = static_cast<int32_t>(call(c, mod(c, fn::DepFind), wish));
    if (d < 0)
        return ret(c, static_cast<uint32_t>(-12));
    const int32_t s = static_cast<int32_t>(call(c, mod(c, fn::SocketOfDep), d));
    ret(c, s < 0 ? static_cast<uint32_t>(-22) : static_cast<uint32_t>(s));
}
} // namespace fn_dbcman_00624_FindSocketDep

// ===== 00670_InitDevice (was 00670_InitDevice.cpp) =====
// dbcman 0x0670 InitDevice(): (RPC 0x80001315) calls dep function 0 of the device linked to socket s. Returns 1, -22 when the socket is
// not open, or -23 when it is not linked.
#include "dbcman.h"
namespace fn_dbcman_00670_InitDevice {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0670, InitDevice)
{
    frame(c, 0x18);
    const uint32_t s = arg(c, 0);
    if (call(c, mod(c, fn::SocketValid), s) != 1)
        return ret(c, static_cast<uint32_t>(-22));
    const int32_t d = static_cast<int32_t>(call(c, mod(c, fn::DepOfSocket), s));
    if (d < 0)
        return ret(c, static_cast<uint32_t>(-23));
    call(c, mod(c, fn::DepInit), d);
    ret(c, 1);
}
} // namespace fn_dbcman_00670_InitDevice

// ===== 006C4_EndDevice (was 006C4_EndDevice.cpp) =====
// dbcman 0x06C4 EndDevice(): (RPC 0x80001316) calls dep function 1 of the device linked to socket s. Returns 1, -22 when the socket is
// not open, or -23 when it is not linked.
#include "dbcman.h"
namespace fn_dbcman_006C4_EndDevice {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x06C4, EndDevice)
{
    frame(c, 0x18);
    const uint32_t s = arg(c, 0);
    if (call(c, mod(c, fn::SocketValid), s) != 1)
        return ret(c, static_cast<uint32_t>(-22));
    const int32_t d = static_cast<int32_t>(call(c, mod(c, fn::DepOfSocket), s));
    if (d < 0)
        return ret(c, static_cast<uint32_t>(-23));
    call(c, mod(c, fn::DepEnd), d);
    ret(c, 1);
}
} // namespace fn_dbcman_006C4_EndDevice

// ===== 00718_GetStatus (was 00718_GetStatus.cpp) =====
// dbcman 0x0718 GetStatus(): (RPC 0x80001317) not supported: prints so and returns 0.
#include "dbcman.h"
namespace fn_dbcman_00718_GetStatus {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0718, GetStatus)
{
    frame(c, 0x18);
    call(c, mod(c, stub::printf), mod(c, s_noStatus));
    ret(c, 0);
}
} // namespace fn_dbcman_00718_GetStatus

// ===== 00740_SendData (was 00740_SendData.cpp) =====
// dbcman 0x0740 SendData(): (RPC 0x80001318) SendData(s, a, b, c, d, e): passes the five values on to dep function 4 of the
// device linked to socket s and returns its result; -22 when the socket is not open, -23 when it is not linked.
#include "dbcman.h"
namespace fn_dbcman_00740_SendData {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0740, SendData)
{
    frame(c, 0x30);
    const uint32_t s = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2), a3 = arg(c, 3), a4 = arg(c, 4), a5 = arg(c, 5);
    if (call(c, mod(c, fn::SocketValid), s) != 1)
        return ret(c, static_cast<uint32_t>(-22));
    const int32_t d = static_cast<int32_t>(call(c, mod(c, fn::DepOfSocket), s));
    if (d < 0)
        return ret(c, static_cast<uint32_t>(-23));
    call(c, mod(c, fn::DepSendData), d, a1, a2, a3, a4, a5);
}
} // namespace fn_dbcman_00740_SendData

// ===== 007D0_SendData2 (was 007D0_SendData2.cpp) =====
// dbcman 0x07D0 SendData2(): (RPC 0x80001319 and the big-buffer servers) SendData2(s, a, b, c): passes the three values on to dep function 5 of the device linked to
// socket s and returns its result; -22 when the socket is not open, -23 when it is not linked.
#include "dbcman.h"
namespace fn_dbcman_007D0_SendData2 {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x07D0, SendData2)
{
    frame(c, 0x28);
    const uint32_t s = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2), a3 = arg(c, 3);
    if (call(c, mod(c, fn::SocketValid), s) != 1)
        return ret(c, static_cast<uint32_t>(-22));
    const int32_t d = static_cast<int32_t>(call(c, mod(c, fn::DepOfSocket), s));
    if (d < 0)
        return ret(c, static_cast<uint32_t>(-23));
    call(c, mod(c, fn::DepSendData2), d, a1, a2, a3);
}
} // namespace fn_dbcman_007D0_SendData2

// ===== 00850_SetWorkData (was 00850_SetWorkData.cpp) =====
// dbcman 0x0850 SetWorkData(): (RPC 0x8000131A) SetWorkData(s, a, b, c): passes the three values on to dep function 3 of the device linked to
// socket s and returns its result; -22 when the socket is not open, -23 when it is not linked.
#include "dbcman.h"
namespace fn_dbcman_00850_SetWorkData {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0850, SetWorkData)
{
    frame(c, 0x28);
    const uint32_t s = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2), a3 = arg(c, 3);
    if (call(c, mod(c, fn::SocketValid), s) != 1)
        return ret(c, static_cast<uint32_t>(-22));
    const int32_t d = static_cast<int32_t>(call(c, mod(c, fn::DepOfSocket), s));
    if (d < 0)
        return ret(c, static_cast<uint32_t>(-23));
    call(c, mod(c, fn::DepSetWork), d, a1, a2, a3);
}
} // namespace fn_dbcman_00850_SetWorkData

// ===== 008D0_SetEeLinkAddr (was 008D0_SetEeLinkAddr.cpp) =====
// dbcman 0x08D0 SetEeLinkAddr(): (RPC 0x80001304) the EE says where its link table is; it is sent at once. Returns 1.
#include "dbcman.h"
namespace fn_dbcman_008D0_SetEeLinkAddr {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x08D0, SetEeLinkAddr)
{
    frame(c, 0x18);
    st32(c, mod(c, g_eeLinkAddr), arg(c, 0));
    call(c, mod(c, fn::SendLinkTable));
    ret(c, 1);
}
} // namespace fn_dbcman_008D0_SetEeLinkAddr

// ===== 008F8_GetModVersion (was 008F8_GetModVersion.cpp) =====
// dbcman 0x08F8 GetModVersion(): (RPC 0x80001363) the module version (0x310).
#include "dbcman.h"
namespace fn_dbcman_008F8_GetModVersion {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x08F8, GetModVersion)
{
    frame(c, 0x18);
    const uint32_t v = mod(c, g_version);
    call(c, mod(c, fn::DebugPrint), mod(c, s_modVersion), ld16(c, v));
    ret(c, ld16(c, v));
}
} // namespace fn_dbcman_008F8_GetModVersion

// ===== 00930_DebugPrint (was 00930_DebugPrint.cpp) =====
// dbcman 0x0930 DebugPrint(): a debug printf compiled out: only stores its arguments in the caller's argument slots.
#include "dbcman.h"
namespace fn_dbcman_00930_DebugPrint {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0930, DebugPrint)
{
    homeArgs(c);
}
} // namespace fn_dbcman_00930_DebugPrint

// ===== 00950_DepsInit (was 00950_DepsInit.cpp) =====
// dbcman 0x0950 DepsInit(): marks all 16 deps free.
#include "dbcman.h"
namespace fn_dbcman_00950_DepsInit {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0950, DepsInit)
{
    for (int32_t i = COUNT - 1; i >= 0; --i)
        st32(c, depAt(c, i) + dep::state, 0);
    ret(c, static_cast<uint32_t>(-0x28)); // left in v0 by the loop's offset counter
}
} // namespace fn_dbcman_00950_DepsInit

// ===== 00978_DepAlloc (was 00978_DepAlloc.cpp) =====
// dbcman 0x0978 DepAlloc(): takes the first free dep for a driver (info = {id1, id2, function table}): registered, no port or
// slot yet, no name. Returns its number, or -1 when all are taken.
#include "dbcman.h"
namespace fn_dbcman_00978_DepAlloc {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0978, DepAlloc)
{
    const uint32_t info = arg(c, 0);
    for (uint32_t i = 0; i < COUNT; ++i)
    {
        const uint32_t d = depAt(c, i);
        if (ld32(c, d + dep::state) != 0)
            continue;
        st32(c, d + dep::state, 1);
        st32(c, d + dep::id1, ld32(c, info + 0x0));
        st32(c, d + dep::id2, ld32(c, info + 0x4));
        const uint32_t funcs = ld32(c, info + 0x8);
        st32(c, d + dep::port, static_cast<uint32_t>(-1));
        st32(c, d + dep::slot, static_cast<uint32_t>(-1));
        st8(c, d + dep::name, 0);
        st32(c, d + dep::funcs, funcs);
        return ret(c, i);
    }
    ret(c, static_cast<uint32_t>(-1));
}
} // namespace fn_dbcman_00978_DepAlloc

// ===== 00A1C_DepFree (was 00A1C_DepFree.cpp) =====
// dbcman 0x0A1C DepFree(): frees dep i, unlinking it from its socket first when linked. Returns 1, or -1 when it was free.
#include "dbcman.h"
namespace fn_dbcman_00A1C_DepFree {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0A1C, DepFree)
{
    frame(c, 0x18);
    const uint32_t i = arg(c, 0);
    const uint32_t d = depAt(c, i);
    const int32_t state = static_cast<int32_t>(ld32(c, d + dep::state));
    if (state <= 0)
        return ret(c, static_cast<uint32_t>(-1));
    if (state >= 3)
        call(c, mod(c, fn::UnlinkDep), i);
    st32(c, d + dep::state, 0);
    ret(c, 1);
}
} // namespace fn_dbcman_00A1C_DepFree

// ===== 00A84_DepAttach (was 00A84_DepAttach.cpp) =====
// dbcman 0x0A84 DepAttach(): a device turned up for registered dep i (info = {port, slot, ?, name[16]}): the dep is attached,
// takes the port, slot and name, and is linked to the first open socket that wants it (state 3 then). Returns 1, or
// -1 when the dep was not just registered.
#include "dbcman.h"
namespace fn_dbcman_00A84_DepAttach {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0A84, DepAttach)
{
    frame(c, 0x18);
    const uint32_t i = arg(c, 0), info = arg(c, 1);
    const uint32_t d = depAt(c, i);
    if (ld32(c, d + dep::state) != 1)
        return ret(c, static_cast<uint32_t>(-1));
    st32(c, d + dep::state, 2);
    for (uint32_t j = 0; j < 16; ++j)
        st8(c, d + dep::name + j, ld8(c, info + 8 + j));
    st32(c, d + dep::port, ld32(c, info + 0x0));
    st32(c, d + dep::slot, ld32(c, info + 0x4));
    if (call(c, mod(c, fn::LinkDep), i, d + dep::id1, d + dep::port) == 1)
        st32(c, d + dep::state, 3);
    ret(c, 1);
}
} // namespace fn_dbcman_00A84_DepAttach

// ===== 00B68_DepDetach (was 00B68_DepDetach.cpp) =====
// dbcman 0x0B68 DepDetach(): the device of dep i went away: unlinks it when linked, and it goes back to registered with no port,
// slot or name. Returns 1, or -1 when it was not attached.
#include "dbcman.h"
namespace fn_dbcman_00B68_DepDetach {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0B68, DepDetach)
{
    frame(c, 0x18);
    const uint32_t i = arg(c, 0);
    const uint32_t d = depAt(c, i);
    const int32_t state = static_cast<int32_t>(ld32(c, d + dep::state));
    if (state < 2)
        return ret(c, static_cast<uint32_t>(-1));
    if (state >= 3)
        call(c, mod(c, fn::UnlinkDep), i);
    st32(c, d + dep::state, 1);
    st32(c, d + dep::port, static_cast<uint32_t>(-1));
    st32(c, d + dep::slot, static_cast<uint32_t>(-1));
    st8(c, d + dep::name, 0);
    ret(c, 1);
}
} // namespace fn_dbcman_00B68_DepDetach

// ===== 00C00_DepFindFree (was 00C00_DepFindFree.cpp) =====
// dbcman 0x0C00 DepFindFree(): the first dep that is attached and not yet linked and matches a socket's wish list (wish = {flags, id1, port,
// slot, id2, name[16]}; flags 1 = same id1, 2 = same port and slot, 4 = same id2, 8 = same name). Returns its
// number, or -1.
#include "dbcman.h"
namespace fn_dbcman_00C00_DepFindFree {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0C00, DepFindFree)
{
    const uint32_t wish = arg(c, 0);
    for (uint32_t i = 0; i < COUNT; ++i)
    {
        const uint32_t d = depAt(c, i);
        const int32_t state = static_cast<int32_t>(ld32(c, d + dep::state));
        if (state != 2)
            continue;
        const uint32_t flags = ld32(c, wish + 0x0);
        if ((flags & 1) && ld32(c, d + dep::id1) != ld32(c, wish + 0x4))
            continue;
        if ((flags & 2) && (ld32(c, d + dep::port) != ld32(c, wish + 0x8) || ld32(c, d + dep::slot) != ld32(c, wish + 0xC)))
            continue;
        if ((flags & 4) && ld32(c, d + dep::id2) != ld32(c, wish + 0x10))
            continue;
        if ((flags & 8) && namesDiffer(c, d + dep::name, wish + 0x14))
            continue;
        return ret(c, i);
    }
    ret(c, static_cast<uint32_t>(-1));
}
} // namespace fn_dbcman_00C00_DepFindFree

// ===== 00D24_DepFind (was 00D24_DepFind.cpp) =====
// dbcman 0x0D24 DepFind(): the first dep that is attached (linked or not) and matches a socket's wish list (wish = {flags, id1, port,
// slot, id2, name[16]}; flags 1 = same id1, 2 = same port and slot, 4 = same id2, 8 = same name). Returns its
// number, or -1.
#include "dbcman.h"
namespace fn_dbcman_00D24_DepFind {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0D24, DepFind)
{
    const uint32_t wish = arg(c, 0);
    for (uint32_t i = 0; i < COUNT; ++i)
    {
        const uint32_t d = depAt(c, i);
        const int32_t state = static_cast<int32_t>(ld32(c, d + dep::state));
        if (state < 2)
            continue;
        const uint32_t flags = ld32(c, wish + 0x0);
        if ((flags & 1) && ld32(c, d + dep::id1) != ld32(c, wish + 0x4))
            continue;
        if ((flags & 2) && (ld32(c, d + dep::port) != ld32(c, wish + 0x8) || ld32(c, d + dep::slot) != ld32(c, wish + 0xC)))
            continue;
        if ((flags & 4) && ld32(c, d + dep::id2) != ld32(c, wish + 0x10))
            continue;
        if ((flags & 8) && namesDiffer(c, d + dep::name, wish + 0x14))
            continue;
        return ret(c, i);
    }
    ret(c, static_cast<uint32_t>(-1));
}
} // namespace fn_dbcman_00D24_DepFind

// ===== 00E48_DepSetLinked (was 00E48_DepSetLinked.cpp) =====
// dbcman 0x0E48 DepSetLinked(): marks attached dep i linked (state 2 -> 3). Returns 1, or 0 when it was not just attached.
#include "dbcman.h"
namespace fn_dbcman_00E48_DepSetLinked {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0E48, DepSetLinked)
{
    const uint32_t d = depAt(c, arg(c, 0));
    if (ld32(c, d + dep::state) != 2)
        return ret(c, 0);
    st32(c, d + dep::state, 3);
    ret(c, 1);
}
} // namespace fn_dbcman_00E48_DepSetLinked

// ===== 00E88_DepSetUnlinked (was 00E88_DepSetUnlinked.cpp) =====
// dbcman 0x0E88 DepSetUnlinked(): marks linked dep i attached again (state 3 -> 2). Returns 1, or 0 when it was not linked.
#include "dbcman.h"
namespace fn_dbcman_00E88_DepSetUnlinked {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0E88, DepSetUnlinked)
{
    const uint32_t d = depAt(c, arg(c, 0));
    if (static_cast<int32_t>(ld32(c, d + dep::state)) < 3)
        return ret(c, 0);
    st32(c, d + dep::state, 2);
    ret(c, 1);
}
} // namespace fn_dbcman_00E88_DepSetUnlinked

// ===== 00ECC_DepFunc (was 00ECC_DepFunc.cpp) =====
// dbcman 0x0ECC DepFunc(): function k of attached dep i's function table, or 0 when the dep is not attached.
#include "dbcman.h"
namespace fn_dbcman_00ECC_DepFunc {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0ECC, DepFunc)
{
    const uint32_t d = depAt(c, arg(c, 0));
    if (static_cast<int32_t>(ld32(c, d + dep::state)) < 2)
        return ret(c, 0);
    ret(c, ld32(c, ld32(c, d + dep::funcs) + arg(c, 1) * 4));
}
} // namespace fn_dbcman_00ECC_DepFunc

// ===== 00F20_SocketsInit (was 00F20_SocketsInit.cpp) =====
// dbcman 0x0F20 SocketsInit(): marks all 16 sockets free.
#include "dbcman.h"
namespace fn_dbcman_00F20_SocketsInit {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0F20, SocketsInit)
{
    for (int32_t i = COUNT - 1; i >= 0; --i)
        st32(c, sockAt(c, i) + sock::state, 0);
    ret(c, static_cast<uint32_t>(-0x30)); // left in v0 by the loop's offset counter
}
} // namespace fn_dbcman_00F20_SocketsInit

// ===== 00F48_SocketAlloc (was 00F48_SocketAlloc.cpp) =====
// dbcman 0x0F48 SocketAlloc(): opens the first free socket with the EE's wish list (info = {flags, id1, port, slot, id2,
// name[16]}) and EE buffers buf0/buf1, and links it at once to a matching device if one is there (state 2 then).
// Returns its number, or -1 when all are open.
#include "dbcman.h"
namespace fn_dbcman_00F48_SocketAlloc {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0F48, SocketAlloc)
{
    frame(c, 0x28);
    const uint32_t info = arg(c, 0), buf0 = arg(c, 1), buf1 = arg(c, 2);
    for (uint32_t i = 0; i < COUNT; ++i)
    {
        const uint32_t s = sockAt(c, i);
        if (static_cast<int32_t>(ld32(c, s + sock::state)) > 0)
            continue;
        st32(c, s + sock::state, 1);
        st32(c, s + sock::buf0, buf0);
        st32(c, s + sock::buf1, buf1);
        st32(c, s + sock::flags, ld32(c, info + 0x00));
        st32(c, s + sock::id1, ld32(c, info + 0x04));
        st32(c, s + sock::port, ld32(c, info + 0x08));
        st32(c, s + sock::slot, ld32(c, info + 0x0C));
        st32(c, s + sock::id2, ld32(c, info + 0x10));
        for (uint32_t j = 0; j < 16; ++j)
            st8(c, s + sock::name + j, ld8(c, info + 0x14 + j));
        if (call(c, mod(c, fn::LinkSocket), i, s + sock::flags) == 1)
            st32(c, s + sock::state, 2);
        return ret(c, i);
    }
    ret(c, static_cast<uint32_t>(-1));
}
} // namespace fn_dbcman_00F48_SocketAlloc

// ===== 01080_SocketBuffer (was 01080_SocketBuffer.cpp) =====
// dbcman 0x1080 SocketBuffer(): EE buffer `which` (0 or 1) of open socket i, or 0 (after a compiled-out debug print) when the socket
// is not open.
#include "dbcman.h"
namespace fn_dbcman_01080_SocketBuffer {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1080, SocketBuffer)
{
    frame(c, 0x18);
    const uint32_t s = sockAt(c, arg(c, 0));
    if (static_cast<int32_t>(ld32(c, s + sock::state)) > 0)
        return ret(c, ld32(c, s + sock::buf0 + arg(c, 1) * 4));
    call(c, mod(c, fn::DebugPrint2), mod(c, s_noBuffer));
    ret(c, 0);
}
} // namespace fn_dbcman_01080_SocketBuffer

// ===== 010E0_SocketFree (was 010E0_SocketFree.cpp) =====
// dbcman 0x10E0 SocketFree(): closes socket i, unlinking it first when linked. Returns 1, or -1 when it was not open.
#include "dbcman.h"
namespace fn_dbcman_010E0_SocketFree {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x10E0, SocketFree)
{
    frame(c, 0x18);
    const uint32_t i = arg(c, 0);
    const uint32_t s = sockAt(c, i);
    const int32_t state = static_cast<int32_t>(ld32(c, s + sock::state));
    if (state <= 0)
        return ret(c, static_cast<uint32_t>(-1));
    if (state >= 2)
        call(c, mod(c, fn::UnlinkSocket), i);
    st32(c, s + sock::state, 0);
    ret(c, 1);
}
} // namespace fn_dbcman_010E0_SocketFree

// ===== 01148_SocketFindFree (was 01148_SocketFindFree.cpp) =====
// dbcman 0x1148 SocketFindFree(): the first open, unlinked socket whose wish list a dep matches (ids = the dep's {id1, id2}, where
// = its {port, slot, ?, ?, name[16]}). Returns its number, or -1.
#include "dbcman.h"
namespace fn_dbcman_01148_SocketFindFree {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1148, SocketFindFree)
{
    const uint32_t ids = arg(c, 0), where = arg(c, 1);
    for (uint32_t i = 0; i < COUNT; ++i)
    {
        const uint32_t s = sockAt(c, i);
        if (ld32(c, s + sock::state) != 1)
            continue;
        const uint32_t flags = ld32(c, s + sock::flags);
        if ((flags & 1) && ld32(c, s + sock::id1) != ld32(c, ids + 0x0))
            continue;
        if ((flags & 2) && (ld32(c, s + sock::port) != ld32(c, where + 0x0) || ld32(c, s + sock::slot) != ld32(c, where + 0x4)))
            continue;
        if ((flags & 4) && ld32(c, s + sock::id2) != ld32(c, ids + 0x4))
            continue;
        if ((flags & 8) && namesDiffer(c, s + sock::name, where + 0x8))
            continue;
        return ret(c, i);
    }
    ret(c, static_cast<uint32_t>(-1));
}
} // namespace fn_dbcman_01148_SocketFindFree

// ===== 01270_SocketSetLinked (was 01270_SocketSetLinked.cpp) =====
// dbcman 0x1270 SocketSetLinked(): marks open socket i linked (state 1 -> 2). Returns 1, or 0 when it was not just open.
#include "dbcman.h"
namespace fn_dbcman_01270_SocketSetLinked {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1270, SocketSetLinked)
{
    const uint32_t s = sockAt(c, arg(c, 0));
    if (ld32(c, s + sock::state) != 1)
        return ret(c, 0);
    st32(c, s + sock::state, 2);
    ret(c, 1);
}
} // namespace fn_dbcman_01270_SocketSetLinked

// ===== 012B0_SocketSetUnlinked (was 012B0_SocketSetUnlinked.cpp) =====
// dbcman 0x12B0 SocketSetUnlinked(): marks linked socket i open again (state 2 -> 1). Returns 1, or 0 when it was not linked.
#include "dbcman.h"
namespace fn_dbcman_012B0_SocketSetUnlinked {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x12B0, SocketSetUnlinked)
{
    const uint32_t s = sockAt(c, arg(c, 0));
    if (static_cast<int32_t>(ld32(c, s + sock::state)) < 2)
        return ret(c, 0);
    st32(c, s + sock::state, 1);
    ret(c, 1);
}
} // namespace fn_dbcman_012B0_SocketSetUnlinked

// ===== 012F4_SocketValid (was 012F4_SocketValid.cpp) =====
// dbcman 0x12F4 SocketValid(): 1 when i is a socket number (0-15) and that socket is open, else 0.
#include "dbcman.h"
namespace fn_dbcman_012F4_SocketValid {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x12F4, SocketValid)
{
    const uint32_t i = arg(c, 0);
    if (i >= COUNT)
        return ret(c, 0);
    ret(c, static_cast<int32_t>(ld32(c, sockAt(c, i) + sock::state)) > 0 ? 1 : 0);
}
} // namespace fn_dbcman_012F4_SocketValid

// ===== 01324_DebugPrint2 (was 01324_DebugPrint2.cpp) =====
// dbcman 0x1324 DebugPrint2(): another debug printf compiled out: only stores its arguments in the caller's argument slots.
#include "dbcman.h"
namespace fn_dbcman_01324_DebugPrint2 {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1324, DebugPrint2)
{
    homeArgs(c);
}
} // namespace fn_dbcman_01324_DebugPrint2

// ===== 01340_PrintLinkTable (was 01340_PrintLinkTable.cpp) =====
// dbcman 0x1340 PrintLinkTable(): prints the used entries of the link table (not called by anything in the module). The row label says
// "dep_num:%d socket_num:%d" but is given the socket first, then the dep.
#include "dbcman.h"
namespace fn_dbcman_01340_PrintLinkTable {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1340, PrintLinkTable)
{
    frame(c, 0x18);
    call(c, mod(c, stub::printf), mod(c, s_linkTableHead));
    for (uint32_t i = 0; i < COUNT; ++i)
    {
        const int32_t s = lds16(c, linkSock(c, i));
        if (s < 0)
            continue;
        call(c, mod(c, stub::printf), mod(c, s_linkTableRow), i, s, static_cast<int32_t>(lds16(c, linkDep(c, i))));
    }
    call(c, mod(c, stub::printf), mod(c, s_linkTableEnd));
}
} // namespace fn_dbcman_01340_PrintLinkTable

// ===== 013C0_LinksInit (was 013C0_LinksInit.cpp) =====
// dbcman 0x13C0 LinksInit(): empties the link table (socket and dep -1 in all 16 entries).
#include "dbcman.h"
namespace fn_dbcman_013C0_LinksInit {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x13C0, LinksInit)
{
    for (uint32_t i = 0; i < COUNT; ++i)
    {
        st16(c, linkSock(c, i), 0xFFFF);
        st16(c, linkDep(c, i), 0xFFFF);
    }
    ret(c, COUNT * 4); // left in v0 by the loop's offset
}
} // namespace fn_dbcman_013C0_LinksInit

// ===== 013FC_LinkDep (was 013FC_LinkDep.cpp) =====
// dbcman 0x13FC LinkDep(): links just-attached dep depNo (ids = its {id1, id2}, where = its {port, slot, ...}) to the first open
// socket that wants it, in the first free link entry. Returns 1, or 0 when the table is full, no socket wants it, or
// the socket could not be marked linked.
#include "dbcman.h"
namespace fn_dbcman_013FC_LinkDep {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x13FC, LinkDep)
{
    frame(c, 0x20);
    const uint32_t depNo = arg(c, 0), ids = arg(c, 1), where = arg(c, 2);
    int32_t free = -1;
    for (uint32_t i = 0; i < COUNT; ++i)
        if (lds16(c, linkSock(c, i)) < 0)
        {
            free = static_cast<int32_t>(i);
            break;
        }
    if (free == -1)
        return ret(c, 0);
    const int32_t s = static_cast<int32_t>(call(c, mod(c, fn::SocketFindFree), ids, where));
    if (s < 0)
        return ret(c, 0);
    if (call(c, mod(c, fn::SocketSetLinked), s) != 1)
        return ret(c, 0);
    st16(c, linkDep(c, free), depNo);
    st16(c, linkSock(c, free), s);
    ret(c, 1);
}
} // namespace fn_dbcman_013FC_LinkDep

// ===== 014CC_UnlinkDep (was 014CC_UnlinkDep.cpp) =====
// dbcman 0x14CC UnlinkDep(): removes the link entry of dep depNo and marks its socket open again. Returns 1, or 0 when the dep
// was not linked.
#include "dbcman.h"
namespace fn_dbcman_014CC_UnlinkDep {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x14CC, UnlinkDep)
{
    frame(c, 0x20);
    const uint32_t depNo = arg(c, 0);
    for (uint32_t i = 0; i < COUNT; ++i)
    {
        if (static_cast<uint32_t>(static_cast<int32_t>(lds16(c, linkDep(c, i)))) != depNo)
            continue;
        call(c, mod(c, fn::SocketSetUnlinked), static_cast<int32_t>(lds16(c, linkSock(c, i))));
        st16(c, linkDep(c, i), 0xFFFF);
        st16(c, linkSock(c, i), 0xFFFF);
        return ret(c, 1);
    }
    ret(c, 0);
}
} // namespace fn_dbcman_014CC_UnlinkDep

// ===== 0154C_LinkSocket (was 0154C_LinkSocket.cpp) =====
// dbcman 0x154C LinkSocket(): links just-opened socket sockNo (wish = its wish list) to the first attached, unlinked dep that
// matches, in the first free link entry. Returns 1, or 0 when the table is full, no dep matches, or the dep could not
// be marked linked.
#include "dbcman.h"
namespace fn_dbcman_0154C_LinkSocket {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x154C, LinkSocket)
{
    frame(c, 0x20);
    const uint32_t sockNo = arg(c, 0), wish = arg(c, 1);
    int32_t free = -1;
    for (uint32_t i = 0; i < COUNT; ++i)
        if (lds16(c, linkSock(c, i)) < 0)
        {
            free = static_cast<int32_t>(i);
            break;
        }
    if (free == -1)
        return ret(c, 0);
    const int32_t d = static_cast<int32_t>(call(c, mod(c, fn::DepFindFree), wish));
    if (d < 0)
        return ret(c, 0);
    if (call(c, mod(c, fn::DepSetLinked), d) != 1)
        return ret(c, 0);
    st16(c, linkDep(c, free), d);
    st16(c, linkSock(c, free), sockNo);
    ret(c, 1);
}
} // namespace fn_dbcman_0154C_LinkSocket

// ===== 01618_UnlinkSocket (was 01618_UnlinkSocket.cpp) =====
// dbcman 0x1618 UnlinkSocket(): removes the link entry of socket sockNo and marks its dep attached again. Returns 1, or 0 when the
// socket was not linked.
#include "dbcman.h"
namespace fn_dbcman_01618_UnlinkSocket {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1618, UnlinkSocket)
{
    frame(c, 0x20);
    const uint32_t sockNo = arg(c, 0);
    for (uint32_t i = 0; i < COUNT; ++i)
    {
        if (static_cast<uint32_t>(static_cast<int32_t>(lds16(c, linkSock(c, i)))) != sockNo)
            continue;
        call(c, mod(c, fn::DepSetUnlinked), static_cast<int32_t>(lds16(c, linkDep(c, i))));
        st16(c, linkDep(c, i), 0xFFFF);
        st16(c, linkSock(c, i), 0xFFFF);
        return ret(c, 1);
    }
    ret(c, 0);
}
} // namespace fn_dbcman_01618_UnlinkSocket

// ===== 01698_DepOfSocket (was 01698_DepOfSocket.cpp) =====
// dbcman 0x1698 DepOfSocket(): the dep linked to socket n (from the link table), or -1.
#include "dbcman.h"
namespace fn_dbcman_01698_DepOfSocket {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1698, DepOfSocket)
{
    const uint32_t n = arg(c, 0);
    for (uint32_t i = 0; i < COUNT; ++i)
        if (static_cast<uint32_t>(static_cast<int32_t>(lds16(c, linkSock(c, i)))) == n)
            return ret(c, static_cast<int32_t>(lds16(c, linkDep(c, i))));
    ret(c, static_cast<uint32_t>(-1));
}
} // namespace fn_dbcman_01698_DepOfSocket

// ===== 016E0_SocketOfDep (was 016E0_SocketOfDep.cpp) =====
// dbcman 0x16E0 SocketOfDep(): the socket linked to dep n (from the link table), or -1.
#include "dbcman.h"
namespace fn_dbcman_016E0_SocketOfDep {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x16E0, SocketOfDep)
{
    const uint32_t n = arg(c, 0);
    for (uint32_t i = 0; i < COUNT; ++i)
        if (static_cast<uint32_t>(static_cast<int32_t>(lds16(c, linkDep(c, i)))) == n)
            return ret(c, static_cast<int32_t>(lds16(c, linkSock(c, i))));
    ret(c, static_cast<uint32_t>(-1));
}
} // namespace fn_dbcman_016E0_SocketOfDep

// ===== 01730_DepInit (was 01730_DepInit.cpp) =====
// dbcman 0x1730 DepInit(): calls function 0 of attached dep d with d, if the dep has one (v0 is that function's result, or 0).
#include "dbcman.h"
namespace fn_dbcman_01730_DepInit {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1730, DepInit)
{
    frame(c, 0x18);
    const uint32_t d = arg(c, 0);
    const uint32_t f = call(c, mod(c, fn::DepFunc), d, 0);
    if (f != 0)
        call(c, f, d); // v0 holds f when it is called
}
} // namespace fn_dbcman_01730_DepInit

// ===== 01768_DepEnd (was 01768_DepEnd.cpp) =====
// dbcman 0x1768 DepEnd(): calls function 1 of attached dep d with d, if the dep has one (v0 is that function's result, or 0).
#include "dbcman.h"
namespace fn_dbcman_01768_DepEnd {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1768, DepEnd)
{
    frame(c, 0x18);
    const uint32_t d = arg(c, 0);
    const uint32_t f = call(c, mod(c, fn::DepFunc), d, 1);
    if (f != 0)
        call(c, f, d); // v0 holds f when it is called
}
} // namespace fn_dbcman_01768_DepEnd

// ===== 017A0_DepFunc2 (was 017A0_DepFunc2.cpp) =====
// dbcman 0x17A0 DepFunc2(): calls function 2 of attached dep d with d, if the dep has one (v0 is that function's result, or 0).
#include "dbcman.h"
namespace fn_dbcman_017A0_DepFunc2 {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x17A0, DepFunc2)
{
    frame(c, 0x18);
    const uint32_t d = arg(c, 0);
    const uint32_t f = call(c, mod(c, fn::DepFunc), d, 2);
    if (f != 0)
        call(c, f, d); // v0 holds f when it is called
}
} // namespace fn_dbcman_017A0_DepFunc2

// ===== 017D8_DepSetWork (was 017D8_DepSetWork.cpp) =====
// dbcman 0x17D8 DepSetWork(): calls function 3 of attached dep d with (d, the other 3 arguments) and returns its result, or -1
// when the dep has none.
#include "dbcman.h"
namespace fn_dbcman_017D8_DepSetWork {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x17D8, DepSetWork)
{
    frame(c, 0x28);
    const uint32_t d = arg(c, 0);
    const uint32_t a1 = arg(c, 1), a2 = arg(c, 2), a3 = arg(c, 3);
    const uint32_t f = call(c, mod(c, fn::DepFunc), d, 3);
    if (f == 0)
        return ret(c, static_cast<uint32_t>(-1));
    call(c, f, d, a1, a2, a3); // v0 holds f when it is called
}
} // namespace fn_dbcman_017D8_DepSetWork

// ===== 01848_DepSendData (was 01848_DepSendData.cpp) =====
// dbcman 0x1848 DepSendData(): calls function 4 of attached dep d with (d, the other 5 arguments) and returns its result, or -1
// when the dep has none.
#include "dbcman.h"
namespace fn_dbcman_01848_DepSendData {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1848, DepSendData)
{
    frame(c, 0x30);
    const uint32_t d = arg(c, 0);
    const uint32_t a1 = arg(c, 1), a2 = arg(c, 2), a3 = arg(c, 3), a4 = arg(c, 4), a5 = arg(c, 5);
    const uint32_t f = call(c, mod(c, fn::DepFunc), d, 4);
    if (f == 0)
        return ret(c, static_cast<uint32_t>(-1));
    c.v0 = a5; // v0 holds the last stack argument, copied through it, when f is called
    call(c, f, d, a1, a2, a3, a4, a5);
}
} // namespace fn_dbcman_01848_DepSendData

// ===== 018CC_DepSendData2 (was 018CC_DepSendData2.cpp) =====
// dbcman 0x18CC DepSendData2(): calls function 5 of attached dep d with (d, the other 3 arguments) and returns its result, or -1
// when the dep has none.
#include "dbcman.h"
namespace fn_dbcman_018CC_DepSendData2 {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x18CC, DepSendData2)
{
    frame(c, 0x28);
    const uint32_t d = arg(c, 0);
    const uint32_t a1 = arg(c, 1), a2 = arg(c, 2), a3 = arg(c, 3);
    const uint32_t f = call(c, mod(c, fn::DepFunc), d, 5);
    if (f == 0)
        return ret(c, static_cast<uint32_t>(-1));
    call(c, f, d, a1, a2, a3); // v0 holds f when it is called
}
} // namespace fn_dbcman_018CC_DepSendData2

// ===== 01940_RpcCreateSocket (was 01940_RpcCreateSocket.cpp) =====
// dbcman 0x1940 RpcCreateSocket(): RPC 0x80001301: data = {wish list (0x24 bytes), result, buf0, buf1}; result = CreateSocket.
// Returns data (the reply).
#include "dbcman.h"
namespace fn_dbcman_01940_RpcCreateSocket {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1940, RpcCreateSocket)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x24, call(c, mod(c, fn::CreateSocket), data, ld32(c, data + 0x28), ld32(c, data + 0x2C)));
    ret(c, data);
}
} // namespace fn_dbcman_01940_RpcCreateSocket

// ===== 01978_RpcDeleteSocket (was 01978_RpcDeleteSocket.cpp) =====
// dbcman 0x1978 RpcDeleteSocket(): RPC 0x80001302: data = {socket, result}; result = DeleteSocket(socket). Returns data (the reply).
#include "dbcman.h"
namespace fn_dbcman_01978_RpcDeleteSocket {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1978, RpcDeleteSocket)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x4, call(c, mod(c, fn::DeleteSocket), ld32(c, data + 0x0)));
    ret(c, data);
}
} // namespace fn_dbcman_01978_RpcDeleteSocket

// ===== 019AC_RpcGetDep (was 019AC_RpcGetDep.cpp) =====
// dbcman 0x19AC RpcGetDep(): RPC 0x80001303: data = {socket, result}; result = GetDepOfSocket(socket). Returns data (the reply).
#include "dbcman.h"
namespace fn_dbcman_019AC_RpcGetDep {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x19AC, RpcGetDep)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x4, call(c, mod(c, fn::GetDepOfSocket), ld32(c, data + 0x0)));
    ret(c, data);
}
} // namespace fn_dbcman_019AC_RpcGetDep

// ===== 019E0_RpcInitDevice (was 019E0_RpcInitDevice.cpp) =====
// dbcman 0x19E0 RpcInitDevice(): RPC 0x80001315: data = {socket, result}; result = InitDevice(socket). Returns data (the reply).
#include "dbcman.h"
namespace fn_dbcman_019E0_RpcInitDevice {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x19E0, RpcInitDevice)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x4, call(c, mod(c, fn::InitDevice), ld32(c, data + 0x0)));
    ret(c, data);
}
} // namespace fn_dbcman_019E0_RpcInitDevice

// ===== 01A14_RpcEndDevice (was 01A14_RpcEndDevice.cpp) =====
// dbcman 0x1A14 RpcEndDevice(): RPC 0x80001316: data = {socket, result}; result = EndDevice(socket). Returns data (the reply).
#include "dbcman.h"
namespace fn_dbcman_01A14_RpcEndDevice {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1A14, RpcEndDevice)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x4, call(c, mod(c, fn::EndDevice), ld32(c, data + 0x0)));
    ret(c, data);
}
} // namespace fn_dbcman_01A14_RpcEndDevice

// ===== 01A48_RpcGetStatus (was 01A48_RpcGetStatus.cpp) =====
// dbcman 0x1A48 RpcGetStatus(): RPC 0x80001317: data = {socket, result}; result = GetStatus(socket). Returns data (the reply).
#include "dbcman.h"
namespace fn_dbcman_01A48_RpcGetStatus {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1A48, RpcGetStatus)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x4, call(c, mod(c, fn::GetStatus), ld32(c, data + 0x0)));
    ret(c, data);
}
} // namespace fn_dbcman_01A48_RpcGetStatus

// ===== 01A7C_RpcFindSocketDep (was 01A7C_RpcFindSocketDep.cpp) =====
// dbcman 0x1A7C RpcFindSocketDep(): RPC 0x8000131D: data = {?, result, wish list}; result = FindSocketDep(wish list). Returns data.
#include "dbcman.h"
namespace fn_dbcman_01A7C_RpcFindSocketDep {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1A7C, RpcFindSocketDep)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x4, call(c, mod(c, fn::FindSocketDep), data + 0x8));
    ret(c, data);
}
} // namespace fn_dbcman_01A7C_RpcFindSocketDep

// ===== 01AAC_RpcSendData (was 01AAC_RpcSendData.cpp) =====
// dbcman 0x1AAC RpcSendData(): RPC 0x80001318: data = {socket, a, then buffers at +8, +0xC, +0x10, +0x90}, result at +0x110 =
// SendData(socket, a, data+8, data+0x10, data+0xC, data+0x90). Returns data.
#include "dbcman.h"
namespace fn_dbcman_01AAC_RpcSendData {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1AAC, RpcSendData)
{
    frame(c, 0x20);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x110, call(c, mod(c, fn::SendData), ld32(c, data + 0x0), ld32(c, data + 0x4), data + 0x8, data + 0x10,
                               data + 0xC, data + 0x90));
    ret(c, data);
}
} // namespace fn_dbcman_01AAC_RpcSendData

// ===== 01AF8_RpcSendData2 (was 01AF8_RpcSendData2.cpp) =====
// dbcman 0x1AF8 RpcSendData2(): RPC 0x80001319: data = {socket, a, buffers at +8 and +0xC}, result at +0x8C = SendData2(socket, a, data+8,
// data+0xC). Returns data.
#include "dbcman.h"
namespace fn_dbcman_01AF8_RpcSendData2 {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1AF8, RpcSendData2)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x8C, call(c, mod(c, fn::SendData2), ld32(c, data + 0x0), ld32(c, data + 0x4), data + 0x8, data + 0xC));
    ret(c, data);
}
} // namespace fn_dbcman_01AF8_RpcSendData2

// ===== 01B34_RpcSetWorkData (was 01B34_RpcSetWorkData.cpp) =====
// dbcman 0x1B34 RpcSetWorkData(): RPC 0x8000131A: data = {socket, a, buffers at +8 and +0xC}, result at +0x8C = SetWorkData(socket, a, data+8,
// data+0xC). Returns data.
#include "dbcman.h"
namespace fn_dbcman_01B34_RpcSetWorkData {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1B34, RpcSetWorkData)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x8C, call(c, mod(c, fn::SetWorkData), ld32(c, data + 0x0), ld32(c, data + 0x4), data + 0x8, data + 0xC));
    ret(c, data);
}
} // namespace fn_dbcman_01B34_RpcSetWorkData

// ===== 01B70_RpcSendData2Big (was 01B70_RpcSendData2Big.cpp) =====
// dbcman 0x1B70 RpcSendData2Big(): RPC 0x8000131E/0x8000131F (thread 3 servers): like RpcSendData2 (result at +0x8C) when the EE sent at most 0x90 bytes;
// otherwise only prints "buffer over". Returns data.
#include "dbcman.h"
namespace fn_dbcman_01B70_RpcSendData2Big {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1B70, RpcSendData2Big)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1), size = arg(c, 2);
    if (size <= 0x90)
        st32(c, data + 0x8C, call(c, mod(c, fn::SendData2), ld32(c, data + 0x0), ld32(c, data + 0x4), data + 0x8, data + 0xC));
    else
        call(c, mod(c, stub::Kprintf), mod(c, s_send2Over), size, 0x90);
    ret(c, data);
}
} // namespace fn_dbcman_01B70_RpcSendData2Big

// ===== 01BCC_RpcSendData3 (was 01BCC_RpcSendData3.cpp) =====
// dbcman 0x1BCC RpcSendData3(): RPC 0x8000131C (thread 2 server): like RpcSendData2 (result at +0x208C) when the EE sent at most 0x2090 bytes;
// otherwise only prints "buffer over". Returns data.
#include "dbcman.h"
namespace fn_dbcman_01BCC_RpcSendData3 {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1BCC, RpcSendData3)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1), size = arg(c, 2);
    if (size <= 0x2090)
        st32(c, data + 0x208C, call(c, mod(c, fn::SendData2), ld32(c, data + 0x0), ld32(c, data + 0x4), data + 0x8, data + 0xC));
    else
        call(c, mod(c, stub::Kprintf), mod(c, s_send3Over), size, 0x2090);
    ret(c, data);
}
} // namespace fn_dbcman_01BCC_RpcSendData3

// ===== 01C28_RpcSetEeLinkAddr (was 01C28_RpcSetEeLinkAddr.cpp) =====
// dbcman 0x1C28 RpcSetEeLinkAddr(): RPC 0x80001304: data = {result, EE address}; result = SetEeLinkAddr(address). Returns data.
#include "dbcman.h"
namespace fn_dbcman_01C28_RpcSetEeLinkAddr {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1C28, RpcSetEeLinkAddr)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x0, call(c, mod(c, fn::SetEeLinkAddr), ld32(c, data + 0x4)));
    ret(c, data);
}
} // namespace fn_dbcman_01C28_RpcSetEeLinkAddr

// ===== 01C5C_RpcGetModVersion (was 01C5C_RpcGetModVersion.cpp) =====
// dbcman 0x1C5C RpcGetModVersion(): RPC 0x80001363: data = {result}; result = the module version. Returns data.
#include "dbcman.h"
namespace fn_dbcman_01C5C_RpcGetModVersion {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1C5C, RpcGetModVersion)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x0, call(c, mod(c, fn::GetModVersion)));
    ret(c, data);
}
} // namespace fn_dbcman_01C5C_RpcGetModVersion

// ===== 01C88_RpcDispatch (was 01C88_RpcDispatch.cpp) =====
// dbcman 0x1C88 RpcDispatch(): the RPC server function of thread 1 (0x80001300): runs the handler of RPC function fno (a switch
// on fno - 0x80001301 through a jump table; unknown numbers do nothing) and returns data as the reply.
#include "dbcman.h"
namespace fn_dbcman_01C88_RpcDispatch {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1C88, RpcDispatch)
{
    frame(c, 0x18);
    const uint32_t fno = arg(c, 0), data = arg(c, 1), size = arg(c, 2);
    uint32_t handler = 0;
    switch (fno - 0x80001301u)
    {
    case 0x00: handler = fn::RpcCreateSocket; break;  // 0x80001301
    case 0x01: handler = fn::RpcDeleteSocket; break;  // 0x80001302
    case 0x02: handler = fn::RpcGetDep; break;        // 0x80001303
    case 0x03: handler = fn::RpcSetEeLinkAddr; break; // 0x80001304
    case 0x14: handler = fn::RpcInitDevice; break;    // 0x80001315
    case 0x15: handler = fn::RpcEndDevice; break;     // 0x80001316
    case 0x16: handler = fn::RpcGetStatus; break;     // 0x80001317
    case 0x17: handler = fn::RpcSendData; break;      // 0x80001318
    case 0x18: handler = fn::RpcSendData2; break;     // 0x80001319
    case 0x19: handler = fn::RpcSetWorkData; break;   // 0x8000131A
    case 0x1C: handler = fn::RpcFindSocketDep; break; // 0x8000131D
    case 0x62: handler = fn::RpcGetModVersion; break; // 0x80001363
    default: break;
    }
    if (handler != 0)
        call(c, mod(c, handler), fno, data, size);
    ret(c, data);
}
} // namespace fn_dbcman_01C88_RpcDispatch

// ===== 01D94_RpcThread (was 01D94_RpcThread.cpp) =====
// dbcman 0x1D94 RpcThread(): thread 1: starts SIF if nobody has yet, then serves RPC 0x80001300 (RpcDispatch, 0x90-byte buffer) forever.
#include "dbcman.h"
namespace fn_dbcman_01D94_RpcThread {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1D94, RpcThread)
{
    frame(c, 0x28);
    if (call(c, mod(c, stub::sceSifCheckInit)) == 0)
    {
        call(c, mod(c, stub::printf), mod(c, s_sifNotInit));
        call(c, mod(c, stub::sceSifInit));
    }
    call(c, mod(c, stub::sceSifInitRpc), 0);
    const uint32_t qd = mod(c, g_rpcQueue);
    call(c, mod(c, stub::sceSifSetRpcQueue), qd, call(c, mod(c, stub::GetThreadId)));
    call(c, mod(c, stub::sceSifRegisterRpc), mod(c, g_rpcServer), 0x80001300u, mod(c, fn::RpcDispatch), mod(c, g_rpcBuffer),
         0, 0, qd);
    call(c, mod(c, stub::sceSifRpcLoop), qd);
}
} // namespace fn_dbcman_01D94_RpcThread

// ===== 01E2C_RpcThread2 (was 01E2C_RpcThread2.cpp) =====
// dbcman 0x1E2C RpcThread2(): thread 2: serves RPC 0x8000131C (RpcSendData3, 0x2090-byte buffer) forever.
#include "dbcman.h"
namespace fn_dbcman_01E2C_RpcThread2 {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1E2C, RpcThread2)
{
    frame(c, 0x28);
    if (call(c, mod(c, stub::sceSifCheckInit)) == 0)
    {
        call(c, mod(c, stub::printf), mod(c, s_sifNotInit));
        call(c, mod(c, stub::sceSifInit));
    }
    call(c, mod(c, stub::sceSifInitRpc), 0);
    const uint32_t qd = mod(c, g_rpcQueue2);
    call(c, mod(c, stub::sceSifSetRpcQueue), qd, call(c, mod(c, stub::GetThreadId)));
    call(c, mod(c, stub::sceSifRegisterRpc), mod(c, g_rpcServer2), 0x8000131Cu, mod(c, fn::RpcSendData3),
         mod(c, g_rpcBuffer2), 0, 0, qd);
    call(c, mod(c, stub::sceSifRpcLoop), qd);
}
} // namespace fn_dbcman_01E2C_RpcThread2

// ===== 01EC4_RpcThread3 (was 01EC4_RpcThread3.cpp) =====
// dbcman 0x1EC4 RpcThread3(): threads 3 and 4 (i = 0, 1): serve RPC 0x8000131E + i (RpcSendData2Big, 0x90-byte buffers) forever.
#include "dbcman.h"
namespace fn_dbcman_01EC4_RpcThread3 {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1EC4, RpcThread3)
{
    const uint32_t i = arg(c, 0);
    frame(c, 0x30);
    if (call(c, mod(c, stub::sceSifCheckInit)) == 0)
    {
        call(c, mod(c, stub::printf), mod(c, s_sifNotInit));
        call(c, mod(c, stub::sceSifInit));
    }
    call(c, mod(c, stub::sceSifInitRpc), 0);
    const uint32_t tid = call(c, mod(c, stub::GetThreadId));
    const uint32_t qd = mod(c, g_rpcQueue3) + i * 0x18;
    call(c, mod(c, stub::sceSifSetRpcQueue), qd, tid);
    call(c, mod(c, stub::sceSifRegisterRpc), mod(c, g_rpcServer3) + i * 0x44, 0x8000131Eu + i, mod(c, fn::RpcSendData2Big),
         mod(c, g_rpcBuffer3) + i * 0x90, 0, 0, qd);
    call(c, mod(c, stub::sceSifRpcLoop), qd);
}
} // namespace fn_dbcman_01EC4_RpcThread3

// ===== 01F98_StartThreads (was 01F98_StartThreads.cpp) =====
// dbcman 0x1F98 StartThreads(): creates and starts the four RPC threads (priority 0x14; stacks 0x800, 0x800, 0x400, 0x400; the
// last two get 0 and 1 as their argument). Returns 1, or 0 as soon as one cannot be created.
#include "dbcman.h"
namespace fn_dbcman_01F98_StartThreads {
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1F98, StartThreads)
{
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x3C); // next to the thread parameters CreateThread is given
    const uint32_t p = f + 0x10; // iop_thread_t {attr, option, thread, stacksize, priority}
    st32(c, p + 0x00, 0x02000000);
    st32(c, p + 0x08, mod(c, fn::RpcThread));
    st32(c, p + 0x10, 0x14);
    st32(c, p + 0x0C, 0x800);
    uint32_t id = call(c, mod(c, stub::CreateThread), p);
    st32(c, mod(c, g_threadId), id);
    if (id == 0)
        return ret(c, 0);
    call(c, mod(c, stub::StartThread), id, 0);
    st32(c, p + 0x00, 0x02000000);
    st32(c, p + 0x08, mod(c, fn::RpcThread2));
    st32(c, p + 0x10, 0x14);
    st32(c, p + 0x0C, 0x800);
    id = call(c, mod(c, stub::CreateThread), p);
    st32(c, mod(c, g_threadId2), id);
    if (id == 0)
        return ret(c, 0);
    call(c, mod(c, stub::StartThread), id, 0);
    for (uint32_t i = 0; i < 2; ++i)
    {
        st32(c, p + 0x00, 0x02000000);
        st32(c, p + 0x08, mod(c, fn::RpcThread3));
        st32(c, p + 0x10, 0x14);
        st32(c, p + 0x0C, 0x400);
        id = call(c, mod(c, stub::CreateThread), p);
        st32(c, mod(c, g_threadId3) + i * 4, id);
        if (id == 0)
            return ret(c, 0);
        call(c, mod(c, stub::StartThread), id, i);
    }
    ret(c, 1);
}
} // namespace fn_dbcman_01F98_StartThreads
