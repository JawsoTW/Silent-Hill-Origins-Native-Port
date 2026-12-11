// 0x17B138 SetFieldC4_17B138(obj, value): the word at +0xC4 of the object = value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B138, SetFieldC4_17B138, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 2);
    g.st32(obj + 0xC4, value);
    retVoid(ctx);
}
