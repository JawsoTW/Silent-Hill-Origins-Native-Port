// 0x1024A8 Start_1024A8(a, b): when b->+0x1E4 is 0, b->+0x1CC = 0 and func_276498 (0x276498)(a) with the float
// at a->+0->+0xC; then b->+0x1DC = 1; returns a
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1024A8, Start_1024A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a = reg64(ctx, 4);
    const uint32_t b = arg(ctx, 1);
    if (g.ld32(b + 0x1E4) == 0)
    {
        g.st32(b + 0x1CC, 0);
        ctx->f[12] = g.ldf(g.ld32(static_cast<uint32_t>(a)) + 0xC);
        call(rdram, ctx, runtime, 0x276498u);
    }
    g.st32(b + 0x1DC, 1);
    setReg64(ctx, 2, a);
    retVoid(ctx);
}
