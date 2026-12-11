// 0x1B3D68 RotatePoints4_26C3A0(points, angle f12, scale f13): rotates the 4 points {x, y} (0x40 bytes apart) about
// their centre by angle (cos 0x26C3A0, sin 0x26C590, called cos, sin, sin, cos for each point) and scales by scale,
// with y squashed by k = 0.857 (0.642857 when (0x33830C)+0x198 is set) while rotating: x' = (dx cos - k dy sin) * s +
// cx, y' = (dx sin + k dy cos) * s / k + cy.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B3D68, RotatePoints4_26C3A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pts = arg(ctx, 0);
    const float angle = ctx->f[12], scale = ctx->f[13];
    float sx = 0.0f, sy = 0.0f;
    for (uint32_t k = 0; k < 4; ++k)
    {
        sx = FPU_ADD_S(sx, g.ldf(pts + k * 0x40u));
        sy = FPU_ADD_S(sy, g.ldf(pts + k * 0x40u + 4u));
    }
    const float cy = FPU_MUL_S(sy, 0.25f), cx = FPU_MUL_S(sx, 0.25f);
    const float k = g.ld32(g.ld32(0x33830Cu) + 0x198u) != 0 ? asFloat(0x3F24924Au) : asFloat(0x3F5B6DB7u);
    const float invK = FPU_DIV_S(1.0f, k);
    auto fn = [&](uint32_t addr) {
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, addr);
        return ctx->f[0];
    };
    for (uint32_t i = 0; i < 4; ++i)
    {
        const uint32_t p = pts + i * 0x40u;
        const float dx = FPU_SUB_S(g.ldf(p), cx);
        const float y = g.ldf(p + 4u);
        const float c1 = fn(0x26C3A0u);
        const float dy = FPU_SUB_S(y, cy);
        const float s1 = fn(0x26C590u);
        const float kdy = FPU_MUL_S(dy, k);
        float nx = FPU_ADD_S(FPU_MUL_S(dx, c1), FPU_MUL_S(kdy, FPU_NEG_S(s1)));
        nx = FPU_MUL_S(nx, scale);
        const float s2 = fn(0x26C590u);
        float ny = FPU_MUL_S(dx, s2);
        const float c2 = fn(0x26C3A0u);
        nx = FPU_ADD_S(nx, cx);
        ctx->f[0] = FPU_MUL_S(kdy, c2);
        g.stf(p, nx);
        ny = FPU_ADD_S(ny, ctx->f[0]);
        ny = FPU_ADD_S(FPU_MUL_S(FPU_MUL_S(ny, scale), invK), cy);
        g.stf(p + 4u, ny);
    }
    retVoid(ctx);
}
