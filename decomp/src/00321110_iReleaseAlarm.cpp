// 0x321110 iReleaseAlarm: libkernel kernel call stub. Kernel call -0xFF: iReleaseAlarm(id): ReleaseAlarm from an interrupt handler (libkernel's number -0xFF, in the slot of call -0x1F).
// addiu v1, zero, -0xFF; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x321110, iReleaseAlarm, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321110u, -0xFF);
}
