// 0x183EE8 ClearField9C_183EE8(obj): the word at +0x9C of the object = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x183EE8, ClearField9C_183EE8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x9C, 0);
    retVoid(ctx);
}
