// 0x321320 CreateSema: libkernel kernel call stub. Kernel call 0x40: CreateSema(param): makes a semaphore from the SemaParam at a0, returns its id.
// addiu v1, zero, 0x40; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x321320, CreateSema, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321320u, 0x40);
}
