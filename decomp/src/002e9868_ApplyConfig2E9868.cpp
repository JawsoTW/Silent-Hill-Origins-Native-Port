// 0x2E9868 ApplyConfig2E9868 (obj, cfg): copies a config into obj +0x40's block: +0x1B8 cfg +4, and from the record cfg +0: +0x1C0 its kind +4,
// +0x1C8 its mode +0xC and +0x1C4 its rate +8 (as is, or for mode 1 packed from the float: 0x308DD8 splits it into a
// mantissa and an exponent word; then (int(exponent bits) << 10) | int(mantissa * 1024) through 0x1F8088). Kind 1:
// 0x3129C8 (strcpy) of the record's +0 into +0x1CC and +0x1BC points there (+0x1040 + 0x1CC); kind 2: 16 bytes from
// +0 to obj +0x28C, +0x1BC = +0x1040 + 0x24C; kind 3: +0x1BC = the record's +0. Then 0x2EDCC0(obj + 0x2C0, cfg) and
// obj +0x2CC = +0x1040 + 0x1B4, which it returns
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2E9868, ApplyConfig2E9868, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    const uint32_t s = obj + 0x40;
    float *const f = ctx->f;
    const Frame frame(ctx, 0x70);
    uint32_t rec = g.ld32(cfg);
    if (g.ld32(rec + 0xC) == 1)
    {
        f[12] = g.ldf(rec + 8);
        jal(rdram, ctx, runtime, 0x308DD8u, {frame.at(0)});
        const float mantissa = f[0];
        f[12] = g.ldf(frame.at(0));
        const uint32_t high = jal(rdram, ctx, runtime, 0x1F8088u) << 10;
        f[12] = mul_s(mantissa, 1024.0f);
        g.st32(s + 0x1C4, high | jal(rdram, ctx, runtime, 0x1F8088u));
    }
    else
        g.st32(s + 0x1C4, g.ld32(rec + 8));
    g.st32(s + 0x1B8, g.ld32(cfg + 4));
    g.st32(s + 0x1C0, g.ld32(g.ld32(cfg) + 4));
    g.st32(s + 0x1C8, g.ld32(g.ld32(cfg) + 0xC));
    rec = g.ld32(cfg);
    const uint32_t kind = g.ld32(rec + 4);
    if (kind == 1)
    {
        jal(rdram, ctx, runtime, 0x3129C8u, {s + 0x1CC, g.ld32(rec)});
        g.st32(s + 0x1BC, g.ld32(obj + 0x1040) + 0x1CC);
    }
    else if (kind == 2)
    {
        const uint32_t from = g.ld32(rec);
        for (uint32_t k = 0; k < 16; ++k)
            g.st8(obj + 0x28C + k, g.ld8(from + k));
        g.st32(s + 0x1BC, g.ld32(obj + 0x1040) + 0x24C);
    }
    else if (kind == 3)
        g.st32(s + 0x1BC, g.ld32(rec));
    jal(rdram, ctx, runtime, 0x2EDCC0u, {obj + 0x2C0, cfg});
    const uint32_t v = g.ld32(obj + 0x1040) + 0x1B4;
    g.st32(obj + 0x2CC, v);
    ret(ctx, v);
}
