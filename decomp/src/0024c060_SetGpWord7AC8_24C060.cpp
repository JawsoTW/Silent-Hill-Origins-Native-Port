// 0x24C060 SetGpWord7AC8_24C060(value): the word at gp - 0x7AC8 = value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24C060, SetGpWord7AC8_24C060, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t value = arg(ctx, 0);
    g.st32(gp - 0x7AC8, value);
    retVoid(ctx);
}
