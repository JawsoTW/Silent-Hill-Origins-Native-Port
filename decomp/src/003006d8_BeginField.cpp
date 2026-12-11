// 0x3006D8 BeginField (dec, out, &mode, pair, &flags): marks the current field (dec->+0x820) of dec (+0x6DC of its 0x140-byte record = 1)
// and +0x1C0 = 1; for a structure (+0x160) of 2 clears out's +0, +0x14, +0x10, +4; mode = 2 for picture type (+0x184)
// 3, else 1 and both words of pair = (type == 2); for structure 1, reports 0x6B0890 (0x2FDD70(dec, ...)) and returns 0,
// else 1; bit 0 of flags is cleared
#include "decomp_d.h"

PS2X_DECOMP(0x3006D8, BeginField, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0), out = arg(ctx, 1), mode = arg(ctx, 2), pair = arg(ctx, 3), flags = arg(ctx, 4);
    const uint32_t field = g.ld32(dec + 0x820) * 0x140u;
    g.st32(field + dec + 0x6DC, 1);
    g.st32(dec + 0x1C0, 1);
    if (g.ld32(dec + 0x160) == 2)
    {
        g.st32(out, 0);
        g.st32(out + 0x14, 0);
        g.st32(out + 0x10, 0);
        g.st32(out + 4, 0);
    }
    if (g.ld32(dec + 0x184) != 3)
    {
        g.st32(mode, 1);
        const uint32_t frame = g.ld32(dec + 0x184) == 2;
        g.st32(pair, frame);
        g.st32(pair + 4, frame);
    }
    else
        g.st32(mode, 2);
    uint32_t result = 1;
    if (g.ld32(dec + 0x160) == 1)
    {
        setReg(ctx, 8, 2); // the game's t0-t2 at this (variadic) call
        setReg(ctx, 9, 1);
        setReg(ctx, 10, field);
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0890u});
        result = 0;
    }
    g.st32(flags, g.ld32(flags) & ~1u);
    ret(ctx, result);
}
