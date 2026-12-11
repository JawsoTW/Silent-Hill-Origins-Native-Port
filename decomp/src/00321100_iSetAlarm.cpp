// 0x321100 iSetAlarm: libkernel kernel call stub. Kernel call -0xFE: iSetAlarm(time, handler, arg): SetAlarm from an interrupt handler (libkernel's number -0xFE, in the slot of call -0x1E).
// addiu v1, zero, -0xFE; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x321100, iSetAlarm, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321100u, -0xFE);
}
