// 0x1E34B8 Count4Times48(obj): the word at obj+4 times 0x30 (the byte size of that many 48-byte items).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E34B8, Count4Times48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 4u) * 0x30u);
}
