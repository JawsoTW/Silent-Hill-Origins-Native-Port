// 0x2D2E08 BeginAndRunEffect (fx, a1, a2, a3, t0, t1, t2): fx->+0x84 = 0; 0x2D2910(fx->+0x70, a1, a2, the word 0xC018 into the bank
// fx->+0x70->+0->+0, t3 = 0x8000), then 0x2CB858(fx, fx->+0x80, fx->+0x84, a3, t0, t1, t2); returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2D2E08, BeginAndRunEffect, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t fx64 = reg64(ctx, 4), a3 = reg64(ctx, 7), t0 = reg64(ctx, 8), t1 = reg64(ctx, 9), t2 = reg64(ctx, 10);
    const uint32_t fx = static_cast<uint32_t>(fx64);
    g.st32(fx + 0x84, 0);
    const uint32_t src = g.ld32(fx + 0x70);
    const uint32_t bank = g.ld32(g.ld32(src)) + 0x8000u;
    setReg(ctx, 4, src);
    setReg(ctx, 7, g.ld32(bank + 0x4018));
    setReg(ctx, 11, 0x8000);
    jal(rdram, ctx, runtime, 0x2D2910u);
    setReg64(ctx, 4, fx64);
    setReg(ctx, 5, g.ld32(fx + 0x80));
    setReg(ctx, 6, g.ld32(fx + 0x84));
    setReg64(ctx, 7, a3);
    setReg64(ctx, 8, t0);
    setReg64(ctx, 9, t1);
    setReg64(ctx, 10, t2);
    jal(rdram, ctx, runtime, 0x2CB858u);
    ret(ctx, 1);
}
