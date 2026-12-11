// 0x191370 SetFieldE0(obj, value): +0xE0 = value and +0xE4 = 1 (set); returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x191370, SetFieldE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xE0, arg(ctx, 1));
    g.st32(obj + 0xE4, 1);
    ret(ctx, 1);
}
