// 0x296EF0 SifRpcRequest9(client): sends RPC function 9 to the IOP with no send or receive data (0x2970F0(client, 0,
// 0, 9, 0x707BD8)) and returns what that returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x296EF0, SifRpcRequest9, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg64(ctx, 5, 0);
    setReg64(ctx, 6, 0);
    setReg(ctx, 7, 9);
    setReg(ctx, 8, 0x707BD8u);
    call(rdram, ctx, runtime, 0x2970F0u);
    ctx->pc = reg(ctx, 31);
}
