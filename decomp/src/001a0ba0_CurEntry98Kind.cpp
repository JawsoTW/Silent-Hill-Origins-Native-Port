// 0x1A0BA0 CurEntry98Kind(obj): flags = word +0x24 of the current 0x98-byte entry (see 0x1A0808): 2 if bit 0x1000
// is set, else 1 if bit 1 is set, else 2.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A0BA0, CurEntry98Kind, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t i = g.ld32(obj + 0x80Cu);
    const uint32_t flags = g.ld32(i * 0x98u + g.ld32(g.ld32(obj + 0x804u) + 8u) + 0x24u);
    if (flags & 0x1000u)
        return ret(ctx, 2);
    ret(ctx, (flags & 1u) ? 1u : 2u);
}
