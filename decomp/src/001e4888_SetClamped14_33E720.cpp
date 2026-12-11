// 0x1E4888 SetClamped14_33E720(v): v (all 64 bits, signed) clamped to 0..0x8000 goes to +0x14 of the object at
// (word at 0x33E720) when there is one. v0 is left as 0x8000, as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E4888, SetClamped14_33E720, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    int64_t v = static_cast<int64_t>(reg64(ctx, 4));
    if (v <= 0)
        v = 0;
    if (v > 0x7FFF)
        v = 0x8000;
    const uint32_t obj = g.ld32(0x33E720u);
    if (obj != 0)
        g.st32(obj + 0x14u, static_cast<uint32_t>(v));
    ret(ctx, 0x8000u);
}
