// 0x136D18 IsHeld_136D18(player): a method (vtable 0x68E054; funcs2 starts it 2 words early, a dead tail): 1 when
// Check1A0A00IfBit6_126D98 says so or +0x1B5C is set, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x136D18, IsHeld_136D18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    uint32_t held = 0;
    if (call(rdram, ctx, runtime, 0x126D98u, {self}) != 0 || g.ld32(self + 0x1B5C) != 0)
        held = 1;
    ret(ctx, held);
}
