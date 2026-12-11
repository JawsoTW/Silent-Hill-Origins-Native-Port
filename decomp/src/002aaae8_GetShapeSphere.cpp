// 0x2AAAE8 GetShapeSphere (shape, out): the bounding sphere of the shape's geometry (+0x40) by its kind (+0x44): kinds 0 and 1 build it
// from the box at +0x50 / +0x48 (0x2B46A8(out, box)), kind 2 copies +0x1C (after 0x254B80 refreshes it when flag 2 of
// +0x4C is set), kind 3 copies the one at (+0x5C) + 4, kind 4 is a point (radius from 0x6B3A34) at the origin; the
// shape's margin (+0x4C) is added to the radius (not for kind 4); returns out, or 0 for other kinds
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2AAAE8, GetShapeSphere, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t shape = arg(ctx, 0), out = arg(ctx, 1);
    const uint64_t out64 = reg64(ctx, 5);
    const uint32_t kind = g.ld32(shape + 0x44);
    uint32_t src;
    if (kind < 2)
    {
        const uint32_t box = g.ld32(shape + 0x40) + (kind == 1 ? 0x48 : 0x50);
        if (box == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t tmp = frame.at(0);
        const uint64_t hi = g.ldu64(box + 0xC);
        const uint32_t hz = g.ld32(box + 0x14);
        g.stu64(tmp + 0x10, hi);
        g.st32(tmp + 0x18, hz);
        const uint64_t lo = g.ldu64(box);
        const uint32_t lz = g.ld32(box + 8);
        g.stu64(tmp, lo);
        g.st32(tmp + 8, lz);
        setReg64(ctx, 4, out64);
        setReg(ctx, 5, tmp);
        setReg64(ctx, 7, lo);
        setReg(ctx, 8, lz);
        jal(rdram, ctx, runtime, 0x2B46A8u);
    }
    else
    {
        if (kind == 2)
        {
            const uint32_t geo = g.ld32(shape + 0x40);
            setReg(ctx, 4, geo);
            if ((g.ld32(geo + 0x4C) & 2) != 0)
                jal(rdram, ctx, runtime, 0x254B80u);
            src = g.ld32(shape + 0x40) + 0x1C;
        }
        else if (kind == 3)
            src = g.ld32(g.ld32(shape + 0x40) + 0x5C) + 4;
        else if (kind == 4)
        {
            const float r = g.ldf(0x6B3A34u);
            ctx->f[0] = 0.0f;
            g.stf(out, 0.0f);
            g.stf(out + 0xC, r);
            g.stf(out + 8, 0.0f);
            g.stf(out + 4, 0.0f);
            setReg64(ctx, 2, out64);
            retVoid(ctx);
            return;
        }
        else
            src = 0;
        if (src == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint64_t a = g.ldu64(src), b = g.ldu64(src + 8);
        g.stu64(out, a);
        g.stu64(out + 8, b);
    }
    ctx->f[0] = add_s(g.ldf(out + 0xC), g.ldf(shape + 0x4C));
    g.stf(out + 0xC, ctx->f[0]);
    setReg64(ctx, 2, out64);
    retVoid(ctx);
}
