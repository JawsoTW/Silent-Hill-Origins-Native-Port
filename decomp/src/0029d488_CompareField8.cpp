// 0x29D488 CompareField8(obj, p): a+8 - b+8 (a sort compare by the word at +8).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29D488, CompareField8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    ret(ctx, g.ld32(obj + 8) - g.ld32(p + 8));
}
