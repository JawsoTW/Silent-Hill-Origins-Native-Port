// 0x2F7F78 FindIn7214C8(id): the number (0 or 1) of the in-use entry of the 2-entry table at 0x7214C8 (36 bytes each,
// in use = +0 set) whose +4 is id, else -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2F7F78, FindIn7214C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t id = arg(ctx, 0);
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t e = 0x7214C8u + i * 0x24;
        if (g.ld32(e) != 0 && g.ld32(e + 4) == id)
            return ret(ctx, i);
    }
    ret(ctx, 0xFFFFFFFFu);
}
