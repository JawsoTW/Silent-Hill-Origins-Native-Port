// 0x2597F8 FindEdge3(face, a, b): of face's three edge pointers (+4, +8, +0xC; each edge = {u16, u16}), the first
// whose pair is {a, b} in either order (a and b as 16-bit), or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2597F8, FindEdge3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t face = arg(ctx, 0);
    const uint16_t a = static_cast<uint16_t>(arg(ctx, 1)), b = static_cast<uint16_t>(arg(ctx, 2));
    for (uint32_t k = 0; k < 3; ++k)
    {
        const uint32_t e = g.ld32(face + 4 + k * 4);
        const uint16_t x = g.ld16(e);
        if ((x == a && g.ld16(e + 2) == b) || (x == b && g.ld16(e + 2) == a))
            return ret(ctx, k == 0 ? g.ld32(face + 4) : e);
    }
    ret(ctx, 0);
}
