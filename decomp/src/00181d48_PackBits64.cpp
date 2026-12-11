// 0x181D48 PackBits64(out, a, b, c, d, e, f): *out (64-bit) = a << 63 | (b & ~0xF) << 32 | c << 31 | d << 28 |
// e << 26 | f (each of c..f its low 32 bits, or-ed together). v0 is left 0xFFFFFFFFFFFFFFF0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x181D48, PackBits64, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    auto lo = [&](int i) { return static_cast<uint64_t>(arg(ctx, i)); };
    const uint64_t v = (lo(1) << 63) | ((lo(2) & 0xFFFFFFF0u) << 32) | ((lo(3) << 32) >> 1) | ((lo(4) << 32) >> 4) |
                       ((lo(5) << 32) >> 6) | lo(6);
    g.st64(arg(ctx, 0), v);
    setReg64(ctx, 2, 0xFFFFFFFFFFFFFFF0ull);
    retVoid(ctx);
}
