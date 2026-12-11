// 0x307140 SetupStreamPacket(src, dst): points dst->+0x10 at gp-0x7300 and dst->+0xC at the packet at 0x686950,
// then fills it from src: packet+8 = src->+0x2C, +0xC and +0 = 0, +0's low byte = the byte at +0x47 + src->u8 +0x24
// of the current record (0x730FC8 + the offset at 0x6B41A8), +0x100 in +0 if src->+0x28 is 0; (gp-0x7300)+4 = 0;
// packet +0x18 = 0x686970, +0x10 = src->+0x28, +0x14 = src->+0x2C. Returns src->+0x28.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x307140, SetupStreamPacket, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0), dst = arg(ctx, 1);
    g.st32(dst + 0x10, reg(ctx, 28) - 0x7300u);
    g.st32(dst + 0xC, 0x686950u);
    g.st32(0x686958u, g.ld32(src + 0x2C));
    g.st32(g.ld32(dst + 0xC) + 0xC, 0);
    g.st32(g.ld32(dst + 0xC), 0);
    const uint32_t rec = g.ld32(0x6B41A8u) + 0x730FC8u;
    const uint32_t pkt = g.ld32(dst + 0xC);
    const uint32_t idx = g.ld8(src + 0x24);
    const uint32_t word = g.ld32(pkt);
    const uint32_t b = g.ld8(rec + idx + 0x47);
    g.st32(pkt, (word & 0xFFFFFF00u) | b);
    if (g.ld32(src + 0x28) == 0)
    {
        const uint32_t p = g.ld32(dst + 0xC);
        g.st32(p, g.ld32(p) | 0x100u);
    }
    g.st32(g.ld32(dst + 0x10) + 4, 0);
    const uint32_t p = g.ld32(dst + 0xC);
    g.st32(p + 0x18, 0x686970u);
    const uint32_t a = g.ld32(src + 0x28);
    g.st32(p + 0x10, a);
    g.st32(p + 0x14, g.ld32(src + 0x2C));
    ret(ctx, a);
}
