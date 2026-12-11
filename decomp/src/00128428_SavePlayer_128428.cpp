// 0x128428 SavePlayer_128428(obj): into the save block func_1F48D0 (0x1F48D0) the section named by the 12-name
// table 0x68CF68 (func_1F4F58 (0x1F4F58)(block, name, 1)), then its entry +0x2C30, gets: whether the float +0xC1C is
// 0
// or less (func_1F4BB8 (0x1F4BB8)), the position func_13C330 (0x13C330)(obj + 0x40) and turn func_13C3C0 (0x13C3C0)
// (three
// floats each, func_1F4C30 (0x1F4C30)), the float +0xD54 and the words +0x27DC, +0x27F8 and +0x2814.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x128428, SavePlayer_128428, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t names = 0x68CF68u;
    const uint32_t block = call(rdram, ctx, runtime, 0x1F48D0u);
    if (block == 0)
    {
        ret(ctx, 0x690000u); // left in v0 by the delay slot
        return;
    }
    const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {block, g.ld32(names), 1});
    if (section == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(obj + 0x2C30) == 0)
    {
        ret(ctx, section);
        return;
    }
    const uint32_t entry = call(rdram, ctx, runtime, 0x1F4F58u, {section, g.ld32(obj + 0x2C30), 1});
    if (entry == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[1] = g.ldf(obj + 0xC1C);
    ctx->f[0] = 0.0f;
    const uint32_t dead = setCC(ctx, FPU_C_OLE_S(ctx->f[1], ctx->f[0])) ? 1u : 0u;
    call(rdram, ctx, runtime, 0x1F4BB8u, {entry, g.ld32(names + 4), dead});
    for (uint32_t i = 0; i < 3; ++i)
    {
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj + 0x40});
        ctx->f[12] = g.ldf(pos + 4 * i);
        call(rdram, ctx, runtime, 0x1F4C30u, {entry, g.ld32(names + 8 + 4 * i)});
    }
    for (uint32_t i = 0; i < 3; ++i)
    {
        const uint32_t turn = call(rdram, ctx, runtime, 0x13C3C0u, {obj + 0x40});
        ctx->f[12] = g.ldf(turn + 4 * i);
        call(rdram, ctx, runtime, 0x1F4C30u, {entry, g.ld32(names + 0x14 + 4 * i)});
    }
    ctx->f[12] = g.ldf(obj + 0xD54);
    call(rdram, ctx, runtime, 0x1F4C30u, {entry, g.ld32(names + 0x20)});
    call(rdram, ctx, runtime, 0x1F4BB8u, {entry, g.ld32(names + 0x24), g.ld32(obj + 0x27DC)});
    call(rdram, ctx, runtime, 0x1F4BB8u, {entry, g.ld32(names + 0x28), g.ld32(obj + 0x27F8)});
    (static_cast<void>(call(rdram, ctx, runtime, 0x1F4BB8u, {entry, g.ld32(names + 0x2C), g.ld32(obj + 0x2814)})), retVoid(ctx));
}
