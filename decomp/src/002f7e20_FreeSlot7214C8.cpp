// 0x2F7E20 FreeSlot7214C8(): the number (0 or 1) of the first unused entry (+0 is 0) of the 36-byte table at
// 0x7214C8, or -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2F7E20, FreeSlot7214C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (int32_t i = 0; i < 2; ++i)
        if (g.ld32(0x7214C8u + i * 0x24u) == 0)
            return ret(ctx, static_cast<uint32_t>(i));
    ret(ctx, 0xFFFFFFFFu);
}
