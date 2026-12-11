// 0x2C6990 AddPathPoint (pos, path; f12 = value, f13 = spacing): appends pos to path (0x28-byte entries, count +0xAC; point at +0xC,
// f12 at +0x18, +0x1C cleared) unless the spacing is 0 or more and pos is within it (summed |dx|+|dy|+|dz|) of the first
// point, or (with 2 or more points) of the last one; returns 1 when added, else 0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2C6990, AddPathPoint, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pos = arg(ctx, 0), path = arg(ctx, 1);
    const uint32_t count = g.ld32(path + 0xAC);
    const float limit = ctx->f[13];
    if (count != 0)
    {
        ctx->f[0] = 0.0f;
        if (le_s(0.0f, limit))
        {
            const float px = g.ldf(pos), py = g.ldf(pos + 4), pz = g.ldf(pos + 8);
            ctx->f[0] = add_s(add_s(abs_s(sub_s(g.ldf(path + 0xC), px)), abs_s(sub_s(g.ldf(path + 0x10), py))),
                              abs_s(sub_s(g.ldf(path + 0x14), pz)));
            if (le_s(ctx->f[0], limit))
            {
                ret(ctx, 0);
                return;
            }
            if (count >= 2)
            {
                const uint32_t last = path + count * 0x28 - 0x1C;
                ctx->f[0] = add_s(add_s(abs_s(sub_s(g.ldf(last), px)), abs_s(sub_s(g.ldf(last + 4), py))),
                                  abs_s(sub_s(g.ldf(last + 8), pz)));
                if (le_s(ctx->f[0], limit))
                {
                    ret(ctx, 0);
                    return;
                }
            }
        }
    }
    const uint32_t e = path + count * 0x28;
    const uint64_t xy = g.ldu64(pos);
    const uint32_t z = g.ld32(pos + 8);
    g.stu64(e + 0xC, xy);
    g.st32(e + 0x14, z);
    g.st32(e + 0x1C, 0);
    const uint32_t n = g.ld32(path + 0xAC);
    g.stf(e + 0x18, ctx->f[12]);
    g.st32(path + 0xAC, n + 1);
    ret(ctx, 1);
}
