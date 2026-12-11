// 0x2F7FC0 GetSlot7214C8Id(i): the id (+4) of entry i of the 36-byte table at 0x7214C8, or -1 if it isn't in use
// (+0 is 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2F7FC0, GetSlot7214C8Id, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t e = 0x7214C8u + arg(ctx, 0) * 0x24u;
    if (g.ld32(e) == 0)
        return ret(ctx, 0xFFFFFFFFu);
    ret(ctx, g.ld32(e + 4));
}
