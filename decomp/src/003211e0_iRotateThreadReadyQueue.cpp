// 0x3211E0 _iRotateThreadReadyQueue: libkernel kernel call stub. Kernel call -0x2C: _iRotateThreadReadyQueue(priority): from an interrupt handler.
// addiu v1, zero, -0x2C; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x3211E0, iRotateThreadReadyQueue, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3211E0u, -0x2C);
}
