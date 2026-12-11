// 0x1037E8 RemoveId274(obj, id): removes the first of the obj+0x28C words at obj+0x274 equal to id (whole register
// compared): the last word is moved into its place and the count goes down by one (returned). Not found: returns
// count * 4 (0 for an empty list).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1037E8, RemoveId274, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x28C) == 0)
        return ret(ctx, 0);
    uint64_t idx = 0;
    if (sext(g.ld32(obj + 0x274)) != reg64(ctx, 5))
        for (;;)
        {
            ++idx;
            if (!(idx < sext(g.ld32(obj + 0x28C)))) // the count is re-read each time, compared as a 64-bit register
                return ret(ctx, static_cast<uint32_t>(idx) << 2);
            if (sext(g.ld32(obj + 0x274 + (static_cast<uint32_t>(idx) << 2))) == reg64(ctx, 5))
                break;
        }
    const int32_t last = static_cast<int32_t>(g.ld32(obj + 0x28C) - 1);
    if (last > 0 && static_cast<int64_t>(idx) < last)
    {
        const uint32_t from = g.ld32(obj + 0x274 + (static_cast<uint32_t>(last) << 2));
        g.st32(obj + 0x274 + (static_cast<uint32_t>(idx) << 2), from);
    }
    const uint32_t n = g.ld32(obj + 0x28C) - 1;
    g.st32(obj + 0x28C, n);
    ret(ctx, n);
}
