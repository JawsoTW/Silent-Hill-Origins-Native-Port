// 0x1A4E08 RemoveValue_At0(obj, value): as 0x1A48C0 with the count at +0 and the words from +4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A4E08, RemoveValue_At0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t value = reg64(ctx, 5);
    const uint32_t words = obj + 4u;
    uint64_t count = sext(g.ld32(obj));
    if (count == 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint64_t i = 0;;)
    {
        const uint32_t slot = words + static_cast<uint32_t>(i) * 4u;
        if (sext(g.ld32(slot)) == value)
        {
            g.st32(slot, g.ld32(words + (static_cast<uint32_t>(count) - 1u) * 4u));
            const uint32_t last = words + (g.ld32(obj) - 1u) * 4u;
            g.st32(last, 0);
            g.st32(obj, g.ld32(obj) - 1u);
            ret(ctx, last);
            return;
        }
        count = sext(g.ld32(obj));
        if (!(++i < count))
            break;
    }
    ret(ctx, 0);
}
