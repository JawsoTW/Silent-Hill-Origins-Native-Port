// 0x1A0278 MarkInRange_1A0278(obj, near f12, far f13): for each item (0x28 bytes at +0x80) of the current group
// (obj+0x80C, 0x98-byte groups at (obj+0x804)+8, count at +0x68): flag i at obj+0x850 becomes 2 when the item's bit 1
// (+0x24) is set and its distance (+0x14) <= far, or 1 when it is clear and the distance <= near.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A0278, MarkInRange_1A0278, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float nearD = ctx->f[12], farD = ctx->f[13];
    auto group = [&]() { return g.ld32(obj + 0x80Cu) * 0x98u + g.ld32(g.ld32(obj + 0x804u) + 8u); };
    setReg(ctx, 2, group());
    if (static_cast<int32_t>(g.ld32(group() + 0x68u)) <= 0)
    {
        retVoid(ctx);
        return;
    }
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(group() + 0x68u)); ++i)
    {
        const uint32_t item = g.ld32(group() + 0x80u) + static_cast<uint32_t>(i) * 0x28u;
        ctx->f[0] = g.ldf(item + 0x14u);
        if (g.ld32(item + 0x24u) & 2u)
        {
            if (FPU_C_OLE_S(ctx->f[0], farD))
                g.st8(obj + 0x850u + static_cast<uint32_t>(i), 2);
        }
        else if (FPU_C_OLE_S(ctx->f[0], nearD))
            g.st8(obj + 0x850u + static_cast<uint32_t>(i), 1);
        setReg(ctx, 2, 0);
    }
    retVoid(ctx);
}
