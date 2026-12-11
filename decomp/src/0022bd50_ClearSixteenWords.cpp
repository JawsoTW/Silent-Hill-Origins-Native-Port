// 0x22BD50 ClearSixteenWords(block): zeroes the 16 words at block+0..+0x3C (last first) and returns block.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22BD50, ClearSixteenWords, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t block = reg64(ctx, 4);
    for (int32_t i = 15; i >= 0; --i)
        g.st32(static_cast<uint32_t>(block) + 4u * static_cast<uint32_t>(i), 0);
    setReg(ctx, 5, 0xFFFFFFFFu);
    setReg(ctx, 3, static_cast<uint32_t>(block) - 4u);
    setReg64(ctx, 2, block);
    ctx->pc = reg(ctx, 31);
}
