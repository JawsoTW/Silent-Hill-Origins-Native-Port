// 0x30FE90 UpdateBodyMass (body): mass (+0x60), centre (+0x68) and inertia tensor from ComputeInertiaTensor; the tensor's frame (0x2B4030) to
// +0x74; picks the axis the game's table (0x21312300 >> (comparison bits)) gives for the negated +0x74 vector, builds
// that unit axis and turns it with 0x2931D0(&dir, &axis, 1, body+0x80); +0x64 = the sum of 0x310030(body, &dir, 0, &tmp;
// f12 = the value at 0x6B3DE8) along the axis and against it; sets flag 2 in +0x94 (returned)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x30FE90, UpdateBodyMass, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t sp = reg(ctx, 29), body = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x311EC8u, {body, body + 0x68, sp, body + 0x60});
    jal(rdram, ctx, runtime, 0x2B4030u, {body + 0x74, sp});
    const float nx = neg_s(g.ldf(body + 0x74)), ny = neg_s(g.ldf(body + 0x78)), nz = neg_s(g.ldf(body + 0x7C));
    g.stf(sp + 0x30, nx);
    g.stf(sp + 0x34, ny);
    g.stf(sp + 0x38, nz);
    uint32_t bits = lt_s(ny, nx) ? 0x10 : 0;
    if (lt_s(nz, nx))
        bits |= 8;
    if (lt_s(nz, ny))
        bits |= 4;
    const uint32_t axis = static_cast<uint32_t>(static_cast<int32_t>(0x21312300) >> bits) & 3;
    const float one = fbits(0x3F800000u);
    for (uint32_t i = 0; i < 3; i++)
    {
        if (axis != i)
            g.st32(sp + 0x30 + i * 4, 0);
        else
            g.stf(sp + 0x30 + i * 4, one);
    }
    const uint32_t dir = sp + 0x40, tmp = sp + 0x50;
    jal(rdram, ctx, runtime, 0x2931D0u, {dir, sp + 0x30, 1, body + 0x80});
    const float step = g.ldf(0x6B3DE8u);
    ctx->f[12] = step;
    jal(rdram, ctx, runtime, 0x310030u, {body, dir, 0, tmp});
    const float along = ctx->f[0];
    {
        const float x = neg_s(g.ldf(sp + 0x30)), y = neg_s(g.ldf(sp + 0x34)), z = neg_s(g.ldf(sp + 0x38));
        g.stf(dir, x);
        g.stf(dir + 4, y);
        g.stf(dir + 8, z);
    }
    ctx->f[12] = step;
    jal(rdram, ctx, runtime, 0x310030u, {body, dir, 0, tmp});
    const uint32_t flags = g.ld32(body + 0x94) | 2;
    g.stf(body + 0x64, add_s(along, ctx->f[0]));
    g.st32(body + 0x94, flags);
    ret(ctx, flags);
}
