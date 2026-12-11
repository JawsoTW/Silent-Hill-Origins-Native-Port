// 0x223240 RwTextureRegisterPluginStream(id, a, b, c): 0x24DB70 _rwPluginRegistryAddPluginStream(0x5C0448, id, a, b,
// c).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x223240, RwTextureRegisterPluginStream, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x24DB70u, {0x5C0448u, arg(ctx, 0), arg(ctx, 1), arg(ctx, 2), arg(ctx, 3)});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
