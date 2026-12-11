// 0x21AD20 GetAt13880(value): the word at p + 0x13880.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21AD20, GetAt13880, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, g.ld32(value + 0x13880));
}
