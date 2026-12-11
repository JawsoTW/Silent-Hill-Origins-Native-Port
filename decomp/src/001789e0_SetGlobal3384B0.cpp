// 0x1789E0 SetGlobal3384B0(obj, off): the word at 0x3384B0 = obj+0xC8 when off is 0, else 0 (v0 keeps the upper half
// of the address).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1789E0, SetGlobal3384B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(0x3384B0u, reg64(ctx, 5) == 0 ? g.ld32(obj + 0xC8) : 0);
    ret(ctx, 0x340000u);
}
