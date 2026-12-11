// 0x1B2A98 ResetScale230(obj): obj+0x238 = 0, float obj+0x230 = 1.2 (0x3F99999A); 1.2 is left in f0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B2A98, ResetScale230, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float scale = asFloat(0x3F99999Au);
    g.st32(obj + 0x238u, 0);
    g.stf(obj + 0x230u, scale);
    ctx->f[0] = scale;
    retVoid(ctx);
}
