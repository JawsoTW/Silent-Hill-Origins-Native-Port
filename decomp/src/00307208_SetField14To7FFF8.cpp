// 0x307208 SetField14To7FFF8(obj): obj+0x14 = 0x7FFF8; returns it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x307208, SetField14To7FFF8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x14, 0x7FFF8u);
    ret(ctx, 0x7FFF8u);
}
