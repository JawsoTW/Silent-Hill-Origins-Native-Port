// 0x3210A0 SetAlarm: libkernel kernel call stub. Kernel call 0xFC: SetAlarm(time, handler, arg): starts an alarm, returns its id (libkernel's number 0xFC, in the slot of call 0x18).
// addiu v1, zero, 0xFC; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x3210A0, SetAlarm, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3210A0u, 0xFC);
}
