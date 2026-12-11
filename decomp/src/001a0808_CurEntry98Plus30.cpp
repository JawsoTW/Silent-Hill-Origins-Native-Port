// 0x1A0808 CurEntry98Plus30(obj): the current 0x98-byte entry (index at obj+0x80C, table = word at (word at
// obj+0x804) + 8) + 0x30.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A0808, CurEntry98Plus30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t i = g.ld32(obj + 0x80Cu);
    ret(ctx, g.ld32(g.ld32(obj + 0x804u) + 8u) + i * 0x98u + 0x30u);
}
