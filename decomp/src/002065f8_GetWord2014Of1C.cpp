// 0x2065F8 GetWord2014Of1C(obj): the word at (word obj+0x1C)+0x2014.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2065F8, GetWord2014Of1C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t inner = ld32(rdram, arg(ctx, 0) + 0x1Cu);
    setReg(ctx, 3, inner);
    ret(ctx, ld32(rdram, inner + 0x2014u));
}
