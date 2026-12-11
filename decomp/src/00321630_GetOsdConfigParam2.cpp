// 0x321630 GetOsdConfigParam2: libkernel kernel call stub. Kernel call 0x6F: GetOsdConfigParam2(config, size, offset): reads the extended console settings.
// addiu v1, zero, 0x6F; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x321630, GetOsdConfigParam2, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321630u, 0x6F);
}
