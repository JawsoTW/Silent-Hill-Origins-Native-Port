// 0x255F08 RpAtomicRegisterPluginStream(id, a, b, c): 0x24DB70 _rwPluginRegistryAddPluginStream(0x5C11E0, id, a, b, c).
// (RenderWare: the atomic plugin registry is at 0x5C11E0.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x255F08, RpAtomicRegisterPluginStream, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x24DB70u, {0x5C11E0u, arg(ctx, 0), arg(ctx, 1), arg(ctx, 2), arg(ctx, 3)});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
