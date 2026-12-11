// 0x3210C0 _iEnableIntc: libkernel kernel call stub. Kernel call -0x1A: _iEnableIntc(cause): _EnableIntc from an interrupt handler.
// addiu v1, zero, -0x1A; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x3210C0, iEnableIntc, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3210C0u, -0x1A);
}
