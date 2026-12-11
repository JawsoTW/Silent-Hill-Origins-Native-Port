// 0x25EA78 WorldForAllWithStats25EA78(data, flags): flags | 0x40000000 go to gp-0x79E8 for the walk. Flag 8 resets a
// cursor (gp-0x79BC = 0x7043D0) and clears the 8 words at 0x7043B0; flag 0x20 clears the counters at gp-0x79E4,
// -0x79DC, -0x79C0, -0x79CC (and -0x79D4 with flag 0x40). Then 0x25E758(the object at 0x730FC8, 0x25EA08, data).
// Afterwards flag 0x20 keeps the maxima (gp-0x79E0 = max(itself, -0x79E4), gp-0x79D8 = max(itself, -0x79DC),
// unsigned) and clears -0x79C8 / -0x79C4 / -0x79C0; flag 8 keeps the most cursor steps (8 bytes each) in gp-0x79D0
// and clears the cursor. Clears gp-0x79E8. Returns data.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25EA78, WorldForAllWithStats25EA78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame
    const uint32_t gp = reg(ctx, 28);
    const uint64_t data = reg64(ctx, 4);
    const uint32_t flags = arg(ctx, 1) | 0x40000000u;
    g.st32(gp - 0x79E8u, flags);
    if (flags & 8u)
    {
        g.st32(gp - 0x79BCu, 0x7043D0u);
        for (uint32_t at = 0x7043CCu; at >= 0x7043B0u; at -= 4u)
            g.st32(at, 0);
    }
    uint32_t now = g.ld32(gp - 0x79E8u);
    if (now & 0x20u)
    {
        g.st32(gp - 0x79E4u, 0);
        g.st32(gp - 0x79DCu, 0);
        g.st32(gp - 0x79C0u, 0);
        g.st32(gp - 0x79CCu, 0);
        if (now & 0x40u)
            g.st32(gp - 0x79D4u, 0);
    }
    call(rdram, ctx, runtime, 0x25E758u, {g.ld32(0x730FC8u), 0x25EA08u, static_cast<uint32_t>(data)});
    now = g.ld32(gp - 0x79E8u);
    if (now & 0x20u)
    {
        if (g.ld32(gp - 0x79E0u) < g.ld32(gp - 0x79E4u))
            g.st32(gp - 0x79E0u, g.ld32(gp - 0x79E4u));
        if (g.ld32(gp - 0x79D8u) < g.ld32(gp - 0x79DCu))
            g.st32(gp - 0x79D8u, g.ld32(gp - 0x79DCu));
        g.st32(gp - 0x79C8u, 0);
        g.st32(gp - 0x79C4u, 0);
        g.st32(gp - 0x79C0u, 0);
    }
    if (g.ld32(gp - 0x79E8u) & 8u)
    {
        const uint32_t steps = (g.ld32(gp - 0x79BCu) - 0x7043D0u) >> 3;
        const bool more = g.ld32(gp - 0x79D0u) < steps;
        g.st32(gp - 0x79BCu, 0);
        if (more)
            g.st32(gp - 0x79D0u, steps);
    }
    g.st32(gp - 0x79E8u, 0);
    setReg64(ctx, 2, data);
    ctx->pc = reg(ctx, 31);
}
