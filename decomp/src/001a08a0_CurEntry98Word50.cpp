// 0x1A08A0 CurEntry98Word50(obj): the word at +0x50 of the current 0x98-byte entry (see 0x1A0808).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A08A0, CurEntry98Word50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t i = g.ld32(obj + 0x80Cu);
    ret(ctx, g.ld32(i * 0x98u + g.ld32(g.ld32(obj + 0x804u) + 8u) + 0x50u));
}
