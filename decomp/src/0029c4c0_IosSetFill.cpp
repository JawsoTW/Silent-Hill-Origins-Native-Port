// 0x29C4C0 IosSetFill(ios, ch) (C++ library): fill(c), sets the halfword _fill (+0x18) and returns the old one
// (sign-extended, lh).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C4C0, IosSetFill, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const int16_t old = static_cast<int16_t>(g.ld16(ios + 0x18u));
    g.st16(ios + 0x18u, static_cast<uint16_t>(arg(ctx, 1)));
    return ret(ctx, static_cast<uint32_t>(static_cast<int32_t>(old)));
}
