// 0x296EB8 SifRpcRequest1(a, buffer): sets the "wait for the answer" flag at 0x680374 and sends RPC request 1
// through 0x2970F0(a, 0, 0, 1, buffer). Returns what that returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x296EB8, SifRpcRequest1, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t buffer = reg64(ctx, 5);
    g.st32(0x680374u, 1);
    setReg(ctx, 3, 0x680000u);
    setReg(ctx, 2, 1);
    setReg64(ctx, 8, buffer);
    setReg64(ctx, 5, 0);
    setReg64(ctx, 6, 0);
    setReg(ctx, 7, 1);
    call(rdram, ctx, runtime, 0x2970F0u);
    ctx->pc = reg(ctx, 31);
}
