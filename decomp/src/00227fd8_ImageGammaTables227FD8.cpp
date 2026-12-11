// 0x227FD8 ImageGammaTables227FD8(gamma in f12) (RenderWare _rwImageSetGamma's table build): in the image module (offset
// at 0x6B3E90 in the engine globals 0x730FC8) the gamma goes to +0x20C and two 256-byte tables are made, entry 0 = 0:
// +0x0C..: (int)(pow(i / 255, 1 / gamma) * 255 + 0.5), +0x10C..: (int)(pow(i / 255, gamma) * 255 + 0.5), for i = 1..255.
// pow is the C library's double one (0x26C850), with 0x1F8150 / 0x1F7E60 for float <-> double. The module offset is
// read again for every entry. Returns 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include "rw_engine.h"

PS2X_DECOMP(0x227FD8, ImageGammaTables227FD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    g.stf(frame.at(0x48), ctx->f[21]);
    g.stf(frame.at(0x60), ctx->f[24]);
    const float gamma = ctx->f[12];
    const float inverse = div_s(1.0f, gamma);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[17], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[18], 16);
    g.stf(frame.at(0x58), ctx->f[23]);
    g.stf(frame.at(0x50), ctx->f[22]);
    std::memcpy(&rdram[frame.at(0x30)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    g.stf(frame.at(0x40), ctx->f[20]);

    const uint32_t module = g.ld32(0x6B3E90u) + rw_engine::kGlobals;
    g.st8(module + 0x10Cu, 0);
    g.stf(module + 0x20Cu, gamma);
    g.st8(module + 0x0Cu, 0);
    const float k255 = fbits(0x437F0000u), kHalf = 0.5f;
    setReg(ctx, 18, rw_engine::kGlobals);
    // one table entry: (int)((float)pow((double)x, (double)power) * 255 + 0.5)
    auto entry = [&](float x, float power) -> int32_t
    {
        ctx->f[12] = x;
        call(rdram, ctx, runtime, 0x1F8150u, {});
        const uint64_t xd = reg64(ctx, 2);
        setReg64(ctx, 16, xd);
        ctx->f[12] = power;
        call(rdram, ctx, runtime, 0x1F8150u, {});
        setReg64(ctx, 4, xd);
        setReg64(ctx, 5, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x26C850u, {});
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x1F7E60u, {});
        ctx->f[0] = add_s(mul_s(ctx->f[0], k255), kHalf);
        const int32_t v = cvtws(ctx->f[0]);
        std::memcpy(&ctx->f[1], &v, 4);
        setReg(ctx, 4, static_cast<uint32_t>(v));
        return v;
    };
    for (int32_t i = 1; i < 0x100; ++i)
    {
        setReg(ctx, 17, static_cast<uint32_t>(i));
        const float x = div_s(cvtsw(i), k255);
        ctx->f[20] = x;
        const int32_t a = entry(x, inverse);
        setReg(ctx, 2, g.ld32(0x6B3E90u) + rw_engine::kGlobals + static_cast<uint32_t>(i));
        g.st8(reg(ctx, 2) + 0x0Cu, static_cast<uint8_t>(a));
        const int32_t b = entry(x, gamma);
        const uint32_t at = g.ld32(0x6B3E90u) + rw_engine::kGlobals + static_cast<uint32_t>(i);
        setReg(ctx, 2, at);
        setReg(ctx, 3, i + 1 < 0x100 ? 1u : 0u);
        g.st8(at + 0x10Cu, static_cast<uint8_t>(b));
    }
    setReg(ctx, 17, 0x100u);
    ctx->f[12] = gamma;
    ctx->f[20] = g.ldf(frame.at(0x40));
    ctx->f[21] = g.ldf(frame.at(0x48));
    ctx->f[22] = g.ldf(frame.at(0x50));
    ctx->f[23] = g.ldf(frame.at(0x58));
    ctx->f[24] = g.ldf(frame.at(0x60));
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x30)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[18], &rdram[frame.at(0x10)], 16);
    setReg(ctx, 2, 1);
    ctx->pc = reg(ctx, 31);
}
