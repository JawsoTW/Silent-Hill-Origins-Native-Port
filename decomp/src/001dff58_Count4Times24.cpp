// 0x1DFF58 Count4Times24(obj): the word at obj+4 times 0x18 (the byte size of that many 24-byte items).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DFF58, Count4Times24, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 4u) * 0x18u);
}
