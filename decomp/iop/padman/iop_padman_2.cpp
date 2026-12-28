// IOP module padman, part 2 of 3 (71 functions), in offset order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   052A0_TdSetCtrl2
//   052F0_TdSetCtrl3
//   05340_TdError
//   05390_TdSetSendSize
//   053E0_TdSetSend
//   05498_TdSetRecvSize
//   054E8_TdGetRecv
//   055A0_TdSetupProbe
//   05680_TransferOne
//   057D4_ProbeSlot
//   05910_DriversInit
//   05940_DriverRegister
//   05B0C_DriverKnown
//   05B68_DriverBuildCmd
//   05BF8_DriverCtrl1
//   05C90_DriverCtrl2
//   05D24_SendSize
//   05D44_RecvSize
//   05D64_Ctrl3
//   05DB4_DriverCall1C
//   05E48_DriverCall20
//   05EDC_DriverCall24
//   05F70_DriverCall28
//   06004_DriverCall2C
//   06098_DriverCall30
//   0612C_DriverCall34
//   061C0_DriverCall38
//   06254_DriverCall3C
//   062E8_DriverCall40
//   0637C_DriverCall44
//   06410_Drv0BuildCmd
//   06430_Drv0Ctrl1
//   06450_Drv0Ctrl2
//   06470_Drv0SendSize
//   06478_Drv0RecvSize
//   06480_Drv0Ctrl3
//   064BC_Drv0EnterConfig
//   064C4_DriverAdd0
//   06570_Drv1BuildCmd
//   06598_Drv1Ctrl1
//   065B8_Drv1Ctrl2
//   065D8_Drv1Ctrl3
//   065E4_Drv1SendSize
//   065EC_Drv1RecvSize
//   065F4_Drv1EnterConfig
//   06620_DriverAdd1
//   066D0_Drv4BuildCmd
//   066F0_Drv4Ctrl1
//   06710_Drv4Ctrl2
//   06730_Drv4Ctrl3
//   0673C_Drv4SendSize
//   06744_Drv4RecvSize
//   0674C_Drv4EnterConfig
//   06770_DriverAdd4
//   06820_Drv7BuildCmd
//   06868_Drv7Ctrl1
//   068DC_Drv7Ctrl2
//   068FC_Drv7EnterConfig
//   06948_DriverAdd7
//   069E0_Drv2BuildCmd
//   06A10_Drv2Ctrl1
//   06A30_Drv2Ctrl2
//   06A50_Drv2Ctrl3
//   06A5C_Drv2SendSize
//   06A64_Drv2RecvSize
//   06A6C_Drv2EnterConfig
//   06AA0_DriverAdd2
//   06B50_Drv5BuildCmd
//   06B80_Drv5Ctrl1
//   06BA0_Drv5Ctrl2
//   06BC0_Drv5Ctrl3

// ===== 052A0_TdSetCtrl2 (was 052A0_TdSetCtrl2.cpp) =====
// padman 0x52A0 TdSetCtrl2(): stores the port control word 2 of port, slot. Returns 1, or 0 for a port above 1.
#include "padman.h"
namespace fn_padman_052A0_TdSetCtrl2 {
using namespace padman;

IOP_DECOMP(padman, 0x52A0, TdSetCtrl2)
{
    const uint32_t port = arg(c, 0);
    if (port >= 2)
        return ret(c, 0);
    st32(c, tdAt(c, port, arg(c, 1)) + td::ctrl2, arg(c, 2));
    ret(c, 1);
}
} // namespace fn_padman_052A0_TdSetCtrl2

// ===== 052F0_TdSetCtrl3 (was 052F0_TdSetCtrl3.cpp) =====
// padman 0x52F0 TdSetCtrl3(): stores the command (regdata) word of port, slot. Returns 1, or 0 for a port above 1.
#include "padman.h"
namespace fn_padman_052F0_TdSetCtrl3 {
using namespace padman;

IOP_DECOMP(padman, 0x52F0, TdSetCtrl3)
{
    const uint32_t port = arg(c, 0);
    if (port >= 2)
        return ret(c, 0);
    st32(c, tdAt(c, port, arg(c, 1)) + td::ctrl3, arg(c, 2));
    ret(c, 1);
}
} // namespace fn_padman_052F0_TdSetCtrl3

// ===== 05340_TdError (was 05340_TdError.cpp) =====
// padman 0x5340 TdError(): the result of the last exchange of port, slot (0 = fine), or -1 for a port above 1.
#include "padman.h"
namespace fn_padman_05340_TdError {
using namespace padman;

IOP_DECOMP(padman, 0x5340, TdError)
{
    const uint32_t port = arg(c, 0);
    if (port >= 2)
        return ret(c, static_cast<uint32_t>(-1));
    ret(c, ld32(c, tdAt(c, port, arg(c, 1)) + td::result));
}
} // namespace fn_padman_05340_TdError

// ===== 05390_TdSetSendSize (was 05390_TdSetSendSize.cpp) =====
// padman 0x5390 TdSetSendSize(): stores the send size of port, slot and returns it (0 for a port above 1).
#include "padman.h"
namespace fn_padman_05390_TdSetSendSize {
using namespace padman;

IOP_DECOMP(padman, 0x5390, TdSetSendSize)
{
    const uint32_t port = arg(c, 0), n = arg(c, 2);
    if (port >= 2)
        return ret(c, 0);
    st32(c, tdAt(c, port, arg(c, 1)) + td::sendSize, n);
    ret(c, n);
}
} // namespace fn_padman_05390_TdSetSendSize

// ===== 053E0_TdSetSend (was 053E0_TdSetSend.cpp) =====
// padman 0x53E0 TdSetSend(): copies n bytes (0 = the exchange's send size) from buf into the exchange of port, slot. Returns n (0 for a port above
// 1).
#include "padman.h"
namespace fn_padman_053E0_TdSetSend {
using namespace padman;

IOP_DECOMP(padman, 0x53E0, TdSetSend)
{
    const uint32_t port = arg(c, 0), slot = arg(c, 1), buf = arg(c, 3);
    if (port >= 2)
        return ret(c, 0);
    const uint32_t t = tdAt(c, port, slot);
    int32_t n = static_cast<int32_t>(arg(c, 2));
    if (n == 0)
        n = static_cast<int32_t>(ld32(c, t + td::sendSize));
    for (int32_t i = 0; i < n; ++i)
        st8(c, t + td::send + i, ld8(c, buf + i));
    ret(c, static_cast<uint32_t>(n));
}
} // namespace fn_padman_053E0_TdSetSend

// ===== 05498_TdSetRecvSize (was 05498_TdSetRecvSize.cpp) =====
// padman 0x5498 TdSetRecvSize(): stores the reply size of port, slot and returns it (0 for a port above 1).
#include "padman.h"
namespace fn_padman_05498_TdSetRecvSize {
using namespace padman;

IOP_DECOMP(padman, 0x5498, TdSetRecvSize)
{
    const uint32_t port = arg(c, 0), n = arg(c, 2);
    if (port >= 2)
        return ret(c, 0);
    st32(c, tdAt(c, port, arg(c, 1)) + td::recvSize, n);
    ret(c, n);
}
} // namespace fn_padman_05498_TdSetRecvSize

// ===== 054E8_TdGetRecv (was 054E8_TdGetRecv.cpp) =====
// padman 0x54E8 TdGetRecv(): copies n bytes (0 = the exchange's reply size) of the reply of port, slot into buf, from the exchange of port, slot. Returns n (0 for a port above
// 1).
#include "padman.h"
namespace fn_padman_054E8_TdGetRecv {
using namespace padman;

IOP_DECOMP(padman, 0x54E8, TdGetRecv)
{
    const uint32_t port = arg(c, 0), slot = arg(c, 1), buf = arg(c, 3);
    if (port >= 2)
        return ret(c, 0);
    const uint32_t t = tdAt(c, port, slot);
    int32_t n = static_cast<int32_t>(arg(c, 2));
    if (n == 0)
        n = static_cast<int32_t>(ld32(c, t + td::recvSize));
    for (int32_t i = 0; i < n; ++i)
        st8(c, buf + i, ld8(c, t + td::recv + i));
    ret(c, static_cast<uint32_t>(n));
}
} // namespace fn_padman_054E8_TdGetRecv

// ===== 055A0_TdSetupProbe (was 055A0_TdSetupProbe.cpp) =====
// padman 0x55A0 TdSetupProbe(): sets up the exchange of port, slot with the "type 0" command (what a not yet known pad gets):
// control words, sizes and the command bytes from driver type 0, for the given SIO2 mode. Returns 1.
#include "padman.h"
namespace fn_padman_055A0_TdSetupProbe {
using namespace padman;

IOP_DECOMP(padman, 0x55A0, TdSetupProbe)
{
    const uint32_t port = arg(c, 0), slot = arg(c, 1), mode = arg(c, 2);
    const uint32_t f = frame(c, 0x40);
    call(c, mod(c, fn::TdSetCtrl1), port, slot, call(c, mod(c, fn::DriverCtrl1), 0, mode, 0));
    call(c, mod(c, fn::TdSetCtrl2), port, slot, call(c, mod(c, fn::DriverCtrl2), 0, mode));
    call(c, mod(c, fn::TdSetCtrl3), port, slot, call(c, mod(c, fn::Ctrl3), 0));
    call(c, mod(c, fn::TdSetSendSize), port, slot, call(c, mod(c, fn::SendSize), 0));
    call(c, mod(c, fn::TdSetRecvSize), port, slot, call(c, mod(c, fn::RecvSize), 0));
    const uint32_t buf = f + 0x10;
    call(c, mod(c, fn::DriverBuildCmd), 0, buf);
    call(c, mod(c, fn::TdSetSend), port, slot, 0, buf);
    ret(c, 1);
}
} // namespace fn_padman_055A0_TdSetupProbe

// ===== 05680_TransferOne (was 05680_TransferOne.cpp) =====
// padman 0x5680 TransferOne(): runs only the exchange of port, slot (the port must be usable): stores the port's status bit as
// its mode, sends, and reads the reply back. A port that is not usable afterwards gets result 10. Returns 1, or 0
// when the port is not usable.
#include "padman.h"
namespace fn_padman_05680_TransferOne {
using namespace padman;

IOP_DECOMP(padman, 0x5680, TransferOne)
{
    const uint32_t port = arg(c, 0), slot = arg(c, 1);
    frame(c, 0x30);
    const uint32_t s = mod(c, g_sio2);
    st32(c, s + sio2td::in_size, 0);
    st32(c, s + sio2td::out_size, 0);
    st32(c, s + sio2td::out_dma, 0);
    st32(c, s + sio2td::in_dma, 0);
    const uint32_t usable = ld32(c, mod(c, g_portUsable) + port * 4);
    if (usable != 1)
        return ret(c, 0);
    const uint32_t stat = call(c, mod(c, stub::sio2_stat70_get));
    if (port == 0)
        call(c, mod(c, fn::TdSetMode), 0, slot, (stat >> 4) & 1);
    if (port == usable)
        call(c, mod(c, fn::TdSetMode), 1, slot, (stat >> 5) & 1);
    call(c, mod(c, fn::TdQueue), 0, port, slot);
    call(c, mod(c, stub::sio2_transfer2), s);
    st32(c, s + sio2td::out_size, 0);
    call(c, mod(c, fn::TdResult), 0, port, slot);
    const uint32_t t = tdAt(c, port, slot);
    st32(c, s + sio2td::out_size, ld32(c, t + td::recvSize));
    if (ld32(c, mod(c, g_portUsable) + port * 4) != usable)
        st32(c, t + td::result, 10);
    ret(c, 1);
}
} // namespace fn_padman_05680_TransferOne

// ===== 057D4_ProbeSlot (was 057D4_ProbeSlot.cpp) =====
// padman 0x57D4 ProbeSlot(): asks whether a pad answers in port, slot: with the pad lock taken and both multitaps on that slot,
// sets up the type 0 command on both ports and runs it on this one. Returns 1 when it answered without error.
#include "padman.h"
namespace fn_padman_057D4_ProbeSlot {
using namespace padman;

IOP_DECOMP(padman, 0x57D4, ProbeSlot)
{
    const uint32_t port = arg(c, 0), slot = arg(c, 1);
    frame(c, 0x28);
    uint32_t ok = 0;
    call(c, mod(c, stub::sio2_pad_transfer_init2));
    const uint32_t m = mod(c, g_mtapSlots);
    for (int i = 0; i < 4; ++i)
        st32(c, m + i * 4, static_cast<uint32_t>(-1));
    st32(c, m + 0, slot);
    st32(c, m + 4, slot);
    call(c, mod(c, stub::sio2_mtap_change_slot), m);
    call(c, mod(c, fn::TdSetupProbe), 0, slot, call(c, mod(c, fn::TdMode), 0, slot));
    call(c, mod(c, fn::TdSetupProbe), 1, slot, call(c, mod(c, fn::TdMode), 1, slot));
    if (call(c, mod(c, fn::TransferOne), port, slot) == 1)
        ok = ld32(c, tdAt(c, port, slot) + td::result) == 0 ? 1 : 0;
    for (int i = 0; i < 4; ++i)
        st32(c, m + i * 4, static_cast<uint32_t>(-1));
    st32(c, m + 0, 0);
    st32(c, m + 4, 0);
    call(c, mod(c, stub::sio2_mtap_change_slot), m);
    call(c, mod(c, stub::sio2_transfer_reset2));
    ret(c, ok);
}
} // namespace fn_padman_057D4_ProbeSlot

// ===== 05910_DriversInit (was 05910_DriversInit.cpp) =====
// padman 0x5910 DriversInit(): empties the driver table.
#include "padman.h"
namespace fn_padman_05910_DriversInit {
using namespace padman;

IOP_DECOMP(padman, 0x5910, DriversInit)
{
    for (int32_t i = 15; i >= 0; --i)
        st8(c, drvAt(c, i) + drv::type, 0);
    st32(c, mod(c, g_driverCount), 0);
    ret(c, static_cast<uint32_t>(-0x48)); // left in v0 by the loop's offset counter
}
} // namespace fn_padman_05910_DriversInit

// ===== 05940_DriverRegister (was 05940_DriverRegister.cpp) =====
// padman 0x5940 DriverRegister(): adds a driver (0x48 bytes: type byte, then 16 function words) to the table. Returns 1, or 0 when
// the table already holds 15, the pointer is 0, or that type is already there.
#include "padman.h"
namespace fn_padman_05940_DriverRegister {
using namespace padman;

IOP_DECOMP(padman, 0x5940, DriverRegister)
{
    const uint32_t d = arg(c, 0);
    const int32_t n = static_cast<int32_t>(ld32(c, mod(c, g_driverCount)));
    if (!(n + 1 < 16) || d == 0)
        return ret(c, 0);
    for (int32_t i = 0; i < n; ++i)
        if (ld8(c, d + drv::type) == ld8(c, drvAt(c, i) + drv::type))
            return ret(c, 0);
    st8(c, drvAt(c, ld32(c, mod(c, g_driverCount))) + drv::type, ld8(c, d + drv::type));
    const uint32_t k = ld32(c, mod(c, g_driverCount));
    for (uint32_t w = 4; w <= 0x44; w += 4)
        st32(c, drvAt(c, k) + w, ld32(c, d + w));
    st32(c, mod(c, g_driverCount), k + 1);
    ret(c, 1);
}
} // namespace fn_padman_05940_DriverRegister

// ===== 05B0C_DriverKnown (was 05B0C_DriverKnown.cpp) =====
// padman 0x5B0C DriverKnown(): 1 when a driver is registered for the pad id's type (high nibble).
#include "padman.h"
namespace fn_padman_05B0C_DriverKnown {
using namespace padman;

IOP_DECOMP(padman, 0x5B0C, DriverKnown)
{
    const uint32_t type = (arg(c, 0) & 0xFF) >> 4;
    const int32_t n = static_cast<int32_t>(ld32(c, mod(c, g_driverCount)));
    for (int32_t i = 0; i < n; ++i)
        if (ld8(c, drvAt(c, i) + drv::type) == type)
            return ret(c, 1);
    ret(c, 0);
}
} // namespace fn_padman_05B0C_DriverKnown

// ===== 05B68_DriverBuildCmd (was 05B68_DriverBuildCmd.cpp) =====
// padman 0x5B68 DriverBuildCmd(): lets the driver of the pad id's type write its command bytes into buf (driver word +4). Returns that
// function's result; 0 when no driver has one (or the count itself when the table is empty).
#include "padman.h"
namespace fn_padman_05B68_DriverBuildCmd {
using namespace padman;

IOP_DECOMP(padman, 0x5B68, DriverBuildCmd)
{
    frame(c, 0x18);
    const uint32_t type = (arg(c, 0) & 0xFF) >> 4, buf = arg(c, 1);
    const int32_t count = static_cast<int32_t>(ld32(c, mod(c, g_driverCount)));
    if (count <= 0)
        return ret(c, static_cast<uint32_t>(count));
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_driverCount))); ++i)
    {
        const uint32_t d = drvAt(c, i);
        if (ld8(c, d + drv::type) != type)
            continue;
        const uint32_t f = ld32(c, d + drv::buildCmd);
        if (f == 0)
            continue;
        c.v0 = f; // v0 holds f when it is called
        call(c, f, buf, buf, i);
        return;
    }
    ret(c, 0);
}
} // namespace fn_padman_05B68_DriverBuildCmd

// ===== 05BF8_DriverCtrl1 (was 05BF8_DriverCtrl1.cpp) =====
// padman 0x5BF8 DriverCtrl1(): port control word 1 for the pad id's type: driver word +8 called with (mode, a2). 0 when none.
#include "padman.h"
namespace fn_padman_05BF8_DriverCtrl1 {
using namespace padman;

IOP_DECOMP(padman, 0x5BF8, DriverCtrl1)
{
    frame(c, 0x18);
    const uint32_t type = (arg(c, 0) & 0xFF) >> 4, a1 = arg(c, 1), a2 = arg(c, 2);
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_driverCount))); ++i)
    {
        const uint32_t d = drvAt(c, i);
        if (ld8(c, d + drv::type) != type)
            continue;
        const uint32_t f = ld32(c, d + drv::ctrl1);
        if (f == 0)
            continue;
        c.v0 = f; // v0 holds f when it is called
        call(c, f, a1, a2, a2, i);
        return;
    }
    ret(c, 0);
}
} // namespace fn_padman_05BF8_DriverCtrl1

// ===== 05C90_DriverCtrl2 (was 05C90_DriverCtrl2.cpp) =====
// padman 0x5C90 DriverCtrl2(): port control word 2 for the pad id's type: driver word +0xC called with (mode). 0 when none.
#include "padman.h"
namespace fn_padman_05C90_DriverCtrl2 {
using namespace padman;

IOP_DECOMP(padman, 0x5C90, DriverCtrl2)
{
    frame(c, 0x18);
    driverCall(c, drv::ctrl2);
}
} // namespace fn_padman_05C90_DriverCtrl2

// ===== 05D24_SendSize (was 05D24_SendSize.cpp) =====
// padman 0x5D24 SendSize(): the send size of a command for pad id `id` (id 0 counts as 0x41): 3 + 2 * (low nibble).
#include "padman.h"
namespace fn_padman_05D24_SendSize {
using namespace padman;

IOP_DECOMP(padman, 0x5D24, SendSize)
{
    uint32_t id = arg(c, 0);
    if ((id & 0xFF) == 0)
        id = 0x41;
    ret(c, (id & 0xF) * 2 + 3);
}
} // namespace fn_padman_05D24_SendSize

// ===== 05D44_RecvSize (was 05D44_RecvSize.cpp) =====
// padman 0x5D44 RecvSize(): the reply size for pad id `id`: the same formula as SendSize (a separate copy).
#include "padman.h"
namespace fn_padman_05D44_RecvSize {
using namespace padman;

IOP_DECOMP(padman, 0x5D44, RecvSize)
{
    uint32_t id = arg(c, 0);
    if ((id & 0xFF) == 0)
        id = 0x41;
    ret(c, (id & 0xF) * 2 + 3);
}
} // namespace fn_padman_05D44_RecvSize

// ===== 05D64_Ctrl3 (was 05D64_Ctrl3.cpp) =====
// padman 0x5D64 Ctrl3(): the SIO2 command word for pad id `id`: send size << 8 | 0x40 | reply size << 18.
#include "padman.h"
namespace fn_padman_05D64_Ctrl3 {
using namespace padman;

IOP_DECOMP(padman, 0x5D64, Ctrl3)
{
    const uint32_t id = arg(c, 0) & 0xFF;
    frame(c, 0x20);
    const uint32_t lo = ((call(c, mod(c, fn::SendSize), id) & 0x1FF) << 8) | 0x40;
    ret(c, lo | ((call(c, mod(c, fn::RecvSize), id) & 0x1FF) << 18));
}
} // namespace fn_padman_05D64_Ctrl3

// ===== 05DB4_DriverCall1C (was 05DB4_DriverCall1C.cpp) =====
// padman 0x5DB4 DriverCall1C(): calls driver word +0x1C of the pad id's type with (a1) and returns its result; 0 when none.
#include "padman.h"
namespace fn_padman_05DB4_DriverCall1C {
using namespace padman;

IOP_DECOMP(padman, 0x5DB4, DriverCall1C)
{
    frame(c, 0x18);
    driverCall(c, 0x1C);
}
} // namespace fn_padman_05DB4_DriverCall1C

// ===== 05E48_DriverCall20 (was 05E48_DriverCall20.cpp) =====
// padman 0x5E48 DriverCall20(): calls driver word +0x20 of the pad id's type with (a1) and returns its result; 0 when none.
#include "padman.h"
namespace fn_padman_05E48_DriverCall20 {
using namespace padman;

IOP_DECOMP(padman, 0x5E48, DriverCall20)
{
    frame(c, 0x18);
    driverCall(c, 0x20);
}
} // namespace fn_padman_05E48_DriverCall20

// ===== 05EDC_DriverCall24 (was 05EDC_DriverCall24.cpp) =====
// padman 0x5EDC DriverCall24(): calls driver word +0x24 of the pad id's type with (a1) and returns its result; 0 when none.
#include "padman.h"
namespace fn_padman_05EDC_DriverCall24 {
using namespace padman;

IOP_DECOMP(padman, 0x5EDC, DriverCall24)
{
    frame(c, 0x18);
    driverCall(c, 0x24);
}
} // namespace fn_padman_05EDC_DriverCall24

// ===== 05F70_DriverCall28 (was 05F70_DriverCall28.cpp) =====
// padman 0x5F70 DriverCall28(): calls driver word +0x28 of the pad id's type with (a1) and returns its result; 0 when none.
#include "padman.h"
namespace fn_padman_05F70_DriverCall28 {
using namespace padman;

IOP_DECOMP(padman, 0x5F70, DriverCall28)
{
    frame(c, 0x18);
    driverCall(c, 0x28);
}
} // namespace fn_padman_05F70_DriverCall28

// ===== 06004_DriverCall2C (was 06004_DriverCall2C.cpp) =====
// padman 0x6004 DriverCall2C(): calls driver word +0x2C of the pad id's type with (a1) and returns its result; 0 when none.
#include "padman.h"
namespace fn_padman_06004_DriverCall2C {
using namespace padman;

IOP_DECOMP(padman, 0x6004, DriverCall2C)
{
    frame(c, 0x18);
    driverCall(c, 0x2C);
}
} // namespace fn_padman_06004_DriverCall2C

// ===== 06098_DriverCall30 (was 06098_DriverCall30.cpp) =====
// padman 0x6098 DriverCall30(): calls driver word +0x30 of the pad id's type with (a1) and returns its result; 0 when none.
#include "padman.h"
namespace fn_padman_06098_DriverCall30 {
using namespace padman;

IOP_DECOMP(padman, 0x6098, DriverCall30)
{
    frame(c, 0x18);
    driverCall(c, 0x30);
}
} // namespace fn_padman_06098_DriverCall30

// ===== 0612C_DriverCall34 (was 0612C_DriverCall34.cpp) =====
// padman 0x612C DriverCall34(): calls driver word +0x34 of the pad id's type with (a1) and returns its result; 0 when none.
#include "padman.h"
namespace fn_padman_0612C_DriverCall34 {
using namespace padman;

IOP_DECOMP(padman, 0x612C, DriverCall34)
{
    frame(c, 0x18);
    driverCall(c, 0x34);
}
} // namespace fn_padman_0612C_DriverCall34

// ===== 061C0_DriverCall38 (was 061C0_DriverCall38.cpp) =====
// padman 0x61C0 DriverCall38(): calls driver word +0x38 of the pad id's type with (a1) and returns its result; 0 when none.
#include "padman.h"
namespace fn_padman_061C0_DriverCall38 {
using namespace padman;

IOP_DECOMP(padman, 0x61C0, DriverCall38)
{
    frame(c, 0x18);
    driverCall(c, 0x38);
}
} // namespace fn_padman_061C0_DriverCall38

// ===== 06254_DriverCall3C (was 06254_DriverCall3C.cpp) =====
// padman 0x6254 DriverCall3C(): calls driver word +0x3C of the pad id's type with (a1) and returns its result; 0 when none.
#include "padman.h"
namespace fn_padman_06254_DriverCall3C {
using namespace padman;

IOP_DECOMP(padman, 0x6254, DriverCall3C)
{
    frame(c, 0x18);
    driverCall(c, 0x3C);
}
} // namespace fn_padman_06254_DriverCall3C

// ===== 062E8_DriverCall40 (was 062E8_DriverCall40.cpp) =====
// padman 0x62E8 DriverCall40(): calls driver word +0x40 of the pad id's type with (a1) and returns its result; 0 when none.
#include "padman.h"
namespace fn_padman_062E8_DriverCall40 {
using namespace padman;

IOP_DECOMP(padman, 0x62E8, DriverCall40)
{
    frame(c, 0x18);
    driverCall(c, 0x40);
}
} // namespace fn_padman_062E8_DriverCall40

// ===== 0637C_DriverCall44 (was 0637C_DriverCall44.cpp) =====
// padman 0x637C DriverCall44(): calls driver word +0x44 of the pad id's type with (a1) and returns its result; 0 when none.
#include "padman.h"
namespace fn_padman_0637C_DriverCall44 {
using namespace padman;

IOP_DECOMP(padman, 0x637C, DriverCall44)
{
    frame(c, 0x18);
    driverCall(c, 0x44);
}
} // namespace fn_padman_0637C_DriverCall44

// ===== 06410_Drv0BuildCmd (was 06410_Drv0BuildCmd.cpp) =====
// padman 0x6410 Drv0BuildCmd(): driver 0: writes the command bytes of a normal read into buf (5 bytes: 01 42 00 00 00).
#include "padman.h"
namespace fn_padman_06410_Drv0BuildCmd {
using namespace padman;

IOP_DECOMP(padman, 0x6410, Drv0BuildCmd)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[5] = {0x01, 0x42, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 5; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x42); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_06410_Drv0BuildCmd

// ===== 06430_Drv0Ctrl1 (was 06430_Drv0Ctrl1.cpp) =====
// padman 0x6430 Drv0Ctrl1(): driver 0: port control word 1: 0xFF060505 on a multitap port (mode != 0), else 0xFFC00505.
#include "padman.h"
namespace fn_padman_06430_Drv0Ctrl1 {
using namespace padman;

IOP_DECOMP(padman, 0x6430, Drv0Ctrl1)
{
    ret(c, arg(c, 0) != 0 ? 0xFF060505u : 0xFFC00505u);
}
} // namespace fn_padman_06430_Drv0Ctrl1

// ===== 06450_Drv0Ctrl2 (was 06450_Drv0Ctrl2.cpp) =====
// padman 0x6450 Drv0Ctrl2(): driver 0: port control word 2: 0x0002012C on a multitap port (mode != 0), else 0x0002000A.
#include "padman.h"
namespace fn_padman_06450_Drv0Ctrl2 {
using namespace padman;

IOP_DECOMP(padman, 0x6450, Drv0Ctrl2)
{
    ret(c, arg(c, 0) != 0 ? 0x2012Cu : 0x2000Au);
}
} // namespace fn_padman_06450_Drv0Ctrl2

// ===== 06470_Drv0SendSize (was 06470_Drv0SendSize.cpp) =====
// padman 0x6470 Drv0SendSize(): driver 0: the send size: 0x5.
#include "padman.h"
namespace fn_padman_06470_Drv0SendSize {
using namespace padman;

IOP_DECOMP(padman, 0x6470, Drv0SendSize)
{
    ret(c, 0x5);
}
} // namespace fn_padman_06470_Drv0SendSize

// ===== 06478_Drv0RecvSize (was 06478_Drv0RecvSize.cpp) =====
// padman 0x6478 Drv0RecvSize(): driver 0: the reply size: 0x5.
#include "padman.h"
namespace fn_padman_06478_Drv0RecvSize {
using namespace padman;

IOP_DECOMP(padman, 0x6478, Drv0RecvSize)
{
    ret(c, 0x5);
}
} // namespace fn_padman_06478_Drv0RecvSize

// ===== 06480_Drv0Ctrl3 (was 06480_Drv0Ctrl3.cpp) =====
// padman 0x6480 Drv0Ctrl3(): driver 0: the SIO2 command word, from the send and reply sizes: (send << 8) | 0x40 | (reply << 18).
#include "padman.h"
namespace fn_padman_06480_Drv0Ctrl3 {
using namespace padman;

IOP_DECOMP(padman, 0x6480, Drv0Ctrl3)
{
    frame(c, 0x18);
    const uint32_t send = call(c, mod(c, 0x06470)) & 0x1FF; // Drv0SendSize
    const uint32_t recv = call(c, mod(c, 0x06478)) & 0x1FF; // Drv0RecvSize
    ret(c, (send << 8 | 0x40) | recv << 18);
}
} // namespace fn_padman_06480_Drv0Ctrl3

// ===== 064BC_Drv0EnterConfig (was 064BC_Drv0EnterConfig.cpp) =====
// padman 0x64BC Drv0EnterConfig(): driver 0: no "enter config" command (0): 0x0.
#include "padman.h"
namespace fn_padman_064BC_Drv0EnterConfig {
using namespace padman;

IOP_DECOMP(padman, 0x64BC, Drv0EnterConfig)
{
    ret(c, 0x0);
}
} // namespace fn_padman_064BC_Drv0EnterConfig

// ===== 064C4_DriverAdd0 (was 064C4_DriverAdd0.cpp) =====
// padman 0x64C4 DriverAdd0(): registers the built-in driver for controller type 0 (its Drv0* functions).
#include "padman.h"
namespace fn_padman_064C4_DriverAdd0 {
using namespace padman;

IOP_DECOMP(padman, 0x64C4, DriverAdd0)
{
    const uint32_t f = frame(c, 0x60);
    const uint32_t d = f + 0x10; // a Driver: type, then words +4..
    st8(c, d + drv::type, 0x0);
    static const uint16_t words[17] = {0x6410, 0x6430, 0x6450, 0x6480, 0x6470, 0x6478, 0x64BC, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
    for (uint32_t k = 0; k < 17; ++k)
        st32(c, d + 4 + k * 4, words[k] ? mod(c, words[k]) : 0);
    call(c, mod(c, fn::DriverRegister), d);
}
} // namespace fn_padman_064C4_DriverAdd0

// ===== 06570_Drv1BuildCmd (was 06570_Drv1BuildCmd.cpp) =====
// padman 0x6570 Drv1BuildCmd(): driver 1: writes the command bytes of a normal read into buf (7 bytes: 01 42 00 00 00 00 00).
#include "padman.h"
namespace fn_padman_06570_Drv1BuildCmd {
using namespace padman;

IOP_DECOMP(padman, 0x6570, Drv1BuildCmd)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[7] = {0x01, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 7; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x42); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_06570_Drv1BuildCmd

// ===== 06598_Drv1Ctrl1 (was 06598_Drv1Ctrl1.cpp) =====
// padman 0x6598 Drv1Ctrl1(): driver 1: port control word 1: 0xFF060505 on a multitap port (mode != 0), else 0xFFC00505.
#include "padman.h"
namespace fn_padman_06598_Drv1Ctrl1 {
using namespace padman;

IOP_DECOMP(padman, 0x6598, Drv1Ctrl1)
{
    ret(c, arg(c, 0) != 0 ? 0xFF060505u : 0xFFC00505u);
}
} // namespace fn_padman_06598_Drv1Ctrl1

// ===== 065B8_Drv1Ctrl2 (was 065B8_Drv1Ctrl2.cpp) =====
// padman 0x65B8 Drv1Ctrl2(): driver 1: port control word 2: 0x0002012C on a multitap port (mode != 0), else 0x00020014.
#include "padman.h"
namespace fn_padman_065B8_Drv1Ctrl2 {
using namespace padman;

IOP_DECOMP(padman, 0x65B8, Drv1Ctrl2)
{
    ret(c, arg(c, 0) != 0 ? 0x2012Cu : 0x20014u);
}
} // namespace fn_padman_065B8_Drv1Ctrl2

// ===== 065D8_Drv1Ctrl3 (was 065D8_Drv1Ctrl3.cpp) =====
// padman 0x65D8 Drv1Ctrl3(): driver 1: the SIO2 command word: 0x1C0740.
#include "padman.h"
namespace fn_padman_065D8_Drv1Ctrl3 {
using namespace padman;

IOP_DECOMP(padman, 0x65D8, Drv1Ctrl3)
{
    ret(c, 0x1C0740);
}
} // namespace fn_padman_065D8_Drv1Ctrl3

// ===== 065E4_Drv1SendSize (was 065E4_Drv1SendSize.cpp) =====
// padman 0x65E4 Drv1SendSize(): driver 1: the send size: 0x7.
#include "padman.h"
namespace fn_padman_065E4_Drv1SendSize {
using namespace padman;

IOP_DECOMP(padman, 0x65E4, Drv1SendSize)
{
    ret(c, 0x7);
}
} // namespace fn_padman_065E4_Drv1SendSize

// ===== 065EC_Drv1RecvSize (was 065EC_Drv1RecvSize.cpp) =====
// padman 0x65EC Drv1RecvSize(): driver 1: the reply size: 0x7.
#include "padman.h"
namespace fn_padman_065EC_Drv1RecvSize {
using namespace padman;

IOP_DECOMP(padman, 0x65EC, Drv1RecvSize)
{
    ret(c, 0x7);
}
} // namespace fn_padman_065EC_Drv1RecvSize

// ===== 065F4_Drv1EnterConfig (was 065F4_Drv1EnterConfig.cpp) =====
// padman 0x65F4 Drv1EnterConfig(): driver 1: writes the "enter config mode" command into buf (7 bytes: 01 43 00 01 00 00 00).
#include "padman.h"
namespace fn_padman_065F4_Drv1EnterConfig {
using namespace padman;

IOP_DECOMP(padman, 0x65F4, Drv1EnterConfig)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[7] = {0x01, 0x43, 0x00, 0x01, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 7; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x7); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_065F4_Drv1EnterConfig

// ===== 06620_DriverAdd1 (was 06620_DriverAdd1.cpp) =====
// padman 0x6620 DriverAdd1(): registers the built-in driver for controller type 1 (its Drv1* functions).
#include "padman.h"
namespace fn_padman_06620_DriverAdd1 {
using namespace padman;

IOP_DECOMP(padman, 0x6620, DriverAdd1)
{
    const uint32_t f = frame(c, 0x60);
    const uint32_t d = f + 0x10; // a Driver: type, then words +4..
    st8(c, d + drv::type, 0x1);
    static const uint16_t words[17] = {0x6570, 0x6598, 0x65B8, 0x65D8, 0x65E4, 0x65EC, 0x65F4, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
    for (uint32_t k = 0; k < 17; ++k)
        st32(c, d + 4 + k * 4, words[k] ? mod(c, words[k]) : 0);
    call(c, mod(c, fn::DriverRegister), d);
}
} // namespace fn_padman_06620_DriverAdd1

// ===== 066D0_Drv4BuildCmd (was 066D0_Drv4BuildCmd.cpp) =====
// padman 0x66D0 Drv4BuildCmd(): driver 4: writes the command bytes of a normal read into buf (5 bytes: 01 42 00 00 00).
#include "padman.h"
namespace fn_padman_066D0_Drv4BuildCmd {
using namespace padman;

IOP_DECOMP(padman, 0x66D0, Drv4BuildCmd)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[5] = {0x01, 0x42, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 5; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x42); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_066D0_Drv4BuildCmd

// ===== 066F0_Drv4Ctrl1 (was 066F0_Drv4Ctrl1.cpp) =====
// padman 0x66F0 Drv4Ctrl1(): driver 4: port control word 1: 0xFF060505 on a multitap port (mode != 0), else 0xFFC00505.
#include "padman.h"
namespace fn_padman_066F0_Drv4Ctrl1 {
using namespace padman;

IOP_DECOMP(padman, 0x66F0, Drv4Ctrl1)
{
    ret(c, arg(c, 0) != 0 ? 0xFF060505u : 0xFFC00505u);
}
} // namespace fn_padman_066F0_Drv4Ctrl1

// ===== 06710_Drv4Ctrl2 (was 06710_Drv4Ctrl2.cpp) =====
// padman 0x6710 Drv4Ctrl2(): driver 4: port control word 2: 0x0002012C on a multitap port (mode != 0), else 0x00020014.
#include "padman.h"
namespace fn_padman_06710_Drv4Ctrl2 {
using namespace padman;

IOP_DECOMP(padman, 0x6710, Drv4Ctrl2)
{
    ret(c, arg(c, 0) != 0 ? 0x2012Cu : 0x20014u);
}
} // namespace fn_padman_06710_Drv4Ctrl2

// ===== 06730_Drv4Ctrl3 (was 06730_Drv4Ctrl3.cpp) =====
// padman 0x6730 Drv4Ctrl3(): driver 4: the SIO2 command word: 0x140540.
#include "padman.h"
namespace fn_padman_06730_Drv4Ctrl3 {
using namespace padman;

IOP_DECOMP(padman, 0x6730, Drv4Ctrl3)
{
    ret(c, 0x140540);
}
} // namespace fn_padman_06730_Drv4Ctrl3

// ===== 0673C_Drv4SendSize (was 0673C_Drv4SendSize.cpp) =====
// padman 0x673C Drv4SendSize(): driver 4: the send size: 0x5.
#include "padman.h"
namespace fn_padman_0673C_Drv4SendSize {
using namespace padman;

IOP_DECOMP(padman, 0x673C, Drv4SendSize)
{
    ret(c, 0x5);
}
} // namespace fn_padman_0673C_Drv4SendSize

// ===== 06744_Drv4RecvSize (was 06744_Drv4RecvSize.cpp) =====
// padman 0x6744 Drv4RecvSize(): driver 4: the reply size: 0x5.
#include "padman.h"
namespace fn_padman_06744_Drv4RecvSize {
using namespace padman;

IOP_DECOMP(padman, 0x6744, Drv4RecvSize)
{
    ret(c, 0x5);
}
} // namespace fn_padman_06744_Drv4RecvSize

// ===== 0674C_Drv4EnterConfig (was 0674C_Drv4EnterConfig.cpp) =====
// padman 0x674C Drv4EnterConfig(): driver 4: writes the "enter config mode" command into buf (5 bytes: 01 43 00 01 00).
#include "padman.h"
namespace fn_padman_0674C_Drv4EnterConfig {
using namespace padman;

IOP_DECOMP(padman, 0x674C, Drv4EnterConfig)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[5] = {0x01, 0x43, 0x00, 0x01, 0x00};
    for (uint32_t i = 0; i < 5; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x5); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_0674C_Drv4EnterConfig

// ===== 06770_DriverAdd4 (was 06770_DriverAdd4.cpp) =====
// padman 0x6770 DriverAdd4(): registers the built-in driver for controller type 4 (its Drv4* functions).
#include "padman.h"
namespace fn_padman_06770_DriverAdd4 {
using namespace padman;

IOP_DECOMP(padman, 0x6770, DriverAdd4)
{
    const uint32_t f = frame(c, 0x60);
    const uint32_t d = f + 0x10; // a Driver: type, then words +4..
    st8(c, d + drv::type, 0x4);
    static const uint16_t words[17] = {0x66D0, 0x66F0, 0x6710, 0x6730, 0x673C, 0x6744, 0x674C, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
    for (uint32_t k = 0; k < 17; ++k)
        st32(c, d + 4 + k * 4, words[k] ? mod(c, words[k]) : 0);
    call(c, mod(c, fn::DriverRegister), d);
}
} // namespace fn_padman_06770_DriverAdd4

// ===== 06820_Drv7BuildCmd (was 06820_Drv7BuildCmd.cpp) =====
// padman 0x6820 Drv7BuildCmd(): driver 7: writes the command bytes of a normal read into buf (15 bytes: 01 42 00 00 00 00 00 00 00 00 00 00 00 00 00).
#include "padman.h"
namespace fn_padman_06820_Drv7BuildCmd {
using namespace padman;

IOP_DECOMP(padman, 0x6820, Drv7BuildCmd)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[15] = {0x01, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 15; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x42); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_06820_Drv7BuildCmd

// ===== 06868_Drv7Ctrl1 (was 06868_Drv7Ctrl1.cpp) =====
// padman 0x6868 Drv7Ctrl1(): driver 7 (DualShock 2): port control word 1: 0xFF060505 on a multitap port (mode != 0); else built from
// the model byte (bit 1 set: 0x0A/0x60, else 0x05/0xC0): 0xFF000000 | b2 << 16 | b << 8 | b.
#include "padman.h"
namespace fn_padman_06868_Drv7Ctrl1 {
using namespace padman;

IOP_DECOMP(padman, 0x6868, Drv7Ctrl1)
{
    const uint32_t mode = arg(c, 0), model = arg(c, 1) & 2;
    if (mode != 0)
        return ret(c, 0xFF060505u);
    const uint32_t b = model ? 0x0A : 0x05, b2 = model ? 0x60 : 0xC0;
    ret(c, 0xFF000000u | b2 << 16 | b << 8 | b);
}
} // namespace fn_padman_06868_Drv7Ctrl1

// ===== 068DC_Drv7Ctrl2 (was 068DC_Drv7Ctrl2.cpp) =====
// padman 0x68DC Drv7Ctrl2(): driver 7: port control word 2: 0x0002012C on a multitap port (mode != 0), else 0x00020014.
#include "padman.h"
namespace fn_padman_068DC_Drv7Ctrl2 {
using namespace padman;

IOP_DECOMP(padman, 0x68DC, Drv7Ctrl2)
{
    ret(c, arg(c, 0) != 0 ? 0x2012Cu : 0x20014u);
}
} // namespace fn_padman_068DC_Drv7Ctrl2

// ===== 068FC_Drv7EnterConfig (was 068FC_Drv7EnterConfig.cpp) =====
// padman 0x68FC Drv7EnterConfig(): driver 7: writes the "enter config mode" command into buf (15 bytes: 01 43 00 01 00 00 00 00 00 00 00 00 00 00 00).
#include "padman.h"
namespace fn_padman_068FC_Drv7EnterConfig {
using namespace padman;

IOP_DECOMP(padman, 0x68FC, Drv7EnterConfig)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[15] = {0x01, 0x43, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 15; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x15); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_068FC_Drv7EnterConfig

// ===== 06948_DriverAdd7 (was 06948_DriverAdd7.cpp) =====
// padman 0x6948 DriverAdd7(): registers the built-in driver for controller type 7 (its Drv7* functions).
#include "padman.h"
namespace fn_padman_06948_DriverAdd7 {
using namespace padman;

IOP_DECOMP(padman, 0x6948, DriverAdd7)
{
    const uint32_t f = frame(c, 0x60);
    const uint32_t d = f + 0x10; // a Driver: type, then words +4..
    st8(c, d + drv::type, 0x7);
    static const uint16_t words[17] = {0x6820, 0x6868, 0x68DC, 0x0000, 0x0000, 0x0000, 0x68FC, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
    for (uint32_t k = 0; k < 17; ++k)
        st32(c, d + 4 + k * 4, words[k] ? mod(c, words[k]) : 0);
    call(c, mod(c, fn::DriverRegister), d);
}
} // namespace fn_padman_06948_DriverAdd7

// ===== 069E0_Drv2BuildCmd (was 069E0_Drv2BuildCmd.cpp) =====
// padman 0x69E0 Drv2BuildCmd(): driver 2: writes the command bytes of a normal read into buf (9 bytes: 01 42 00 00 00 00 00 00 00).
#include "padman.h"
namespace fn_padman_069E0_Drv2BuildCmd {
using namespace padman;

IOP_DECOMP(padman, 0x69E0, Drv2BuildCmd)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x42); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_069E0_Drv2BuildCmd

// ===== 06A10_Drv2Ctrl1 (was 06A10_Drv2Ctrl1.cpp) =====
// padman 0x6A10 Drv2Ctrl1(): driver 2: port control word 1: 0xFF060505 on a multitap port (mode != 0), else 0xFFC00505.
#include "padman.h"
namespace fn_padman_06A10_Drv2Ctrl1 {
using namespace padman;

IOP_DECOMP(padman, 0x6A10, Drv2Ctrl1)
{
    ret(c, arg(c, 0) != 0 ? 0xFF060505u : 0xFFC00505u);
}
} // namespace fn_padman_06A10_Drv2Ctrl1

// ===== 06A30_Drv2Ctrl2 (was 06A30_Drv2Ctrl2.cpp) =====
// padman 0x6A30 Drv2Ctrl2(): driver 2: port control word 2: 0x0002012C on a multitap port (mode != 0), else 0x00020014.
#include "padman.h"
namespace fn_padman_06A30_Drv2Ctrl2 {
using namespace padman;

IOP_DECOMP(padman, 0x6A30, Drv2Ctrl2)
{
    ret(c, arg(c, 0) != 0 ? 0x2012Cu : 0x20014u);
}
} // namespace fn_padman_06A30_Drv2Ctrl2

// ===== 06A50_Drv2Ctrl3 (was 06A50_Drv2Ctrl3.cpp) =====
// padman 0x6A50 Drv2Ctrl3(): driver 2: the SIO2 command word: 0x240940.
#include "padman.h"
namespace fn_padman_06A50_Drv2Ctrl3 {
using namespace padman;

IOP_DECOMP(padman, 0x6A50, Drv2Ctrl3)
{
    ret(c, 0x240940);
}
} // namespace fn_padman_06A50_Drv2Ctrl3

// ===== 06A5C_Drv2SendSize (was 06A5C_Drv2SendSize.cpp) =====
// padman 0x6A5C Drv2SendSize(): driver 2: the send size: 0x9.
#include "padman.h"
namespace fn_padman_06A5C_Drv2SendSize {
using namespace padman;

IOP_DECOMP(padman, 0x6A5C, Drv2SendSize)
{
    ret(c, 0x9);
}
} // namespace fn_padman_06A5C_Drv2SendSize

// ===== 06A64_Drv2RecvSize (was 06A64_Drv2RecvSize.cpp) =====
// padman 0x6A64 Drv2RecvSize(): driver 2: the reply size: 0x9.
#include "padman.h"
namespace fn_padman_06A64_Drv2RecvSize {
using namespace padman;

IOP_DECOMP(padman, 0x6A64, Drv2RecvSize)
{
    ret(c, 0x9);
}
} // namespace fn_padman_06A64_Drv2RecvSize

// ===== 06A6C_Drv2EnterConfig (was 06A6C_Drv2EnterConfig.cpp) =====
// padman 0x6A6C Drv2EnterConfig(): driver 2: writes the "enter config mode" command into buf (9 bytes: 01 43 00 01 00 00 00 00 00).
#include "padman.h"
namespace fn_padman_06A6C_Drv2EnterConfig {
using namespace padman;

IOP_DECOMP(padman, 0x6A6C, Drv2EnterConfig)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x43, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x9); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_06A6C_Drv2EnterConfig

// ===== 06AA0_DriverAdd2 (was 06AA0_DriverAdd2.cpp) =====
// padman 0x6AA0 DriverAdd2(): registers the built-in driver for controller type 2 (its Drv2* functions).
#include "padman.h"
namespace fn_padman_06AA0_DriverAdd2 {
using namespace padman;

IOP_DECOMP(padman, 0x6AA0, DriverAdd2)
{
    const uint32_t f = frame(c, 0x60);
    const uint32_t d = f + 0x10; // a Driver: type, then words +4..
    st8(c, d + drv::type, 0x2);
    static const uint16_t words[17] = {0x69E0, 0x6A10, 0x6A30, 0x6A50, 0x6A5C, 0x6A64, 0x6A6C, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
    for (uint32_t k = 0; k < 17; ++k)
        st32(c, d + 4 + k * 4, words[k] ? mod(c, words[k]) : 0);
    call(c, mod(c, fn::DriverRegister), d);
}
} // namespace fn_padman_06AA0_DriverAdd2

// ===== 06B50_Drv5BuildCmd (was 06B50_Drv5BuildCmd.cpp) =====
// padman 0x6B50 Drv5BuildCmd(): driver 5: writes the command bytes of a normal read into buf (9 bytes: 01 42 00 00 00 00 00 00 00).
#include "padman.h"
namespace fn_padman_06B50_Drv5BuildCmd {
using namespace padman;

IOP_DECOMP(padman, 0x6B50, Drv5BuildCmd)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x42); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_06B50_Drv5BuildCmd

// ===== 06B80_Drv5Ctrl1 (was 06B80_Drv5Ctrl1.cpp) =====
// padman 0x6B80 Drv5Ctrl1(): driver 5: port control word 1: 0xFF060505 on a multitap port (mode != 0), else 0xFFC00505.
#include "padman.h"
namespace fn_padman_06B80_Drv5Ctrl1 {
using namespace padman;

IOP_DECOMP(padman, 0x6B80, Drv5Ctrl1)
{
    ret(c, arg(c, 0) != 0 ? 0xFF060505u : 0xFFC00505u);
}
} // namespace fn_padman_06B80_Drv5Ctrl1

// ===== 06BA0_Drv5Ctrl2 (was 06BA0_Drv5Ctrl2.cpp) =====
// padman 0x6BA0 Drv5Ctrl2(): driver 5: port control word 2: 0x0002012C on a multitap port (mode != 0), else 0x00020014.
#include "padman.h"
namespace fn_padman_06BA0_Drv5Ctrl2 {
using namespace padman;

IOP_DECOMP(padman, 0x6BA0, Drv5Ctrl2)
{
    ret(c, arg(c, 0) != 0 ? 0x2012Cu : 0x20014u);
}
} // namespace fn_padman_06BA0_Drv5Ctrl2

// ===== 06BC0_Drv5Ctrl3 (was 06BC0_Drv5Ctrl3.cpp) =====
// padman 0x6BC0 Drv5Ctrl3(): driver 5: the SIO2 command word: 0x240940.
#include "padman.h"
namespace fn_padman_06BC0_Drv5Ctrl3 {
using namespace padman;

IOP_DECOMP(padman, 0x6BC0, Drv5Ctrl3)
{
    ret(c, 0x240940);
}
} // namespace fn_padman_06BC0_Drv5Ctrl3
