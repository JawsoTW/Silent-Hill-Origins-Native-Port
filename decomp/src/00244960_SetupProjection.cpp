// 0x244960 SetupProjection(cam): fills the projection block at 0x5C1010..0x5C112F from cam (near +0x80, far +0x84,
// +0x88, +0x8C, +0x90, mode +0x14, raster info at *(cam+0x60): {raster +0, width +0xC, height +0x10, x / y offset
// as halfwords +0x1C / +0x1E}, the raster's own width / height at +0xC / +0x10): near / far in four floats each,
// screen sizes and offsets (integer halves as the compiler does them, round toward 0), the depth scale -255 / (far -
// +0x88) or, when the word at 0x6B4180 is 0, -255 / (the float at 0x6B4184 - +0x88) with that float as far, clip
// sizes min(offset, 4095.94 - offset) and their inverses, 1 / (far - near) terms. Mode 1 (perspective) clears bit 3
// of the byte at gp-0x7B20 and stores -2 far near / (far - near) and (far + near) / (far - near); other modes set
// it and store -(far + near) / (far - near) and 2 / (far - near). v0 = the new byte, f0 = the last value computed.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x244960, SetupProjection, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), gp = reg(ctx, 28);
    const uint32_t info = g.ld32(cam + 0x60);
    auto half = [](uint32_t v) { return static_cast<uint32_t>(static_cast<int32_t>(v) / 2); }; // (v + sign) >> 1
    auto i32 = [](uint32_t v) { return static_cast<int32_t>(v); };                             // 32-bit wrap
    auto cvt = [&](uint32_t addr) { return cvtsw(static_cast<int32_t>(g.ld32(addr))); };
    const float nearZ = g.ldf(cam + 0x80);
    g.stf(0x5C1050u, nearZ);
    g.stf(0x5C1054u, nearZ);
    g.stf(0x5C105Cu, nearZ);
    g.stf(0x5C1058u, nearZ);
    const float farZ = g.ldf(cam + 0x84);
    g.stf(0x5C1060u, farZ);
    g.stf(0x5C1064u, farZ);
    g.stf(0x5C106Cu, farZ);
    g.stf(0x5C1068u, farZ);
    g.stf(0x5C1080u, cvt(info + 0xC));
    g.stf(0x5C1084u, cvt(info + 0x10));
    const float f8c = g.ldf(cam + 0x8C);
    g.st32(0x5C108Cu, 0);
    g.stf(0x5C1088u, f8c);
    g.st32(0x5C1090u, 0);
    g.st32(0x5C1094u, 0);
    const float f90 = g.ldf(cam + 0x90);
    g.st32(0x5C109Cu, 0);
    g.stf(0x5C1098u, f90);
    for (uint32_t i = 0; i < 2; ++i) // screen offsets: x / y offset - (raster size / 2 - 0x800) + own size / 2
    {
        const uint32_t raster = g.ld32(info), own = g.ld32(info + 0xC + i * 4);
        const uint32_t rs = half(g.ld32(raster + 0xC + i * 4)) - 0x800;
        const uint32_t pos = static_cast<uint32_t>(static_cast<int16_t>(g.ld16(info + 0x1C + i * 2)));
        g.stf(0x5C10A0u + i * 4, cvtsw(i32(pos - rs + half(own))));
    }
    g.st32(0x5C10A8u, 0);
    g.st32(0x5C10ACu, 0);
    {
        const uint32_t raster = g.ld32(info);
        const uint32_t x = static_cast<uint32_t>(static_cast<int16_t>(g.ld16(info + 0x1C)));
        const uint32_t rw = g.ld32(raster + 0xC);
        const uint32_t useFar = g.ld32(0x6B4180u);
        g.stf(0x5C1120u, cvtsw(i32(x - (half(rw) - 0x800))));
        const uint32_t raster2 = g.ld32(info);
        const uint32_t y = static_cast<uint32_t>(static_cast<int16_t>(g.ld16(info + 0x1E)));
        const uint32_t rh = g.ld32(raster2 + 0x10);
        g.st32(0x5C112Cu, 0);
        g.st32(0x5C1128u, 0);
        g.stf(0x5C1124u, cvtsw(i32(y - (half(rh) - 0x800))));
        float depth;
        if (useFar != 0)
        {
            g.stf(0x5C107Cu, g.ldf(cam + 0x84));
            depth = div_s(fbits(0xC37F0000u), sub_s(g.ldf(cam + 0x84), g.ldf(cam + 0x88))); // -255
        }
        else
        {
            const float f = g.ldf(0x6B4184u);
            g.stf(0x5C107Cu, f);
            depth = div_s(fbits(0xC37F0000u), sub_s(f, g.ldf(cam + 0x88)));
        }
        g.stf(0x5C1078u, depth);
    }
    const float lim = fbits(0x457FFF00u), one = 1.0f; // 4095.94
    const float ox = g.ldf(0x5C10A0u);
    const float range = sub_s(g.ldf(cam + 0x84), g.ldf(cam + 0x80));
    const float mx = sub_s(lim, ox);
    const float k = div_s(one, range); // 1 / (far - near)
    g.stf(0x5C1010u, le_s(ox, mx) ? ox : mx);
    {
        const float inv = div_s(one, g.ldf(0x5C1010u));
        const float oy = g.ldf(0x5C10A4u), my = sub_s(lim, oy);
        g.stf(0x5C1014u, inv);
        g.stf(0x5C101Cu, g.ldf(cam + 0x84));
        g.stf(0x5C1020u, le_s(oy, my) ? oy : my);
        g.stf(0x5C1024u, div_s(one, g.ldf(0x5C1020u)));
        g.stf(0x5C102Cu, g.ldf(cam + 0x80));
    }
    for (uint32_t i = 0; i < 2; ++i) // width / 2 + 5 and its inverse, height likewise
    {
        const uint32_t at = 0x5C1030u + i * 0x10;
        g.stf(at, cvtsw(i32(static_cast<uint32_t>(i32(g.ld32(info + 0xC + i * 4)) >> 1) + 5)));
        g.stf(at + 4, div_s(one, cvtsw(i32(static_cast<uint32_t>(i32(g.ld32(info + 0xC + i * 4)) >> 1) + 5))));
        g.stf(at + 0xC, g.ldf(cam + (i == 0 ? 0x84 : 0x80)));
    }
    const uint32_t mode = g.ld32(cam + 0x14);
    const float n = g.ldf(cam + 0x80);
    uint8_t flags;
    if (mode == 1)
    {
        const float a = mul_s(mul_s(mul_s(g.ldf(cam + 0x84), fbits(0xC0000000u)), n), k); // -2 far near k
        flags = g.ld8(gp - 0x7B20u) & 0xF7;
        g.stf(0x5C1018u, a);
        g.stf(0x5C1038u, a);
        const float nn = g.ldf(cam + 0x80), ff = g.ldf(cam + 0x84);
        g.st8(gp - 0x7B20u, flags);
        const float b = mul_s(add_s(ff, nn), k);
        g.stf(0x5C1028u, b);
        g.stf(0x5C1048u, b);
        ctx->f[0] = b;
    }
    else
    {
        const float ff = g.ldf(cam + 0x84);
        const float two = add_s(k, k);
        flags = g.ld8(gp - 0x7B20u) | 8;
        g.stf(0x5C1028u, two);
        g.stf(0x5C1048u, two);
        const float a = mul_s(add_s(ff, n), neg_s(k));
        g.st8(gp - 0x7B20u, flags);
        g.stf(0x5C1018u, a);
        g.stf(0x5C1038u, a);
        ctx->f[0] = a;
    }
    ret(ctx, flags);
}
