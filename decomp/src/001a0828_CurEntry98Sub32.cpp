// 0x1A0828 CurEntry98Sub32(obj, k): the 32-byte item k of the current 0x98-byte entry (see 0x1A0808): the word at
// +0x94 + k * 32, or 0 when the entry's +0x7C is 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A0828, CurEntry98Sub32, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t i = g.ld32(obj + 0x80Cu);
    const uint32_t e = i * 0x98u + g.ld32(g.ld32(obj + 0x804u) + 8u);
    if (g.ld32(e + 0x7Cu) == 0)
        return ret(ctx, 0);
    ret(ctx, g.ld32(e + 0x94u) + (arg(ctx, 1) << 5));
}
