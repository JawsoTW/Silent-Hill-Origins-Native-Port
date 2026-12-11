// 0x3213C0 SetOsdConfigParam: libkernel kernel call stub. Kernel call 0x4A: SetOsdConfigParam(config): writes the console settings (language, screen type...).
// addiu v1, zero, 0x4A; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x3213C0, SetOsdConfigParam, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3213C0u, 0x4A);
}
