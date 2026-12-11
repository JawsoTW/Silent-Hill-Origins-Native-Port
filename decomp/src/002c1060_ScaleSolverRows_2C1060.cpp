// 0x2C1060 ScaleSolverRows_2C1060(&rows, &lo, &hi, &loB, &hiB, &diag, &rhs, &out, [stack] &frames, f12 k): the
// nine arguments point at 12-byte array descriptors (+0 the array, +4 the count); the function copies them to its
// stack (the first as 16 bytes). For each of the out count rows i (row blocks of 0x100 at rows +0 + 256i: four
// sub-rows of 0x40, each four 3-vectors; bodies at block +0xC and +0x2C, -1 none): each sub-row c's squared length
// is summed through TransformTableEntry_2C0F60 (table = the rows descriptor, out at sp+0x90, the body's frame from
// frames + 0x30 x id, t1 = 0 for the first body, 1 for the second), plus k x diag[i][c]. Each nonzero sum s
// becomes 1 / sqrt(s) (r), and s x r is kept as well. The sub-row is scaled by r; the limits lo/loB (unless equal
// to the constant at 0x6B3B10) and hi/hiB (unless equal to 0x6B3B14) by s x r; diag by r squared; rhs and out by
// r. v0 is left at &diag[last], or the stack argument with no rows; f0 at the last product.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2C1060, ScaleSolverRows_2C1060, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x1A0);
    auto at = [&](uint32_t off) { return frame.at(off); };
    const float k = ctx->f[12];
    // the descriptors' copies: rows +0 (16 bytes), lo +0x10, hi +0x20, loB +0x30, hiB +0x40, diag +0x50, rhs +0x60,
    // out +0x70, frames +0x80
    auto copy12 = [&](uint32_t from, uint32_t to) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };
    g.stu64(at(0), g.ldu64(arg(ctx, 0)));
    g.stu64(at(8), g.ldu64(arg(ctx, 0) + 8));
    const uint32_t framesAt = g.ld32(at(0x1A0));
    copy12(arg(ctx, 1), at(0x10));
    copy12(arg(ctx, 2), at(0x20));
    copy12(arg(ctx, 3), at(0x30));
    copy12(arg(ctx, 4), at(0x40));
    copy12(arg(ctx, 5), at(0x50));
    g.st32(at(0xD0), at(0x50));
    copy12(arg(ctx, 6), at(0x60));
    g.st32(at(0xD4), at(0x60));
    g.st32(at(0xD8), at(0x70));
    copy12(arg(ctx, 7), at(0x70));
    copy12(framesAt, at(0x80));
    g.st32(at(0xDC), at(0x80));
    const uint32_t count = g.ld32(at(0x74));
    g.st32(at(0xE0), count);
    if (count == 0)
    {
        ret(ctx, framesAt);
        return;
    }
    const uint32_t entry = at(0x90), sums = at(0xB0), scaled = at(0xC0);
    const float lowFree = g.ldf(0x6B3B10u), highFree = g.ldf(0x6B3B14u);
    float f0 = 0.0f;
    uint32_t i = 0;
    do
    {
        for (uint32_t o = 0; o < 0x20; o += 4)
            g.st32(sums + o, 0);
        g.st32(at(0xE4), i * 256);
        const uint32_t block = g.ld32(at(0)) + i * 256;
        const int32_t bodyA = static_cast<int32_t>(g.ld32(block + 0xC));
        const int32_t bodyB = static_cast<int32_t>(g.ld32(block + 0x2C));
        // each sub-row's squared length, per body
        auto addBody = [&](int32_t body, uint32_t which) {
            const uint32_t bodyFrame = g.ld32(g.ld32(at(0xDC))) + static_cast<uint32_t>(body) * 0x30;
            for (uint32_t c = 0; c < 4; ++c)
            {
                call(rdram, ctx, runtime, 0x2C0F60u, {at(0), entry, bodyFrame, i, c, which});
                const float x0 = g.ldf(entry), x1 = g.ldf(entry + 4), x2 = g.ldf(entry + 8);
                const float y0 = g.ldf(entry + 0x10), y1 = g.ldf(entry + 0x14), y2 = g.ldf(entry + 0x18);
                float sq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x0, x0), FPU_MUL_S(x1, x1)), FPU_MUL_S(x2, x2));
                sq = FPU_ADD_S(FPU_ADD_S(FPU_ADD_S(sq, FPU_MUL_S(y0, y0)), FPU_MUL_S(y1, y1)), FPU_MUL_S(y2, y2));
                g.stf(sums + 4 * c, FPU_ADD_S(g.ldf(sums + 4 * c), sq));
            }
        };
        if (bodyA != -1)
            addBody(bodyA, 0);
        if (bodyB != -1)
            addBody(bodyB, 1);
        const uint32_t diag = g.ld32(at(0x50)) + i * 16;
        for (uint32_t c = 0; c < 4; ++c)
            g.stf(sums + 4 * c, FPU_ADD_S(g.ldf(sums + 4 * c), FPU_MUL_S(k, g.ldf(diag + 4 * c))));
        for (uint32_t c = 0; c < 4; ++c)
        {
            const float s = g.ldf(sums + 4 * c);
            if (!setCC(ctx, FPU_C_EQ_S(s, 0.0f)))
            {
                const float r = FPU_RSQRT_S(1.0f, s);
                g.stf(sums + 4 * c, r);
                g.stf(scaled + 4 * c, FPU_MUL_S(s, r));
            }
        }
        // the sub-rows
        const uint32_t rowBlock = g.ld32(at(0)) + g.ld32(at(0xE4));
        for (uint32_t c = 0; c < 4; ++c)
            for (uint32_t v = 0; v < 4; ++v)
                for (uint32_t o = 0; o < 12; o += 4)
                {
                    const uint32_t a = rowBlock + 0x40 * c + 0x10 * v + o;
                    g.stf(a, FPU_MUL_S(g.ldf(a), g.ldf(sums + 4 * c)));
                }
        // the limits, unless free
        auto limits = [&](uint32_t descAt, float free) {
            for (uint32_t c = 0; c < 4; ++c)
            {
                const uint32_t a = g.ld32(descAt) + i * 16 + 4 * c;
                const float v = g.ldf(a);
                if (!setCC(ctx, FPU_C_EQ_S(v, free)))
                    g.stf(a, FPU_MUL_S(v, g.ldf(scaled + 4 * c)));
            }
        };
        limits(at(0x10), lowFree);
        limits(at(0x20), highFree);
        limits(at(0x30), lowFree);
        limits(at(0x40), highFree);
        // diag by r squared, rhs and out by r
        const uint32_t d = g.ld32(g.ld32(at(0xD0))) + i * 16;
        const uint32_t rhs = g.ld32(g.ld32(at(0xD4))) + i * 16, out = g.ld32(g.ld32(at(0xD8))) + i * 16;
        for (uint32_t c = 0; c < 4; ++c)
        {
            const float r = g.ldf(sums + 4 * c);
            g.stf(d + 4 * c, FPU_MUL_S(g.ldf(d + 4 * c), FPU_MUL_S(r, r)));
        }
        for (uint32_t c = 0; c < 4; ++c)
            g.stf(rhs + 4 * c, FPU_MUL_S(g.ldf(rhs + 4 * c), g.ldf(sums + 4 * c)));
        for (uint32_t c = 0; c < 4; ++c)
        {
            f0 = FPU_MUL_S(g.ldf(out + 4 * c), g.ldf(sums + 4 * c));
            g.stf(out + 4 * c, f0);
        }
        setReg(ctx, 2, d);
        ++i;
    } while (i != g.ld32(at(0xE0)));
    ctx->f[0] = f0;
    retVoid(ctx);
}
