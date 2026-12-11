// 0x131EF0 Update_131EF0(obj): func_126B98 (0x126B98)(obj), then *0x339168->+0x248 = 1; the animation to start
// (func_1242C0 (0x1242C0)(obj, name)): with +0x1B74 set, 0x68DCF0 unless +0x1B78 is set (then none); else 0x68DD00
// when
// +0x1980 is set (which is cleared), else 0x68DD18 when the float +0x194C is below +0xBE0, else 0x68DCF0; then
// func_13C308 (0x13C308)(obj, &buf), func_10F1F0 (0x10F1F0)(obj + 0x310, +0xEC4, &buf), func_10F220 (0x10F220)(obj +
// 0x310, +0x14D8), func_10D908 (0x10D908)(*0x3382F0, 0, 1, 1) and returns func_137C40 (0x137C40)(obj).
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.lt.s does (NaN never ordered, denormals not 0);
// the
// EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x131EF0, Update_131EF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t buf = frame.at(0);
    call(rdram, ctx, runtime, 0x126B98u, {obj});
    g.st32(g.ld32(0x339168u) + 0x248, 1);
    setReg(ctx, 4, 1);
    setReg(ctx, 5, 0);
    ctx->f[1] = g.ldf(obj + 0xBE0);
    uint32_t name = 0;
    if (g.ld32(obj + 0x1B74) != 0)
    {
        if (g.ld32(obj + 0x1B78) == 0)
            name = 0x68DCF0u;
    }
    else if (g.ld32(obj + 0x1980) != 0)
    {
        g.st32(obj + 0x1980, 0);
        name = 0x68DD00u;
    }
    else
    {
        ctx->f[0] = g.ldf(obj + 0x194C);
        name = setCC(ctx, ctx->f[0] < ctx->f[1]) ? 0x68DD18u : 0x68DCF0u;
    }
    if (name != 0)
        call(rdram, ctx, runtime, 0x1242C0u, {obj, name});
    call(rdram, ctx, runtime, 0x13C308u, {obj, buf});
    call(rdram, ctx, runtime, 0x10F1F0u, {obj + 0x310, g.ld32(obj + 0xEC4), buf});
    call(rdram, ctx, runtime, 0x10F220u, {obj + 0x310, g.ld32(obj + 0x14D8)});
    call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), 0, 1, 1});
    (static_cast<void>(call(rdram, ctx, runtime, 0x137C40u, {obj})), retVoid(ctx));
}
