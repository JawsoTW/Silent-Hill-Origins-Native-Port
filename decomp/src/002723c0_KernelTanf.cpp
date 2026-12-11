// 0x2723C0 KernelTanf(x f12, y f13, iy a0) (C library, fdlibm __kernel_tanf): tan of x + y on [-pi/4, pi/4],
// or -1 / tan when iy is -1. Tiny |x| (below 2^-28) returns x, -1 / x, or 1 / fabsf(x) (0x26C488) for x = 0 with
// iy = -1. From 0.6744 up, x is folded to pi/4 - |x| (y likewise, kept low part). The odd polynomial uses the
// thirteen constants at 0x6ACA58 (T[0] first, T[1]..T[12] at +4..+0x30). Leaves v0 as the game does.
// PS2RECOMP-QUIRK: all of it in add.s / sub.s / mul.s / div.s / cvt.w.s / cvt.s.w (PS2 float rules, no denormals).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x2723C0, KernelTanf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10);
    uint64_t ra;
    std::memcpy(&ra, &ctx->r[31], 8);
    g.st64(stackFrame.at(0), ra); // sd ra
    const int32_t iy = static_cast<int32_t>(arg(ctx, 0));
    const uint32_t hx = std::bit_cast<uint32_t>(ctx->f[12]), ix = hx & 0x7FFFFFFFu;
    constexpr uint32_t kT = 0x6ACA58u;
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7], &f8 = ctx->f[8], &f9 = ctx->f[9], &f10 = ctx->f[10], &f11 = ctx->f[11];
    float &x = ctx->f[12], &y = ctx->f[13], &f14 = ctx->f[14], &f15 = ctx->f[15];

    if (ix < 0x31800000u)
    {
        f0 = std::bit_cast<float>(cvtws(x));
        if (std::bit_cast<int32_t>(f0) == 0)
        {
            if ((static_cast<uint32_t>(iy + 1) | ix) == 0)
            {
                call(rdram, ctx, runtime, 0x26C488u, {}); // fabsf(x)
                f1 = 1.0f;
                f0 = div_s(f1, f0);
                return retVoid(ctx);
            }
            setReg(ctx, 2, 1);
            if (iy == 1)
                f0 = x;
            else
            {
                f0 = -1.0f;
                f0 = div_s(f0, x);
            }
            return retVoid(ctx);
        }
    }
    if (ix >= 0x3F2CA140u)
    {
        if (static_cast<int32_t>(hx) < 0)
        {
            x = neg_s(x);
            y = neg_s(y);
        }
        f0 = fbits(0x3F490FDAu); // pi/4
        f1 = fbits(0x33222168u); // its low part
        f14 = sub_s(f0, x);
        f11 = sub_s(f1, y);
        y = 0.0f;
        x = add_s(f14, f11);
    }
    f14 = mul_s(x, x); // z
    f9 = ldf(kT);
    f4 = ldf(kT + 0x30u);
    f11 = mul_s(f14, f14); // w
    f5 = ldf(kT + 0x2Cu);
    f6 = ldf(kT + 0x28u);
    f15 = mul_s(f14, x); // s
    f2 = ldf(kT + 0x24u);
    f4 = mul_s(f11, f4);
    f3 = ldf(kT + 0x20u);
    f5 = mul_s(f11, f5);
    f0 = ldf(kT + 0x1Cu);
    f7 = ldf(kT + 0x18u);
    f9 = mul_s(f9, f15);
    f6 = add_s(f6, f4);
    f1 = ldf(kT + 0x14u);
    f2 = add_s(f2, f5);
    f4 = ldf(kT + 0x10u);
    f5 = ldf(kT + 0xCu);
    f6 = mul_s(f11, f6);
    f8 = ldf(kT + 8u);
    f2 = mul_s(f11, f2);
    f10 = ldf(kT + 4u);
    f3 = add_s(f3, f6);
    f0 = add_s(f0, f2);
    f3 = mul_s(f11, f3);
    f0 = mul_s(f11, f0);
    f7 = add_s(f7, f3);
    f1 = add_s(f1, f0);
    f7 = mul_s(f11, f7);
    f1 = mul_s(f11, f1);
    f4 = add_s(f4, f7);
    f5 = add_s(f5, f1);
    f4 = mul_s(f11, f4);
    f5 = mul_s(f11, f5);
    f8 = add_s(f8, f4);
    f3 = add_s(f10, f5);
    f4 = mul_s(f14, f8);
    f0 = add_s(f3, f4);
    f0 = mul_s(f15, f0);
    f0 = add_s(f0, y);
    f0 = mul_s(f14, f0);
    f3 = add_s(y, f0);
    f3 = add_s(f3, f9); // r
    f11 = add_s(x, f3); // w = x + r

    if (ix >= 0x3F2CA140u)
    {
        f4 = cvtsw(iy);
        const uint32_t sign = (static_cast<uint32_t>(static_cast<int32_t>(hx) >> 30)) & 2u;
        f0 = mul_s(f11, f11);
        f1 = add_s(f11, f4);
        setReg(ctx, 2, 1u - sign);
        f2 = cvtsw(static_cast<int32_t>(1u - sign));
        f0 = div_s(f0, f1);
        f0 = sub_s(f0, f3);
        f0 = sub_s(x, f0);
        f0 = add_s(f0, f0);
        f0 = sub_s(f4, f0);
        f0 = mul_s(f2, f0);
        return retVoid(ctx);
    }
    setReg(ctx, 2, 1);
    f0 = f11;
    if (iy == 1)
        return retVoid(ctx);
    // -1 / (x + r), with the high parts split off
    f14 = std::bit_cast<float>(std::bit_cast<uint32_t>(f11) & 0xFFFFF000u);
    f1 = sub_s(f14, x);
    f0 = -1.0f;
    f0 = div_s(f0, f11);
    f4 = sub_s(f3, f1);
    const uint32_t a = std::bit_cast<uint32_t>(f0), t = a & 0xFFFFF000u;
    f0 = std::bit_cast<float>(t);
    f1 = mul_s(f0, f14);
    f0 = 1.0f;
    f15 = add_s(f1, f0);
    f1 = std::bit_cast<float>(t);
    f0 = mul_s(f1, f4);
    f1 = std::bit_cast<float>(a);
    f0 = add_s(f15, f0);
    f0 = mul_s(f1, f0);
    f1 = std::bit_cast<float>(t);
    f0 = add_s(f1, f0);
    setReg(ctx, 2, 0xFFFFF000u);
    setReg(ctx, 4, a);
    setReg(ctx, 3, t);
    retVoid(ctx);
}
