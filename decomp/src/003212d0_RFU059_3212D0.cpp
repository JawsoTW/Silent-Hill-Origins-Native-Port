// 0x3212D0 RFU059: libkernel kernel call stub. Kernel call 0x3B: reserved kernel call 59 (JoinThread on later kernels).
// addiu v1, zero, 0x3B; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x3212D0, RFU059_3212D0, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3212D0u, 0x3B);
}
