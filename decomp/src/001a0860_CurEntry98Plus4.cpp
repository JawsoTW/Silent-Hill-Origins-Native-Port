// 0x1A0860 CurEntry98Plus4(obj): the current 0x98-byte entry (see 0x1A0808) + 4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A0860, CurEntry98Plus4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t i = g.ld32(obj + 0x80Cu);
    ret(ctx, g.ld32(g.ld32(obj + 0x804u) + 8u) + i * 0x98u + 4u);
}
