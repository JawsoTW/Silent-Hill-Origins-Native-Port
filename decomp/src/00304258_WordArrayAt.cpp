// 0x304258 WordArrayAt(array, i): array = {in use +0, count +4, words +8}: the address of word i, or 0 if array is
// 0, not in use, or i >= count.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x304258, WordArrayAt, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t array = arg(ctx, 0), i = arg(ctx, 1);
    if (array == 0 || g.ld32(array) == 0 || !(i < g.ld32(array + 4)))
        return ret(ctx, 0);
    ret(ctx, g.ld32(array + 8) + (i << 2));
}
