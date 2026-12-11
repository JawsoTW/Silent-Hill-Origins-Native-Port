// 0x222D28 BoundsOfPoints(box, points, n): box max (+0) and min (+0xC) = the first point (unaligned 12-byte copies),
// then grown by the other n - 1 points (12 bytes each). Quirk of the original: n = 0 runs 2^32 - 1 times. Returns
// box; f0 = the last max z read (unchanged when n <= 1).
#include "upper_fpu.h"

PS2X_DECOMP(0x222D28, BoundsOfPoints, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0);
    uint32_t p = arg(ctx, 1);
    uint64_t xy = g.ldu64(p);
    uint32_t z = g.ld32(p + 8);
    g.stu64(box + 0xC, xy);
    g.st32(box + 0x14, z);
    xy = g.ldu64(p);
    z = g.ld32(p + 8);
    g.stu64(box, xy);
    g.st32(box + 8, z);
    for (uint32_t left = arg(ctx, 2) - 1; left != 0; --left)
    {
        p += 0xC;
        for (uint32_t k = 0; k < 12; k += 4) // min
        {
            const float v = g.ldf(p + k);
            if (lt_s(v, g.ldf(box + 0xC + k)))
                g.stf(box + 0xC + k, v);
        }
        for (uint32_t k = 0; k < 12; k += 4) // max
        {
            const float cur = g.ldf(box + k), v = g.ldf(p + k);
            if (lt_s(cur, v))
                g.stf(box + k, v);
            ctx->f[0] = cur;
        }
    }
    ret(ctx, box);
}
