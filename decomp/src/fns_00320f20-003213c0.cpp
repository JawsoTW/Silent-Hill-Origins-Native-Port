// Hand-written game functions 0x320F20 to 0x3213C0 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x320F20 SetGsCrt
//   0x320F30 RFU003_320F30
//   0x320F40 Exit
//   0x320F50 RFU005_320F50
//   0x320F60 LoadExecPS2
//   0x320F70 ExecPS2
//   0x320F80 RFU008_320F80
//   0x320F90 RFU009_320F90
//   0x320FA0 AddSbusIntcHandler
//   0x320FB0 RemoveSbusIntcHandler
//   0x320FC0 Interrupt2Iop
//   0x320FD0 SetVTLBRefillHandler
//   0x320FE0 SetVCommonHandler
//   0x320FF0 SetVInterruptHandler
//   0x321000 AddIntcHandler
//   0x321010 AddIntcHandler2
//   0x321020 RemoveIntcHandler
//   0x321030 AddDmacHandler
//   0x321040 AddDmacHandler2
//   0x321050 RemoveDmacHandler
//   0x321060 EnableIntc
//   0x321070 DisableIntc
//   0x321080 EnableDmac
//   0x321090 DisableDmac
//   0x3210A0 SetAlarm
//   0x3210B0 ReleaseAlarm
//   0x3210C0 iEnableIntc
//   0x3210D0 iDisableIntc
//   0x3210E0 iEnableDmac
//   0x3210F0 iDisableDmac
//   0x321100 iSetAlarm
//   0x321110 iReleaseAlarm
//   0x321120 CreateThread
//   0x321130 DeleteThread
//   0x321140 StartThread
//   0x321150 ExitThread
//   0x321160 ExitDeleteThread
//   0x321170 TerminateThread
//   0x321180 iTerminateThread
//   0x321190 DisableDispatchThread
//   0x3211A0 EnableDispatchThread
//   0x3211B0 ChangeThreadPriority
//   0x3211C0 iChangeThreadPriority
//   0x3211D0 RotateThreadReadyQueue
//   0x3211E0 iRotateThreadReadyQueue
//   0x3211F0 ReleaseWaitThread
//   0x321200 iReleaseWaitThread
//   0x321210 GetThreadId
//   0x321220 ReferThreadStatus
//   0x321230 iReferThreadStatus
//   0x321240 SleepThread
//   0x321250 WakeupThread
//   0x321260 iWakeupThread
//   0x321270 CancelWakeupThread
//   0x321280 iCancelWakeupThread
//   0x321290 SuspendThread
//   0x3212A0 iSuspendThread
//   0x3212B0 ResumeThread
//   0x3212C0 iResumeThread
//   0x3212D0 RFU059_3212D0
//   0x3212E0 SetupThread
//   0x3212F0 SetupHeap
//   0x321300 EndOfHeap
//   0x321310 RFU063_321310
//   0x321320 CreateSema
//   0x321330 DeleteSema
//   0x321340 SignalSema
//   0x321350 iSignalSema
//   0x321360 WaitSema
//   0x321370 PollSema
//   0x321380 iPollSema
//   0x321390 ReferSemaStatus
//   0x3213A0 iReferSemaStatus
//   0x3213B0 RFU073_3213B0
//   0x3213C0 SetOsdConfigParam

// ===== 0x320F20 SetGsCrt (was 00320f20_SetGsCrt.cpp) =====
// 0x320F20 SetGsCrt: libkernel kernel call stub. Kernel call 0x2: SetGsCrt(interlace, mode, field): sets the GS video mode.
// addiu v1, zero, 0x2; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00320f20 {
PS2X_DECOMP(0x320F20, SetGsCrt, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x320F20u, 0x2);
}
} // namespace fn_00320f20

// ===== 0x320F30 RFU003_320F30 (was 00320f30_RFU003_320F30.cpp) =====
// 0x320F30 RFU003: libkernel kernel call stub. Kernel call 0x3: reserved kernel call 3.
// addiu v1, zero, 0x3; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00320f30 {
PS2X_DECOMP(0x320F30, RFU003_320F30, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x320F30u, 0x3);
}
} // namespace fn_00320f30

// ===== 0x320F40 Exit (was 00320f40_Exit.cpp) =====
// 0x320F40 Exit: libkernel kernel call stub. Kernel call 0x4: Exit(status): ends the program and goes back to the browser.
// addiu v1, zero, 0x4; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00320f40 {
PS2X_DECOMP(0x320F40, Exit, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x320F40u, 0x4);
}
} // namespace fn_00320f40

// ===== 0x320F50 RFU005_320F50 (was 00320f50_RFU005_320F50.cpp) =====
// 0x320F50 RFU005: libkernel kernel call stub. Kernel call 0x5: reserved kernel call 5.
// addiu v1, zero, 0x5; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00320f50 {
PS2X_DECOMP(0x320F50, RFU005_320F50, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x320F50u, 0x5);
}
} // namespace fn_00320f50

// ===== 0x320F60 LoadExecPS2 (was 00320f60_LoadExecPS2.cpp) =====
// 0x320F60 LoadExecPS2: libkernel kernel call stub. Kernel call 0x6: LoadExecPS2(filename, argc, argv): loads and runs another ELF.
// addiu v1, zero, 0x6; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00320f60 {
PS2X_DECOMP(0x320F60, LoadExecPS2, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x320F60u, 0x6);
}
} // namespace fn_00320f60

// ===== 0x320F70 ExecPS2 (was 00320f70_ExecPS2.cpp) =====
// 0x320F70 ExecPS2: libkernel kernel call stub. Kernel call 0x7: ExecPS2(entry, gp, argc, argv): runs code already in memory.
// addiu v1, zero, 0x7; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00320f70 {
PS2X_DECOMP(0x320F70, ExecPS2, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x320F70u, 0x7);
}
} // namespace fn_00320f70

// ===== 0x320F80 RFU008_320F80 (was 00320f80_RFU008_320F80.cpp) =====
// 0x320F80 RFU008: libkernel kernel call stub. Kernel call 0x8: reserved kernel call 8.
// addiu v1, zero, 0x8; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00320f80 {
PS2X_DECOMP(0x320F80, RFU008_320F80, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x320F80u, 0x8);
}
} // namespace fn_00320f80

// ===== 0x320F90 RFU009_320F90 (was 00320f90_RFU009_320F90.cpp) =====
// 0x320F90 RFU009: libkernel kernel call stub. Kernel call 0x9: reserved kernel call 9.
// addiu v1, zero, 0x9; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00320f90 {
PS2X_DECOMP(0x320F90, RFU009_320F90, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x320F90u, 0x9);
}
} // namespace fn_00320f90

// ===== 0x320FA0 AddSbusIntcHandler (was 00320fa0_AddSbusIntcHandler.cpp) =====
// 0x320FA0 AddSbusIntcHandler: libkernel kernel call stub. Kernel call 0xA: AddSbusIntcHandler(cause, handler): handler for an SBUS (IOP) interrupt.
// addiu v1, zero, 0xA; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00320fa0 {
PS2X_DECOMP(0x320FA0, AddSbusIntcHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x320FA0u, 0xA);
}
} // namespace fn_00320fa0

// ===== 0x320FB0 RemoveSbusIntcHandler (was 00320fb0_RemoveSbusIntcHandler.cpp) =====
// 0x320FB0 RemoveSbusIntcHandler: libkernel kernel call stub. Kernel call 0xB: RemoveSbusIntcHandler(cause).
// addiu v1, zero, 0xB; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00320fb0 {
PS2X_DECOMP(0x320FB0, RemoveSbusIntcHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x320FB0u, 0xB);
}
} // namespace fn_00320fb0

// ===== 0x320FC0 Interrupt2Iop (was 00320fc0_Interrupt2Iop.cpp) =====
// 0x320FC0 Interrupt2Iop: libkernel kernel call stub. Kernel call 0xC: Interrupt2Iop(cause): raises an SBUS interrupt on the IOP.
// addiu v1, zero, 0xC; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00320fc0 {
PS2X_DECOMP(0x320FC0, Interrupt2Iop, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x320FC0u, 0xC);
}
} // namespace fn_00320fc0

// ===== 0x320FD0 SetVTLBRefillHandler (was 00320fd0_SetVTLBRefillHandler.cpp) =====
// 0x320FD0 SetVTLBRefillHandler: libkernel kernel call stub. Kernel call 0xD: SetVTLBRefillHandler(cause, handler): TLB refill exception handler.
// addiu v1, zero, 0xD; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00320fd0 {
PS2X_DECOMP(0x320FD0, SetVTLBRefillHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x320FD0u, 0xD);
}
} // namespace fn_00320fd0

// ===== 0x320FE0 SetVCommonHandler (was 00320fe0_SetVCommonHandler.cpp) =====
// 0x320FE0 SetVCommonHandler: libkernel kernel call stub. Kernel call 0xE: SetVCommonHandler(cause, handler): common exception handler.
// addiu v1, zero, 0xE; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00320fe0 {
PS2X_DECOMP(0x320FE0, SetVCommonHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x320FE0u, 0xE);
}
} // namespace fn_00320fe0

// ===== 0x320FF0 SetVInterruptHandler (was 00320ff0_SetVInterruptHandler.cpp) =====
// 0x320FF0 SetVInterruptHandler: libkernel kernel call stub. Kernel call 0xF: SetVInterruptHandler(cause, handler): interrupt exception handler.
// addiu v1, zero, 0xF; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00320ff0 {
PS2X_DECOMP(0x320FF0, SetVInterruptHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x320FF0u, 0xF);
}
} // namespace fn_00320ff0

// ===== 0x321000 AddIntcHandler (was 00321000_AddIntcHandler.cpp) =====
// 0x321000 AddIntcHandler: libkernel kernel call stub. Kernel call 0x10: AddIntcHandler(cause, handler, next): adds an INTC interrupt handler, returns its id.
// addiu v1, zero, 0x10; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321000 {
PS2X_DECOMP(0x321000, AddIntcHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321000u, 0x10);
}
} // namespace fn_00321000

// ===== 0x321010 AddIntcHandler2 (was 00321010_AddIntcHandler2.cpp) =====
// 0x321010 AddIntcHandler2: libkernel kernel call stub. Kernel call 0x10: AddIntcHandler2(cause, handler, next, arg): the same call with a handler argument.
// addiu v1, zero, 0x10; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321010 {
PS2X_DECOMP(0x321010, AddIntcHandler2, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321010u, 0x10);
}
} // namespace fn_00321010

// ===== 0x321020 RemoveIntcHandler (was 00321020_RemoveIntcHandler.cpp) =====
// 0x321020 RemoveIntcHandler: libkernel kernel call stub. Kernel call 0x11: RemoveIntcHandler(cause, id).
// addiu v1, zero, 0x11; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321020 {
PS2X_DECOMP(0x321020, RemoveIntcHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321020u, 0x11);
}
} // namespace fn_00321020

// ===== 0x321030 AddDmacHandler (was 00321030_AddDmacHandler.cpp) =====
// 0x321030 AddDmacHandler: libkernel kernel call stub. Kernel call 0x12: AddDmacHandler(channel, handler, next): adds a DMAC interrupt handler, returns its id.
// addiu v1, zero, 0x12; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321030 {
PS2X_DECOMP(0x321030, AddDmacHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321030u, 0x12);
}
} // namespace fn_00321030

// ===== 0x321040 AddDmacHandler2 (was 00321040_AddDmacHandler2.cpp) =====
// 0x321040 AddDmacHandler2: libkernel kernel call stub. Kernel call 0x12: AddDmacHandler2(channel, handler, next, arg): the same call with a handler argument.
// addiu v1, zero, 0x12; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321040 {
PS2X_DECOMP(0x321040, AddDmacHandler2, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321040u, 0x12);
}
} // namespace fn_00321040

// ===== 0x321050 RemoveDmacHandler (was 00321050_RemoveDmacHandler.cpp) =====
// 0x321050 RemoveDmacHandler: libkernel kernel call stub. Kernel call 0x13: RemoveDmacHandler(channel, id).
// addiu v1, zero, 0x13; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321050 {
PS2X_DECOMP(0x321050, RemoveDmacHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321050u, 0x13);
}
} // namespace fn_00321050

// ===== 0x321060 EnableIntc (was 00321060_EnableIntc.cpp) =====
// 0x321060 _EnableIntc: libkernel kernel call stub. Kernel call 0x14: _EnableIntc(cause): unmasks an INTC interrupt.
// addiu v1, zero, 0x14; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321060 {
PS2X_DECOMP(0x321060, EnableIntc, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321060u, 0x14);
}
} // namespace fn_00321060

// ===== 0x321070 DisableIntc (was 00321070_DisableIntc.cpp) =====
// 0x321070 _DisableIntc: libkernel kernel call stub. Kernel call 0x15: _DisableIntc(cause): masks an INTC interrupt.
// addiu v1, zero, 0x15; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321070 {
PS2X_DECOMP(0x321070, DisableIntc, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321070u, 0x15);
}
} // namespace fn_00321070

// ===== 0x321080 EnableDmac (was 00321080_EnableDmac.cpp) =====
// 0x321080 _EnableDmac: libkernel kernel call stub. Kernel call 0x16: _EnableDmac(channel): unmasks a DMAC channel interrupt.
// addiu v1, zero, 0x16; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321080 {
PS2X_DECOMP(0x321080, EnableDmac, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321080u, 0x16);
}
} // namespace fn_00321080

// ===== 0x321090 DisableDmac (was 00321090_DisableDmac.cpp) =====
// 0x321090 _DisableDmac: libkernel kernel call stub. Kernel call 0x17: _DisableDmac(channel): masks a DMAC channel interrupt.
// addiu v1, zero, 0x17; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321090 {
PS2X_DECOMP(0x321090, DisableDmac, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321090u, 0x17);
}
} // namespace fn_00321090

// ===== 0x3210A0 SetAlarm (was 003210a0_SetAlarm.cpp) =====
// 0x3210A0 SetAlarm: libkernel kernel call stub. Kernel call 0xFC: SetAlarm(time, handler, arg): starts an alarm, returns its id (libkernel's number 0xFC, in the slot of call 0x18).
// addiu v1, zero, 0xFC; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003210a0 {
PS2X_DECOMP(0x3210A0, SetAlarm, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3210A0u, 0xFC);
}
} // namespace fn_003210a0

// ===== 0x3210B0 ReleaseAlarm (was 003210b0_ReleaseAlarm.cpp) =====
// 0x3210B0 ReleaseAlarm: libkernel kernel call stub. Kernel call 0xFD: ReleaseAlarm(id): stops an alarm (libkernel's number 0xFD, in the slot of call 0x19).
// addiu v1, zero, 0xFD; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003210b0 {
PS2X_DECOMP(0x3210B0, ReleaseAlarm, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3210B0u, 0xFD);
}
} // namespace fn_003210b0

// ===== 0x3210C0 iEnableIntc (was 003210c0_iEnableIntc.cpp) =====
// 0x3210C0 _iEnableIntc: libkernel kernel call stub. Kernel call -0x1A: _iEnableIntc(cause): _EnableIntc from an interrupt handler.
// addiu v1, zero, -0x1A; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003210c0 {
PS2X_DECOMP(0x3210C0, iEnableIntc, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3210C0u, -0x1A);
}
} // namespace fn_003210c0

// ===== 0x3210D0 iDisableIntc (was 003210d0_iDisableIntc.cpp) =====
// 0x3210D0 _iDisableIntc: libkernel kernel call stub. Kernel call -0x1B: _iDisableIntc(cause): _DisableIntc from an interrupt handler.
// addiu v1, zero, -0x1B; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003210d0 {
PS2X_DECOMP(0x3210D0, iDisableIntc, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3210D0u, -0x1B);
}
} // namespace fn_003210d0

// ===== 0x3210E0 iEnableDmac (was 003210e0_iEnableDmac.cpp) =====
// 0x3210E0 _iEnableDmac: libkernel kernel call stub. Kernel call -0x1C: _iEnableDmac(channel): _EnableDmac from an interrupt handler.
// addiu v1, zero, -0x1C; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003210e0 {
PS2X_DECOMP(0x3210E0, iEnableDmac, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3210E0u, -0x1C);
}
} // namespace fn_003210e0

// ===== 0x3210F0 iDisableDmac (was 003210f0_iDisableDmac.cpp) =====
// 0x3210F0 _iDisableDmac: libkernel kernel call stub. Kernel call -0x1D: _iDisableDmac(channel): _DisableDmac from an interrupt handler.
// addiu v1, zero, -0x1D; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003210f0 {
PS2X_DECOMP(0x3210F0, iDisableDmac, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3210F0u, -0x1D);
}
} // namespace fn_003210f0

// ===== 0x321100 iSetAlarm (was 00321100_iSetAlarm.cpp) =====
// 0x321100 iSetAlarm: libkernel kernel call stub. Kernel call -0xFE: iSetAlarm(time, handler, arg): SetAlarm from an interrupt handler (libkernel's number -0xFE, in the slot of call -0x1E).
// addiu v1, zero, -0xFE; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321100 {
PS2X_DECOMP(0x321100, iSetAlarm, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321100u, -0xFE);
}
} // namespace fn_00321100

// ===== 0x321110 iReleaseAlarm (was 00321110_iReleaseAlarm.cpp) =====
// 0x321110 iReleaseAlarm: libkernel kernel call stub. Kernel call -0xFF: iReleaseAlarm(id): ReleaseAlarm from an interrupt handler (libkernel's number -0xFF, in the slot of call -0x1F).
// addiu v1, zero, -0xFF; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321110 {
PS2X_DECOMP(0x321110, iReleaseAlarm, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321110u, -0xFF);
}
} // namespace fn_00321110

// ===== 0x321120 CreateThread (was 00321120_CreateThread.cpp) =====
// 0x321120 CreateThread: libkernel kernel call stub. Kernel call 0x20: CreateThread(param): makes a thread from the ThreadParam at a0, returns its id.
// addiu v1, zero, 0x20; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321120 {
PS2X_DECOMP(0x321120, CreateThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321120u, 0x20);
}
} // namespace fn_00321120

// ===== 0x321130 DeleteThread (was 00321130_DeleteThread.cpp) =====
// 0x321130 DeleteThread: libkernel kernel call stub. Kernel call 0x21: DeleteThread(id).
// addiu v1, zero, 0x21; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321130 {
PS2X_DECOMP(0x321130, DeleteThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321130u, 0x21);
}
} // namespace fn_00321130

// ===== 0x321140 StartThread (was 00321140_StartThread.cpp) =====
// 0x321140 StartThread: libkernel kernel call stub. Kernel call 0x22: StartThread(id, arg).
// addiu v1, zero, 0x22; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321140 {
PS2X_DECOMP(0x321140, StartThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321140u, 0x22);
}
} // namespace fn_00321140

// ===== 0x321150 ExitThread (was 00321150_ExitThread.cpp) =====
// 0x321150 ExitThread: libkernel kernel call stub. Kernel call 0x23: ExitThread(): ends the calling thread.
// addiu v1, zero, 0x23; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321150 {
PS2X_DECOMP(0x321150, ExitThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321150u, 0x23);
}
} // namespace fn_00321150

// ===== 0x321160 ExitDeleteThread (was 00321160_ExitDeleteThread.cpp) =====
// 0x321160 ExitDeleteThread: libkernel kernel call stub. Kernel call 0x24: ExitDeleteThread(): ends and deletes the calling thread.
// addiu v1, zero, 0x24; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321160 {
PS2X_DECOMP(0x321160, ExitDeleteThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321160u, 0x24);
}
} // namespace fn_00321160

// ===== 0x321170 TerminateThread (was 00321170_TerminateThread.cpp) =====
// 0x321170 TerminateThread: libkernel kernel call stub. Kernel call 0x25: TerminateThread(id).
// addiu v1, zero, 0x25; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321170 {
PS2X_DECOMP(0x321170, TerminateThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321170u, 0x25);
}
} // namespace fn_00321170

// ===== 0x321180 iTerminateThread (was 00321180_iTerminateThread.cpp) =====
// 0x321180 iTerminateThread: libkernel kernel call stub. Kernel call -0x26: iTerminateThread(id): TerminateThread from an interrupt handler.
// addiu v1, zero, -0x26; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321180 {
PS2X_DECOMP(0x321180, iTerminateThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321180u, -0x26);
}
} // namespace fn_00321180

// ===== 0x321190 DisableDispatchThread (was 00321190_DisableDispatchThread.cpp) =====
// 0x321190 DisableDispatchThread: libkernel kernel call stub. Kernel call 0x27: DisableDispatchThread(): stops thread switching.
// addiu v1, zero, 0x27; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321190 {
PS2X_DECOMP(0x321190, DisableDispatchThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321190u, 0x27);
}
} // namespace fn_00321190

// ===== 0x3211A0 EnableDispatchThread (was 003211a0_EnableDispatchThread.cpp) =====
// 0x3211A0 EnableDispatchThread: libkernel kernel call stub. Kernel call 0x28: EnableDispatchThread(): allows thread switching again.
// addiu v1, zero, 0x28; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003211a0 {
PS2X_DECOMP(0x3211A0, EnableDispatchThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3211A0u, 0x28);
}
} // namespace fn_003211a0

// ===== 0x3211B0 ChangeThreadPriority (was 003211b0_ChangeThreadPriority.cpp) =====
// 0x3211B0 ChangeThreadPriority: libkernel kernel call stub. Kernel call 0x29: ChangeThreadPriority(id, priority).
// addiu v1, zero, 0x29; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003211b0 {
PS2X_DECOMP(0x3211B0, ChangeThreadPriority, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3211B0u, 0x29);
}
} // namespace fn_003211b0

// ===== 0x3211C0 iChangeThreadPriority (was 003211c0_iChangeThreadPriority.cpp) =====
// 0x3211C0 iChangeThreadPriority: libkernel kernel call stub. Kernel call -0x2A: iChangeThreadPriority(id, priority): from an interrupt handler.
// addiu v1, zero, -0x2A; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003211c0 {
PS2X_DECOMP(0x3211C0, iChangeThreadPriority, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3211C0u, -0x2A);
}
} // namespace fn_003211c0

// ===== 0x3211D0 RotateThreadReadyQueue (was 003211d0_RotateThreadReadyQueue.cpp) =====
// 0x3211D0 RotateThreadReadyQueue: libkernel kernel call stub. Kernel call 0x2B: RotateThreadReadyQueue(priority): gives way to the next ready thread of that priority.
// addiu v1, zero, 0x2B; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003211d0 {
PS2X_DECOMP(0x3211D0, RotateThreadReadyQueue, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3211D0u, 0x2B);
}
} // namespace fn_003211d0

// ===== 0x3211E0 iRotateThreadReadyQueue (was 003211e0_iRotateThreadReadyQueue.cpp) =====
// 0x3211E0 _iRotateThreadReadyQueue: libkernel kernel call stub. Kernel call -0x2C: _iRotateThreadReadyQueue(priority): from an interrupt handler.
// addiu v1, zero, -0x2C; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003211e0 {
PS2X_DECOMP(0x3211E0, iRotateThreadReadyQueue, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3211E0u, -0x2C);
}
} // namespace fn_003211e0

// ===== 0x3211F0 ReleaseWaitThread (was 003211f0_ReleaseWaitThread.cpp) =====
// 0x3211F0 ReleaseWaitThread: libkernel kernel call stub. Kernel call 0x2D: ReleaseWaitThread(id): wakes a thread out of any wait.
// addiu v1, zero, 0x2D; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003211f0 {
PS2X_DECOMP(0x3211F0, ReleaseWaitThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3211F0u, 0x2D);
}
} // namespace fn_003211f0

// ===== 0x321200 iReleaseWaitThread (was 00321200_iReleaseWaitThread.cpp) =====
// 0x321200 iReleaseWaitThread: libkernel kernel call stub. Kernel call -0x2E: iReleaseWaitThread(id): from an interrupt handler.
// addiu v1, zero, -0x2E; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321200 {
PS2X_DECOMP(0x321200, iReleaseWaitThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321200u, -0x2E);
}
} // namespace fn_00321200

// ===== 0x321210 GetThreadId (was 00321210_GetThreadId.cpp) =====
// 0x321210 GetThreadId: libkernel kernel call stub. Kernel call 0x2F: GetThreadId(): the calling thread's id.
// addiu v1, zero, 0x2F; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321210 {
PS2X_DECOMP(0x321210, GetThreadId, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321210u, 0x2F);
}
} // namespace fn_00321210

// ===== 0x321220 ReferThreadStatus (was 00321220_ReferThreadStatus.cpp) =====
// 0x321220 ReferThreadStatus: libkernel kernel call stub. Kernel call 0x30: ReferThreadStatus(id, status): fills the ThreadParam at a1.
// addiu v1, zero, 0x30; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321220 {
PS2X_DECOMP(0x321220, ReferThreadStatus, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321220u, 0x30);
}
} // namespace fn_00321220

// ===== 0x321230 iReferThreadStatus (was 00321230_iReferThreadStatus.cpp) =====
// 0x321230 iReferThreadStatus: libkernel kernel call stub. Kernel call -0x31: iReferThreadStatus(id, status): from an interrupt handler.
// addiu v1, zero, -0x31; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321230 {
PS2X_DECOMP(0x321230, iReferThreadStatus, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321230u, -0x31);
}
} // namespace fn_00321230

// ===== 0x321240 SleepThread (was 00321240_SleepThread.cpp) =====
// 0x321240 SleepThread: libkernel kernel call stub. Kernel call 0x32: SleepThread(): waits until WakeupThread.
// addiu v1, zero, 0x32; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321240 {
PS2X_DECOMP(0x321240, SleepThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321240u, 0x32);
}
} // namespace fn_00321240

// ===== 0x321250 WakeupThread (was 00321250_WakeupThread.cpp) =====
// 0x321250 WakeupThread: libkernel kernel call stub. Kernel call 0x33: WakeupThread(id).
// addiu v1, zero, 0x33; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321250 {
PS2X_DECOMP(0x321250, WakeupThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321250u, 0x33);
}
} // namespace fn_00321250

// ===== 0x321260 iWakeupThread (was 00321260_iWakeupThread.cpp) =====
// 0x321260 _iWakeupThread: libkernel kernel call stub. Kernel call -0x34: _iWakeupThread(id): from an interrupt handler.
// addiu v1, zero, -0x34; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321260 {
PS2X_DECOMP(0x321260, iWakeupThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321260u, -0x34);
}
} // namespace fn_00321260

// ===== 0x321270 CancelWakeupThread (was 00321270_CancelWakeupThread.cpp) =====
// 0x321270 CancelWakeupThread: libkernel kernel call stub. Kernel call 0x35: CancelWakeupThread(id): drops pending wakeups, returns how many.
// addiu v1, zero, 0x35; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321270 {
PS2X_DECOMP(0x321270, CancelWakeupThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321270u, 0x35);
}
} // namespace fn_00321270

// ===== 0x321280 iCancelWakeupThread (was 00321280_iCancelWakeupThread.cpp) =====
// 0x321280 iCancelWakeupThread: libkernel kernel call stub. Kernel call -0x36: iCancelWakeupThread(id): from an interrupt handler.
// addiu v1, zero, -0x36; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321280 {
PS2X_DECOMP(0x321280, iCancelWakeupThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321280u, -0x36);
}
} // namespace fn_00321280

// ===== 0x321290 SuspendThread (was 00321290_SuspendThread.cpp) =====
// 0x321290 SuspendThread: libkernel kernel call stub. Kernel call 0x37: SuspendThread(id).
// addiu v1, zero, 0x37; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321290 {
PS2X_DECOMP(0x321290, SuspendThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321290u, 0x37);
}
} // namespace fn_00321290

// ===== 0x3212A0 iSuspendThread (was 003212a0_iSuspendThread.cpp) =====
// 0x3212A0 _iSuspendThread: libkernel kernel call stub. Kernel call -0x38: _iSuspendThread(id): from an interrupt handler.
// addiu v1, zero, -0x38; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003212a0 {
PS2X_DECOMP(0x3212A0, iSuspendThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3212A0u, -0x38);
}
} // namespace fn_003212a0

// ===== 0x3212B0 ResumeThread (was 003212b0_ResumeThread.cpp) =====
// 0x3212B0 ResumeThread: libkernel kernel call stub. Kernel call 0x39: ResumeThread(id).
// addiu v1, zero, 0x39; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003212b0 {
PS2X_DECOMP(0x3212B0, ResumeThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3212B0u, 0x39);
}
} // namespace fn_003212b0

// ===== 0x3212C0 iResumeThread (was 003212c0_iResumeThread.cpp) =====
// 0x3212C0 iResumeThread: libkernel kernel call stub. Kernel call -0x3A: iResumeThread(id): from an interrupt handler.
// addiu v1, zero, -0x3A; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003212c0 {
PS2X_DECOMP(0x3212C0, iResumeThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3212C0u, -0x3A);
}
} // namespace fn_003212c0

// ===== 0x3212D0 RFU059_3212D0 (was 003212d0_RFU059_3212D0.cpp) =====
// 0x3212D0 RFU059: libkernel kernel call stub. Kernel call 0x3B: reserved kernel call 59 (JoinThread on later kernels).
// addiu v1, zero, 0x3B; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003212d0 {
PS2X_DECOMP(0x3212D0, RFU059_3212D0, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3212D0u, 0x3B);
}
} // namespace fn_003212d0

// ===== 0x3212E0 SetupThread (was 003212e0_SetupThread.cpp) =====
// 0x3212E0 SetupThread: libkernel kernel call stub. Kernel call 0x3C: SetupThread(gp, stack, stack_size, args, root): sets up the main thread, returns its stack pointer.
// addiu v1, zero, 0x3C; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003212e0 {
PS2X_DECOMP(0x3212E0, SetupThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3212E0u, 0x3C);
}
} // namespace fn_003212e0

// ===== 0x3212F0 SetupHeap (was 003212f0_SetupHeap.cpp) =====
// 0x3212F0 SetupHeap: libkernel kernel call stub. Kernel call 0x3D: SetupHeap(heap_start, heap_size): sets the end of the program's heap.
// addiu v1, zero, 0x3D; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003212f0 {
PS2X_DECOMP(0x3212F0, SetupHeap, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3212F0u, 0x3D);
}
} // namespace fn_003212f0

// ===== 0x321300 EndOfHeap (was 00321300_EndOfHeap.cpp) =====
// 0x321300 EndOfHeap: libkernel kernel call stub. Kernel call 0x3E: EndOfHeap(): where the heap ends.
// addiu v1, zero, 0x3E; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321300 {
PS2X_DECOMP(0x321300, EndOfHeap, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321300u, 0x3E);
}
} // namespace fn_00321300

// ===== 0x321310 RFU063_321310 (was 00321310_RFU063_321310.cpp) =====
// 0x321310 RFU063: libkernel kernel call stub. Kernel call 0x3F: reserved kernel call 63.
// addiu v1, zero, 0x3F; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321310 {
PS2X_DECOMP(0x321310, RFU063_321310, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321310u, 0x3F);
}
} // namespace fn_00321310

// ===== 0x321320 CreateSema (was 00321320_CreateSema.cpp) =====
// 0x321320 CreateSema: libkernel kernel call stub. Kernel call 0x40: CreateSema(param): makes a semaphore from the SemaParam at a0, returns its id.
// addiu v1, zero, 0x40; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321320 {
PS2X_DECOMP(0x321320, CreateSema, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321320u, 0x40);
}
} // namespace fn_00321320

// ===== 0x321330 DeleteSema (was 00321330_DeleteSema.cpp) =====
// 0x321330 DeleteSema: libkernel kernel call stub. Kernel call 0x41: DeleteSema(id).
// addiu v1, zero, 0x41; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321330 {
PS2X_DECOMP(0x321330, DeleteSema, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321330u, 0x41);
}
} // namespace fn_00321330

// ===== 0x321340 SignalSema (was 00321340_SignalSema.cpp) =====
// 0x321340 SignalSema: libkernel kernel call stub. Kernel call 0x42: SignalSema(id).
// addiu v1, zero, 0x42; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321340 {
PS2X_DECOMP(0x321340, SignalSema, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321340u, 0x42);
}
} // namespace fn_00321340

// ===== 0x321350 iSignalSema (was 00321350_iSignalSema.cpp) =====
// 0x321350 iSignalSema: libkernel kernel call stub. Kernel call -0x43: iSignalSema(id): SignalSema from an interrupt handler.
// addiu v1, zero, -0x43; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321350 {
PS2X_DECOMP(0x321350, iSignalSema, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321350u, -0x43);
}
} // namespace fn_00321350

// ===== 0x321360 WaitSema (was 00321360_WaitSema.cpp) =====
// 0x321360 WaitSema: libkernel kernel call stub. Kernel call 0x44: WaitSema(id): waits until the semaphore can be taken.
// addiu v1, zero, 0x44; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321360 {
PS2X_DECOMP(0x321360, WaitSema, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321360u, 0x44);
}
} // namespace fn_00321360

// ===== 0x321370 PollSema (was 00321370_PollSema.cpp) =====
// 0x321370 PollSema: libkernel kernel call stub. Kernel call 0x45: PollSema(id): takes the semaphore if it can without waiting.
// addiu v1, zero, 0x45; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321370 {
PS2X_DECOMP(0x321370, PollSema, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321370u, 0x45);
}
} // namespace fn_00321370

// ===== 0x321380 iPollSema (was 00321380_iPollSema.cpp) =====
// 0x321380 iPollSema: libkernel kernel call stub. Kernel call -0x46: iPollSema(id): from an interrupt handler.
// addiu v1, zero, -0x46; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321380 {
PS2X_DECOMP(0x321380, iPollSema, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321380u, -0x46);
}
} // namespace fn_00321380

// ===== 0x321390 ReferSemaStatus (was 00321390_ReferSemaStatus.cpp) =====
// 0x321390 ReferSemaStatus: libkernel kernel call stub. Kernel call 0x47: ReferSemaStatus(id, status): fills the SemaParam at a1.
// addiu v1, zero, 0x47; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00321390 {
PS2X_DECOMP(0x321390, ReferSemaStatus, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321390u, 0x47);
}
} // namespace fn_00321390

// ===== 0x3213A0 iReferSemaStatus (was 003213a0_iReferSemaStatus.cpp) =====
// 0x3213A0 iReferSemaStatus: libkernel kernel call stub. Kernel call -0x48: iReferSemaStatus(id, status): from an interrupt handler.
// addiu v1, zero, -0x48; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003213a0 {
PS2X_DECOMP(0x3213A0, iReferSemaStatus, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3213A0u, -0x48);
}
} // namespace fn_003213a0

// ===== 0x3213B0 RFU073_3213B0 (was 003213b0_RFU073_3213B0.cpp) =====
// 0x3213B0 RFU073: libkernel kernel call stub. Kernel call 0x49: reserved kernel call 73.
// addiu v1, zero, 0x49; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003213b0 {
PS2X_DECOMP(0x3213B0, RFU073_3213B0, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3213B0u, 0x49);
}
} // namespace fn_003213b0

// ===== 0x3213C0 SetOsdConfigParam (was 003213c0_SetOsdConfigParam.cpp) =====
// 0x3213C0 SetOsdConfigParam: libkernel kernel call stub. Kernel call 0x4A: SetOsdConfigParam(config): writes the console settings (language, screen type...).
// addiu v1, zero, 0x4A; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003213c0 {
PS2X_DECOMP(0x3213C0, SetOsdConfigParam, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3213C0u, 0x4A);
}
} // namespace fn_003213c0
