// 0x2A9C80 Copy64Unless2 (dst, src): unless bit 2 of dst->+0x5C->+0x40 is set, copies 64 bytes as four quadwords (lq / sq,
// addresses rounded down to 16); then v0 / v1 hold the last two quadwords, else v0 = 2
#include "decomp_d.h"

PS2X_DECOMP(0x2A9C80, Copy64Unless2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t flag = g.ld32(g.ld32(dst + 0x5C) + 0x40) & 2u;
    if (flag != 0)
    {
        ret(ctx, flag);
        return;
    }
    for (uint32_t o = 0; o < 0x40; o += 0x10)
    {
        const uint32_t s = (src + o) & ~0xFu, d = (dst + o) & ~0xFu;
        const uint64_t lo = g.ld64(s), hi = g.ld64(s + 8);
        g.st64(d, lo);
        g.st64(d + 8, hi);
        const uint64_t q[2] = {lo, hi};
        std::memcpy(&ctx->r[o == 0x30 ? 3 : 2], q, 16);
    }
    retVoid(ctx);
}
