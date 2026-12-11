// 0x14CB50 ApplyTintToModel(obj): with a model obj->+0x120 that GetAtGpOffset (0x25E8F8) says is ready (0)
// and an owner obj->+0x20: the colour bytes at 0x6B4128 become floats 0..1 at obj->+0x124 (r, g, b, a); then
// Reparent (0x22B5A8)(model, owner->+4), SetFloat14AndLink (0x2570E8)(model, *0x735060), SetRangeAllSame
// (0x257128)(model, obj + 0x124) and Call25E7F8OnItem (0x17BAA8)(*0x33870C, model, (*0x33870C)->+0xC); returns
// what the last call returned
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x14CB50, ApplyTintToModel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    if (g.ld32(obj + 0x120) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x25E8F8u, {g.ld32(obj + 0x120)});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t owner = g.ld32(obj + 0x20);
    if (owner == 0)
    {
        retVoid(ctx);
        return;
    }
    // the game copies the 4 colour bytes through two stack words byte by byte
    const uint32_t colour = g.ld32(0x6B4128u);
    g.st32(frame.at(0x10), colour);
    g.st32(frame.at(0), colour);
    const float level = g.ldf(0x735060u);
    const uint32_t model = g.ld32(obj + 0x120);
    auto unit = [&](uint32_t byte) { return FPU_DIV_S(FPU_CVT_S_W(g.ld8(frame.at(byte))), asFloat(0x437F0000u)); };
    const float c1 = unit(1), c3 = unit(3), c0 = unit(0), c2 = unit(2);
    g.stf(obj + 0x128, c1);
    g.stf(obj + 0x130, c3);
    g.stf(obj + 0x124, c0);
    g.stf(obj + 0x12C, c2);
    call(rdram, ctx, runtime, 0x22B5A8u, {model, g.ld32(owner + 4)});
    ctx->f[12] = level;
    call(rdram, ctx, runtime, 0x2570E8u, {g.ld32(obj + 0x120)});
    call(rdram, ctx, runtime, 0x257128u, {g.ld32(obj + 0x120), obj + 0x124});
    const uint32_t scene = g.ld32(0x33870Cu);
    call(rdram, ctx, runtime, 0x17BAA8u, {scene, g.ld32(obj + 0x120), g.ld32(scene + 0xC)});
    retVoid(ctx);
}
