// 0x2A8350 BuildBoxPlanes (obj, axes, planes, points): for each of the three axes (12 bytes at axes + 0, + 0x10, + 0x20) and half-sizes
// obj->+0x40 / +0x44 / +0x48: two planes of 0x14 bytes {axis, -h} and {axis, h} - stored as axis, -h, h - and the axis again in
// points; returns 1
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2A8350, BuildBoxPlanes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), axes = arg(ctx, 1), planes = arg(ctx, 2), points = arg(ctx, 3);
    for (uint32_t k = 0; k < 3; ++k)
    {
        const uint32_t axis = axes + k * 0x10, plane = planes + k * 0x14, point = points + k * 0xC;
        const uint64_t xy = g.ldu64(axis);
        const uint32_t z = g.ld32(axis + 8);
        g.stu64(plane, xy);
        g.st32(plane + 8, z);
        ctx->f[0] = g.ldf(obj + 0x40 + k * 4);
        g.stf(plane + 0x10, ctx->f[0]);
        g.stf(plane + 0xC, neg_s(ctx->f[0]));
        const uint64_t xy2 = g.ldu64(axis);
        const uint32_t z2 = g.ld32(axis + 8);
        g.stu64(point, xy2);
        g.st32(point + 8, z2);
    }
    ret(ctx, 1);
}
