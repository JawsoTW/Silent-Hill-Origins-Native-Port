// 0x2AD350 TryAddToSet (set, obj): obj when it is already in its owner's bitmap (+0x24 -> +0x60, bit +0x20); else, when the set has
// room (+0x4C below +0x48) and obj's vtable +0x10 slot accepts, sets the bit in set->+0x60, counts it, clears the warning flag
// gp-0x7624 and returns obj; else sets that flag and returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x2AD350, TryAddToSet, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 5);
    const uint32_t set = arg(ctx, 0), obj = static_cast<uint32_t>(obj64);
    const uint32_t owner = g.ld32(obj + 0x24);
    if (owner != 0)
    {
        const uint32_t bit = g.ld16(obj + 0x20);
        if ((g.ld32(g.ld32(owner + 0x60) + (bit >> 5) * 4) & (1u << (bit & 31))) != 0)
        {
            setReg64(ctx, 2, obj64);
            retVoid(ctx);
            return;
        }
        setReg(ctx, 5, g.ld32(owner + 0x60)); // left in a1 by the bit test
    }
    if (!(g.ld32(set + 0x4C) < g.ld32(set + 0x48)))
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, obj64);
    jal(rdram, ctx, runtime, g.ld32(g.ld32(obj) + 0x10));
    if (reg64(ctx, 2) == 0)
    {
        if (g.ld32(0x6BB070u - 0x7624u) == 0)
            g.st32(0x6BB070u - 0x7624u, 1);
        ret(ctx, 0);
        return;
    }
    const uint32_t bit = g.ld16(obj + 0x20);
    const uint32_t word = g.ld32(set + 0x60) + (bit >> 5) * 4;
    g.st32(word, g.ld32(word) | (1u << (bit & 31)));
    g.st32(0x6BB070u - 0x7624u, 0);
    g.st32(set + 0x4C, g.ld32(set + 0x4C) + 1);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
