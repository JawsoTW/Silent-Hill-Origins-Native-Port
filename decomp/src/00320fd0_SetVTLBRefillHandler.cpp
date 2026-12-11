// 0x320FD0 SetVTLBRefillHandler: libkernel kernel call stub. Kernel call 0xD: SetVTLBRefillHandler(cause, handler): TLB refill exception handler.
// addiu v1, zero, 0xD; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x320FD0, SetVTLBRefillHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x320FD0u, 0xD);
}
