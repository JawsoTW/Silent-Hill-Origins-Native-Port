// 0x321590 GetCop0: libkernel kernel call stub. Kernel call 0x63: GetCop0(reg): reads a COP0 register.
// addiu v1, zero, 0x63; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x321590, GetCop0, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321590u, 0x63);
}
