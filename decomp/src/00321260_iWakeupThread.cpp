// 0x321260 _iWakeupThread: libkernel kernel call stub. Kernel call -0x34: _iWakeupThread(id): from an interrupt handler.
// addiu v1, zero, -0x34; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x321260, iWakeupThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321260u, -0x34);
}
