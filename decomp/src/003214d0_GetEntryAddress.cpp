// 0x3214D0 GetEntryAddress: libkernel kernel call stub. Kernel call 0x5B: GetEntryAddress(syscall): the kernel address of a kernel call's handler.
// addiu v1, zero, 0x5B; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x3214D0, GetEntryAddress, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3214D0u, 0x5B);
}
