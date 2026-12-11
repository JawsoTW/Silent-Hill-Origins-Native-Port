// 0x2C5220 CollectMeshTriangles (mesh, pairKey, partId, other, idBase, template): for each triangle (mesh+0x44, 0x4C bytes, mesh+0x48 of them)
// without flag 0x10 at +0x48, while contact records (mesh+0x58, 0x60 bytes, used +0x5C of +0x60) and pairs (mesh+0xC,
// 0x14 bytes, used +0x10 of +0x14) are left: copies it into a record (type 0x6AEC28, material from template +0x4C..+0x5A),
// with mesh+0x50 bit 1 rebuilds and normalizes (0x2B4830) its normal (skipping it below FLT_MIN), sets the plane distance
// (+0x1C), and files a pair (pairKey's 8 bytes, partId, record, other) that 0x2A9F80 fills. Running out sets mesh+0x78 = 1.
// Returns the pairs made
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2C5220, CollectMeshTriangles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xD0);
    const uint32_t mesh = arg(ctx, 0), key = arg(ctx, 1), part = arg(ctx, 2) & 0xFFFF, other = arg(ctx, 3);
    const uint32_t idBase = arg(ctx, 4), tmpl = arg(ctx, 5);
    const uint32_t sp = frame.at(0);
    g.st32(sp, key);
    g.st32(sp + 8, idBase);
    g.st32(sp + 0x10, 0);
    g.st32(sp + 0xC, 0);
    g.st32(sp + 4, part);
    const float tiny = fbits(0x00800000u);
    uint32_t made = 0;
    uint32_t tri = g.ld32(mesh + 0x44);
    for (uint32_t i = 0; i < g.ld32(mesh + 0x48); ++i, tri += 0x4C)
    {
        if (g.ld32(tri + 0x48) & 0x10)
            continue;
        const uint32_t used = g.ld32(mesh + 0x5C);
        if (!(used < g.ld32(mesh + 0x60)) || !(g.ld32(mesh + 0x10) < g.ld32(mesh + 0x14)))
        {
            g.st32(mesh + 0x78, 1);
            ret(ctx, made);
            return;
        }
        const uint32_t rec = g.ld32(mesh + 0x58) + used * 0x60;
        g.st32(mesh + 0x5C, used + 1);
        for (uint32_t o = 0; o < 0x40; o += 0x20)
        {
            uint64_t w[4];
            for (int k = 0; k < 4; ++k)
                w[k] = g.ldu64(tri + o + k * 8);
            for (int k = 0; k < 4; ++k)
                g.stu64(rec + o + k * 8, w[k]);
        }
        const uint64_t tail = g.ldu64(tri + 0x40);
        const uint32_t tailWord = g.ld32(tri + 0x48);
        g.stu64(rec + 0x40, tail);
        g.st32(rec + 0x48, tailWord);
        g.st32(rec + 0x5C, 0x6AEC28u);
        const uint32_t friction = g.ld32(tmpl + 0x4C), material = g.ld16(tmpl + 0x5A);
        g.st32(rec + 0x4C, friction);
        const uint32_t meshFlags = g.ld32(mesh + 0x50);
        const uint32_t bounce = g.ld32(tmpl + 0x50);
        g.st16(rec + 0x5A, material);
        g.st32(rec + 0x50, bounce);
        g.st32(rec + 0x54, g.ld32(tmpl + 0x54));
        if (meshFlags & 2)
        {
            // the normal from the three corners (+0, +0x10, +0x20)
            const auto v = [&](int corner, int axis) { return g.ldf(tri + corner * 0x10 + axis * 4); };
            for (int axis = 0; axis < 3; ++axis)
            {
                const int a = (axis + 1) % 3, b = (axis + 2) % 3; // the products use axis a, the differences axis b
                const float d0 = sub_s(v(1, b), v(2, b)), d1 = sub_s(v(2, b), v(0, b)), d2 = sub_s(v(0, b), v(1, b));
                g.stf(rec + 0x30 + axis * 4, add_s(add_s(mul_s(v(0, a), d0), mul_s(v(1, a), d1)), mul_s(v(2, a), d2)));
            }
            jal(rdram, ctx, runtime, 0x2B4830u, {rec + 0x30, rec + 0x30});
            if (lt_s(ctx->f[0], tiny))
                continue;
        }
        ++made;
        g.st32(sp + 0x10, made);
        const float dist = add_s(add_s(mul_s(g.ldf(rec + 0x30), g.ldf(tri)), mul_s(g.ldf(rec + 0x34), g.ldf(tri + 4))), mul_s(g.ldf(rec + 0x38), g.ldf(tri + 8)));
        const uint32_t n = g.ld32(mesh + 0x10);
        const uint32_t pair = g.ld32(mesh + 0xC) + n * 0x14, boxes = g.ld32(mesh + 0x24) + n * 32;
        g.stf(rec + 0x1C, dist);
        const uint64_t keyWord = g.ldu64(key);
        g.stu64(pair, keyWord);
        g.st32(pair + 8, rec);
        g.st16(pair + 4, part);
        g.st32(pair + 0x10, other);
        setReg(ctx, 8, 0x14); // the game leaves the pair size, the part id and the key in t0-t2
        setReg(ctx, 9, part);
        setReg64(ctx, 10, keyWord);
        jal(rdram, ctx, runtime, 0x2A9F80u, {rec, other, 0, boxes});
        g.st32(pair + 0xC, g.ld32(tri + 0x44) + idBase);
        g.st32(mesh + 0x10, g.ld32(mesh + 0x10) + 1);
    }
    ret(ctx, made);
}
