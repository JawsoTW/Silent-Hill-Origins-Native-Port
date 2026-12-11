// 0x24F1E8 RwStrrchr(text, c) (RenderWare stringFuncs rwstrrchr): the last place in text holding the character c
// (as a signed byte; c 0 finds the terminator), or NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24F1E8, RwStrrchr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int8_t c = static_cast<int8_t>(static_cast<uint8_t>(arg(ctx, 1)));
    uint64_t at = reg64(ctx, 4), found = 0;
    int8_t ch;
    do
    {
        ch = static_cast<int8_t>(g.ld8(static_cast<uint32_t>(at)));
        if (ch == c)
            found = at;
        at = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(at) + 1u)));
    } while (ch != 0);
    setReg64(ctx, 4, at);
    setReg(ctx, 5, static_cast<uint32_t>(static_cast<int32_t>(c)));
    setReg(ctx, 3, static_cast<uint32_t>(static_cast<int32_t>(ch)));
    setReg64(ctx, 6, found);
    setReg64(ctx, 2, found);
    ctx->pc = reg(ctx, 31);
}
