// 0x321A18 sbrk (increment): with interrupts off, moves the heap end (0x687544) on by increment unless that passes the
// limit (0x321300, EndOfHeap): then errno (0x312268) = ENOMEM (12) and -1; returns the old end; interrupts back on
// (ei) when they were
#include "decomp_d.h"

PS2X_DECOMP(0x321A18, sbrk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t increment = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const bool wasOn = (ctx->cop0_status & 0x10000u) != 0;
    if (wasOn)
        do
            ctx->cop0_status &= ~0x10000u; // di; sync.p
        while ((ctx->cop0_status & 0x10000u) != 0);
    const uint32_t newEnd = g.ld32(0x687544u) + increment;
    const uint32_t limit = jal(rdram, ctx, runtime, 0x321300u);
    const uint32_t oldEnd = g.ld32(0x687544u);
    if (limit < newEnd)
    {
        g.st32(jal(rdram, ctx, runtime, 0x312268u), 12);
        setReg(ctx, 3, 12);
        if (wasOn)
            ctx->cop0_status |= 0x10000u; // ei
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    g.st32(0x687544u, newEnd);
    if (wasOn)
        ctx->cop0_status |= 0x10000u; // ei
    ret(ctx, oldEnd);
}
