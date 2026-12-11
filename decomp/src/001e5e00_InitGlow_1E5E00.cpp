// 0x1E5E00 InitGlow_1E5E00(glow, w, h): +0 = w, +4 = h, +8 = a 16x16 texture 0x2286C0(0x10, 0x10, 0x20, 0x504);
// its pixels (0x2287C8(tex, 0, 1)) become white with alpha 128 * distance from the centre - 32 (0..255), then
// 0x2282C0(tex); 0x22AD40(tex) whenever there is a texture. Returns glow.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1E5E00, InitGlow_1E5E00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t glow = arg(ctx, 0);
    g.st32(glow, arg(ctx, 1));
    g.st32(glow + 4u, arg(ctx, 2));
    const uint32_t tex = call(rdram, ctx, runtime, 0x2286C0u, {0x10u, 0x10u, 0x20u, 0x504u});
    g.st32(glow + 8u, tex);
    if (tex == 0)
    {
        ret(ctx, glow);
        return;
    }
    uint32_t pix = call(rdram, ctx, runtime, 0x2287C8u, {tex, 0, 1});
    if (pix != 0)
    {
        for (int32_t y = 0; y < 16; ++y)
        {
            const float dy = FPU_SUB_S(FPU_MUL_S(static_cast<float>(y), 0.125f), 1.0f);
            const float dy2 = FPU_MUL_S(dy, dy);
            for (int32_t x = 0; x < 16; ++x)
            {
                const float dx = FPU_SUB_S(FPU_MUL_S(static_cast<float>(x), 0.125f), 1.0f);
                const float sum = FPU_ADD_S(FPU_MUL_S(dx, dx), dy2);
                ctx->f[12] = sum;
                float dist = FPU_SQRT_S(sum);
                if (!FPU_C_EQ_S(dist, dist)) // NaN: the library sqrtf
                {
                    call(rdram, ctx, runtime, 0x26D4B8u, {});
                    dist = ctx->f[0];
                }
                dist = FPU_MUL_S(dist, 128.0f);
                ctx->f[0] = dist;
                g.st8(pix, 0xFF);
                g.st8(pix + 1u, 0xFF);
                g.st8(pix + 2u, 0xFF);
                int32_t alpha = cvtWS(dist) - 0x20;
                if (!(alpha < 0x100))
                    alpha = 0xFF;
                setReg(ctx, 4, -1 < alpha ? 1u : 0u);
                if (!(-1 < alpha))
                    alpha = 0;
                g.st8(pix + 3u, static_cast<uint8_t>(alpha));
                setReg(ctx, 5, x + 1 < 16 ? 1u : 0u);
                pix += 4u;
            }
        }
        call(rdram, ctx, runtime, 0x2282C0u, {g.ld32(glow + 8u)});
    }
    call(rdram, ctx, runtime, 0x22AD40u, {g.ld32(glow + 8u)});
    ret(ctx, glow);
}
