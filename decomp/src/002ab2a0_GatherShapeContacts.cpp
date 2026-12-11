// 0x2AB2A0 GatherShapeContacts (shape, matrix, box, -, result): clears result +4/+0xC, grows box (max +0, min +0x10, read as 16-byte rows)
// by shape's margin (+0x4C) and gathers the owner's (+0x40) triangles there by kind (+0x44): 0 a mesh walk 0x27CC20 with
// 0x2AB738 per triangle; 1 a grid (0x2ABA10 materials, 0x2AB048) and result+0xC |= 2; 2 an AABB query 0x27C858 (0x2B46A8
// box, 0x2ABA38 materials) and 3 the same in the matrix's local space (0x27CD40), both with callback 0x2AB8C0 and
// result+0xC |= 1; other kinds nothing. Returns shape
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2AB2A0, GatherShapeContacts, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t shape = arg(ctx, 0), matrix = arg(ctx, 1), box = arg(ctx, 2), result = arg(ctx, 4);
    g.st32(result + 4, 0);
    g.st32(result + 0xC, 0);
    const float m = g.ldf(shape + 0x4C);
    const uint32_t sp = frame.at(0), hi = sp + 0x20, lo = sp + 0x30;
    {
        const uint32_t row = box & ~0xFu; // lq
        const uint64_t a = g.ld64(row + 0x10), b = g.ld64(row + 0x18), c = g.ld64(row), d = g.ld64(row + 8);
        g.st64(lo, a); g.st64(lo + 8, b);
        g.st64(hi, c); g.st64(hi + 8, d);
    }
    const uint32_t kind = g.ld32(shape + 0x44);
    for (int i = 0; i < 3; ++i)
        g.stf(lo + i * 4, sub_s(g.ldf(lo + i * 4), m));
    for (int i = 0; i < 3; ++i)
        g.stf(hi + i * 4, add_s(g.ldf(hi + i * 4), m));
    ctx->f[0] = g.ldf(hi + 8);
    setReg(ctx, 7, kind);
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t xy = g.ldu64(from);
        const uint32_t z = g.ld32(from + 8);
        g.stu64(to, xy);
        g.st32(to + 8, z);
        return xy;
    };
    switch (kind)
    {
    case 0:
    {
        g.st32(sp + 0x18, 4);
        copy12(sp + 0xC, lo);
        const uint64_t first = copy12(sp, hi);
        setReg64(ctx, 9, first);
        jal(rdram, ctx, runtime, 0x27CC20u, {g.ld32(shape + 0x40), sp, 0x2AB738u, result});
        break;
    }
    case 1:
        jal(rdram, ctx, runtime, 0x2ABA10u, {g.ld32(shape + 0x40)});
        g.st32(result + 0x10, static_cast<uint32_t>(reg64(ctx, 2)));
        jal(rdram, ctx, runtime, 0x2AB048u, {g.ld32(shape + 0x40), hi, result});
        g.st32(result + 0xC, g.ld32(result + 0xC) | 2);
        break;
    case 2:
        g.st32(sp + 0x18, 3);
        jal(rdram, ctx, runtime, 0x2B46A8u, {sp, hi});
        jal(rdram, ctx, runtime, 0x2ABA38u, {g.ld32(g.ld32(shape + 0x40) + 0x18)});
        g.st32(result + 0x10, static_cast<uint32_t>(reg64(ctx, 2)));
        jal(rdram, ctx, runtime, 0x27C858u, {g.ld32(shape + 0x40), sp, 0x2AB8C0u, result});
        g.st32(result + 0xC, g.ld32(result + 0xC) | 1);
        break;
    case 3:
    {
        // both corners into the matrix's local space: (corner - origin) through the rotation rows
        g.st32(sp + 0x18, 4);
        const auto local = [&](uint32_t corner, uint32_t diff, uint32_t to) {
            float d[3];
            for (int i = 0; i < 3; ++i)
            {
                d[i] = sub_s(g.ldf(corner + i * 4), g.ldf(matrix + 0x30 + i * 4));
                g.stf(diff + i * 4, d[i]);
            }
            float r[3];
            for (int i = 0; i < 3; ++i)
                r[i] = add_s(add_s(mul_s(d[0], g.ldf(matrix + i * 0x10)), mul_s(d[1], g.ldf(matrix + i * 0x10 + 4))), mul_s(d[2], g.ldf(matrix + i * 0x10 + 8)));
            g.stf(to + 8, r[2]); g.stf(to, r[0]); g.stf(to + 4, r[1]);
        };
        local(hi, sp + 0x40, sp);
        local(lo, sp + 0x50, sp + 0xC);
        jal(rdram, ctx, runtime, 0x2ABA38u, {g.ld32(shape + 0x40)});
        g.st32(result + 0x10, static_cast<uint32_t>(reg64(ctx, 2)));
        jal(rdram, ctx, runtime, 0x27CD40u, {g.ld32(shape + 0x40), sp, 0x2AB8C0u, result});
        g.st32(result + 0xC, g.ld32(result + 0xC) | 1);
        break;
    }
    default:
        break;
    }
    ret(ctx, shape);
}
