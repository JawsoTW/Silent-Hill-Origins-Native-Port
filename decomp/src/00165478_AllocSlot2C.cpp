// 0x165478 AllocSlot2C(obj): the first free (+0 is 0) 0x2C-byte slot from obj+0x100C among the obj+0x648C in use; if
// none, the next one (the count goes up by one). Returns its address.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x165478, AllocSlot2C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint64_t idx = ~0ull;
    if (g.ld32(obj + 0x648C) != 0)
    {
        if (g.ld32(obj + 0x100C) == 0)
            idx = 0;
        else
            for (uint64_t i = 1; i < sext(g.ld32(obj + 0x648C)); ++i) // re-read each time, compared as 64-bit registers
                if (g.ld32(static_cast<uint32_t>(i) * 0x2Cu + obj + 0x100C) == 0)
                {
                    idx = i;
                    break;
                }
    }
    uint32_t k = static_cast<uint32_t>(idx);
    if (idx == ~0ull)
    {
        k = g.ld32(obj + 0x648C);
        g.st32(obj + 0x648C, k + 1);
    }
    ret(ctx, obj + (k * 0x2Cu + 0x100C));
}
