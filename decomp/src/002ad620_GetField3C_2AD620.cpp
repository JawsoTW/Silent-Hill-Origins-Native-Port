// 0x2AD620 GetField3C_2AD620(obj): the word at +0x3C of the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2AD620, GetField3C_2AD620, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x3C));
}
