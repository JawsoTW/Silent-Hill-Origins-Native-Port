// 0x26C4A8 floorf(x) (newlib s_floorf.c, here with the EE's float add/compare): result in f0. 11 call sites.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x26C4A8, floorf, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const float x = farg(ctx, 0);
    const float huge = fbits(0x7149F2CAu); // 1e30
    uint32_t ix = std::bit_cast<uint32_t>(x);
    const int32_t j0 = ((static_cast<int32_t>(ix) >> 23) & 0xFF) - 0x7F;
    if (j0 < 23)
    {
        if (j0 < 0)
        {
            if (lt_s(0.0f, add_s(x, huge)))
            {
                if (static_cast<int32_t>(ix) >= 0)
                    ix = 0;
                else if ((ix & 0x7FFFFFFFu) != 0)
                    ix = 0xBF800000u;
            }
        }
        else
        {
            const uint32_t i = 0x007FFFFFu >> j0;
            if ((ix & i) == 0)
            {
                ctx->f[0] = x;
                return retVoid(ctx);
            }
            if (lt_s(0.0f, add_s(x, huge)))
            {
                if (static_cast<int32_t>(ix) < 0)
                    ix += 0x00800000u >> j0;
                ix &= ~i;
            }
        }
        ctx->f[12] = fbits(ix);
        ctx->f[0] = fbits(ix);
        return retVoid(ctx);
    }
    ctx->f[0] = j0 == 0x80 ? add_s(x, x) : x; // inf or NaN : integral
    retVoid(ctx);
}
