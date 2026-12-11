// 0x257E88 RpMaterialSetStreamRightsCallBack(id, value): 0x24DBE8 _rwPluginRegistryAddPlgnStrmRightsCB(0x5C1240, id,
// value). (RenderWare: the material plugin registry is at 0x5C1240.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x257E88, RpMaterialSetStreamRightsCallBack, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x24DBE8u, {0x5C1240u, arg(ctx, 0), arg(ctx, 1)});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
