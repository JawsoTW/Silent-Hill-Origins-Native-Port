// 0x2D27C0 GetTransformedPair (obj, matrix, unused, out): copies two quadwords from obj->+0x40 + 0x50 to out, then, when matrix
// != 0, 0x2B3678(out, out, matrix); returns out
#include "decomp_d.h"

PS2X_DECOMP(0x2D27C0, GetTransformedPair, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = g.ld32(arg(ctx, 0) + 0x40) + 0x50, out = arg(ctx, 3);
    const uint64_t matrix = reg64(ctx, 5);
    for (uint32_t o = 0; o < 0x20; o += 0x10)
    {
        const uint32_t s = (src + o) & ~0xFu, d = (out + o) & ~0xFu;
        const uint64_t lo = g.ld64(s), hi = g.ld64(s + 8);
        g.st64(d, lo);
        g.st64(d + 8, hi);
    }
    if (matrix != 0)
        jal(rdram, ctx, runtime, 0x2B3678u, {out, out, static_cast<uint32_t>(matrix)});
    ret(ctx, out);
}
