// 0x125608 GetFieldC70_125608(obj): the word at +0xC70 of the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125608, GetFieldC70_125608, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0xC70));
}
