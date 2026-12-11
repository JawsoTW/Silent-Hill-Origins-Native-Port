// 0x1A08C0 CurEntry98GetVec5C(obj, out): as 0x1A09B8 for the current 0x98-byte entry (index at obj+0x80C; index and
// table read again for each of the 3 floats). Returns the entry's address.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A08C0, CurEntry98GetVec5C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    auto entry = [&]() { const uint32_t i = g.ld32(obj + 0x80Cu); return i * 0x98u + g.ld32(g.ld32(obj + 0x804u) + 8u); };
    g.stf(out + 8u, g.ldf(entry() + 0x5Cu));
    g.stf(out, g.ldf(entry() + 0x60u));
    const uint32_t e = entry();
    const float z = g.ldf(e + 0x64u);
    g.stf(out + 4u, z);
    ctx->f[0] = z;
    ret(ctx, e);
}
