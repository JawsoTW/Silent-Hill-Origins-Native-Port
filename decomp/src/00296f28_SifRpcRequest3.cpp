// 0x296F28 SifRpcRequest3(): clears the "wait for the answer" flag at 0x680374 and sends RPC request 3 with no
// data through 0x2970F0(0, 0, 0, 3, 0x707BD8). Returns what that returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x296F28, SifRpcRequest3, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    g.st32(0x680374u, 0);
    setReg(ctx, 2, 0x680000u);
    setReg(ctx, 8, 0x707BD8u);
    call(rdram, ctx, runtime, 0x2970F0u, {0, 0, 0, 3});
    ctx->pc = reg(ctx, 31);
}
