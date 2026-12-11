// 0x2E99D0 QueryConfig2E99D0 (obj, cfg): asks the other processor about a config. Builds the request at 0x70E480 (+0 obj +0x1044, +4 = 2, +0x88
// the kind cfg +4; +8 the name / 16 bytes / pointer for kinds 1 / 2 / 3, like ApplyConfig2E9868), flushes it (0x321B90),
// sends 0xC0 bytes through 0x2E8E00(gp-0x737C word, request, 0xC0, 0x3C, 0, 0x321210's answer, 0, 0) with 0x321210 /
// 0x321240 around it, and reads the answer back uncached (0x2070E480). Answer +0x88 = 0: cfg +0x10, +4, +0xC cleared.
// Else cfg +0x10 = +0x8C, cfg +8 = +0x90, or for mode 1 (cfg +0xC) the float +0x90 / +0x94 (both unsigned)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2E99D0, QueryConfig2E99D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    const uint32_t request = 0x70E480u, answer = request | 0x20000000u; // the answer is read through the uncached mirror
    float *const f = ctx->f;
    g.st32(request + 0, g.ld32(obj + 0x1044));
    g.st32(request + 4, 2);
    g.st32(request + 0x88, g.ld32(cfg + 4));
    const uint32_t kind = g.ld32(cfg + 4);
    if (kind == 2)
    {
        const uint32_t from = g.ld32(cfg);
        for (uint32_t k = 0; k < 16; ++k)
            g.st8(request + 8 + k, g.ld8(from + k));
    }
    else if (kind == 1)
        jal(rdram, ctx, runtime, 0x3129C8u, {request + 8, g.ld32(cfg)});
    else if (kind == 3)
        g.st32(request + 8, g.ld32(cfg));
    jal(rdram, ctx, runtime, 0x321B90u, {request, request + 0xBF});
    const uint32_t state = jal(rdram, ctx, runtime, 0x321210u);
    jal(rdram, ctx, runtime, 0x2E8E00u, {g.ld32(reg(ctx, 28) - 0x737C), request, 0xC0, 0x3C, 0, state, 0, 0});
    jal(rdram, ctx, runtime, 0x321240u);
    if (g.ld32(answer + 0x88) == 0)
    {
        g.st32(cfg + 0x10, 0);
        g.st32(cfg + 4, 0);
        g.st32(cfg + 0xC, 0);
        retVoid(ctx); // 0x321240's v0
        return;
    }
    g.st32(cfg + 0x10, g.ld32(answer + 0x8C));
    const uint32_t mode = g.ld32(cfg + 0xC);
    uint32_t num = g.ld32(answer + 0x90);
    g.st32(cfg + 8, num);
    if (mode != 1)
    {
        ret(ctx, num);
        return;
    }
    // unsigned to float the way the compiler does it: halve (keeping the low bit) when the top bit is set, then double
    auto toFloat = [](uint32_t &v) {
        if (static_cast<int32_t>(v) >= 0)
            return cvtsw(static_cast<int32_t>(v));
        v = (v & 1) | (v >> 1);
        const float half = cvtsw(static_cast<int32_t>(v));
        return add_s(half, half);
    };
    f[1] = toFloat(num);
    uint32_t den = g.ld32(answer + 0x94);
    f[0] = toFloat(den);
    f[0] = div_s(f[1], f[0]);
    g.stf(cfg + 8, f[0]);
    ret(ctx, den); // v0 is the (maybe halved) denominator word
}
