// 0x258380 FindLastIndexOf(array {entries, count}, value): searches from the end; the index of the last entry equal
// to value, or -1 (count - 1 when count is negative).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x258380, FindLastIndexOf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t array = arg(ctx, 0), value = arg(ctx, 1);
    setReg64(ctx, 7, reg64(ctx, 4));
    int32_t i = static_cast<int32_t>(g.ld32(array + 4u));
    while (i > 0)
    {
        i--;
        const uint32_t at = g.ld32(array) + (static_cast<uint32_t>(i) << 2);
        const uint32_t entry = g.ld32(at);
        setReg(ctx, 3, at);
        setReg(ctx, 4, entry);
        if (entry == value)
        {
            setReg(ctx, 6, static_cast<uint32_t>(i));
            return ret(ctx, static_cast<uint32_t>(i));
        }
    }
    i--;
    setReg(ctx, 6, static_cast<uint32_t>(i));
    return ret(ctx, static_cast<uint32_t>(i));
}
