// 0x3213B0 RFU073: libkernel kernel call stub. Kernel call 0x49: reserved kernel call 73.
// addiu v1, zero, 0x49; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x3213B0, RFU073_3213B0, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3213B0u, 0x49);
}
