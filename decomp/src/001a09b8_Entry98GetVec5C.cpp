// 0x1A09B8 Entry98GetVec5C(obj, i, out): from 0x98-byte entry i (see 0x1A05E8): out[2] = +0x5C, out[0] = +0x60,
// out[1] = +0x64 (floats; the table pointer is read again for each). v0 is left as the word at obj+0x804.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A09B8, Entry98GetVec5C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    const uint32_t off = arg(ctx, 1) * 0x98u;
    g.stf(out + 8u, g.ldf(off + g.ld32(g.ld32(obj + 0x804u) + 8u) + 0x5Cu));
    g.stf(out, g.ldf(off + g.ld32(g.ld32(obj + 0x804u) + 8u) + 0x60u));
    const uint32_t t = g.ld32(obj + 0x804u);
    const float z = g.ldf(off + g.ld32(t + 8u) + 0x64u);
    g.stf(out + 4u, z);
    ctx->f[0] = z;
    ret(ctx, t);
}
