// 0x1A7090 SameKey_1A7090(obj, key): 1 when the word at key equals obj +0xC, else 0. (funcs2 starts it 2 words early, a dead
// tail.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A7090, SameKey_1A7090, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mine = g.ld32(arg(ctx, 0) + 0xCu);
    setReg(ctx, 3, mine);
    ret(ctx, g.ld32(arg(ctx, 1)) == mine ? 1u : 0u);
}
