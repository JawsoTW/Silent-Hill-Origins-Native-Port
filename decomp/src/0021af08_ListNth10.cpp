// 0x21AF08 ListNth10(list, n): from list+4, follows +0x10 n times, then returns that node's +0xC.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21AF08, ListNth10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t node = g.ld32(arg(ctx, 0) + 4);
    if (static_cast<int64_t>(reg64(ctx, 5)) > 0) // the EE tests the whole register first, then counts the low 32 bits
    {
        int32_t n = static_cast<int32_t>(arg(ctx, 1));
        do
        {
            --n;
            node = g.ld32(node + 0x10);
        } while (n > 0);
    }
    ret(ctx, g.ld32(node + 0xC));
}
