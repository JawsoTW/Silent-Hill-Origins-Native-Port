// 0x321CC0 InvalidateDCache (start, end): 0x321C18 on the 64-byte aligned range with interrupts off (0x326E90; back on through a
// tail jump to 0x326EE0 when they were on)
#include "decomp_d.h"

PS2X_DECOMP(0x321CC0, InvalidateDCache, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t start = reg64(ctx, 4), end = reg64(ctx, 5); // kept whole in s2 / s1
    bool wasOn;
    {
        const Frame frame(ctx, 0x40);
        wasOn = (ctx->cop0_status & 0x10000u) != 0;
        if (wasOn)
            jal(rdram, ctx, runtime, 0x326E90u);
        setReg64(ctx, 5, end & ~0x3Full);
        setReg64(ctx, 4, start & ~0x3Full);
        jal(rdram, ctx, runtime, 0x321C18u);
    }
    if (wasOn)
    {
        tailJump(ctx, 0x326EE0u);
        return;
    }
    retVoid(ctx);
}
