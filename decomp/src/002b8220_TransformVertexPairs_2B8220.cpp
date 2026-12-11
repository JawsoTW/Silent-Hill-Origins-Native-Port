// 0x2B8220 TransformVertexPairs_2B8220(out, &second, firstAndList, &mats): for each entry i of the list (the
// high word of firstAndList: +0 the indices, +4 the count) with matrix i (mats +0, 0x30 apart: three rows 0x10
// apart, the scale at +0xC): P = the matrix times itself; out[index] (32 bytes) = first[index] (the low word) with
// +0..+8 scaled by the scale squared and +0x10..+0x18 taken through P; second +0 [i] the same, in place. The
// 64-bit arguments, the copies and P's rows stay on the stack as the game leaves them; v0 is left at the count and
// f0 at the last result.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2B8220, TransformVertexPairs_2B8220, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), secondAt = arg(ctx, 1), matsAt = arg(ctx, 3);
    const Frame frame(ctx, 0xA0);
    auto at = [&](uint32_t off) { return frame.at(off); };
    g.stu64(at(0x20), reg64(ctx, 6));
    g.stu64(at(0), reg64(ctx, 4));
    for (uint32_t o = 0; o < 12; o += 4)
        g.st32(at(0x10) + o, g.ld32(secondAt + o));
    for (uint32_t o = 0; o < 12; o += 4)
        g.st32(at(0x30) + o, g.ld32(matsAt + o));
    const uint32_t list = g.ld32(at(0x24)), first = g.ld32(at(0x20));
    uint32_t m = g.ld32(at(0x30));
    const uint32_t copyAt = at(0x70), rows = at(0x40), row = at(0x90), scaleAt = at(0x4C);
    // v (32 bytes): +0..+8 = from x scale, +0x10..+0x18 = from +0x10..+0x18 through P (rows at sp +0x40..+0x60)
    auto apply = [&](uint32_t v, uint32_t from) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(from + o), g.ldf(scaleAt)));
        for (uint32_t c = 0; c < 12; c += 4)
        {
            const float sum = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(from + 0x10), g.ldf(rows + c)),
                                                  FPU_MUL_S(g.ldf(from + 0x14), g.ldf(rows + 0x10 + c))),
                                        FPU_MUL_S(g.ldf(from + 0x18), g.ldf(rows + 0x20 + c)));
            g.stf(v + 0x10 + c, sum);
            ctx->f[0] = sum;
        }
    };
    uint32_t i = 0;
    if (g.ld32(list + 4) != 0)
    {
        do
        {
            const uint32_t index = g.ld32(g.ld32(list) + 4 * i);
            const uint32_t second = g.ld32(at(0x10)) + 0x20 * i;
            ++i;
            for (uint32_t o = 0; o < 0x20; o += 8)
                g.stu64(copyAt + o, g.ldu64(second + o));
            g.stf(scaleAt, FPU_MUL_S(g.ldf(m + 0xC), g.ldf(m + 0xC)));
            for (uint32_t r = 0; r < 3; ++r) // P's row r: (m[c] R0 + m[4 + c] R1) + m[8 + c] R2, R = the matrix's row r
            {
                const uint32_t R = m + 0x10 * r;
                for (uint32_t c = 0; c < 12; c += 4)
                    g.stf(row + c, FPU_MUL_S(g.ldf(m + c), g.ldf(R)));
                for (uint32_t k = 1; k < 3; ++k)
                    for (uint32_t c = 0; c < 12; c += 4)
                    {
                        const float term = FPU_MUL_S(g.ldf(m + 0x10 * k + c), g.ldf(R + 4 * k));
                        g.stf(row + c, FPU_ADD_S(g.ldf(row + c), term));
                    }
                for (uint32_t o = 0; o < 12; o += 4)
                    g.st32(rows + 0x10 * r + o, g.ld32(row + o));
            }
            m += 0x30;
            apply(out + index * 32, first + index * 32);
            apply(second, copyAt);
        } while (i != g.ld32(list + 4));
    }
    setReg(ctx, 2, g.ld32(list + 4));
    retVoid(ctx);
}
