// 0x2817C8 SetSlotMode(obj): r = *(obj + the offset at gp-0x77E8). If r->+0x80 is 3, the 64-bit word at r+0x68 =
// (r->+0x4C ? 0x58 : 0x80_00000068); otherwise the one at r+0x28 = (r->+0xC ? 0x58 : 0x80_00000068). Returns the
// flag word it looked at.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2817C8, SetSlotMode, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x77E8u));
    const bool three = g.ld32(r + 0x80) == 3;
    const uint32_t flag = g.ld32(r + (three ? 0x4C : 0xC));
    g.st64(r + (three ? 0x68 : 0x28), flag != 0 ? 0x58ull : 0x8000000068ull);
    ret(ctx, flag);
}
