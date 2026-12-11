// 0x1AC388 SteerAround_1AC388(self, other, out, f12 speed, f13 radius): steering away from other's position:
// out = the flat way from other to self (+0..+8), normalized. Farther than 1.5 x radius: returns 0. Else returns 1
// with out scaled by 0.3, unless speed is below 0.0001 and self faces (+0x20, normalized) against out (dot below
// -0.5): then out is the way round, one of out's two flat perpendiculars (right when the cross of self's +0x30
// with out has y below 0, else left); both side points (other + perpendicular x radius) are walked to from other's
// spot in self's cell (+0x44, WalkCells_1A8198 through the cell table at 0x6F81B0) but the answers are not used.
// f0 is left as the game leaves it.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1AC388, SteerAround_1AC388, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0), other = arg(ctx, 1), out = arg(ctx, 2);
    const float speed = ctx->f[12], radius = ctx->f[13];
    const Frame frame(ctx, 0x120);
    auto at = [&](uint32_t off) { return frame.at(off); };
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(dst + o, g.ld32(src + o));
    };
    // v / |v| (by Dot3), or v x |v| when the length is 0
    auto normalize = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float len = FPU_SQRT_S(ctx->f[0]);
        const float k = setCC(ctx, FPU_C_LT_S(0.0f, len)) ? FPU_DIV_S(1.0f, len) : len;
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(v + o), k));
    };
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(at(0x10) + o, FPU_SUB_S(g.ldf(self + o), g.ldf(other + o)));
    copy3(at(0), at(0x10));
    copy3(out, at(0));
    g.st32(out + 4, 0);
    const float x = g.ldf(out), z = g.ldf(out + 8);
    const float flatDist = FPU_SQRT_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), g.ldf(out + 4)), FPU_MUL_S(z, z)));
    normalize(out);
    const float reach = FPU_MUL_S(radius, 1.5f);
    if (!setCC(ctx, FPU_C_LT_S(flatDist, reach)))
    {
        ctx->f[0] = reach;
        ret(ctx, 0);
        return;
    }
    const uint32_t facing = at(0);
    copy3(facing, self + 0x20);
    normalize(facing);
    auto backOff = [&]() {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(out + o, FPU_MUL_S(g.ldf(out + o), asFloat(0x3E99999Au))); // 0.3
        ctx->f[0] = g.ldf(out + 8);
        ret(ctx, 1);
    };
    if (!setCC(ctx, FPU_C_LT_S(speed, asFloat(0x38D1B717u)))) // 0.0001
    {
        backOff();
        return;
    }
    const float ox = g.ldf(out), oy = g.ldf(out + 4), oz = g.ldf(out + 8);
    const float facingDot = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(facing), ox), FPU_MUL_S(g.ldf(facing + 4), oy)),
                                      FPU_MUL_S(g.ldf(facing + 8), oz));
    if (!setCC(ctx, FPU_C_LT_S(facingDot, -0.5f)))
    {
        backOff();
        return;
    }
    const uint32_t right = at(0x10), left = at(0x20), up = at(0x30), cross = at(0x40);
    g.stf(right, oz);
    g.stf(right + 4, oy);
    g.stf(right + 8, -ox);
    g.stf(left, -oz);
    g.stf(left + 4, oy);
    g.stf(left + 8, ox);
    copy3(up, self + 0x30);
    const float ux = g.ldf(up), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
    g.stf(cross + 8, FPU_SUB_S(FPU_MUL_S(ux, oy), FPU_MUL_S(uy, ox)));
    g.stf(cross + 4, FPU_SUB_S(FPU_MUL_S(uz, ox), FPU_MUL_S(ux, oz)));
    g.stf(cross, FPU_SUB_S(FPU_MUL_S(uy, oz), FPU_MUL_S(uz, oy)));
    // the two side points, other + each perpendicular x radius
    const uint32_t sideR = at(0x50), sideL = at(0x60), t70 = at(0x70), t80 = at(0x80);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(t70 + o, FPU_MUL_S(g.ldf(right + o), radius));
    copy3(sideL, t70);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(t70 + o, FPU_ADD_S(g.ldf(other + o), g.ldf(sideL + o)));
    copy3(sideR, t70);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(t80 + o, FPU_MUL_S(g.ldf(left + o), radius));
    copy3(t70, t80);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(t80 + o, FPU_ADD_S(g.ldf(other + o), g.ldf(t70 + o)));
    copy3(sideL, t80);
    const uint32_t table = 0x6F81B0u, index = g.ld16(self + 0x44);
    copy3(t70, other);
    const uint32_t cells = g.ld32(table + 8);
    const uint32_t cell = cells != 0 && index < g.ld32(table + 4) ? cells + index * 0x30 : 0u;
    call(rdram, ctx, runtime, 0x1A8198u, {table, t70, cell, sideR, at(0x90)});
    call(rdram, ctx, runtime, 0x1A8198u, {table, t70, cell, sideL, at(0x90)});
    ctx->f[0] = 0.0f;
    copy3(out, setCC(ctx, FPU_C_LT_S(g.ldf(cross + 4), 0.0f)) ? right : left);
    ret(ctx, 1);
}
