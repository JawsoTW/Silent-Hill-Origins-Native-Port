// 0x1A5828 Project_1A5828(line, pt*): builds line first (0x1A54B8) while line+0x18 is 0; returns the dot product of
// (pt - line origin {+0, +4}) with the direction at line+0x10 / +0x14.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A5828, Project_1A5828, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t line = arg(ctx, 0), pt = arg(ctx, 1);
    if (g.ld32(line + 0x18u) == 0)
        call(rdram, ctx, runtime, 0x1A54B8u, {line, pt});
    const float dx = FPU_SUB_S(asFloat(g.ld32(pt)), g.ldf(line));
    const float dy = FPU_SUB_S(asFloat(g.ld32(pt + 4u)), g.ldf(line + 4u));
    setReg64(ctx, 2, (static_cast<uint64_t>(asBits(dy)) << 32) | asBits(dx)); // the 8-byte copy left in v0
    const float ux = g.ldf(line + 0x10u), uy = g.ldf(line + 0x14u);
    ctx->f[1] = FPU_MUL_S(dx, ux);
    ctx->f[2] = g.ldf(line + 4u);
    ctx->f[3] = ux;
    ctx->f[4] = uy;
    fret(ctx, FPU_ADD_S(ctx->f[1], FPU_MUL_S(dy, uy)));
}
