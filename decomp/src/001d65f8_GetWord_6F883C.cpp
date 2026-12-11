// 0x1D65F8 GetWord_6F883C(): the word at 0x6F883C.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D65F8, GetWord_6F883C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x6F883Cu));
}
