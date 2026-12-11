// 0x126A20 SetFieldF58_126A20(obj, value): the word at +0xF58 of the object = value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126A20, SetFieldF58_126A20, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0xF58, value);
    retVoid(ctx);
}
