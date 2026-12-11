// 0x320F00 RFU000: libkernel kernel call stub. Kernel call 0x0: reserved kernel call 0 (full reset on some BIOSes).
// addiu v1, zero, 0x0; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x320F00, RFU000_320F00, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x320F00u, 0x0);
}
