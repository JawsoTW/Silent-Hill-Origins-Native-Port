// 0x1F2420 CountKeyInList271C(obj, key): walks the list at obj+0x271C (next at +0) and counts the words +4 and +8
// equal to key (each one counts; compared with the whole 64-bit key register, as the game's xor does).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F2420, CountKeyInList271C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t key = reg64(ctx, 5);
    uint32_t n = 0;
    for (uint32_t p = g.ld32(arg(ctx, 0) + 0x271Cu); p != 0;)
    {
        const uint64_t w4 = sext(g.ld32(p + 4u)), w8 = sext(g.ld32(p + 8u));
        p = g.ld32(p);
        if (w4 == key)
            ++n;
        if (w8 == key)
            ++n;
    }
    ret(ctx, n);
}
