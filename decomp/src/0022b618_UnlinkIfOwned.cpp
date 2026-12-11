// 0x22B618 UnlinkIfOwned(object) (RenderWare): if the object has an owner (+4), takes it off the owner's list (link
// next +8, prev +0xC). v0 is left as the game leaves it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22B618, UnlinkIfOwned, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(object);
    setReg64(ctx, 5, object);
    setReg(ctx, 2, g.ld32(o + 4u));
    if (reg64(ctx, 2) != 0)
    {
        g.st32(g.ld32(o + 0xCu), g.ld32(o + 8u));
        setReg(ctx, 4, g.ld32(o + 0xCu));
        setReg(ctx, 2, g.ld32(o + 8u));
        g.st32(g.ld32(o + 8u) + 4u, g.ld32(o + 0xCu));
    }
    ctx->pc = reg(ctx, 31);
}
