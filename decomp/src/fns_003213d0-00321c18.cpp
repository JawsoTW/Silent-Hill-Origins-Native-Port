// Hand-written game functions 0x3213D0 to 0x321C18 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x3213D0 GetOsdConfigParam
//   0x3213E0 GetGsHParam
//   0x3213F0 GetGsVParam
//   0x321400 SetGsHParam
//   0x321410 SetGsVParam
//   0x321420 CreateEventFlag
//   0x321430 DeleteEventFlag
//   0x321440 SetEventFlag
//   0x321450 iSetEventFlag
//   0x321460 ClearEventFlag
//   0x321470 iClearEventFlag
//   0x321480 WaitEventFlag
//   0x321490 PollEventFlag
//   0x3214A0 iPollEventFlag
//   0x3214B0 ReferEventFlagStatus
//   0x3214C0 iReferEventFlagStatus
//   0x3214D0 GetEntryAddress
//   0x3214E0 EnableIntcHandler
//   0x3214F0 iEnableIntcHandler
//   0x321500 DisableIntcHandler
//   0x321510 iDisableIntcHandler
//   0x321520 EnableDmacHandler
//   0x321530 iEnableDmacHandler
//   0x321540 DisableDmacHandler
//   0x321550 iDisableDmacHandler
//   0x321560 KSeg0
//   0x321570 EnableCache
//   0x321580 DisableCache
//   0x321590 GetCop0
//   0x3215A0 FlushCache
//   0x3215B0 CpuConfig
//   0x3215C0 iGetCop0
//   0x3215D0 iFlushCache
//   0x3215E0 iCpuConfig
//   0x3215F0 SifStopDma
//   0x321600 SetCPUTimerHandler
//   0x321610 SetCPUTimer
//   0x321620 SetOsdConfigParam2
//   0x321630 GetOsdConfigParam2
//   0x321640 GsGetIMR
//   0x321650 iGsGetIMR
//   0x321660 GsPutIMR
//   0x321670 iGsPutIMR
//   0x321680 SetPgifHandler
//   0x321690 SetVSyncFlag
//   0x3216A0 SetSyscall
//   0x3216B0 print
//   0x3216C0 SifDmaStat
//   0x3216D0 iSifDmaStat
//   0x3216E0 SifSetDma
//   0x3216F0 iSifSetDma
//   0x321700 SifSetDChain
//   0x321710 iSifSetDChain
//   0x321720 SifSetReg
//   0x321730 SifGetReg
//   0x321740 ExecOSD
//   0x321750 Deci2Call
//   0x321760 PSMode
//   0x321770 MachineType
//   0x321780 GetMemorySize
//   0x321790 InitTLB
//   0x3217A0 ClearGlobal687540
//   0x3217B0 WaitVSyncStart
//   0x321840 WaitVSyncFlagged
//   0x3218E8 OpenFirstTimeStd
//   0x321968 OpenFirstTime
//   0x3219E0 SetErrno5Fail
//   0x321A08 ReturnMinus1_321A08
//   0x321A10 ReturnMinus1_321A10
//   0x321A18 sbrk
//   0x321AC8 Return1_321AC8
//   0x321AD0 ResetStream
//   0x321AE8 WritebackDCacheLines
//   0x321B90 WritebackDCache
//   0x321C18 InvalidateDCacheLines

// ===== 0x3213D0 GetOsdConfigParam (was 003213d0_GetOsdConfigParam.cpp) =====
// 0x3213D0 GetOsdConfigParam: libkernel kernel call stub. Kernel call 0x4B: GetOsdConfigParam(config): reads the console settings.
// addiu v1, zero, 0x4B; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003213d0 {
PS2X_DECOMP(0x3213D0, GetOsdConfigParam, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3213D0u, 0x4B);
}
} // namespace fn_003213d0

// ===== 0x3213E0 GetGsHParam (was 003213e0_GetGsHParam.cpp) =====
// 0x3213E0 GetGsHParam: libkernel kernel call stub. Kernel call 0x4C: GetGsHParam(...): reads the GS horizontal display settings.
// addiu v1, zero, 0x4C; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003213e0 {
PS2X_DECOMP(0x3213E0, GetGsHParam, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3213E0u, 0x4C);
}
} // namespace fn_003213e0

// ===== 0x3213F0 GetGsVParam (was 003213f0_GetGsVParam.cpp) =====
// 0x3213F0 GetGsVParam: libkernel kernel call stub. Kernel call 0x4D: GetGsVParam(...): reads the GS vertical display settings.
// addiu v1, zero, 0x4D; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003213f0 {
PS2X_DECOMP(0x3213F0, GetGsVParam, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3213F0u, 0x4D);
}
} // namespace fn_003213f0

// ===== 0x321400 SetGsHParam (was 00321400_SetGsHParam.cpp) =====
// 0x321400 SetGsHParam: libkernel kernel call stub. Kernel call 0x4E: SetGsHParam(...): sets the GS horizontal display settings.
// addiu v1, zero, 0x4E; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321400 {
PS2X_DECOMP(0x321400, SetGsHParam, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321400u, 0x4E);
}
} // namespace fn_00321400

// ===== 0x321410 SetGsVParam (was 00321410_SetGsVParam.cpp) =====
// 0x321410 SetGsVParam: libkernel kernel call stub. Kernel call 0x4F: SetGsVParam(...): sets the GS vertical display settings.
// addiu v1, zero, 0x4F; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321410 {
PS2X_DECOMP(0x321410, SetGsVParam, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321410u, 0x4F);
}
} // namespace fn_00321410

// ===== 0x321420 CreateEventFlag (was 00321420_CreateEventFlag.cpp) =====
// 0x321420 CreateEventFlag: libkernel kernel call stub. Kernel call 0x50: CreateEventFlag(param): reserved call 80 on the EE (RFU080).
// addiu v1, zero, 0x50; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321420 {
PS2X_DECOMP(0x321420, CreateEventFlag, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321420u, 0x50);
}
} // namespace fn_00321420

// ===== 0x321430 DeleteEventFlag (was 00321430_DeleteEventFlag.cpp) =====
// 0x321430 DeleteEventFlag: libkernel kernel call stub. Kernel call 0x51: DeleteEventFlag(id): reserved call 81 (RFU081).
// addiu v1, zero, 0x51; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321430 {
PS2X_DECOMP(0x321430, DeleteEventFlag, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321430u, 0x51);
}
} // namespace fn_00321430

// ===== 0x321440 SetEventFlag (was 00321440_SetEventFlag.cpp) =====
// 0x321440 SetEventFlag: libkernel kernel call stub. Kernel call 0x52: SetEventFlag(id, bits): reserved call 82 (RFU082).
// addiu v1, zero, 0x52; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321440 {
PS2X_DECOMP(0x321440, SetEventFlag, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321440u, 0x52);
}
} // namespace fn_00321440

// ===== 0x321450 iSetEventFlag (was 00321450_iSetEventFlag.cpp) =====
// 0x321450 iSetEventFlag: libkernel kernel call stub. Kernel call -0x53: iSetEventFlag(id, bits): from an interrupt handler.
// addiu v1, zero, -0x53; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321450 {
PS2X_DECOMP(0x321450, iSetEventFlag, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321450u, -0x53);
}
} // namespace fn_00321450

// ===== 0x321460 ClearEventFlag (was 00321460_ClearEventFlag.cpp) =====
// 0x321460 ClearEventFlag: libkernel kernel call stub. Kernel call 0x54: ClearEventFlag(id, bits): reserved call 84 (RFU084).
// addiu v1, zero, 0x54; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321460 {
PS2X_DECOMP(0x321460, ClearEventFlag, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321460u, 0x54);
}
} // namespace fn_00321460

// ===== 0x321470 iClearEventFlag (was 00321470_iClearEventFlag.cpp) =====
// 0x321470 iClearEventFlag: libkernel kernel call stub. Kernel call -0x55: iClearEventFlag(id, bits): from an interrupt handler.
// addiu v1, zero, -0x55; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321470 {
PS2X_DECOMP(0x321470, iClearEventFlag, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321470u, -0x55);
}
} // namespace fn_00321470

// ===== 0x321480 WaitEventFlag (was 00321480_WaitEventFlag.cpp) =====
// 0x321480 WaitEventFlag: libkernel kernel call stub. Kernel call 0x56: WaitEventFlag(id, bits, mode, result): reserved call 86 (RFU086).
// addiu v1, zero, 0x56; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321480 {
PS2X_DECOMP(0x321480, WaitEventFlag, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321480u, 0x56);
}
} // namespace fn_00321480

// ===== 0x321490 PollEventFlag (was 00321490_PollEventFlag.cpp) =====
// 0x321490 PollEventFlag: libkernel kernel call stub. Kernel call 0x57: PollEventFlag(id, bits, mode, result).
// addiu v1, zero, 0x57; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321490 {
PS2X_DECOMP(0x321490, PollEventFlag, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321490u, 0x57);
}
} // namespace fn_00321490

// ===== 0x3214A0 iPollEventFlag (was 003214a0_iPollEventFlag.cpp) =====
// 0x3214A0 iPollEventFlag: libkernel kernel call stub. Kernel call -0x58: iPollEventFlag(id, bits, mode, result): from an interrupt handler.
// addiu v1, zero, -0x58; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003214a0 {
PS2X_DECOMP(0x3214A0, iPollEventFlag, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3214A0u, -0x58);
}
} // namespace fn_003214a0

// ===== 0x3214B0 ReferEventFlagStatus (was 003214b0_ReferEventFlagStatus.cpp) =====
// 0x3214B0 ReferEventFlagStatus: libkernel kernel call stub. Kernel call 0x59: ReferEventFlagStatus(id, status).
// addiu v1, zero, 0x59; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003214b0 {
PS2X_DECOMP(0x3214B0, ReferEventFlagStatus, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3214B0u, 0x59);
}
} // namespace fn_003214b0

// ===== 0x3214C0 iReferEventFlagStatus (was 003214c0_iReferEventFlagStatus.cpp) =====
// 0x3214C0 iReferEventFlagStatus: libkernel kernel call stub. Kernel call -0x5A: iReferEventFlagStatus(id, status): from an interrupt handler.
// addiu v1, zero, -0x5A; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003214c0 {
PS2X_DECOMP(0x3214C0, iReferEventFlagStatus, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3214C0u, -0x5A);
}
} // namespace fn_003214c0

// ===== 0x3214D0 GetEntryAddress (was 003214d0_GetEntryAddress.cpp) =====
// 0x3214D0 GetEntryAddress: libkernel kernel call stub. Kernel call 0x5B: GetEntryAddress(syscall): the kernel address of a kernel call's handler.
// addiu v1, zero, 0x5B; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003214d0 {
PS2X_DECOMP(0x3214D0, GetEntryAddress, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3214D0u, 0x5B);
}
} // namespace fn_003214d0

// ===== 0x3214E0 EnableIntcHandler (was 003214e0_EnableIntcHandler.cpp) =====
// 0x3214E0 EnableIntcHandler: libkernel kernel call stub. Kernel call 0x5C: EnableIntcHandler(cause, id).
// addiu v1, zero, 0x5C; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003214e0 {
PS2X_DECOMP(0x3214E0, EnableIntcHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3214E0u, 0x5C);
}
} // namespace fn_003214e0

// ===== 0x3214F0 iEnableIntcHandler (was 003214f0_iEnableIntcHandler.cpp) =====
// 0x3214F0 iEnableIntcHandler: libkernel kernel call stub. Kernel call -0x5C: iEnableIntcHandler(cause, id): from an interrupt handler.
// addiu v1, zero, -0x5C; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003214f0 {
PS2X_DECOMP(0x3214F0, iEnableIntcHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3214F0u, -0x5C);
}
} // namespace fn_003214f0

// ===== 0x321500 DisableIntcHandler (was 00321500_DisableIntcHandler.cpp) =====
// 0x321500 DisableIntcHandler: libkernel kernel call stub. Kernel call 0x5D: DisableIntcHandler(cause, id).
// addiu v1, zero, 0x5D; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321500 {
PS2X_DECOMP(0x321500, DisableIntcHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321500u, 0x5D);
}
} // namespace fn_00321500

// ===== 0x321510 iDisableIntcHandler (was 00321510_iDisableIntcHandler.cpp) =====
// 0x321510 iDisableIntcHandler: libkernel kernel call stub. Kernel call -0x5D: iDisableIntcHandler(cause, id): from an interrupt handler.
// addiu v1, zero, -0x5D; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321510 {
PS2X_DECOMP(0x321510, iDisableIntcHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321510u, -0x5D);
}
} // namespace fn_00321510

// ===== 0x321520 EnableDmacHandler (was 00321520_EnableDmacHandler.cpp) =====
// 0x321520 EnableDmacHandler: libkernel kernel call stub. Kernel call 0x5E: EnableDmacHandler(channel, id).
// addiu v1, zero, 0x5E; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321520 {
PS2X_DECOMP(0x321520, EnableDmacHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321520u, 0x5E);
}
} // namespace fn_00321520

// ===== 0x321530 iEnableDmacHandler (was 00321530_iEnableDmacHandler.cpp) =====
// 0x321530 iEnableDmacHandler: libkernel kernel call stub. Kernel call -0x5E: iEnableDmacHandler(channel, id): from an interrupt handler.
// addiu v1, zero, -0x5E; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321530 {
PS2X_DECOMP(0x321530, iEnableDmacHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321530u, -0x5E);
}
} // namespace fn_00321530

// ===== 0x321540 DisableDmacHandler (was 00321540_DisableDmacHandler.cpp) =====
// 0x321540 DisableDmacHandler: libkernel kernel call stub. Kernel call 0x5F: DisableDmacHandler(channel, id).
// addiu v1, zero, 0x5F; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321540 {
PS2X_DECOMP(0x321540, DisableDmacHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321540u, 0x5F);
}
} // namespace fn_00321540

// ===== 0x321550 iDisableDmacHandler (was 00321550_iDisableDmacHandler.cpp) =====
// 0x321550 iDisableDmacHandler: libkernel kernel call stub. Kernel call -0x5F: iDisableDmacHandler(channel, id): from an interrupt handler.
// addiu v1, zero, -0x5F; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321550 {
PS2X_DECOMP(0x321550, iDisableDmacHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321550u, -0x5F);
}
} // namespace fn_00321550

// ===== 0x321560 KSeg0 (was 00321560_KSeg0.cpp) =====
// 0x321560 KSeg0: libkernel kernel call stub. Kernel call 0x60: KSeg0(on): turns the kernel segment 0 cache mode on or off.
// addiu v1, zero, 0x60; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321560 {
PS2X_DECOMP(0x321560, KSeg0, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321560u, 0x60);
}
} // namespace fn_00321560

// ===== 0x321570 EnableCache (was 00321570_EnableCache.cpp) =====
// 0x321570 EnableCache: libkernel kernel call stub. Kernel call 0x61: EnableCache(which).
// addiu v1, zero, 0x61; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321570 {
PS2X_DECOMP(0x321570, EnableCache, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321570u, 0x61);
}
} // namespace fn_00321570

// ===== 0x321580 DisableCache (was 00321580_DisableCache.cpp) =====
// 0x321580 DisableCache: libkernel kernel call stub. Kernel call 0x62: DisableCache(which).
// addiu v1, zero, 0x62; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321580 {
PS2X_DECOMP(0x321580, DisableCache, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321580u, 0x62);
}
} // namespace fn_00321580

// ===== 0x321590 GetCop0 (was 00321590_GetCop0.cpp) =====
// 0x321590 GetCop0: libkernel kernel call stub. Kernel call 0x63: GetCop0(reg): reads a COP0 register.
// addiu v1, zero, 0x63; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321590 {
PS2X_DECOMP(0x321590, GetCop0, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321590u, 0x63);
}
} // namespace fn_00321590

// ===== 0x3215A0 FlushCache (was 003215a0_FlushCache.cpp) =====
// 0x3215A0 FlushCache: libkernel kernel call stub. Kernel call 0x64: FlushCache(which): 0 writes back the data cache, 2 clears the instruction cache.
// addiu v1, zero, 0x64; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003215a0 {
PS2X_DECOMP(0x3215A0, FlushCache, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3215A0u, 0x64);
}
} // namespace fn_003215a0

// ===== 0x3215B0 CpuConfig (was 003215b0_CpuConfig.cpp) =====
// 0x3215B0 CpuConfig: libkernel kernel call stub. Kernel call 0x66: CpuConfig(config): reads or changes the CPU configuration.
// addiu v1, zero, 0x66; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003215b0 {
PS2X_DECOMP(0x3215B0, CpuConfig, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3215B0u, 0x66);
}
} // namespace fn_003215b0

// ===== 0x3215C0 iGetCop0 (was 003215c0_iGetCop0.cpp) =====
// 0x3215C0 iGetCop0: libkernel kernel call stub. Kernel call -0x67: iGetCop0(reg): from an interrupt handler.
// addiu v1, zero, -0x67; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003215c0 {
PS2X_DECOMP(0x3215C0, iGetCop0, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3215C0u, -0x67);
}
} // namespace fn_003215c0

// ===== 0x3215D0 iFlushCache (was 003215d0_iFlushCache.cpp) =====
// 0x3215D0 iFlushCache: libkernel kernel call stub. Kernel call -0x68: iFlushCache(which): from an interrupt handler.
// addiu v1, zero, -0x68; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003215d0 {
PS2X_DECOMP(0x3215D0, iFlushCache, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3215D0u, -0x68);
}
} // namespace fn_003215d0

// ===== 0x3215E0 iCpuConfig (was 003215e0_iCpuConfig.cpp) =====
// 0x3215E0 iCpuConfig: libkernel kernel call stub. Kernel call -0x6A: iCpuConfig(config): from an interrupt handler.
// addiu v1, zero, -0x6A; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003215e0 {
PS2X_DECOMP(0x3215E0, iCpuConfig, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3215E0u, -0x6A);
}
} // namespace fn_003215e0

// ===== 0x3215F0 SifStopDma (was 003215f0_SifStopDma.cpp) =====
// 0x3215F0 SifStopDma: libkernel kernel call stub. Kernel call 0x6B: SifStopDma(): stops the SIF DMA channels.
// addiu v1, zero, 0x6B; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003215f0 {
PS2X_DECOMP(0x3215F0, SifStopDma, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3215F0u, 0x6B);
}
} // namespace fn_003215f0

// ===== 0x321600 SetCPUTimerHandler (was 00321600_SetCPUTimerHandler.cpp) =====
// 0x321600 SetCPUTimerHandler: libkernel kernel call stub. Kernel call 0x6C: SetCPUTimerHandler(handler).
// addiu v1, zero, 0x6C; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321600 {
PS2X_DECOMP(0x321600, SetCPUTimerHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321600u, 0x6C);
}
} // namespace fn_00321600

// ===== 0x321610 SetCPUTimer (was 00321610_SetCPUTimer.cpp) =====
// 0x321610 SetCPUTimer: libkernel kernel call stub. Kernel call 0x6D: SetCPUTimer(compare).
// addiu v1, zero, 0x6D; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321610 {
PS2X_DECOMP(0x321610, SetCPUTimer, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321610u, 0x6D);
}
} // namespace fn_00321610

// ===== 0x321620 SetOsdConfigParam2 (was 00321620_SetOsdConfigParam2.cpp) =====
// 0x321620 SetOsdConfigParam2: libkernel kernel call stub. Kernel call 0x6E: SetOsdConfigParam2(config, size, offset): writes the extended console settings.
// addiu v1, zero, 0x6E; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321620 {
PS2X_DECOMP(0x321620, SetOsdConfigParam2, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321620u, 0x6E);
}
} // namespace fn_00321620

// ===== 0x321630 GetOsdConfigParam2 (was 00321630_GetOsdConfigParam2.cpp) =====
// 0x321630 GetOsdConfigParam2: libkernel kernel call stub. Kernel call 0x6F: GetOsdConfigParam2(config, size, offset): reads the extended console settings.
// addiu v1, zero, 0x6F; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321630 {
PS2X_DECOMP(0x321630, GetOsdConfigParam2, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321630u, 0x6F);
}
} // namespace fn_00321630

// ===== 0x321640 GsGetIMR (was 00321640_GsGetIMR.cpp) =====
// 0x321640 GsGetIMR: libkernel kernel call stub. Kernel call 0x70: GsGetIMR(): the GS interrupt mask.
// addiu v1, zero, 0x70; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321640 {
PS2X_DECOMP(0x321640, GsGetIMR, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321640u, 0x70);
}
} // namespace fn_00321640

// ===== 0x321650 iGsGetIMR (was 00321650_iGsGetIMR.cpp) =====
// 0x321650 iGsGetIMR: libkernel kernel call stub. Kernel call -0x70: iGsGetIMR(): from an interrupt handler.
// addiu v1, zero, -0x70; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321650 {
PS2X_DECOMP(0x321650, iGsGetIMR, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321650u, -0x70);
}
} // namespace fn_00321650

// ===== 0x321660 GsPutIMR (was 00321660_GsPutIMR.cpp) =====
// 0x321660 GsPutIMR: libkernel kernel call stub. Kernel call 0x71: GsPutIMR(mask): sets the GS interrupt mask, returns the old one.
// addiu v1, zero, 0x71; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321660 {
PS2X_DECOMP(0x321660, GsPutIMR, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321660u, 0x71);
}
} // namespace fn_00321660

// ===== 0x321670 iGsPutIMR (was 00321670_iGsPutIMR.cpp) =====
// 0x321670 iGsPutIMR: libkernel kernel call stub. Kernel call -0x71: iGsPutIMR(mask): from an interrupt handler.
// addiu v1, zero, -0x71; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321670 {
PS2X_DECOMP(0x321670, iGsPutIMR, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321670u, -0x71);
}
} // namespace fn_00321670

// ===== 0x321680 SetPgifHandler (was 00321680_SetPgifHandler.cpp) =====
// 0x321680 SetPgifHandler: libkernel kernel call stub. Kernel call 0x72: SetPgifHandler(handler): the PGIF (PS1 mode) handler.
// addiu v1, zero, 0x72; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321680 {
PS2X_DECOMP(0x321680, SetPgifHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321680u, 0x72);
}
} // namespace fn_00321680

// ===== 0x321690 SetVSyncFlag (was 00321690_SetVSyncFlag.cpp) =====
// 0x321690 SetVSyncFlag: libkernel kernel call stub. Kernel call 0x73: SetVSyncFlag(flag, csr): words the kernel sets at each vsync.
// addiu v1, zero, 0x73; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321690 {
PS2X_DECOMP(0x321690, SetVSyncFlag, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321690u, 0x73);
}
} // namespace fn_00321690

// ===== 0x3216A0 SetSyscall (was 003216a0_SetSyscall.cpp) =====
// 0x3216A0 SetSyscall: libkernel kernel call stub. Kernel call 0x74: SetSyscall(number, address): points a kernel call at new code.
// addiu v1, zero, 0x74; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003216a0 {
PS2X_DECOMP(0x3216A0, SetSyscall, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3216A0u, 0x74);
}
} // namespace fn_003216a0

// ===== 0x3216B0 print (was 003216b0_print.cpp) =====
// 0x3216B0 _print: libkernel kernel call stub. Kernel call 0x75: _print(format, ...): kernel debug print.
// addiu v1, zero, 0x75; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003216b0 {
PS2X_DECOMP(0x3216B0, print, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3216B0u, 0x75);
}
} // namespace fn_003216b0

// ===== 0x3216C0 SifDmaStat (was 003216c0_SifDmaStat.cpp) =====
// 0x3216C0 SifDmaStat: libkernel kernel call stub. Kernel call 0x76: SifDmaStat(id): whether a SIF DMA transfer is still going.
// addiu v1, zero, 0x76; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003216c0 {
PS2X_DECOMP(0x3216C0, SifDmaStat, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3216C0u, 0x76);
}
} // namespace fn_003216c0

// ===== 0x3216D0 iSifDmaStat (was 003216d0_iSifDmaStat.cpp) =====
// 0x3216D0 iSifDmaStat: libkernel kernel call stub. Kernel call -0x76: iSifDmaStat(id): from an interrupt handler.
// addiu v1, zero, -0x76; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003216d0 {
PS2X_DECOMP(0x3216D0, iSifDmaStat, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3216D0u, -0x76);
}
} // namespace fn_003216d0

// ===== 0x3216E0 SifSetDma (was 003216e0_SifSetDma.cpp) =====
// 0x3216E0 SifSetDma: libkernel kernel call stub. Kernel call 0x77: SifSetDma(transfers, count): starts SIF DMA transfers, returns an id.
// addiu v1, zero, 0x77; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003216e0 {
PS2X_DECOMP(0x3216E0, SifSetDma, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3216E0u, 0x77);
}
} // namespace fn_003216e0

// ===== 0x3216F0 iSifSetDma (was 003216f0_iSifSetDma.cpp) =====
// 0x3216F0 iSifSetDma: libkernel kernel call stub. Kernel call -0x77: iSifSetDma(transfers, count): from an interrupt handler.
// addiu v1, zero, -0x77; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003216f0 {
PS2X_DECOMP(0x3216F0, iSifSetDma, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3216F0u, -0x77);
}
} // namespace fn_003216f0

// ===== 0x321700 SifSetDChain (was 00321700_SifSetDChain.cpp) =====
// 0x321700 SifSetDChain: libkernel kernel call stub. Kernel call 0x78: SifSetDChain(): sets the SIF0 channel to chain mode.
// addiu v1, zero, 0x78; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321700 {
PS2X_DECOMP(0x321700, SifSetDChain, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321700u, 0x78);
}
} // namespace fn_00321700

// ===== 0x321710 iSifSetDChain (was 00321710_iSifSetDChain.cpp) =====
// 0x321710 iSifSetDChain: libkernel kernel call stub. Kernel call -0x78: iSifSetDChain(): from an interrupt handler.
// addiu v1, zero, -0x78; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321710 {
PS2X_DECOMP(0x321710, iSifSetDChain, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321710u, -0x78);
}
} // namespace fn_00321710

// ===== 0x321720 SifSetReg (was 00321720_SifSetReg.cpp) =====
// 0x321720 SifSetReg: libkernel kernel call stub. Kernel call 0x79: SifSetReg(reg, value): writes a SIF register.
// addiu v1, zero, 0x79; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321720 {
PS2X_DECOMP(0x321720, SifSetReg, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321720u, 0x79);
}
} // namespace fn_00321720

// ===== 0x321730 SifGetReg (was 00321730_SifGetReg.cpp) =====
// 0x321730 SifGetReg: libkernel kernel call stub. Kernel call 0x7A: SifGetReg(reg): reads a SIF register.
// addiu v1, zero, 0x7A; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321730 {
PS2X_DECOMP(0x321730, SifGetReg, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321730u, 0x7A);
}
} // namespace fn_00321730

// ===== 0x321740 ExecOSD (was 00321740_ExecOSD.cpp) =====
// 0x321740 ExecOSD: libkernel kernel call stub. Kernel call 0x7B: ExecOSD(argc, argv): goes back to the console's browser.
// addiu v1, zero, 0x7B; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321740 {
PS2X_DECOMP(0x321740, ExecOSD, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321740u, 0x7B);
}
} // namespace fn_00321740

// ===== 0x321750 Deci2Call (was 00321750_Deci2Call.cpp) =====
// 0x321750 Deci2Call: libkernel kernel call stub. Kernel call 0x7C: Deci2Call(call, param): debug (DECI2) service.
// addiu v1, zero, 0x7C; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321750 {
PS2X_DECOMP(0x321750, Deci2Call, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321750u, 0x7C);
}
} // namespace fn_00321750

// ===== 0x321760 PSMode (was 00321760_PSMode.cpp) =====
// 0x321760 PSMode: libkernel kernel call stub. Kernel call 0x7D: PSMode(): switches to the PSX (DESR) mode.
// addiu v1, zero, 0x7D; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321760 {
PS2X_DECOMP(0x321760, PSMode, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321760u, 0x7D);
}
} // namespace fn_00321760

// ===== 0x321770 MachineType (was 00321770_MachineType.cpp) =====
// 0x321770 MachineType: libkernel kernel call stub. Kernel call 0x7E: MachineType(): the console type.
// addiu v1, zero, 0x7E; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321770 {
PS2X_DECOMP(0x321770, MachineType, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321770u, 0x7E);
}
} // namespace fn_00321770

// ===== 0x321780 GetMemorySize (was 00321780_GetMemorySize.cpp) =====
// 0x321780 GetMemorySize: libkernel kernel call stub. Kernel call 0x7F: GetMemorySize(): the EE RAM size.
// addiu v1, zero, 0x7F; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321780 {
PS2X_DECOMP(0x321780, GetMemorySize, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321780u, 0x7F);
}
} // namespace fn_00321780

// ===== 0x321790 InitTLB (was 00321790_InitTLB.cpp) =====
// 0x321790 InitTLB: libkernel kernel call stub. Kernel call 0x82: InitTLB(): sets up the TLB.
// addiu v1, zero, 0x82; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321790 {
PS2X_DECOMP(0x321790, InitTLB, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321790u, 0x82);
}
} // namespace fn_00321790

// ===== 0x3217A0 ClearGlobal687540 (was 003217a0_ClearGlobal687540.cpp) =====
// 0x3217A0 ClearGlobal687540(): the word at 0x687540 = 0 (v0 keeps the upper half of that address).
#include "ps2x_decomp.h"
namespace fn_003217a0 {
PS2X_DECOMP(0x3217A0, ClearGlobal687540, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x687540u, 0);
    ret(ctx, 0x680000u);
}
} // namespace fn_003217a0

// ===== 0x3217B0 WaitVSyncStart (was 003217b0_WaitVSyncStart.cpp) =====
// 0x3217B0 WaitVSyncStart (): clears the INTC VBLANK-start flag (INTC_STAT 0x1000F000 bit 2) with interrupts off, waits for it to
// be set again, then clears it again (interrupts back on each time when they were; the last through a tail jump)
#include "decomp_d.h"
namespace fn_003217b0 {
PS2X_DECOMP(0x3217B0, WaitVSyncStart, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    {
        const Frame frame(ctx, 0x10);
        jal(rdram, ctx, runtime, 0x326E90u);
        setReg(ctx, 4, 4);
        g.st32(0x1000F000u, 4); // sync
        if (reg64(ctx, 2) != 0)
            jal(rdram, ctx, runtime, 0x326EE0u);
        while ((g.ld32(0x1000F000u) & 4) == 0)
        {
            pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
        }
        jal(rdram, ctx, runtime, 0x326E90u);
        g.st32(0x1000F000u, 4); // sync
        setReg(ctx, 3, 0x1000F000u);
        setReg(ctx, 4, 4);
    }
    if (reg64(ctx, 2) != 0)
    {
        tailJump(ctx, 0x326EE0u);
        return;
    }
    retVoid(ctx);
}
} // namespace fn_003217b0

// ===== 0x321840 WaitVSyncFlagged (was 00321840_WaitVSyncFlagged.cpp) =====
// 0x321840 WaitVSyncFlagged (): SetVSyncFlag(&flag, &data) (0x321690, syscall 0x73) on a stack flag set to 0, clears INTC
// VBLANK start (0x1000F000 bit 2) with interrupts off, waits for that bit or the flag, clears it again; returns the
// 64-bit data the kernel left
#include "decomp_d.h"
namespace fn_00321840 {
PS2X_DECOMP(0x321840, WaitVSyncFlagged, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t flag = frame.at(0), data = frame.at(0) | 8;
    g.st32(flag, 0);
    jal(rdram, ctx, runtime, 0x321690u, {flag, data});
    jal(rdram, ctx, runtime, 0x326E90u);
    setReg(ctx, 4, 4);
    g.st32(0x1000F000u, 4); // sync
    if (reg64(ctx, 2) != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    while ((g.ld32(0x1000F000u) & 4) == 0 && g.ld32(flag) == 0)
    {
        pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
    }
    jal(rdram, ctx, runtime, 0x326E90u);
    setReg(ctx, 3, 4);
    setReg(ctx, 1, 0x10010000u);
    g.st32(0x1000F000u, 4); // sync
    if (reg64(ctx, 2) != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    setReg64(ctx, 2, g.ld64(data));
    retVoid(ctx);
}
} // namespace fn_00321840

// ===== 0x3218E8 OpenFirstTimeStd (was 003218e8_OpenFirstTimeStd.cpp) =====
// 0x3218E8 OpenFirstTimeStd (fd, a, b): -1 unless fd is 1 or 2; the first time, 0x322850(a) must work (else -1) and the done flag at
// 0x687540 is set; then returns 0x322608(a, b)
#include "decomp_d.h"
namespace fn_003218e8 {
PS2X_DECOMP(0x3218E8, OpenFirstTimeStd, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 1), b = arg(ctx, 2);
    if (!(arg(ctx, 0) - 1u < 2u))
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if (g.ld32(0x687540u) == 0)
    {
        jal(rdram, ctx, runtime, 0x322850u, {a});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        g.st32(0x687540u, 1);
    }
    jal(rdram, ctx, runtime, 0x322608u, {a, b});
    retVoid(ctx);
}
} // namespace fn_003218e8

// ===== 0x321968 OpenFirstTime (was 00321968_OpenFirstTime.cpp) =====
// 0x321968 OpenFirstTime (fd, a, b): -1 unless fd is 0; the first time, 0x322850(a) must work (else -1) and the done flag at 0x687540 is
// set; then returns 0x322780(a, b)
#include "decomp_d.h"
namespace fn_00321968 {
PS2X_DECOMP(0x321968, OpenFirstTime, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 1), b = arg(ctx, 2);
    if (reg64(ctx, 4) != 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if (g.ld32(0x687540u) == 0)
    {
        jal(rdram, ctx, runtime, 0x322850u, {a});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        g.st32(0x687540u, 1);
    }
    jal(rdram, ctx, runtime, 0x322780u, {a, b});
    retVoid(ctx);
}
} // namespace fn_00321968

// ===== 0x3219E0 SetErrno5Fail (was 003219e0_SetErrno5Fail.cpp) =====
// 0x3219E0 SetErrno5Fail (): sets errno (through __getreent, 0x312268) to 5 (EIO) and returns -1
#include "decomp_d.h"
namespace fn_003219e0 {
PS2X_DECOMP(0x3219E0, SetErrno5Fail, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t reent = jal(rdram, ctx, runtime, 0x312268u);
    g.st32(reent, 5);
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_003219e0

// ===== 0x321A08 ReturnMinus1_321A08 (was 00321a08_ReturnMinus1_321A08.cpp) =====
// 0x321A08 ReturnMinus1_321A08(): returns -1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00321a08 {
PS2X_DECOMP(0x321A08, ReturnMinus1_321A08, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_00321a08

// ===== 0x321A10 ReturnMinus1_321A10 (was 00321a10_ReturnMinus1_321A10.cpp) =====
// 0x321A10 ReturnMinus1_321A10(): returns -1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00321a10 {
PS2X_DECOMP(0x321A10, ReturnMinus1_321A10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_00321a10

// ===== 0x321A18 sbrk (was 00321a18_sbrk.cpp) =====
// 0x321A18 sbrk (increment): with interrupts off, moves the heap end (0x687544) on by increment unless that passes the
// limit (0x321300, EndOfHeap): then errno (0x312268) = ENOMEM (12) and -1; returns the old end; interrupts back on
// (ei) when they were
#include "decomp_d.h"
namespace fn_00321a18 {
PS2X_DECOMP(0x321A18, sbrk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t increment = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const bool wasOn = (ctx->cop0_status & 0x10000u) != 0;
    if (wasOn)
        do
            ctx->cop0_status &= ~0x10000u; // di; sync.p
        while ((ctx->cop0_status & 0x10000u) != 0);
    const uint32_t newEnd = g.ld32(0x687544u) + increment;
    const uint32_t limit = jal(rdram, ctx, runtime, 0x321300u);
    const uint32_t oldEnd = g.ld32(0x687544u);
    if (limit < newEnd)
    {
        g.st32(jal(rdram, ctx, runtime, 0x312268u), 12);
        setReg(ctx, 3, 12);
        if (wasOn)
            ctx->cop0_status |= 0x10000u; // ei
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    g.st32(0x687544u, newEnd);
    if (wasOn)
        ctx->cop0_status |= 0x10000u; // ei
    ret(ctx, oldEnd);
}
} // namespace fn_00321a18

// ===== 0x321AC8 Return1_321AC8 (was 00321ac8_Return1_321AC8.cpp) =====
// 0x321AC8 Return1_321AC8(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00321ac8 {
PS2X_DECOMP(0x321AC8, Return1_321AC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_00321ac8

// ===== 0x321AD0 ResetStream (was 00321ad0_ResetStream.cpp) =====
// 0x321AD0 ResetStream(obj): p+0x48 (64-bit) = 0, p+4 = 0x2000; returns 0.
#include "ps2x_decomp.h"
namespace fn_00321ad0 {
PS2X_DECOMP(0x321AD0, ResetStream, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    g.st64(obj + 0x48, 0ull);
    g.st32(obj + 4, 0x2000u);
    ret(ctx, 0);
}
} // namespace fn_00321ad0

// ===== 0x321AE8 WritebackDCacheLines (was 00321ae8_WritebackDCacheLines.cpp) =====
// 0x321AE8 WritebackDCacheLines (start, end): every D-cache line (64 lines x 2 ways): its tag (cache 0x10 DXLTG, then TagLo & ~0xFFF plus
// the line offset) inside [start, end] gets write back and invalidate (cache 0x14, DHWBIN); returns 0
#include "decomp_d.h"
namespace fn_00321ae8 {
PS2X_DECOMP(0x321AE8, WritebackDCacheLines, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    // PS2RECOMP-QUIRK: PS2Recomp ignores the cache instructions (no data-cache model), so this only reads TagLo as the
    // game does and changes nothing; on the PS2 it writes back / invalidates the D-cache lines of the range.
    const uint32_t start = arg(ctx, 0), end = arg(ctx, 1);
    uint32_t below = 0, above = 0;
    for (uint32_t line = 0; line < 0x1000; line += 0x40)
        for (uint32_t way = 0; way < 2; ++way)
        {
            const uint32_t tag = (ctx->cop0_taglo & 0xFFFFF000u) + line; // cache 0x10 (line + way): TagLo
            above = end < tag;
            below = tag < start;
            // when !below && !above: the cache operation on (line + way)
        }
    setReg(ctx, 4, start);
    setReg(ctx, 6, 0x1000);
    setReg(ctx, 7, 0xFFFFF000u);
    setReg(ctx, 3, above);
    (void)below;
    ret(ctx, 0);
}
} // namespace fn_00321ae8

// ===== 0x321B90 WritebackDCache (was 00321b90_WritebackDCache.cpp) =====
// 0x321B90 WritebackDCache (start, end): 0x321AE8 on the 64-byte aligned range with interrupts off (0x326E90; back on through a
// tail jump to 0x326EE0 when they were on)
#include "decomp_d.h"
namespace fn_00321b90 {
PS2X_DECOMP(0x321B90, WritebackDCache, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t start = reg64(ctx, 4), end = reg64(ctx, 5); // kept whole in s2 / s1
    bool wasOn;
    {
        const Frame frame(ctx, 0x40);
        wasOn = (ctx->cop0_status & 0x10000u) != 0;
        if (wasOn)
            jal(rdram, ctx, runtime, 0x326E90u);
        setReg64(ctx, 5, end & ~0x3Full);
        setReg64(ctx, 4, start & ~0x3Full);
        jal(rdram, ctx, runtime, 0x321AE8u);
    }
    if (wasOn)
    {
        tailJump(ctx, 0x326EE0u);
        return;
    }
    retVoid(ctx);
}
} // namespace fn_00321b90

// ===== 0x321C18 InvalidateDCacheLines (was 00321c18_InvalidateDCacheLines.cpp) =====
// 0x321C18 InvalidateDCacheLines (start, end): every D-cache line (64 lines x 2 ways): its tag (cache 0x10 DXLTG, then TagLo & ~0xFFF plus
// the line offset) inside [start, end] gets invalidate (cache 0x16, DHIN); returns 0
#include "decomp_d.h"
namespace fn_00321c18 {
PS2X_DECOMP(0x321C18, InvalidateDCacheLines, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    // PS2RECOMP-QUIRK: PS2Recomp ignores the cache instructions (no data-cache model), so this only reads TagLo as the
    // game does and changes nothing; on the PS2 it writes back / invalidates the D-cache lines of the range.
    const uint32_t start = arg(ctx, 0), end = arg(ctx, 1);
    uint32_t below = 0, above = 0;
    for (uint32_t line = 0; line < 0x1000; line += 0x40)
        for (uint32_t way = 0; way < 2; ++way)
        {
            const uint32_t tag = (ctx->cop0_taglo & 0xFFFFF000u) + line; // cache 0x10 (line + way): TagLo
            above = end < tag;
            below = tag < start;
            // when !below && !above: the cache operation on (line + way)
        }
    setReg(ctx, 4, start);
    setReg(ctx, 6, 0x1000);
    setReg(ctx, 7, 0xFFFFF000u);
    setReg(ctx, 3, above);
    (void)below;
    ret(ctx, 0);
}
} // namespace fn_00321c18
