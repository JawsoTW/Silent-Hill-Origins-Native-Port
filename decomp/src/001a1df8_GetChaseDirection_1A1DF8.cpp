// 0x1A1DF8 GetChaseDirection_1A1DF8(chaser, target, out): sets chaser +0x1284 to "not target +0x2D84"; with a path
// (+0x1334) that UpdatePath_1AACE8 (+0x10, +0x1230) still follows, writes a direction to out and returns 1: the
// path's
// +0x1250 flattened (y 0) and normalized when it is not zero, else (when the point +0x1360 is more than 1 away from
// the
// target's flattened, normalized position, as the game computes it) the way to that point, flattened and normalized;
// each falls back to the target's facing (GetPart30_13C3C0, flattened, normalized, or (0, 0, 1)). Otherwise returns
// 0.
// Leaves in f0 what the game does (the last x written, or the sums it compared).PS2RECOMP-QUIRK: the compares follow
// IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A1DF8, GetChaseDirection_1A1DF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0), target = arg(ctx, 1), out = arg(ctx, 2);
    const Frame frame(ctx, 0xD0);
    const uint32_t facing = frame.at(0), v10 = frame.at(0x10), v20 = frame.at(0x20), v30 = frame.at(0x30);
    const uint32_t v40 = frame.at(0x40), v50 = frame.at(0x50), v60 = frame.at(0x60), v70 = frame.at(0x70);
    // 12 bytes as the game copies them: a doubleword into register lo, the last word into register hi
    auto copy3 = [&](uint32_t dst, uint32_t src, int lo, int hi) {
        const uint64_t first = g.ldu64(src);
        const uint32_t last = g.ld32(src + 8);
        setReg64(ctx, lo, first);
        setReg(ctx, hi, last);
        g.stu64(dst, first);
        g.st32(dst + 8, last);
    };
    auto flatSquared = [&](uint32_t v) { // x x + 0 + z z, y taken as the 0 just stored
        return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(v), g.ldf(v)), 0.0f), FPU_MUL_S(g.ldf(v + 8), g.ldf(v + 8)));
    };
    auto squared = [&](uint32_t v) {
        return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(v), g.ldf(v)), FPU_MUL_S(g.ldf(v + 4), g.ldf(v + 4))),
                         FPU_MUL_S(g.ldf(v + 8), g.ldf(v + 8)));
    };
    // v / |v| (by Dot3), or v x |v| when the length is 0; f0 left at the new x
    auto normalize = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float len = FPU_SQRT_S(ctx->f[0]);
        const float k = setCC(ctx, FPU_C_LT_S(0.0f, len)) ? FPU_DIV_S(1.0f, len) : len;
        const float x = FPU_MUL_S(g.ldf(v), k), y = FPU_MUL_S(g.ldf(v + 4), k), z = FPU_MUL_S(g.ldf(v + 8), k);
        g.stf(v, x);
        g.stf(v + 4, y);
        g.stf(v + 8, z);
        ctx->f[0] = x;
    };
    // v flattened and normalized, or the fallback when it has no length on the ground plane
    auto flatten = [&](uint32_t v, uint32_t fallback, int lo, int hi) {
        g.stf(v + 4, 0.0f);
        const float n = flatSquared(v);
        ctx->f[0] = n;
        if (setCC(ctx, FPU_C_EQ_S(n, 0.0f)))
            copy3(v, fallback, lo, hi);
        else
            normalize(v);
    };

    g.st32(self + 0x1284, g.ld32(target + 0x2D84) ^ 1);
    if (g.ld32(self + 0x1334) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x1AACE8u, {self + 0x10, self + 0x1230}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t body = target + 0x40;
    // the target's facing on the ground, or (0, 0, 1)
    copy3(v10, call(rdram, ctx, runtime, 0x13C3C0u, {body}), 3, 4);
    g.stf(v10 + 4, 0.0f);
    g.st32(v20, 0);
    g.st32(v20 + 4, 0);
    g.stf(v20 + 8, 1.0f);
    flatten(v10, v20, 2, 3);
    copy3(facing, v10, 6, 2);

    // the path's own direction
    copy3(v10, self + 0x1250, 5, 6);
    {
        const float n = squared(v10);
        ctx->f[0] = n;
        if (setCC(ctx, FPU_C_LT_S(0.0f, n)))
        {
            copy3(v30, v10, 4, 5);
            copy3(v40, facing, 3, 4);
            flatten(v30, v40, 2, 3);
            copy3(v20, v30, 6, 2);
            copy3(out, v20, 5, 6);
            ret(ctx, 1);
            return;
        }
    }

    // toward the point +0x1360, from the target's position flattened and normalized
    copy3(v30, call(rdram, ctx, runtime, 0x13C330u, {body}), 5, 6);
    g.st32(v40, 0);
    g.st32(v40 + 4, 0);
    g.stf(v40 + 8, 1.0f);
    flatten(v30, v40, 5, 6);
    copy3(v20, v30, 4, 5);
    copy3(v30, self + 0x1360, 3, 4);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(v50 + o, FPU_SUB_S(g.ldf(v30 + o), g.ldf(v20 + o)));
    copy3(v40, v50, 2, 3);
    {
        const float n = squared(v40);
        ctx->f[0] = n;
        if (!setCC(ctx, FPU_C_LT_S(1.0f, n)))
        {
            ret(ctx, 0);
            return;
        }
    }
    copy3(v60, v40, 6, 2);
    copy3(v70, facing, 5, 6);
    flatten(v60, v70, 4, 5);
    copy3(v50, v60, 3, 4);
    copy3(out, v50, 3, 4);
    ret(ctx, 1);
}
