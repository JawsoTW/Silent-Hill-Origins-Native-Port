// 0x13BAD8 ToggleBit338418(obj, on): with bit = the word at 0x338418 and mask = *(the word at 0x33841C):
// on (all 64 bits) 0: if bit 2 of the byte obj->+2 is set, 0x1DA868(obj, 0) and the bit is set in mask; on: if the
// bit is set in mask, 0x1DA868(obj, 1) and it is cleared; then bit goes up by one, held at 31; returns obj (the
// whole register)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13BAD8, ToggleBit338418, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4);
    if (reg64(ctx, 5) == 0)
    {
        if (g.ld8(obj + 2) & 4)
        {
            call(rdram, ctx, runtime, 0x1DA868u, {obj, 0});
            const uint32_t bit = g.ld32(0x338418u), mask = g.ld32(0x33841Cu);
            g.st32(mask, g.ld32(mask) | (1u << (bit & 31)));
        }
    }
    else
    {
        const uint32_t mask = g.ld32(0x33841Cu), bit = g.ld32(0x338418u);
        if (g.ld32(mask) & (1u << (bit & 31)))
        {
            setReg64(ctx, 4, objWhole);
            setReg(ctx, 5, 1);
            call(rdram, ctx, runtime, 0x1DA868u);
            const uint32_t m2 = g.ld32(0x33841Cu), b2 = g.ld32(0x338418u);
            g.st32(m2, g.ld32(m2) & ~(1u << (b2 & 31)));
        }
    }
    const uint32_t next = g.ld32(0x338418u) + 1;
    g.st32(0x338418u, next);
    if (next >= 0x20)
        g.st32(0x338418u, 0x1F);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
