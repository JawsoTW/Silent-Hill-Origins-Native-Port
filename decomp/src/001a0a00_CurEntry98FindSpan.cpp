// 0x1A0A00 CurEntry98FindSpan(obj, t f12): in the current 0x98-byte entry (see 0x1A0808) the spans {from, to, ?}
// (12 bytes each, count at +0x74, array at +0x8C) are searched for the first with from <= t + (float obj+0x814) and
// t < to; obj+0x830 = its index and its address is returned; 0 if none. (Index and table read again as the game does.)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A0A00, CurEntry98FindSpan, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t i = g.ld32(obj + 0x80Cu);
    uint32_t tab = g.ld32(obj + 0x804u);
    const float off = g.ldf(obj + 0x814u);
    const uint32_t n = g.ld32(i * 0x98u + g.ld32(tab + 8u) + 0x74u);
    const float lim = FPU_ADD_S(ctx->f[12], off);
    ctx->f[0] = off;
    ctx->f[1] = lim;
    if (static_cast<int32_t>(n) <= 0)
        return ret(ctx, 0);
    uint32_t k = 0, o = 0;
    for (;;)
    {
        const uint32_t eoff = i * 0x98u;
        const uint32_t span = o + g.ld32(eoff + g.ld32(tab + 8u) + 0x8Cu);
        float f = g.ldf(span);
        ctx->f[0] = f;
        if (FPU_C_OLE_S(f, lim))
        {
            f = g.ldf(span + 4u);
            ctx->f[0] = f;
            if (FPU_C_OLT_S(ctx->f[12], f))
            {
                g.st32(obj + 0x830u, k);
                return ret(ctx, g.ld32(eoff + g.ld32(tab + 8u) + 0x8Cu) + o);
            }
        }
        i = g.ld32(obj + 0x80Cu);
        ++k;
        tab = g.ld32(obj + 0x804u);
        const uint32_t cnt = g.ld32(i * 0x98u + g.ld32(tab + 8u) + 0x74u);
        o += 0xCu;
        if (!(static_cast<int32_t>(k) < static_cast<int32_t>(cnt)))
            break;
    }
    ret(ctx, 0);
}
