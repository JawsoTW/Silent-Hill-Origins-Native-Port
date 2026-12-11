// 0x2AAD70 ShapeBounds (shape, matrix, -, out): the bounds (out+0 max, out+0x10 min) of a collision shape grown by its margin (+0x4C),
// by kind (+0x44): 0/1 the box stored in the owner (+0x40) at +0x50 / +0x48, moved by matrix through 0x2B3678 when given;
// 2 and 3 a sphere (the owner's own at +0x1C, after 0x254B80 when its +0x4C has flag 2; or the one behind owner+0x5C at
// +4) whose centre goes through matrix; 4 a cube of +-gp-0x7F34. Returns out, or 0 for other kinds
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2AAD70, ShapeBounds, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t shape = arg(ctx, 0), matrix = arg(ctx, 1), out = arg(ctx, 3);
    const uint32_t kind = g.ld32(shape + 0x44);
    const auto margin = [&]() { return g.ldf(shape + 0x4C); };
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t xy = g.ldu64(from);
        const uint32_t z = g.ld32(from + 8);
        g.stu64(to, xy);
        g.st32(to + 8, z);
    };
    if (kind < 2)
    {
        const uint32_t box = g.ld32(shape + 0x40) + (kind == 1 ? 0x48 : 0x50);
        if (box == 0)
        {
            ret(ctx, 0);
            return;
        }
        copy12(out + 0x10, box + 0xC);
        copy12(out, box);
        for (int i = 0; i < 3; ++i)
            g.stf(out + 0x10 + i * 4, sub_s(g.ldf(out + 0x10 + i * 4), margin()));
        for (int i = 0; i < 3; ++i)
        {
            ctx->f[0] = margin();
            g.stf(out + i * 4, add_s(g.ldf(out + i * 4), ctx->f[0]));
        }
        if (matrix != 0)
            jal(rdram, ctx, runtime, 0x2B3678u, {out, out, matrix});
        ret(ctx, out);
        return;
    }
    uint32_t sphere = 0;
    if (kind == 2)
    {
        const uint32_t owner = g.ld32(shape + 0x40);
        if (g.ld32(owner + 0x4C) & 2)
            jal(rdram, ctx, runtime, 0x254B80u, {owner});
        sphere = g.ld32(shape + 0x40) + 0x1C;
    }
    else if (kind == 3)
        sphere = g.ld32(g.ld32(shape + 0x40) + 0x5C) + 4;
    else if (kind == 4)
    {
        const float r = g.ldf(0x6BB070u - 0x7F34u);
        ctx->f[0] = neg_s(r);
        g.stf(out + 8, r); g.stf(out, r); g.stf(out + 4, r);
        g.stf(out + 0x18, ctx->f[0]); g.stf(out + 0x10, ctx->f[0]); g.stf(out + 0x14, ctx->f[0]);
        ret(ctx, out);
        return;
    }
    if (sphere == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t sp = frame.at(0);
    if (matrix != 0)
    {
        float c[3];
        for (int i = 0; i < 3; ++i)
        {
            c[i] = add_s(add_s(mul_s(g.ldf(sphere), g.ldf(matrix + i * 4)), mul_s(g.ldf(sphere + 4), g.ldf(matrix + 0x10 + i * 4))),
                         mul_s(g.ldf(sphere + 8), g.ldf(matrix + 0x20 + i * 4)));
            g.stf(sp + 0x20 + i * 4, c[i]);
        }
        const float x = add_s(c[0], g.ldf(matrix + 0x30)), z = add_s(c[2], g.ldf(matrix + 0x38)), y = add_s(c[1], g.ldf(matrix + 0x34));
        g.stf(sp, x); g.stf(sp + 8, z); g.stf(sp + 4, y);
    }
    else
        copy12(sp, sphere);
    const float r = add_s(g.ldf(sphere + 0xC), margin());
    g.stf(sp + 0x10, r); g.stf(sp + 0x14, r); g.stf(sp + 0x18, r);
    const float x = g.ldf(sp), y = g.ldf(sp + 4), z = g.ldf(sp + 8);
    g.stf(out, add_s(x, r));
    g.stf(out + 4, add_s(y, r));
    g.stf(out + 8, add_s(z, r));
    g.stf(out + 0x10, sub_s(x, r));
    ctx->f[0] = sub_s(z, r);
    g.stf(out + 0x18, ctx->f[0]);
    g.stf(out + 0x14, sub_s(y, r));
    ret(ctx, out);
}
