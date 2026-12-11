// 0x2DDB40 StreamBytesToUnits (s, bytes): turns a byte count of stream s into its units: with the formats at 0x6AF130 or 0x6AF190 (by
// 0x2DF450 on s->+4) and 2 channels (+0xD) the ratio bytes / 0x2DD478(s) is scaled by gp-0x7D64 in floats, otherwise
// 0x2DD8F8(s) * (bytes / 0x2DD478(s)); divided by the channel count unless flag 4 of +0x18
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2DDB40, StreamBytesToUnits, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(s64), bytes = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x2DD8F8u);
    const uint32_t per = static_cast<uint32_t>(reg64(ctx, 2));
    setReg64(ctx, 4, s64);
    jal(rdram, ctx, runtime, 0x2DD478u);
    const uint32_t block = static_cast<uint32_t>(reg64(ctx, 2));
    setReg(ctx, 4, g.ld32(s + 4));
    setReg(ctx, 5, 0x6AF130u);
    jal(rdram, ctx, runtime, 0x2DF450u);
    bool known = reg64(ctx, 2) == 0;
    if (!known)
    {
        setReg(ctx, 4, g.ld32(s + 4));
        setReg(ctx, 5, 0x6AF190u);
        jal(rdram, ctx, runtime, 0x2DF450u);
        known = reg64(ctx, 2) == 0;
    }
    // a zero divisor would hit the game's break 7 (divide by zero) trap; the divide itself gives 0xFFFFFFFF
    uint32_t units;
    if (known && g.ld8(s + 0xD) == 2)
    {
        // (the game converts the low 32 bits as unsigned values)
        auto utof = [](uint32_t v) {
            if (static_cast<int32_t>(v) >= 0)
                return cvtsw(static_cast<int32_t>(v));
            const float h = cvtsw(static_cast<int32_t>((v >> 1) | (v & 1u)));
            return add_s(h, h);
        };
        const float ratio = div_s(utof(bytes), utof(block));
        ctx->f[0] = mul_s(g.ldf(0x6BB070u - 0x7D64u), ratio);
        units = static_cast<uint32_t>(cvtws(ctx->f[0]));
    }
    else
        units = per * (block != 0 ? bytes / block : 0xFFFFFFFFu);
    if ((g.ld8(s + 0x18) & 4) == 0)
    {
        const uint32_t channels = g.ld8(s + 0xD);
        units = channels != 0 ? units / channels : 0xFFFFFFFFu;
    }
    ret(ctx, units);
}
