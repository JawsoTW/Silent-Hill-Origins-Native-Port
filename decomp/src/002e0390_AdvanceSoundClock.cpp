// 0x2E0390 AdvanceSoundClock (): now = 0x2E3568() and rate = 0x2E3578(); the ticks since the last call (gp-0x73D8; one less when the counter
// wrapped) over the rate, times 1000, are added (truncated) to the millisecond count at gp-0x73DC, which it returns
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2E0390, AdvanceSoundClock, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t now = jal(rdram, ctx, runtime, 0x2E3568u);
    const uint32_t rate = jal(rdram, ctx, runtime, 0x2E3578u);
    const uint32_t last = g.ld32(0x6BB070u - 0x73D8u);
    const uint32_t ticks = now < last ? (now - 1) - last : now - last;
    float t, r;
    if (static_cast<int32_t>(ticks) >= 0)
        t = cvtsw(static_cast<int32_t>(ticks));
    else
    {
        const float half = cvtsw(static_cast<int32_t>((ticks >> 1) | (ticks & 1u)));
        t = add_s(half, half);
    }
    if (static_cast<int32_t>(rate) >= 0)
        r = cvtsw(static_cast<int32_t>(rate));
    else
    {
        const float half = cvtsw(static_cast<int32_t>((rate >> 1) | (rate & 1u)));
        r = add_s(half, half);
    }
    const float seconds = div_s(t, r);
    const uint32_t ms = g.ld32(0x6BB070u - 0x73DCu);
    g.st32(0x6BB070u - 0x73D8u, now);
    ctx->f[0] = mul_s(seconds, 1000.0f);
    const uint32_t total = ms + static_cast<uint32_t>(cvtws(ctx->f[0]));
    g.st32(0x6BB070u - 0x73DCu, total);
    ret(ctx, total);
}
