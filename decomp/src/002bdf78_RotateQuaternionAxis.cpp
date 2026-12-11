// 0x2BDF78 RotateQuaternionAxis (q, axis, angle f12): turns the quaternion q (x, y, z, w floats) by angle about axis (x, y, z; any length): with
// the axis length L (nothing when |L| is below [gp-0x7DFC]), n = axis / L, s / c = 0x26C590 sinf / 0x26C3A0 cosf of
// L * angle / 2: q = (c*q.xyz + w*s*n + s*(n x q.xyz), c*w - s*(q.xyz . n)). f0 is left with c * q.y
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2BDF78, RotateQuaternionAxis, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t sp = frame.at(0);
    const uint32_t q = arg(ctx, 0), axis = arg(ctx, 1);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    const float ax = ld(axis), ay = ld(axis + 4), az = ld(axis + 8);
    const float length = sqrt_s(add_s(add_s(mul_s(ax, ax), mul_s(ay, ay)), mul_s(az, az)));
    const float epsilon = ld(reg(ctx, 28) - 0x7DFC);
    if (lt_s(abs_s(length), epsilon))
    {
        ctx->f[0] = epsilon;
        ctx->f[1] = abs_s(length);
        ctx->f[2] = length;
        retVoid(ctx);
        return;
    }
    const float half = mul_s(mul_s(length, ctx->f[12]), 0.5f);
    const float inverse = div_s(1.0f, length);
    const float nz = mul_s(inverse, az), nx = mul_s(inverse, ax), ny = mul_s(inverse, ay);
    st(sp + 0x18, nz);
    st(sp + 0x10, nx);
    st(sp + 0x14, ny);
    ctx->f[12] = half;
    jal(rdram, ctx, runtime, 0x26C590u); // sinf
    const float s = ctx->f[0];
    ctx->f[12] = half;
    jal(rdram, ctx, runtime, 0x26C3A0u); // cosf
    const float c = ctx->f[0];
    const float qx = ld(q), qy = ld(q + 4), qz = ld(q + 8), qw = ld(q + 0xC);
    const float w = sub_s(mul_s(qw, c), mul_s(add_s(add_s(mul_s(qx, nx), mul_s(qy, ny)), mul_s(qz, nz)), s));
    const float crossX = sub_s(mul_s(ny, qz), mul_s(nz, qy));
    const float crossY = sub_s(mul_s(nz, qx), mul_s(nx, qz));
    const float crossZ = sub_s(mul_s(nx, qy), mul_s(ny, qx));
    st(sp, crossX);
    st(sp + 4, crossY);
    st(sp + 8, crossZ);
    st(q + 0xC, w);
    const float ws = mul_s(qw, s);
    const float cy = mul_s(c, qy);
    st(q + 8, add_s(add_s(mul_s(ws, nz), mul_s(c, qz)), mul_s(s, crossZ)));
    st(q, add_s(add_s(mul_s(ws, nx), mul_s(c, qx)), mul_s(s, crossX)));
    st(q + 4, add_s(add_s(mul_s(ws, ny), cy), mul_s(s, crossY)));
    ctx->f[0] = cy;
    retVoid(ctx);
}
