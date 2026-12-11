// 0x3212E0 SetupThread: libkernel kernel call stub. Kernel call 0x3C: SetupThread(gp, stack, stack_size, args, root): sets up the main thread, returns its stack pointer.
// addiu v1, zero, 0x3C; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x3212E0, SetupThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3212E0u, 0x3C);
}
