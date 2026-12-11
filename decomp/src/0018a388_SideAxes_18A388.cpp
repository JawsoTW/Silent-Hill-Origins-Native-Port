// 0x18A388 SideAxes_18A388(obj, forward, side, which): PickTwo_18A2A8 (0x18A2A8)(obj, &picked, which). With a pick,
// takes the picked object's (+0x40) direction +0x30 with y = 0, scales it to length 1 (sqrt of Dot3 (0x1190B0);
// a zero length leaves it as is) and stores 0 minus it in forward (z, x, y order, z from a cleared word); without a
// pick forward = (0, 0, -1). Then side = forward x (0, 1, 0), written x, y, z.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ. The c.lt.s compare follows IEEE rules (NaN, Inf,
// denormals), which the EE FPU does not have (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x18A388, SideAxes_18A388, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t forward = arg(ctx, 1), side = arg(ctx, 2);
    const uint64_t which = reg64(ctx, 7);
    const Frame frame(ctx, 0x50);
    const uint32_t picked = frame.at(0), dir = frame.at(0x10);
    setReg(ctx, 5, picked);
    setReg64(ctx, 6, which);
    if (call(rdram, ctx, runtime, 0x18A2A8u) != 0)
    {
        const uint32_t from = g.ld32(g.ld32(picked) + 0x40);
        g.stu64(dir, g.ldu64(from + 0x30));
        g.st32(dir + 8, g.ld32(from + 0x38));
        g.st32(dir + 4, 0);
        call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
        const float length = sqrt_s(ctx->f[0]);
        float scale = length;
        if (setCC(ctx, lt_s(0.0f, length)))
            scale = div_s(1.0f, length);
        const float x = mul_s(g.ldf(dir), scale), y = mul_s(g.ldf(dir + 4), scale), z = mul_s(g.ldf(dir + 8), scale);
        g.stf(dir, x);
        g.stf(dir + 4, y);
        g.stf(dir + 8, z);
        g.st32(forward + 8, 0);
        const float zero = g.ldf(forward + 8);
        const float nz = sub_s(zero, z), nx = sub_s(zero, x), ny = sub_s(zero, y);
        g.stf(forward + 8, nz);
        g.stf(forward, nx);
        g.stf(forward + 4, ny);
    }
    else
    {
        g.st32(forward, 0);
        g.stf(forward + 8, -1.0f);
        g.st32(forward + 4, 0);
    }
    g.st32(dir + 8, 0);
    g.stf(dir + 4, 1.0f);
    g.st32(dir, 0);
    const float upZ = g.ldf(dir + 8);
    const float yz = mul_s(g.ldf(forward + 4), upZ);
    g.stf(side, sub_s(yz, g.ldf(forward + 8)));
    const float zz = mul_s(g.ldf(forward + 8), upZ), xz = mul_s(g.ldf(forward), upZ);
    g.stf(side + 4, sub_s(zz, xz));
    const float yz2 = mul_s(g.ldf(forward + 4), upZ);
    const float sideZ = sub_s(g.ldf(forward), yz2);
    g.stf(side + 8, sideZ);
    ctx->f[0] = yz2;
    ctx->f[1] = sideZ;
    ctx->f[2] = upZ;
    retVoid(ctx);
}
