// 0x2946F8 GetGsDxDyOffset: a private copy of the libkernel stub (in the code at 0x29xxxx). Kernel call 0x80: GetGsDxDyOffset(mode, dx, dy, dw, dh): the screen offsets for a video mode.
// addiu v1, zero, 0x80; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x2946F8, GetGsDxDyOffset_2946F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x2946F8u, 0x80);
}
