// 0x1E3E20 Count4Times16(obj): the word at obj+4 times 16 (the byte size of that many 16-byte items).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E3E20, Count4Times16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 4u) << 4);
}
