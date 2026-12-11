// 0x320F10 ResetEE: libkernel kernel call stub. Kernel call 0x1: ResetEE(init_bitfield): resets the chosen EE units (DMAC, VIF0/1, GIF, VU0/1, IPU).
// addiu v1, zero, 0x1; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x320F10, ResetEE, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x320F10u, 0x1);
}
