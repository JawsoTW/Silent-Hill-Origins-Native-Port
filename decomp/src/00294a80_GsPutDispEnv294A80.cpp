// 0x294A80 GsPutDispEnv294A80(env): sceGsPutDispEnv. Writes the display environment's registers to the GS:
// PMODE (env+0) always; for the GS revision 1 (state +6 == 1) DISPFB2 / DISPLAY2 (+0x10 / +0x18) and +0x20 to
// 0x120000C0; otherwise SMODE2 (+8), DISPFB2 / DISPLAY2 at 0x12000090 / 0x120000A0 and BGCOLOR (+0x20).
// Returns what the game leaves in v0: +0x18 for revision 1, else +0x20.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x294A80, GsPutDispEnv294A80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t env = arg(ctx, 0);
    setReg64(ctx, 16, reg64(ctx, 4));
    const uint32_t state = call(rdram, ctx, runtime, 0x2945E0u, {});
    uint64_t v0;
    g.st64(0x12000000u, g.ld64(env));
    if (static_cast<int16_t>(g.ld16(state + 6u)) == 1)
    {
        g.st64(0x12000070u, g.ld64(env + 0x10u));
        v0 = g.ld64(env + 0x18u);
        g.st64(0x12000080u, v0);
        g.st64(0x120000C0u, g.ld64(env + 0x20u));
    }
    else
    {
        g.st64(0x12000020u, g.ld64(env + 8u));
        g.st64(0x12000090u, g.ld64(env + 0x10u));
        g.st64(0x120000A0u, g.ld64(env + 0x18u));
        v0 = g.ld64(env + 0x20u);
        g.st64(0x120000E0u, v0);
    }
    setReg64(ctx, 2, v0);
    setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
    ctx->pc = reg(ctx, 31);
}
