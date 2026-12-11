// 0x1E30E0 ComposeKeys(out, a, b): out+8..+0x14 = the quaternion product of a's and b's (x, y, z, w) at +8..+0x14
// (w = wa*wb - dot; xyz = cross(a, b) + wb*a + wa*b, built up in place in out), then the six floats at
// +0x18..+0x2C added. Same order of loads and stores as the original, so out may overlap a or b. f0 = b+0x2C.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1E30E0, ComposeKeys, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const auto A = [&](uint32_t o) { return g.ldf(a + o); };
    const auto B = [&](uint32_t o) { return g.ldf(b + o); };

    const float dot = add_s(add_s(mul_s(A(8), B(8)), mul_s(A(0xC), B(0xC))), mul_s(A(0x10), B(0x10)));
    g.stf(out + 0x14u, sub_s(mul_s(A(0x14), B(0x14)), dot));
    float x = sub_s(mul_s(A(0xC), B(0x10)), mul_s(A(0x10), B(0xC)));
    g.stf(out + 8u, x);
    float y = sub_s(mul_s(A(0x10), B(8)), mul_s(A(8), B(0x10)));
    g.stf(out + 0xCu, y);
    float z = sub_s(mul_s(A(8), B(0xC)), mul_s(A(0xC), B(8)));
    g.stf(out + 0x10u, z);
    x = add_s(x, mul_s(B(8), A(0x14)));
    g.stf(out + 8u, x);
    y = add_s(y, mul_s(B(0xC), A(0x14)));
    g.stf(out + 0xCu, y);
    z = add_s(z, mul_s(B(0x10), A(0x14)));
    g.stf(out + 0x10u, z);
    x = add_s(x, mul_s(A(8), B(0x14)));
    g.stf(out + 8u, x);
    y = add_s(y, mul_s(A(0xC), B(0x14)));
    g.stf(out + 0xCu, y);
    z = add_s(z, mul_s(A(0x10), B(0x14)));
    g.stf(out + 0x10u, z);
    for (uint32_t o = 0x18u; o <= 0x2Cu; o += 4u)
    {
        const float va = A(o), vb = B(o);
        g.stf(out + o, add_s(va, vb));
        if (o == 0x2Cu)
            ctx->f[0] = vb; // the last pair is loaded the other way round: f0 keeps b+0x2C
    }
    retVoid(ctx);
}
