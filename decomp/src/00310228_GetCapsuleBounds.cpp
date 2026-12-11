// 0x310228 GetCapsuleBounds (object, matrix, oriented, box): the box round a capsule (radius +0x40, half length +0x44, margin
// +0x4C): without a matrix (h, h, r) about the origin; with one but not oriented a cube of sqrt(h*h + r*r); oriented,
// per axis sqrt|1 - at*at| * h + |at| * r (at = the matrix's +0x20 row); the margin is added and the box is centred on
// the matrix's position (+0x30), or on 0 without one; returns box (the sqrt.s here are the raw "c1" words the
// disassembler shows)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x310228, GetCapsuleBounds, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t boxReg = reg64(ctx, 7);
    const uint32_t object = arg(ctx, 0), matrix = arg(ctx, 1), oriented = arg(ctx, 2), box = arg(ctx, 3);
    const float margin = g.ldf(object + 0x4C), r = g.ldf(object + 0x40), h = g.ldf(object + 0x44);
    float e[3];
    if (matrix == 0)
    {
        e[0] = h;
        e[1] = h;
        e[2] = r;
    }
    else if (oriented == 0)
    {
        const float s = sqrt_s(add_s(mul_s(h, h), mul_s(r, r)));
        e[0] = e[1] = e[2] = s;
    }
    else
    {
        // the at row, copied first (12 bytes, unaligned)
        const uint64_t xy = g.ldu64(matrix + 0x20);
        const uint32_t zBits = g.ld32(matrix + 0x28);
        float at[3];
        std::memcpy(at, &xy, 8);
        std::memcpy(&at[2], &zBits, 4);
        for (int i = 0; i < 3; ++i)
            e[i] = add_s(mul_s(sqrt_s(abs_s(sub_s(1.0f, mul_s(at[i], at[i])))), h), mul_s(abs_s(at[i]), r));
    }
    for (int i = 0; i < 3; ++i)
        e[i] = add_s(e[i], margin);
    float f0;
    if (matrix != 0)
    {
        for (uint32_t i = 0; i < 3; ++i)
            g.stf(box + i * 4, add_s(g.ldf(matrix + 0x30 + i * 4), e[i]));
        for (uint32_t i = 0; i < 3; ++i)
        {
            const float v = sub_s(g.ldf(matrix + 0x30 + i * 4), e[i]);
            g.stf(box + 0x10 + i * 4, v);
            if (i == 1)
                f0 = v;
        }
    }
    else
    {
        uint64_t xy;
        std::memcpy(&xy, e, 8);
        g.stu64(box, xy);
        g.stf(box + 8, e[2]);
        for (uint32_t i = 0; i < 3; ++i)
            g.stf(box + 0x10 + i * 4, neg_s(e[i]));
        f0 = neg_s(e[0]);
    }
    ctx->f[0] = f0;
    setReg64(ctx, 2, boxReg);
    retVoid(ctx);
}
