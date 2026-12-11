// 0x321000 AddIntcHandler: libkernel kernel call stub. Kernel call 0x10: AddIntcHandler(cause, handler, next): adds an INTC interrupt handler, returns its id.
// addiu v1, zero, 0x10; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x321000, AddIntcHandler, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321000u, 0x10);
}
