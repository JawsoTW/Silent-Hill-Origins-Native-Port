// 0x189D90 GetEntryCWordC0(obj): for i = obj->+0xDC below 2, the word at +0xC0 of entry i (12 bytes each) of obj;
// else 0x26.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x189D90, GetEntryCWordC0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t i = g.ld32(obj + 0xDC);
    if (i >= 2u)
        return ret(ctx, 0x26);
    ret(ctx, g.ld32(i * 12u + obj + 0xC0));
}
