// 0x194BB8 LookupFloatById(obj, p): p = {id, float out}. Ids at obj+0x90, +0x98, +0xA0, +0xA8 go with the floats at
// obj+0x3C, +0x40, +0x44, +0x48 (returns the id); ids at obj+0xB0 + 8k (k = 0..15) with the float at obj+0x50 + 4k
// (returns obj + 4k, or the id for k = 0). The float of the first match goes to p+4; none: returns 0x80.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x194BB8, LookupFloatById, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t id = g.ld32(p);
    static const uint32_t kPairs[][2] = {{0x90, 0x3C}, {0x98, 0x40}, {0xA0, 0x44}, {0xA8, 0x48}, {0xB0, 0x50}};
    for (const auto &pr : kPairs)
    {
        const uint32_t v = g.ld32(obj + pr[0]);
        if (v == id)
        {
            ctx->f[0] = g.ldf(obj + pr[1]);
            g.stf(p + 4, ctx->f[0]);
            return ret(ctx, v);
        }
    }
    for (uint32_t k = 1; k < 16; ++k)
        if (g.ld32(p) == g.ld32(obj + (k << 3) + 0xB0))
        {
            ctx->f[0] = g.ldf(obj + (k << 2) + 0x50);
            g.stf(p + 4, ctx->f[0]);
            return ret(ctx, obj + (k << 2));
        }
    ret(ctx, 16u << 3);
}
