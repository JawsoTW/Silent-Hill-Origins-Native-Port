// 0x2F6DB8 HasId686340(i, id): 1 if id is one of the 32 words at +0xD0 of record i (0x184 bytes each) of the table
// at 0x686340, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2F6DB8, HasId686340, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t words = 0x686340u + arg(ctx, 0) * 0x184u + 0xD0, id = arg(ctx, 1);
    for (uint32_t i = 0; i < 32; ++i)
        if (g.ld32(words + i * 4) == id)
            return ret(ctx, 1);
    ret(ctx, 0);
}
