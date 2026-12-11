// 0x219BB0 FindOrAddVertex(table, pos): rounds the position to thousandths ((int)(v * 1000 + 0.5) / 1000, each
// component) and looks for it among the table's 0x10-byte entries (count at +0x13880, exact float compares). Returns
// its index, or adds it at the end and returns the new index. A leaf with the rounded position on the stack.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x219BB0, FindOrAddVertex, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), pos = arg(ctx, 1);
    const Frame frame(ctx, 0x10);

    // PS2RECOMP-QUIRK: mul.s / add.s / cvt.w.s / cvt.s.w / div.s and c.eq.s go through the recompiler's FPU helpers.
    const float k1000 = fbits(0x447A0000u), half = fbits(0x3F000000u);
    const auto round = [&](float v) { return div_s(cvtsw(cvtws(add_s(mul_s(v, k1000), half))), k1000); };
    const float x = round(g.ldf(pos)), y = round(g.ldf(pos + 4u)), z = round(g.ldf(pos + 8u));
    const uint32_t at = frame.at(0);
    g.stf(at + 8u, z);
    g.stf(at, x);
    g.stf(at + 4u, y);

    const uint32_t countAt = table + 0x13880u;
    const int32_t count = static_cast<int32_t>(g.ld32(countAt));
    float last = z;
    int32_t i = 0;
    for (uint32_t e = table; i < count; ++i, e += 0x10u)
    {
        last = g.ldf(e);
        bool same = eq_s(x, last);
        if (same)
        {
            last = g.ldf(e + 4u);
            same = eq_s(y, last);
            if (same)
            {
                last = g.ldf(e + 8u);
                same = eq_s(z, last);
            }
        }
        setCC(ctx, same);
        if (same)
        {
            ctx->f[0] = last;
            ret(ctx, static_cast<uint32_t>(i));
            return;
        }
    }
    g.st32(countAt, g.ld32(countAt) + 1u);
    const uint32_t to = static_cast<uint32_t>(i) * 0x10u + table;
    g.st64(to, g.ld64(at)); // ldl / ldr, sdl / sdr
    g.st32(to + 8u, g.ld32(at + 8u));
    ctx->f[0] = last;
    ret(ctx, static_cast<uint32_t>(i));
}
