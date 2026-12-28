// IOP module padman, part 3 of 3 (69 functions), in offset order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   06BCC_Drv5SendSize
//   06BD4_Drv5RecvSize
//   06BDC_Drv5EnterConfig
//   06C10_DriverAdd5
//   06CC0_Drv3BuildCmd
//   06CE4_Drv3Ctrl1
//   06D04_Drv3Ctrl2
//   06D24_Drv3Ctrl3
//   06D30_Drv3SendSize
//   06D38_Drv3RecvSize
//   06D40_Drv3EnterConfig
//   06D64_DriverAdd3
//   06E10_Drv6BuildCmd
//   06E40_Drv6Ctrl1
//   06E60_Drv6Ctrl2
//   06E80_Drv6Ctrl3
//   06E8C_Drv6SendSize
//   06E94_Drv6RecvSize
//   06E9C_Drv6EnterConfig
//   06ED0_DriverAdd6
//   06F80_DrvEBuildCmd
//   06FC0_DrvECtrl1
//   06FE0_DrvECtrl2
//   07000_DrvECtrl3
//   0700C_DrvESendSize
//   07014_DrvERecvSize
//   0701C_DrvEEnterConfig
//   07060_DriverAddE
//   07110_DrvFBuildCmd
//   07144_DrvFCtrl1
//   07164_DrvFCtrl2
//   07184_DrvFCtrl3
//   07190_DrvFSendSize
//   07198_DrvFRecvSize
//   071A0_DrvFExitConfig
//   071D8_DrvFQueryModel
//   07210_DrvFQueryAct
//   07248_DrvFQueryComb
//   07280_DrvFQueryMode
//   072B8_DrvFQueryButtonMask
//   072F0_DrvFSetButtonMask
//   07324_DrvFSetButtonInfo
//   07358_DrvFSetMainMode
//   0738C_DrvFSetActAlign
//   073C0_DriverAddF
//   074B0_RpcInit
//   074E8_RpcEnd
//   07514_RpcSetDebug
//   07548_RpcModVersion
//   07574_RpcPortOpen
//   075B0_RpcPortClose
//   075EC_RpcInfoAct
//   0762C_RpcInfoComb
//   0766C_RpcInfoMode
//   076AC_RpcSetMainMode
//   076EC_RpcSetActDirect
//   07724_RpcSetActAlign
//   0775C_RpcModeInfo
//   07794_RpcRequestMode
//   077D0_RpcSetButtonInfo
//   07808_RpcPortMax
//   07834_RpcSlotMax
//   07868_RpcSetUseSifCmd
//   0789C_RpcDispatch
//   07A28_RpcThread
//   07ABC_Rpc2Dispatch
//   07AEC_Rpc2Thread
//   07B80_SifInit
//   07CB0_Nop

// ===== 06BCC_Drv5SendSize (was 06BCC_Drv5SendSize.cpp) =====
// padman 0x6BCC Drv5SendSize(): driver 5: the send size: 0x9.
#include "padman.h"
namespace fn_padman_06BCC_Drv5SendSize {
using namespace padman;

IOP_DECOMP(padman, 0x6BCC, Drv5SendSize)
{
    ret(c, 0x9);
}
} // namespace fn_padman_06BCC_Drv5SendSize

// ===== 06BD4_Drv5RecvSize (was 06BD4_Drv5RecvSize.cpp) =====
// padman 0x6BD4 Drv5RecvSize(): driver 5: the reply size: 0x9.
#include "padman.h"
namespace fn_padman_06BD4_Drv5RecvSize {
using namespace padman;

IOP_DECOMP(padman, 0x6BD4, Drv5RecvSize)
{
    ret(c, 0x9);
}
} // namespace fn_padman_06BD4_Drv5RecvSize

// ===== 06BDC_Drv5EnterConfig (was 06BDC_Drv5EnterConfig.cpp) =====
// padman 0x6BDC Drv5EnterConfig(): driver 5: writes the "enter config mode" command into buf (9 bytes: 01 43 00 01 00 00 00 00 00).
#include "padman.h"
namespace fn_padman_06BDC_Drv5EnterConfig {
using namespace padman;

IOP_DECOMP(padman, 0x6BDC, Drv5EnterConfig)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x43, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x9); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_06BDC_Drv5EnterConfig

// ===== 06C10_DriverAdd5 (was 06C10_DriverAdd5.cpp) =====
// padman 0x6C10 DriverAdd5(): registers the built-in driver for controller type 5 (its Drv5* functions).
#include "padman.h"
namespace fn_padman_06C10_DriverAdd5 {
using namespace padman;

IOP_DECOMP(padman, 0x6C10, DriverAdd5)
{
    const uint32_t f = frame(c, 0x60);
    const uint32_t d = f + 0x10; // a Driver: type, then words +4..
    st8(c, d + drv::type, 0x5);
    static const uint16_t words[17] = {0x6B50, 0x6B80, 0x6BA0, 0x6BC0, 0x6BCC, 0x6BD4, 0x6BDC, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
    for (uint32_t k = 0; k < 17; ++k)
        st32(c, d + 4 + k * 4, words[k] ? mod(c, words[k]) : 0);
    call(c, mod(c, fn::DriverRegister), d);
}
} // namespace fn_padman_06C10_DriverAdd5

// ===== 06CC0_Drv3BuildCmd (was 06CC0_Drv3BuildCmd.cpp) =====
// padman 0x6CC0 Drv3BuildCmd(): driver 3: writes the command bytes of a normal read into buf (5 bytes: 01 42 00 10 00).
#include "padman.h"
namespace fn_padman_06CC0_Drv3BuildCmd {
using namespace padman;

IOP_DECOMP(padman, 0x6CC0, Drv3BuildCmd)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[5] = {0x01, 0x42, 0x00, 0x10, 0x00};
    for (uint32_t i = 0; i < 5; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x10); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_06CC0_Drv3BuildCmd

// ===== 06CE4_Drv3Ctrl1 (was 06CE4_Drv3Ctrl1.cpp) =====
// padman 0x6CE4 Drv3Ctrl1(): driver 3: port control word 1: 0xFF060505 on a multitap port (mode != 0), else 0xFFC00505.
#include "padman.h"
namespace fn_padman_06CE4_Drv3Ctrl1 {
using namespace padman;

IOP_DECOMP(padman, 0x6CE4, Drv3Ctrl1)
{
    ret(c, arg(c, 0) != 0 ? 0xFF060505u : 0xFFC00505u);
}
} // namespace fn_padman_06CE4_Drv3Ctrl1

// ===== 06D04_Drv3Ctrl2 (was 06D04_Drv3Ctrl2.cpp) =====
// padman 0x6D04 Drv3Ctrl2(): driver 3: port control word 2: 0x0002012C on a multitap port (mode != 0), else 0x00020014.
#include "padman.h"
namespace fn_padman_06D04_Drv3Ctrl2 {
using namespace padman;

IOP_DECOMP(padman, 0x6D04, Drv3Ctrl2)
{
    ret(c, arg(c, 0) != 0 ? 0x2012Cu : 0x20014u);
}
} // namespace fn_padman_06D04_Drv3Ctrl2

// ===== 06D24_Drv3Ctrl3 (was 06D24_Drv3Ctrl3.cpp) =====
// padman 0x6D24 Drv3Ctrl3(): driver 3: the SIO2 command word: 0x140540.
#include "padman.h"
namespace fn_padman_06D24_Drv3Ctrl3 {
using namespace padman;

IOP_DECOMP(padman, 0x6D24, Drv3Ctrl3)
{
    ret(c, 0x140540);
}
} // namespace fn_padman_06D24_Drv3Ctrl3

// ===== 06D30_Drv3SendSize (was 06D30_Drv3SendSize.cpp) =====
// padman 0x6D30 Drv3SendSize(): driver 3: the send size: 0x5.
#include "padman.h"
namespace fn_padman_06D30_Drv3SendSize {
using namespace padman;

IOP_DECOMP(padman, 0x6D30, Drv3SendSize)
{
    ret(c, 0x5);
}
} // namespace fn_padman_06D30_Drv3SendSize

// ===== 06D38_Drv3RecvSize (was 06D38_Drv3RecvSize.cpp) =====
// padman 0x6D38 Drv3RecvSize(): driver 3: the reply size: 0x5.
#include "padman.h"
namespace fn_padman_06D38_Drv3RecvSize {
using namespace padman;

IOP_DECOMP(padman, 0x6D38, Drv3RecvSize)
{
    ret(c, 0x5);
}
} // namespace fn_padman_06D38_Drv3RecvSize

// ===== 06D40_Drv3EnterConfig (was 06D40_Drv3EnterConfig.cpp) =====
// padman 0x6D40 Drv3EnterConfig(): driver 3: writes the "enter config mode" command into buf (5 bytes: 01 43 00 01 00).
#include "padman.h"
namespace fn_padman_06D40_Drv3EnterConfig {
using namespace padman;

IOP_DECOMP(padman, 0x6D40, Drv3EnterConfig)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[5] = {0x01, 0x43, 0x00, 0x01, 0x00};
    for (uint32_t i = 0; i < 5; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x5); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_06D40_Drv3EnterConfig

// ===== 06D64_DriverAdd3 (was 06D64_DriverAdd3.cpp) =====
// padman 0x6D64 DriverAdd3(): registers the built-in driver for controller type 3 (its Drv3* functions).
#include "padman.h"
namespace fn_padman_06D64_DriverAdd3 {
using namespace padman;

IOP_DECOMP(padman, 0x6D64, DriverAdd3)
{
    const uint32_t f = frame(c, 0x60);
    const uint32_t d = f + 0x10; // a Driver: type, then words +4..
    st8(c, d + drv::type, 0x3);
    static const uint16_t words[17] = {0x6CC0, 0x6CE4, 0x6D04, 0x6D24, 0x6D30, 0x6D38, 0x6D40, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
    for (uint32_t k = 0; k < 17; ++k)
        st32(c, d + 4 + k * 4, words[k] ? mod(c, words[k]) : 0);
    call(c, mod(c, fn::DriverRegister), d);
}
} // namespace fn_padman_06D64_DriverAdd3

// ===== 06E10_Drv6BuildCmd (was 06E10_Drv6BuildCmd.cpp) =====
// padman 0x6E10 Drv6BuildCmd(): driver 6: writes the command bytes of a normal read into buf (9 bytes: 01 42 00 00 00 00 00 00 00).
#include "padman.h"
namespace fn_padman_06E10_Drv6BuildCmd {
using namespace padman;

IOP_DECOMP(padman, 0x6E10, Drv6BuildCmd)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x42); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_06E10_Drv6BuildCmd

// ===== 06E40_Drv6Ctrl1 (was 06E40_Drv6Ctrl1.cpp) =====
// padman 0x6E40 Drv6Ctrl1(): driver 6: port control word 1: 0xFF060505 on a multitap port (mode != 0), else 0xFFC00505.
#include "padman.h"
namespace fn_padman_06E40_Drv6Ctrl1 {
using namespace padman;

IOP_DECOMP(padman, 0x6E40, Drv6Ctrl1)
{
    ret(c, arg(c, 0) != 0 ? 0xFF060505u : 0xFFC00505u);
}
} // namespace fn_padman_06E40_Drv6Ctrl1

// ===== 06E60_Drv6Ctrl2 (was 06E60_Drv6Ctrl2.cpp) =====
// padman 0x6E60 Drv6Ctrl2(): driver 6: port control word 2: 0x0002012C on a multitap port (mode != 0), else 0x00020014.
#include "padman.h"
namespace fn_padman_06E60_Drv6Ctrl2 {
using namespace padman;

IOP_DECOMP(padman, 0x6E60, Drv6Ctrl2)
{
    ret(c, arg(c, 0) != 0 ? 0x2012Cu : 0x20014u);
}
} // namespace fn_padman_06E60_Drv6Ctrl2

// ===== 06E80_Drv6Ctrl3 (was 06E80_Drv6Ctrl3.cpp) =====
// padman 0x6E80 Drv6Ctrl3(): driver 6: the SIO2 command word: 0x240940.
#include "padman.h"
namespace fn_padman_06E80_Drv6Ctrl3 {
using namespace padman;

IOP_DECOMP(padman, 0x6E80, Drv6Ctrl3)
{
    ret(c, 0x240940);
}
} // namespace fn_padman_06E80_Drv6Ctrl3

// ===== 06E8C_Drv6SendSize (was 06E8C_Drv6SendSize.cpp) =====
// padman 0x6E8C Drv6SendSize(): driver 6: the send size: 0x9.
#include "padman.h"
namespace fn_padman_06E8C_Drv6SendSize {
using namespace padman;

IOP_DECOMP(padman, 0x6E8C, Drv6SendSize)
{
    ret(c, 0x9);
}
} // namespace fn_padman_06E8C_Drv6SendSize

// ===== 06E94_Drv6RecvSize (was 06E94_Drv6RecvSize.cpp) =====
// padman 0x6E94 Drv6RecvSize(): driver 6: the reply size: 0x9.
#include "padman.h"
namespace fn_padman_06E94_Drv6RecvSize {
using namespace padman;

IOP_DECOMP(padman, 0x6E94, Drv6RecvSize)
{
    ret(c, 0x9);
}
} // namespace fn_padman_06E94_Drv6RecvSize

// ===== 06E9C_Drv6EnterConfig (was 06E9C_Drv6EnterConfig.cpp) =====
// padman 0x6E9C Drv6EnterConfig(): driver 6: writes the "enter config mode" command into buf (9 bytes: 01 43 00 01 00 00 00 00 00).
#include "padman.h"
namespace fn_padman_06E9C_Drv6EnterConfig {
using namespace padman;

IOP_DECOMP(padman, 0x6E9C, Drv6EnterConfig)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x43, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x9); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_06E9C_Drv6EnterConfig

// ===== 06ED0_DriverAdd6 (was 06ED0_DriverAdd6.cpp) =====
// padman 0x6ED0 DriverAdd6(): registers the built-in driver for controller type 6 (its Drv6* functions).
#include "padman.h"
namespace fn_padman_06ED0_DriverAdd6 {
using namespace padman;

IOP_DECOMP(padman, 0x6ED0, DriverAdd6)
{
    const uint32_t f = frame(c, 0x60);
    const uint32_t d = f + 0x10; // a Driver: type, then words +4..
    st8(c, d + drv::type, 0x6);
    static const uint16_t words[17] = {0x6E10, 0x6E40, 0x6E60, 0x6E80, 0x6E8C, 0x6E94, 0x6E9C, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
    for (uint32_t k = 0; k < 17; ++k)
        st32(c, d + 4 + k * 4, words[k] ? mod(c, words[k]) : 0);
    call(c, mod(c, fn::DriverRegister), d);
}
} // namespace fn_padman_06ED0_DriverAdd6

// ===== 06F80_DrvEBuildCmd (was 06F80_DrvEBuildCmd.cpp) =====
// padman 0x6F80 DrvEBuildCmd(): driver E: writes the command bytes of a normal read into buf (13 bytes: 01 42 00 00 00 00 00 00 00 00 00 00 00).
#include "padman.h"
namespace fn_padman_06F80_DrvEBuildCmd {
using namespace padman;

IOP_DECOMP(padman, 0x6F80, DrvEBuildCmd)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[13] = {0x01, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 13; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x42); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_06F80_DrvEBuildCmd

// ===== 06FC0_DrvECtrl1 (was 06FC0_DrvECtrl1.cpp) =====
// padman 0x6FC0 DrvECtrl1(): driver E: port control word 1: 0xFF060505 on a multitap port (mode != 0), else 0xFFC00505.
#include "padman.h"
namespace fn_padman_06FC0_DrvECtrl1 {
using namespace padman;

IOP_DECOMP(padman, 0x6FC0, DrvECtrl1)
{
    ret(c, arg(c, 0) != 0 ? 0xFF060505u : 0xFFC00505u);
}
} // namespace fn_padman_06FC0_DrvECtrl1

// ===== 06FE0_DrvECtrl2 (was 06FE0_DrvECtrl2.cpp) =====
// padman 0x6FE0 DrvECtrl2(): driver E: port control word 2: 0x0002012C on a multitap port (mode != 0), else 0x00020014.
#include "padman.h"
namespace fn_padman_06FE0_DrvECtrl2 {
using namespace padman;

IOP_DECOMP(padman, 0x6FE0, DrvECtrl2)
{
    ret(c, arg(c, 0) != 0 ? 0x2012Cu : 0x20014u);
}
} // namespace fn_padman_06FE0_DrvECtrl2

// ===== 07000_DrvECtrl3 (was 07000_DrvECtrl3.cpp) =====
// padman 0x7000 DrvECtrl3(): driver E: the SIO2 command word: 0x340D40.
#include "padman.h"
namespace fn_padman_07000_DrvECtrl3 {
using namespace padman;

IOP_DECOMP(padman, 0x7000, DrvECtrl3)
{
    ret(c, 0x340D40);
}
} // namespace fn_padman_07000_DrvECtrl3

// ===== 0700C_DrvESendSize (was 0700C_DrvESendSize.cpp) =====
// padman 0x700C DrvESendSize(): driver E: the send size: 0xD.
#include "padman.h"
namespace fn_padman_0700C_DrvESendSize {
using namespace padman;

IOP_DECOMP(padman, 0x700C, DrvESendSize)
{
    ret(c, 0xD);
}
} // namespace fn_padman_0700C_DrvESendSize

// ===== 07014_DrvERecvSize (was 07014_DrvERecvSize.cpp) =====
// padman 0x7014 DrvERecvSize(): driver E: the reply size: 0xD.
#include "padman.h"
namespace fn_padman_07014_DrvERecvSize {
using namespace padman;

IOP_DECOMP(padman, 0x7014, DrvERecvSize)
{
    ret(c, 0xD);
}
} // namespace fn_padman_07014_DrvERecvSize

// ===== 0701C_DrvEEnterConfig (was 0701C_DrvEEnterConfig.cpp) =====
// padman 0x701C DrvEEnterConfig(): driver E: writes the "enter config mode" command into buf (13 bytes: 01 43 00 01 00 00 00 00 00 00 00 00 00).
#include "padman.h"
namespace fn_padman_0701C_DrvEEnterConfig {
using namespace padman;

IOP_DECOMP(padman, 0x701C, DrvEEnterConfig)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[13] = {0x01, 0x43, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 13; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0xD); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_0701C_DrvEEnterConfig

// ===== 07060_DriverAddE (was 07060_DriverAddE.cpp) =====
// padman 0x7060 DriverAddE(): registers the built-in driver for controller type E (its DrvE* functions).
#include "padman.h"
namespace fn_padman_07060_DriverAddE {
using namespace padman;

IOP_DECOMP(padman, 0x7060, DriverAddE)
{
    const uint32_t f = frame(c, 0x60);
    const uint32_t d = f + 0x10; // a Driver: type, then words +4..
    st8(c, d + drv::type, 0xE);
    static const uint16_t words[17] = {0x6F80, 0x6FC0, 0x6FE0, 0x7000, 0x700C, 0x7014, 0x701C, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
    for (uint32_t k = 0; k < 17; ++k)
        st32(c, d + 4 + k * 4, words[k] ? mod(c, words[k]) : 0);
    call(c, mod(c, fn::DriverRegister), d);
}
} // namespace fn_padman_07060_DriverAddE

// ===== 07110_DrvFBuildCmd (was 07110_DrvFBuildCmd.cpp) =====
// padman 0x7110 DrvFBuildCmd(): driver F: writes the command bytes of a normal read into buf (9 bytes: 01 42 00 5A 5A 5A 5A 5A 5A).
#include "padman.h"
namespace fn_padman_07110_DrvFBuildCmd {
using namespace padman;

IOP_DECOMP(padman, 0x7110, DrvFBuildCmd)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x42, 0x00, 0x5A, 0x5A, 0x5A, 0x5A, 0x5A, 0x5A};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x5A); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_07110_DrvFBuildCmd

// ===== 07144_DrvFCtrl1 (was 07144_DrvFCtrl1.cpp) =====
// padman 0x7144 DrvFCtrl1(): driver F: port control word 1: 0xFF060505 on a multitap port (mode != 0), else 0xFFC00505.
#include "padman.h"
namespace fn_padman_07144_DrvFCtrl1 {
using namespace padman;

IOP_DECOMP(padman, 0x7144, DrvFCtrl1)
{
    ret(c, arg(c, 0) != 0 ? 0xFF060505u : 0xFFC00505u);
}
} // namespace fn_padman_07144_DrvFCtrl1

// ===== 07164_DrvFCtrl2 (was 07164_DrvFCtrl2.cpp) =====
// padman 0x7164 DrvFCtrl2(): driver F: port control word 2: 0x0002012C on a multitap port (mode != 0), else 0x00020014.
#include "padman.h"
namespace fn_padman_07164_DrvFCtrl2 {
using namespace padman;

IOP_DECOMP(padman, 0x7164, DrvFCtrl2)
{
    ret(c, arg(c, 0) != 0 ? 0x2012Cu : 0x20014u);
}
} // namespace fn_padman_07164_DrvFCtrl2

// ===== 07184_DrvFCtrl3 (was 07184_DrvFCtrl3.cpp) =====
// padman 0x7184 DrvFCtrl3(): driver F: the SIO2 command word: 0x240940.
#include "padman.h"
namespace fn_padman_07184_DrvFCtrl3 {
using namespace padman;

IOP_DECOMP(padman, 0x7184, DrvFCtrl3)
{
    ret(c, 0x240940);
}
} // namespace fn_padman_07184_DrvFCtrl3

// ===== 07190_DrvFSendSize (was 07190_DrvFSendSize.cpp) =====
// padman 0x7190 DrvFSendSize(): driver F: the send size: 0x9.
#include "padman.h"
namespace fn_padman_07190_DrvFSendSize {
using namespace padman;

IOP_DECOMP(padman, 0x7190, DrvFSendSize)
{
    ret(c, 0x9);
}
} // namespace fn_padman_07190_DrvFSendSize

// ===== 07198_DrvFRecvSize (was 07198_DrvFRecvSize.cpp) =====
// padman 0x7198 DrvFRecvSize(): driver F: the reply size: 0x9.
#include "padman.h"
namespace fn_padman_07198_DrvFRecvSize {
using namespace padman;

IOP_DECOMP(padman, 0x7198, DrvFRecvSize)
{
    ret(c, 0x9);
}
} // namespace fn_padman_07198_DrvFRecvSize

// ===== 071A0_DrvFExitConfig (was 071A0_DrvFExitConfig.cpp) =====
// padman 0x71A0 DrvFExitConfig(): driver F: writes the "exit config mode" command into buf (9 bytes: 01 43 00 00 5A 5A 5A 5A 5A).
#include "padman.h"
namespace fn_padman_071A0_DrvFExitConfig {
using namespace padman;

IOP_DECOMP(padman, 0x71A0, DrvFExitConfig)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x43, 0x00, 0x00, 0x5A, 0x5A, 0x5A, 0x5A, 0x5A};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x9); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_071A0_DrvFExitConfig

// ===== 071D8_DrvFQueryModel (was 071D8_DrvFQueryModel.cpp) =====
// padman 0x71D8 DrvFQueryModel(): driver F: writes the "query model" command (0x45) into buf (9 bytes: 01 45 00 5A 5A 5A 5A 5A 5A).
#include "padman.h"
namespace fn_padman_071D8_DrvFQueryModel {
using namespace padman;

IOP_DECOMP(padman, 0x71D8, DrvFQueryModel)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x45, 0x00, 0x5A, 0x5A, 0x5A, 0x5A, 0x5A, 0x5A};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x9); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_071D8_DrvFQueryModel

// ===== 07210_DrvFQueryAct (was 07210_DrvFQueryAct.cpp) =====
// padman 0x7210 DrvFQueryAct(): driver F: writes the "query actuator" command (0x46) into buf (9 bytes: 01 46 00 00 5A 5A 5A 5A 5A).
#include "padman.h"
namespace fn_padman_07210_DrvFQueryAct {
using namespace padman;

IOP_DECOMP(padman, 0x7210, DrvFQueryAct)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x46, 0x00, 0x00, 0x5A, 0x5A, 0x5A, 0x5A, 0x5A};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x9); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_07210_DrvFQueryAct

// ===== 07248_DrvFQueryComb (was 07248_DrvFQueryComb.cpp) =====
// padman 0x7248 DrvFQueryComb(): driver F: writes the "query combination" command (0x47) into buf (9 bytes: 01 47 00 00 5A 5A 5A 5A 5A).
#include "padman.h"
namespace fn_padman_07248_DrvFQueryComb {
using namespace padman;

IOP_DECOMP(padman, 0x7248, DrvFQueryComb)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x47, 0x00, 0x00, 0x5A, 0x5A, 0x5A, 0x5A, 0x5A};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x9); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_07248_DrvFQueryComb

// ===== 07280_DrvFQueryMode (was 07280_DrvFQueryMode.cpp) =====
// padman 0x7280 DrvFQueryMode(): driver F: writes the "query mode" command (0x4C) into buf (9 bytes: 01 4C 00 00 5A 5A 5A 5A 5A).
#include "padman.h"
namespace fn_padman_07280_DrvFQueryMode {
using namespace padman;

IOP_DECOMP(padman, 0x7280, DrvFQueryMode)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x4C, 0x00, 0x00, 0x5A, 0x5A, 0x5A, 0x5A, 0x5A};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x9); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_07280_DrvFQueryMode

// ===== 072B8_DrvFQueryButtonMask (was 072B8_DrvFQueryButtonMask.cpp) =====
// padman 0x72B8 DrvFQueryButtonMask(): driver F: writes the "query button mask" command (0x41) into buf (9 bytes: 01 41 00 5A 5A 5A 5A 5A 5A).
#include "padman.h"
namespace fn_padman_072B8_DrvFQueryButtonMask {
using namespace padman;

IOP_DECOMP(padman, 0x72B8, DrvFQueryButtonMask)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x41, 0x00, 0x5A, 0x5A, 0x5A, 0x5A, 0x5A, 0x5A};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x9); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_072B8_DrvFQueryButtonMask

// ===== 072F0_DrvFSetButtonMask (was 072F0_DrvFSetButtonMask.cpp) =====
// padman 0x72F0 DrvFSetButtonMask(): driver F: writes the "set button mask" command (0x4F) into buf (9 bytes: 01 4F 00 00 00 00 00 00 00).
#include "padman.h"
namespace fn_padman_072F0_DrvFSetButtonMask {
using namespace padman;

IOP_DECOMP(padman, 0x72F0, DrvFSetButtonMask)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x4F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x9); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_072F0_DrvFSetButtonMask

// ===== 07324_DrvFSetButtonInfo (was 07324_DrvFSetButtonInfo.cpp) =====
// padman 0x7324 DrvFSetButtonInfo(): driver F: writes the "set button info" command (0x40) into buf (9 bytes: 01 40 00 00 00 00 00 00 00).
#include "padman.h"
namespace fn_padman_07324_DrvFSetButtonInfo {
using namespace padman;

IOP_DECOMP(padman, 0x7324, DrvFSetButtonInfo)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x9); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_07324_DrvFSetButtonInfo

// ===== 07358_DrvFSetMainMode (was 07358_DrvFSetMainMode.cpp) =====
// padman 0x7358 DrvFSetMainMode(): driver F: writes the "set main mode" command (0x44) into buf (9 bytes: 01 44 00 00 00 00 00 00 00).
#include "padman.h"
namespace fn_padman_07358_DrvFSetMainMode {
using namespace padman;

IOP_DECOMP(padman, 0x7358, DrvFSetMainMode)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x9); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_07358_DrvFSetMainMode

// ===== 0738C_DrvFSetActAlign (was 0738C_DrvFSetActAlign.cpp) =====
// padman 0x738C DrvFSetActAlign(): driver F: writes the "set actuator alignment" command (0x4D) into buf (9 bytes: 01 4D 00 00 00 00 00 00 00).
#include "padman.h"
namespace fn_padman_0738C_DrvFSetActAlign {
using namespace padman;

IOP_DECOMP(padman, 0x738C, DrvFSetActAlign)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x4D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x9); // what the original leaves in v0 (the last value it stored or its byte count)
}
} // namespace fn_padman_0738C_DrvFSetActAlign

// ===== 073C0_DriverAddF (was 073C0_DriverAddF.cpp) =====
// padman 0x73C0 DriverAddF(): registers the built-in driver for controller type F (its DrvF* functions).
#include "padman.h"
namespace fn_padman_073C0_DriverAddF {
using namespace padman;

IOP_DECOMP(padman, 0x73C0, DriverAddF)
{
    const uint32_t f = frame(c, 0x60);
    const uint32_t d = f + 0x10; // a Driver: type, then words +4..
    st8(c, d + drv::type, 0xF);
    static const uint16_t words[17] = {0x7110, 0x7144, 0x7164, 0x7184, 0x7190, 0x7198, 0x0000, 0x71A0, 0x71D8, 0x7210, 0x7248, 0x7280, 0x72B8, 0x72F0, 0x7324, 0x7358, 0x738C};
    for (uint32_t k = 0; k < 17; ++k)
        st32(c, d + 4 + k * 4, words[k] ? mod(c, words[k]) : 0);
    call(c, mod(c, fn::DriverRegister), d);
}
} // namespace fn_padman_073C0_DriverAddF

// ===== 074B0_RpcInit (was 074B0_RpcInit.cpp) =====
// padman 0x74B0 RpcInit(): RPC: padInit(buf[4], buf[5]); the result goes to buf+0xC. Returns buf.
#include "padman.h"
namespace fn_padman_074B0_RpcInit {
using namespace padman;

IOP_DECOMP(padman, 0x74B0, RpcInit)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0xC, call(c, mod(c, 0x035B0), ld32(c, buf + 0x10), ld32(c, buf + 0x14))); // PadInit
    ret(c, buf);
}
} // namespace fn_padman_074B0_RpcInit

// ===== 074E8_RpcEnd (was 074E8_RpcEnd.cpp) =====
// padman 0x74E8 RpcEnd(): RPC: padEnd(); the result goes to buf+0xC. Returns buf.
#include "padman.h"
namespace fn_padman_074E8_RpcEnd {
using namespace padman;

IOP_DECOMP(padman, 0x74E8, RpcEnd)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0xC, call(c, mod(c, 0x03858))); // PadEnd
    ret(c, buf);
}
} // namespace fn_padman_074E8_RpcEnd

// ===== 07514_RpcSetDebug (was 07514_RpcSetDebug.cpp) =====
// padman 0x7514 RpcSetDebug(): RPC: sets the debug level to buf[1]; the result goes to buf+0x8. Returns buf.
#include "padman.h"
namespace fn_padman_07514_RpcSetDebug {
using namespace padman;

IOP_DECOMP(padman, 0x7514, RpcSetDebug)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0x8, call(c, mod(c, 0x04928), ld32(c, buf + 0x4))); // PadSetDebug
    ret(c, buf);
}
} // namespace fn_padman_07514_RpcSetDebug

// ===== 07548_RpcModVersion (was 07548_RpcModVersion.cpp) =====
// padman 0x7548 RpcModVersion(): RPC: the module version; the result goes to buf+0xC. Returns buf.
#include "padman.h"
namespace fn_padman_07548_RpcModVersion {
using namespace padman;

IOP_DECOMP(padman, 0x7548, RpcModVersion)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0xC, call(c, mod(c, 0x04918))); // PadModVersion
    ret(c, buf);
}
} // namespace fn_padman_07548_RpcModVersion

// ===== 07574_RpcPortOpen (was 07574_RpcPortOpen.cpp) =====
// padman 0x7574 RpcPortOpen(): RPC: padPortOpen(port, slot, EE address buf[4], &buf[5]); the result goes to buf+0xC. Returns buf.
#include "padman.h"
namespace fn_padman_07574_RpcPortOpen {
using namespace padman;

IOP_DECOMP(padman, 0x7574, RpcPortOpen)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0xC, call(c, mod(c, 0x039CC), ld32(c, buf + 0x4), ld32(c, buf + 0x8), ld32(c, buf + 0x10), buf + 0x14)); // PadPortOpen
    ret(c, buf);
}
} // namespace fn_padman_07574_RpcPortOpen

// ===== 075B0_RpcPortClose (was 075B0_RpcPortClose.cpp) =====
// padman 0x75B0 RpcPortClose(): RPC: padPortClose(port, slot, buf[4]); the result goes to buf+0xC. Returns buf.
#include "padman.h"
namespace fn_padman_075B0_RpcPortClose {
using namespace padman;

IOP_DECOMP(padman, 0x75B0, RpcPortClose)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0xC, call(c, mod(c, 0x03C78), ld32(c, buf + 0x4), ld32(c, buf + 0x8), ld32(c, buf + 0x10))); // PadPortClose
    ret(c, buf);
}
} // namespace fn_padman_075B0_RpcPortClose

// ===== 075EC_RpcInfoAct (was 075EC_RpcInfoAct.cpp) =====
// padman 0x75EC RpcInfoAct(): RPC: padInfoAct(port, slot, buf[3], buf[4]); the result goes to buf+0x14. Returns buf.
#include "padman.h"
namespace fn_padman_075EC_RpcInfoAct {
using namespace padman;

IOP_DECOMP(padman, 0x75EC, RpcInfoAct)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0x14, call(c, mod(c, 0x04158), ld32(c, buf + 0x4), ld32(c, buf + 0x8), ld32(c, buf + 0xC), ld32(c, buf + 0x10))); // PadInfoAct
    ret(c, buf);
}
} // namespace fn_padman_075EC_RpcInfoAct

// ===== 0762C_RpcInfoComb (was 0762C_RpcInfoComb.cpp) =====
// padman 0x762C RpcInfoComb(): RPC: padInfoComb(port, slot, buf[3], buf[4]); the result goes to buf+0x14. Returns buf.
#include "padman.h"
namespace fn_padman_0762C_RpcInfoComb {
using namespace padman;

IOP_DECOMP(padman, 0x762C, RpcInfoComb)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0x14, call(c, mod(c, 0x04258), ld32(c, buf + 0x4), ld32(c, buf + 0x8), ld32(c, buf + 0xC), ld32(c, buf + 0x10))); // PadInfoComb
    ret(c, buf);
}
} // namespace fn_padman_0762C_RpcInfoComb

// ===== 0766C_RpcInfoMode (was 0766C_RpcInfoMode.cpp) =====
// padman 0x766C RpcInfoMode(): RPC: padInfoMode(port, slot, buf[3], buf[4]); the result goes to buf+0x14. Returns buf.
#include "padman.h"
namespace fn_padman_0766C_RpcInfoMode {
using namespace padman;

IOP_DECOMP(padman, 0x766C, RpcInfoMode)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0x14, call(c, mod(c, 0x04344), ld32(c, buf + 0x4), ld32(c, buf + 0x8), ld32(c, buf + 0xC), ld32(c, buf + 0x10))); // PadInfoMode
    ret(c, buf);
}
} // namespace fn_padman_0766C_RpcInfoMode

// ===== 076AC_RpcSetMainMode (was 076AC_RpcSetMainMode.cpp) =====
// padman 0x76AC RpcSetMainMode(): RPC: padSetMainMode(port, slot, buf[3], buf[4]); the result goes to buf+0x14. Returns buf.
#include "padman.h"
namespace fn_padman_076AC_RpcSetMainMode {
using namespace padman;

IOP_DECOMP(padman, 0x76AC, RpcSetMainMode)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0x14, call(c, mod(c, 0x0453C), ld32(c, buf + 0x4), ld32(c, buf + 0x8), ld32(c, buf + 0xC), ld32(c, buf + 0x10))); // PadRequestMainMode
    ret(c, buf);
}
} // namespace fn_padman_076AC_RpcSetMainMode

// ===== 076EC_RpcSetActDirect (was 076EC_RpcSetActDirect.cpp) =====
// padman 0x76EC RpcSetActDirect(): RPC: padSetActDirect(port, slot, the 6 bytes at buf+0xC); the result goes to buf+0x14. Returns buf.
#include "padman.h"
namespace fn_padman_076EC_RpcSetActDirect {
using namespace padman;

IOP_DECOMP(padman, 0x76EC, RpcSetActDirect)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0x14, call(c, mod(c, 0x0447C), ld32(c, buf + 0x4), ld32(c, buf + 0x8), buf + 0xC)); // PadSetActDirect
    ret(c, buf);
}
} // namespace fn_padman_076EC_RpcSetActDirect

// ===== 07724_RpcSetActAlign (was 07724_RpcSetActAlign.cpp) =====
// padman 0x7724 RpcSetActAlign(): RPC: padSetActAlign(port, slot, the 6 bytes at buf+0xC); the result goes to buf+0x14. Returns buf.
#include "padman.h"
namespace fn_padman_07724_RpcSetActAlign {
using namespace padman;

IOP_DECOMP(padman, 0x7724, RpcSetActAlign)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0x14, call(c, mod(c, 0x045EC), ld32(c, buf + 0x4), ld32(c, buf + 0x8), buf + 0xC)); // PadRequestActAlign
    ret(c, buf);
}
} // namespace fn_padman_07724_RpcSetActAlign

// ===== 0775C_RpcModeInfo (was 0775C_RpcModeInfo.cpp) =====
// padman 0x775C RpcModeInfo(): RPC: the mode info of port, slot (0x484C); the result goes to buf+0xC. Returns buf.
#include "padman.h"
namespace fn_padman_0775C_RpcModeInfo {
using namespace padman;

IOP_DECOMP(padman, 0x775C, RpcModeInfo)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0xC, call(c, mod(c, 0x0484C), ld32(c, buf + 0x4), ld32(c, buf + 0x8))); // PadModeInfo
    ret(c, buf);
}
} // namespace fn_padman_0775C_RpcModeInfo

// ===== 07794_RpcRequestMode (was 07794_RpcRequestMode.cpp) =====
// padman 0x7794 RpcRequestMode(): RPC: the 0x4768 request for port, slot with buf[3]; the result goes to buf+0x10. Returns buf.
#include "padman.h"
namespace fn_padman_07794_RpcRequestMode {
using namespace padman;

IOP_DECOMP(padman, 0x7794, RpcRequestMode)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0x10, call(c, mod(c, 0x04768), ld32(c, buf + 0x4), ld32(c, buf + 0x8), ld32(c, buf + 0xC))); // PadRequestMode
    ret(c, buf);
}
} // namespace fn_padman_07794_RpcRequestMode

// ===== 077D0_RpcSetButtonInfo (was 077D0_RpcSetButtonInfo.cpp) =====
// padman 0x77D0 RpcSetButtonInfo(): RPC: padSetButtonInfo(port, slot, the 12 bytes at buf+0xC); the result goes to buf+0x1C. Returns buf.
#include "padman.h"
namespace fn_padman_077D0_RpcSetButtonInfo {
using namespace padman;

IOP_DECOMP(padman, 0x77D0, RpcSetButtonInfo)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0x1C, call(c, mod(c, 0x046A0), ld32(c, buf + 0x4), ld32(c, buf + 0x8), buf + 0xC)); // PadRequestButtonInfo
    ret(c, buf);
}
} // namespace fn_padman_077D0_RpcSetButtonInfo

// ===== 07808_RpcPortMax (was 07808_RpcPortMax.cpp) =====
// padman 0x7808 RpcPortMax(): RPC: the number of ports; the result goes to buf+0xC. Returns buf.
#include "padman.h"
namespace fn_padman_07808_RpcPortMax {
using namespace padman;

IOP_DECOMP(padman, 0x7808, RpcPortMax)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0xC, call(c, mod(c, 0x048F0))); // PadPortMax
    ret(c, buf);
}
} // namespace fn_padman_07808_RpcPortMax

// ===== 07834_RpcSlotMax (was 07834_RpcSlotMax.cpp) =====
// padman 0x7834 RpcSlotMax(): RPC: the number of slots of port buf[1]; the result goes to buf+0xC. Returns buf.
#include "padman.h"
namespace fn_padman_07834_RpcSlotMax {
using namespace padman;

IOP_DECOMP(padman, 0x7834, RpcSlotMax)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0xC, call(c, mod(c, 0x048F8), ld32(c, buf + 0x4))); // PadSlotMax
    ret(c, buf);
}
} // namespace fn_padman_07834_RpcSlotMax

// ===== 07868_RpcSetUseSifCmd (was 07868_RpcSetUseSifCmd.cpp) =====
// padman 0x7868 RpcSetUseSifCmd(): RPC: sets the "SIF command after the DMA" switch to buf[1]; the result goes to buf+0x8. Returns buf.
#include "padman.h"
namespace fn_padman_07868_RpcSetUseSifCmd {
using namespace padman;

IOP_DECOMP(padman, 0x7868, RpcSetUseSifCmd)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0x8, call(c, mod(c, 0x04938), ld32(c, buf + 0x4))); // PadSetUseSifCmd
    ret(c, buf);
}
} // namespace fn_padman_07868_RpcSetUseSifCmd

// ===== 0789C_RpcDispatch (was 0789C_RpcDispatch.cpp) =====
// padman 0x789C RpcDispatch(): the RPC server function of 0x80000100: runs the command in buf[0] (1..24, jump table at 0x8230; the
// rest print "... code (%03x)"). Returns buf.
#include "padman.h"
namespace fn_padman_0789C_RpcDispatch {
using namespace padman;

IOP_DECOMP(padman, 0x789C, RpcDispatch)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 1);
    const uint32_t cmd = ld32(c, buf);
    static const uint16_t handlers[24] = {
        0x7574, 0,      0x75EC, 0x762C, 0x766C, 0x76AC, 0x76EC, 0x7724, 0x775C, 0x7794, 0x77D0, 0x7808,
        0x7834, 0x75B0, 0x74E8, 0x74B0, 0,      0x7548, 0xFFFF, 0x7514, 0,      0,      0,      0x7868};
    const uint32_t h = cmd - 1 < 24 ? handlers[cmd - 1] : 0;
    if (h == 0xFFFF) // command 19: nothing
        return ret(c, buf);
    if (h == 0)
    {
        call(c, mod(c, stub::printf), mod(c, 0x08210), ld32(c, buf)); // "invalid function code (%03x)\n"
        return ret(c, buf);
    }
    call(c, mod(c, h), buf);
    ret(c, buf);
}
} // namespace fn_padman_0789C_RpcDispatch

// ===== 07A28_RpcThread (was 07A28_RpcThread.cpp) =====
// padman 0x7A28 RpcThread(): the RPC thread: initialises the SIF when nobody has yet, then serves 0x80000100 (RpcDispatch,
// buffer 0x9DA0) until the server ends.
#include "padman.h"
namespace fn_padman_07A28_RpcThread {
using namespace padman;

IOP_DECOMP(padman, 0x7A28, RpcThread)
{
    const uint32_t f = frame(c, 0x28);
    if (call(c, mod(c, stub::sceSifCheckInit)) == 0)
    {
        call(c, mod(c, stub::printf), mod(c, 0x08290)); // "yet sif hasn't been init\n"
        call(c, mod(c, stub::sceSifInit));
    }
    call(c, mod(c, stub::sceSifInitRpc), 0);
    const uint32_t q = mod(c, 0x09D44); // queue data, then the server data (+0x18) and its buffer (+0x5C)
    call(c, mod(c, stub::sceSifSetRpcQueue), q, call(c, mod(c, stub::GetThreadId)));
    st32(c, f + 0x10, 0);
    st32(c, f + 0x14, 0);
    st32(c, f + 0x18, q);
    call(c, mod(c, stub::sceSifRegisterRpc), q + 0x18, 0x80000100u, mod(c, 0x0789C), q + 0x5C, 0, 0, q);
    call(c, mod(c, stub::sceSifRpcLoop), q);
}
} // namespace fn_padman_07A28_RpcThread

// ===== 07ABC_Rpc2Dispatch (was 07ABC_Rpc2Dispatch.cpp) =====
// padman 0x7ABC Rpc2Dispatch(): the RPC server function of 0x80000101 (the extended service): only prints that it is not
// supported. Returns buf.
#include "padman.h"
namespace fn_padman_07ABC_Rpc2Dispatch {
using namespace padman;

IOP_DECOMP(padman, 0x7ABC, Rpc2Dispatch)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 1);
    call(c, mod(c, stub::printf), mod(c, 0x082AC)); // "Extend Service : this service ..."
    ret(c, buf);
}
} // namespace fn_padman_07ABC_Rpc2Dispatch

// ===== 07AEC_Rpc2Thread (was 07AEC_Rpc2Thread.cpp) =====
// padman 0x7AEC Rpc2Thread(): the second RPC thread: like RpcThread for 0x80000101 (Rpc2Dispatch, buffer 0x9E80).
#include "padman.h"
namespace fn_padman_07AEC_Rpc2Thread {
using namespace padman;

IOP_DECOMP(padman, 0x7AEC, Rpc2Thread)
{
    const uint32_t f = frame(c, 0x28);
    if (call(c, mod(c, stub::sceSifCheckInit)) == 0)
    {
        call(c, mod(c, stub::printf), mod(c, 0x08290)); // "yet sif hasn't been init\n"
        call(c, mod(c, stub::sceSifInit));
    }
    call(c, mod(c, stub::sceSifInitRpc), 0);
    const uint32_t q = mod(c, 0x09E24); // queue data, then the server data (+0x18) and its buffer (+0x5C)
    call(c, mod(c, stub::sceSifSetRpcQueue), q, call(c, mod(c, stub::GetThreadId)));
    st32(c, f + 0x10, 0);
    st32(c, f + 0x14, 0);
    st32(c, f + 0x18, q);
    call(c, mod(c, stub::sceSifRegisterRpc), q + 0x18, 0x80000101u, mod(c, 0x07ABC), q + 0x5C, 0, 0, q);
    call(c, mod(c, stub::sceSifRpcLoop), q);
}
} // namespace fn_padman_07AEC_Rpc2Thread

// ===== 07B80_SifInit (was 07B80_SifInit.cpp) =====
// padman 0x7B80 SifInit(): creates and starts the two RPC threads (priority prio, 0x2E when 0). 1 when both were created.
#include "padman.h"
namespace fn_padman_07B80_SifInit {
using namespace padman;

IOP_DECOMP(padman, 0x7B80, SifInit)
{
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x38); // next to the thread parameters given to CreateThread
    uint32_t prio = arg(c, 0);
    if (prio == 0)
        prio = 0x2E;
    const uint32_t th = f + 0x10; // {attr, option (left as it is), entry, stack size, priority}
    st32(c, th + 0x00, 0x2000000);
    st32(c, th + 0x08, mod(c, fn::RpcThread));
    st32(c, th + 0x10, prio);
    st32(c, th + 0x0C, 0x800);
    uint32_t id = call(c, mod(c, stub::CreateThread), th);
    st32(c, mod(c, g_rpcThreads), id);
    if (id == 0)
        return ret(c, 0);
    call(c, mod(c, stub::StartThread), id, 0);
    st32(c, th + 0x00, 0x2000000);
    st32(c, th + 0x08, mod(c, fn::Rpc2Thread));
    st32(c, th + 0x10, prio);
    st32(c, th + 0x0C, 0x800);
    id = call(c, mod(c, stub::CreateThread), th);
    st32(c, mod(c, g_rpcThreads) + 0xE0, id);
    if (id == 0)
        return ret(c, 0);
    call(c, mod(c, stub::StartThread), id, 0);
    ret(c, 1);
}
} // namespace fn_padman_07B80_SifInit

// ===== 07CB0_Nop (was 07CB0_Nop.cpp) =====
// padman 0x7CB0 Nop(): an empty export (padman entries 1 and 3): returns at once.
#include "padman.h"
namespace fn_padman_07CB0_Nop {
using namespace padman;

IOP_DECOMP(padman, 0x7CB0, Nop)
{
}
} // namespace fn_padman_07CB0_Nop
