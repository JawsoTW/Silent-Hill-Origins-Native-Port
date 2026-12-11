// 0x10E8E0 IsIdle13E8(obj): 1 when obj's +0x13E8 is set and +0x1354 is 0, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10E8E0, IsIdle13E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x13E8) != 0 && g.ld32(obj + 0x1354) == 0 ? 1u : 0u);
}
