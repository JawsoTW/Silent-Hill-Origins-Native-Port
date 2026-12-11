// 0x256CD8 RpGeometryRegisterPluginStream(id, a, b, c): 0x24DB70 _rwPluginRegistryAddPluginStream(0x5C1210, id, a, b,
// c). (RenderWare: the geometry plugin registry is at 0x5C1210.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x256CD8, RpGeometryRegisterPluginStream, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x24DB70u, {0x5C1210u, arg(ctx, 0), arg(ctx, 1), arg(ctx, 2), arg(ctx, 3)});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
