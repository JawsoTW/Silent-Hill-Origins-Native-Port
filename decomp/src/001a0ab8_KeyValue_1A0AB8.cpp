// 0x1A0AB8 KeyValue_1A0AB8(obj, t f12): when bit 6 of +0x83C is set, the current group (obj+0x80C, 0x98-byte groups at
// (obj+0x804)+8) has keys {start, end, value} (12 bytes at +0x8C, count at +0x74): the first with start <= t +
// obj+0x814 and t < end becomes +0x830 and its value is returned in f0; otherwise 0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A0AB8, KeyValue_1A0AB8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float t = ctx->f[12];
    const uint32_t on = (g.ld32(obj + 0x83Cu) >> 6) & 1u;
    setReg(ctx, 2, on);
    if (on == 0)
    {
        fret(ctx, 0.0f);
        return;
    }
    const uint32_t index = g.ld32(obj + 0x80Cu), groups = obj + 0x804u;
    auto group = [&]() { return index * 0x98u + g.ld32(g.ld32(groups) + 8u); };
    const float at = FPU_ADD_S(t, g.ldf(obj + 0x814u));
    ctx->f[1] = at;
    setReg(ctx, 2, 0);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(group() + 0x74u)); ++i)
    {
        const uint32_t key = g.ld32(group() + 0x8Cu) + static_cast<uint32_t>(i) * 0xCu;
        ctx->f[0] = g.ldf(key);
        if (!FPU_C_OLE_S(g.ldf(key), at))
            continue;
        ctx->f[0] = g.ldf(key + 4u);
        if (FPU_C_OLT_S(t, g.ldf(key + 4u)))
        {
            g.st32(obj + 0x830u, static_cast<uint32_t>(i));
            const uint32_t found = g.ld32(group() + 0x8Cu) + static_cast<uint32_t>(i) * 0xCu;
            setReg(ctx, 2, found);
            if (found == 0)
                fret(ctx, 0.0f);
            else
                fret(ctx, g.ldf(found + 8u));
            return;
        }
    }
    setReg(ctx, 2, 0);
    fret(ctx, 0.0f);
}
