// 0x2736B0 SetGpWord707C_2736B0(value): the word at gp - 0x707C = value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2736B0, SetGpWord707C_2736B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t value = arg(ctx, 0);
    g.st32(gp - 0x707C, value);
    retVoid(ctx);
}
