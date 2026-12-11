// 0x24B6F0 OrthonormalizeMatrixCall(out, m): calls 0x24A850 OrthonormalizeMatrix(out, m) and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24B6F0, OrthonormalizeMatrixCall, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x24A850u, {arg(ctx, 0), arg(ctx, 1)});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
