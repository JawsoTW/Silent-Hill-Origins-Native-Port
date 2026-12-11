// 0x1ABCA8 NearestOnPath_1ABCA8(out, obj, point, index, t0 = best*, t1 = near*): returns (in out) the point on the
// path segment from point index-1 to point index (0x1ABFC8 on the path at obj +0x60; only when index-1 is a real
// segment, i.e. index >= 1 and index-1 < count-1) nearest to the given point, else (0, 0, 0). The segment parameter
// is clamped to 0 .. 1 and never goes below *best, which it updates; *near is set to 1 when it reaches 0.85 (it is
// cleared first). The vectors are built through stack temporaries as the original does.
// The function list runs this entry on into the next functions; only this first function is written here.
// dst = a op b, component by component
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1ABCA8, NearestOnPath_1ABCA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), obj = arg(ctx, 1), point = arg(ctx, 2), index = arg(ctx, 3);
    const uint32_t best = static_cast<uint32_t>(reg64(ctx, 8)), nearFlag = static_cast<uint32_t>(reg64(ctx, 9));
    Frame f(ctx, 0x100);
    {
        uint64_t q[16];
        std::memcpy(q, &ctx->r[16], 128);
        const uint32_t slots[8] = {0xF0u, 0xE0u, 0xD0u, 0xC0u, 0xB0u, 0xA0u, 0x90u, 0x80u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x70u), reg64(ctx, 31));
    }
    const uint32_t result = f.at(0x0u), from = f.at(0x10u), to = f.at(0x20u), along = f.at(0x30u);
    const uint32_t t40 = f.at(0x40u), t50 = f.at(0x50u), t60 = f.at(0x60u);
    auto copy3 = [&](uint32_t dst, uint32_t src)
    {
        for (uint32_t k = 0; k < 12; k += 4)
            g.st32(dst + k, g.ld32(src + k));
    };
    auto sub3 = [&](uint32_t dst, uint32_t a, uint32_t b)
    {
        for (uint32_t k = 0; k < 12; k += 4)
            g.stf(dst + k, FPU_SUB_S(g.ldf(a + k), g.ldf(b + k)));
    };
    g.st32(result + 0x8u, 0);
    g.st32(result + 0x4u, 0);
    g.st32(result + 0x0u, 0);
    g.st32(nearFlag, 0);
    const uint32_t path = obj + 0x60u;
    uint32_t segment = index - 1u;
    while (segment < index && segment < g.ld32(path + 0x1000u) - 1u)
    {
        copy3(from, call(rdram, ctx, runtime, 0x1ABFC8u, {path, segment}));
        ++segment;
        setReg(ctx, 6, g.ld32(from + 8u)); // a2 keeps the first point's last word
        copy3(to, call(rdram, ctx, runtime, 0x1ABFC8u, {path, segment}));
        sub3(t40, to, from);
        copy3(along, t40);
        sub3(t50, point, from);
        copy3(t40, t50);
        const float dx = g.ldf(along + 0u), dy = g.ldf(along + 4u), dz = g.ldf(along + 8u);
        const float ex = g.ldf(t40 + 0u), ey = g.ldf(t40 + 4u), ez = g.ldf(t40 + 8u);
        const float length2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
        const float dot = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(ex, dx), FPU_MUL_S(ey, dy)), FPU_MUL_S(ez, dz));
        float t = FPU_DIV_S(dot, length2);
        if (setCC(ctx, FPU_C_LT_S(t, 0.0f)))
            t = 0.0f;
        else if (setCC(ctx, FPU_C_LT_S(1.0f, t)))
            t = 1.0f;
        if (setCC(ctx, FPU_C_LT_S(g.ldf(best), t)))
            g.stf(best, t);
        else
            t = g.ldf(best);
        for (uint32_t k = 0; k < 12; k += 4)
            g.stf(t60 + k, FPU_MUL_S(g.ldf(along + k), t));
        copy3(t50, t60);
        for (uint32_t k = 0; k < 12; k += 4)
            g.stf(t60 + k, FPU_ADD_S(g.ldf(from + k), g.ldf(t50 + k)));
        copy3(t40, t60);
        ctx->f[0] = 0.85f;
        copy3(result, t40);
        if (setCC(ctx, FPU_C_LE_S(asFloat(0x3F59999Au), t)))
            g.st32(nearFlag, 1);
    }
    copy3(out, result);
    ret(ctx, out);
}
