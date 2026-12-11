// 0x29C4D0 IosFill(ios) (C++ library): fill(), the halfword _fill (+0x18), sign-extended (lh).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C4D0, IosFill, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int16_t fill = static_cast<int16_t>(g.ld16(arg(ctx, 0) + 0x18u));
    return ret(ctx, static_cast<uint32_t>(static_cast<int32_t>(fill)));
}
