// 0x1561F8 StaticInit_1561F8(init, key): the static-object helper for key 0xFFFF (any other key: v0 = 0xFFFF).
// With init set it clears the 0x10-byte block 0x6BF028, fills the layout box 0x6BF028..0x6BF048 from the template
// 0x692A08 (halves, offsets of 4.5 / 6.5 / 9 / 13 / 5 / 33 / 43, the size 12), clears the ref 0x6BF050 (ClearRef
// (0x1FEF98)), keeps InternString (0x1FC9A8)(0x6929F8) in 0x6BF058 and builds the table 0x6BF060
// (NewNodeAndInsert (0x1FE1A8)(table, 0x6929F8, 0x156388, 0x10C)); with init 0 it tears the table down
// (func_1FD730 (0x1FD730)(table, 2)) and destroys the ref (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1561F8, StaticInit_1561F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    if (reg64(ctx, 5) != 0xFFFFu)
        return ret(ctx, 0xFFFFu);
    constexpr uint32_t kBox = 0x6BF028u, kRef = 0x6BF050u, kTable = 0x6BF060u, kName = 0x6929F8u;
    if (reg64(ctx, 4) == 0)
    {
        call(rdram, ctx, runtime, 0x1FD730u, {kTable, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {kRef, 2});
        return retVoid(ctx);
    }
    call(rdram, ctx, runtime, 0x3124F4u, {kBox, 0, 0x10});
    constexpr uint32_t t = 0x692A08u; // the layout template
    const float halfW = sub_s(mul_s(g.ldf(t + 0x28), 0.5f), 4.5f);
    const float halfH = sub_s(mul_s(g.ldf(t + 0xC), 0.5f), 6.5f);
    const float right = add_s(add_s(g.ldf(t + 0x40), g.ldf(t + 0x48)), 9.0f);
    const float left = sub_s(sub_s(g.ldf(t), 9.0f), 5.0f);
    const float top = sub_s(sub_s(g.ldf(t + 0x24), 13.0f), 5.0f);
    const float y = add_s(g.ldf(t + 4), halfH);
    const float x = add_s(g.ldf(t + 0x20), halfW);
    const float x2 = add_s(g.ldf(t + 0x20), 43.0f);
    const float y2 = add_s(g.ldf(t + 0x24), 33.0f);
    g.stf(kBox + 0xC, 12.0f);
    g.stf(0x6BF038u, y);
    g.stf(0x6BF040u, right);
    g.stf(0x6BF03Cu, left);
    g.stf(0x6BF044u, x);
    g.stf(kBox, x2);
    g.stf(0x6BF048u, top);
    g.stf(kBox + 4, y2);
    g.stf(kBox + 8, 12.0f);
    call(rdram, ctx, runtime, 0x1FEF98u, {kRef});
    g.st32(0x6BF058u, call(rdram, ctx, runtime, 0x1FC9A8u, {kName}));
    call(rdram, ctx, runtime, 0x1FE1A8u, {kTable, kName, 0x156388u, 0x10C});
    retVoid(ctx);
}
