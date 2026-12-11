// 0x22DCD8 SetByteGp7BFC(value): stores the low byte of value at gp-0x7BFC. v0 is left as it came in.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22DCD8, SetByteGp7BFC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st8(reg(ctx, 28) - 0x7BFCu, static_cast<uint8_t>(reg(ctx, 4)));
    retVoid(ctx);
}
