// 0x1DDB80 GetItemFieldC_730FC8(i): o = word at 0x730FC8 + (word at 0x33E688); t = word at o+0x14; returns 0 if t
// is 0, i < 0 or i >= the count at (word at t+4)+4 (signed, i as the whole register); else word +0xC of item i of
// the array at (word at t+4)+0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DDB80, GetItemFieldC_730FC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int64_t i = static_cast<int64_t>(reg64(ctx, 4));
    const uint32_t o = g.ld32(g.ld32(0x33E688u) + 0x730FC8u);
    const uint32_t t = g.ld32(o + 0x14u);
    if (t == 0 || i < 0)
        return ret(ctx, 0);
    const uint32_t arr = g.ld32(t + 4u);
    if (!(i < static_cast<int64_t>(sext(g.ld32(arr + 4u)))))
        return ret(ctx, 0);
    const uint32_t item = g.ld32((static_cast<uint32_t>(i) << 2) + g.ld32(arr));
    ret(ctx, g.ld32(item + 0xCu));
}
