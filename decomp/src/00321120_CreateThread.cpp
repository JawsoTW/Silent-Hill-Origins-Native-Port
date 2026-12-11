// 0x321120 CreateThread: libkernel kernel call stub. Kernel call 0x20: CreateThread(param): makes a thread from the ThreadParam at a0, returns its id.
// addiu v1, zero, 0x20; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x321120, CreateThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321120u, 0x20);
}
