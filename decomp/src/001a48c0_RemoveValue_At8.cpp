// 0x1A48C0 RemoveValue_At8(obj, value): obj {+8 count, +0xC words}: the first word equal to value is replaced by the
// last one, the last becomes 0 and the count goes down; returns the last slot's address (0 when value is not
// there; v0 unchanged when the count is 0). The count is read again where the game does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A48C0, RemoveValue_At8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t value = reg64(ctx, 5);
    const uint32_t words = obj + 0xCu;
    uint64_t count = sext(g.ld32(obj + 8u));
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
            const uint32_t last = words + (g.ld32(obj + 8u) - 1u) * 4u;
            g.st32(last, 0);
            g.st32(obj + 8u, g.ld32(obj + 8u) - 1u);
            ret(ctx, last);
            return;
        }
        count = sext(g.ld32(obj + 8u));
        if (!(++i < count))
            break;
    }
    ret(ctx, 0);
}
