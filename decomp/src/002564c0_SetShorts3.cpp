// 0x2564C0 SetShorts3(r, p, x, y, z): p's three 16-bit values = x, y, z (z first); returns r.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2564C0, SetShorts3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 1);
    g.st16(p + 4, static_cast<uint16_t>(arg(ctx, 4)));
    g.st16(p + 0, static_cast<uint16_t>(arg(ctx, 2)));
    g.st16(p + 2, static_cast<uint16_t>(arg(ctx, 3)));
    setReg64(ctx, 2, reg64(ctx, 4)); // v0 = r
    retVoid(ctx);
}
