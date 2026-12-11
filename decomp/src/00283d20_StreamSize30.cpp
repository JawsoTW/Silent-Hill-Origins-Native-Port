// 0x283D20 StreamSize30(obj): 0xC when the count at +0x30 is 0, else 0xC + the word at +0 + 2 * (+0x30) + 2 * (+0x34).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x283D20, StreamSize30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t count = g.ld32(obj + 0x30u);
    setReg64(ctx, 3, reg64(ctx, 4));
    setReg(ctx, 4, count);
    if (count == 0)
        return ret(ctx, 0xCu);
    const uint32_t total = g.ld32(obj) + (count << 1) + (g.ld32(obj + 0x34u) << 1);
    setReg(ctx, 4, count << 1);
    setReg(ctx, 3, total);
    return ret(ctx, total + 0xCu);
}
