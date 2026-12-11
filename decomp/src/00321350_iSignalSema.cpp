// 0x321350 iSignalSema: libkernel kernel call stub. Kernel call -0x43: iSignalSema(id): SignalSema from an interrupt handler.
// addiu v1, zero, -0x43; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x321350, iSignalSema, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321350u, -0x43);
}
