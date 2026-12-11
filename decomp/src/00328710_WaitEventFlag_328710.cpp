// 0x328710 WaitEventFlag: a private copy of the libkernel stub (in the code at the kernel patch / start-up code). Kernel call 0x56: WaitEventFlag(id, bits, mode, result): reserved call 86 (RFU086).
// addiu v1, zero, 0x56; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x328710, WaitEventFlag_328710, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x328710u, 0x56);
}
