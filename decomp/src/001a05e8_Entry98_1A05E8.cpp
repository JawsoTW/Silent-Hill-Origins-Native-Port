// 0x1A05E8 Entry98_1A05E8(obj, i): 0x98-byte entry i of obj's table (word at (word at obj+0x804) + 8); i = -1 means
// the current one (index at obj+0x80C). The -1 test is on the whole 64-bit register, as the game's beql.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A05E8, Entry98_1A05E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t i = arg(ctx, 1);
    if (reg64(ctx, 5) == ~0ull)
        i = g.ld32(obj + 0x80Cu);
    ret(ctx, g.ld32(g.ld32(obj + 0x804u) + 8u) + i * 0x98u);
}
