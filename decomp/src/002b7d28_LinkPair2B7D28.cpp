// 0x2B7D28 LinkPair2B7D28 (pool, x, y): takes two nodes A and B off the pool's free list (16-bit index at pool+0xC, 8-byte nodes
// {u16 prev, next, other, twin} at pool->+8; none left (0xFFFF): returns 0); A = {x, x's next, y, B}, B = {y, y's
// next, x, A}, A put after node x and B after node y. Returns the node after B
#include "decomp_d.h"

PS2X_DECOMP(0x2B7D28, LinkPair2B7D28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), x = arg(ctx, 1), y = arg(ctx, 2);
    if (g.ld16(pool + 0xC) == 0xFFFFu)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t a = g.ld16(pool + 0xC), nodes = g.ld32(pool + 8);
    const uint32_t x16 = x & 0xFFFFu, y16 = y & 0xFFFFu;
    const uint32_t na = nodes + (a << 3), nx = nodes + (x16 << 3), ny = nodes + (y16 << 3);
    const uint32_t b = g.ld16(na + 2);
    g.st16(pool + 0xC, static_cast<uint16_t>(b));
    const uint32_t nb = nodes + (b << 3);
    g.st16(pool + 0xC, g.ld16(nb + 2));
    g.st16(na + 4, static_cast<uint16_t>(y));
    g.st16(na + 6, static_cast<uint16_t>(b));
    g.st16(nb + 4, static_cast<uint16_t>(x));
    g.st16(nb + 6, static_cast<uint16_t>(a));
    uint32_t nxt = g.ld16(nx + 2);
    g.st16(na, static_cast<uint16_t>(x16));
    g.st16(na + 2, static_cast<uint16_t>(nxt));
    g.st16(nodes + (nxt << 3), static_cast<uint16_t>(a));
    g.st16(nx + 2, static_cast<uint16_t>(a));
    nxt = g.ld16(ny + 2);
    g.st16(nb, static_cast<uint16_t>(y16));
    g.st16(nb + 2, static_cast<uint16_t>(nxt));
    g.st16(nodes + (nxt << 3), static_cast<uint16_t>(b));
    g.st16(ny + 2, static_cast<uint16_t>(b));
    ret(ctx, nodes + (nxt << 3));
}
