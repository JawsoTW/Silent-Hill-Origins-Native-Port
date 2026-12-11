// 0x228F60 ResampleImage228F60(dst, src): scales src into dst (32-bit pixels). The steps are src size / dst size in
// 16.16 fixed point (width +4, height +8); dst keeps flag bit 1 of src (+0). For every dst pixel 0x228CD0(src, x0,
// x1, y0, y1, rgba) averages the src box [x0, x1] x [y0, y1] into four floats, which become bytes as
// (int)(c * 255 + 0.5). Rows are at dst+0x14 with stride +0x10. Returns dst.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x228F60, ResampleImage228F60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x100);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0xE0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0xD0)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0xC0)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
    g.stf(frame.at(0xF8), ctx->f[21]);
    g.stf(frame.at(0xF0), ctx->f[20]);
    const float savedF20 = ctx->f[20], savedF21 = ctx->f[21];

    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const int32_t dstW = static_cast<int32_t>(g.ld32(dst + 4u));
    const int32_t dstH = static_cast<int32_t>(g.ld32(dst + 8u));
    const float fx = div_s(cvtsw(static_cast<int32_t>(g.ld32(src + 4u))), cvtsw(dstW));
    g.st32(dst, g.ld32(dst) | (g.ld32(src) & 2u));
    const float fy = div_s(cvtsw(static_cast<int32_t>(g.ld32(src + 8u))), cvtsw(dstH));
    const float fx16 = mul_s(fx, 65536.0f), fy16 = mul_s(fy, 65536.0f);
    const uint32_t stepX = static_cast<uint32_t>(cvtws(fx16));
    const uint32_t stepY = static_cast<uint32_t>(cvtws(fy16));
    g.st32(frame.at(0x10), stepY);
    ctx->f[0] = fy16;
    ctx->f[1] = std::bit_cast<float>(stepY);
    ctx->f[2] = std::bit_cast<float>(stepX);

    const uint32_t rgba = frame.at(0);
    uint32_t y0 = 0;
    for (int32_t row = 0; row < dstH; ++row)
    {
        const uint32_t y1 = y0 + g.ld32(frame.at(0x10));
        uint32_t out = g.ld32(dst + 0x14u) + g.ld32(dst + 0x10u) * static_cast<uint32_t>(row);
        if (dstW > 0)
        {
            ctx->f[21] = 255.0f;
            ctx->f[20] = 0.5f;
            uint32_t x0 = 0, x1 = stepX - 1u;
            for (int32_t n = dstW; n != 0; --n)
            {
                setReg(ctx, 8, y1 - 1u);
                setReg(ctx, 9, rgba);
                setReg64(ctx, 10, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(y0))));
                setReg64(ctx, 11, static_cast<uint64_t>(static_cast<int64_t>(dstW)));
                setReg64(ctx, 12, static_cast<uint64_t>(static_cast<int64_t>(dstH)));
                call(rdram, ctx, runtime, 0x228CD0u, {src, x0, x1, y0});
                for (uint32_t c = 0; c < 4; ++c)
                {
                    const float v = add_s(mul_s(g.ldf(rgba + 4u * c), 255.0f), 0.5f);
                    const int32_t b = cvtws(v);
                    g.st8(out + c, static_cast<uint8_t>(b));
                    ctx->f[0] = v;
                    ctx->f[1] = std::bit_cast<float>(b);
                }
                x1 += stepX;
                x0 += stepX;
                out += 4u;
            }
        }
        y0 = y1;
    }
    ctx->f[20] = savedF20;
    ctx->f[21] = savedF21;
    return ret(ctx, dst);
}
