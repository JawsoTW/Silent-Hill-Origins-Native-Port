// 0x321420 CreateEventFlag: libkernel kernel call stub. Kernel call 0x50: CreateEventFlag(param): reserved call 80 on the EE (RFU080).
// addiu v1, zero, 0x50; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x321420, CreateEventFlag, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321420u, 0x50);
}
