// 0x3210B0 ReleaseAlarm: libkernel kernel call stub. Kernel call 0xFD: ReleaseAlarm(id): stops an alarm (libkernel's number 0xFD, in the slot of call 0x19).
// addiu v1, zero, 0xFD; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x3210B0, ReleaseAlarm, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3210B0u, 0xFD);
}
