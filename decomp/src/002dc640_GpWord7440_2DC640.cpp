// 0x2DC640 GpWord7440_2DC640(): the word at gp - 0x7440.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DC640, GpWord7440_2DC640, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    ret(ctx, g.ld32(gp - 0x7440));
}
