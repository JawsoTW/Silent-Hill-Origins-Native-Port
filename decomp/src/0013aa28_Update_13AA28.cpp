// 0x13AA28 Update_13AA28(obj, f12 dt): func_12A490 (0x12A490) and func_13ABE8 (0x13ABE8)(obj, dt); +0x2DB8 = 1
// when the current animation name (func_1A0860 (0x1A0860)(+0x360)) is "0x68EDC0" or "0x68EDC8" (func_197160
// (0x197160)); func_13B3B0 (0x13B3B0)(obj, the motion +0x1E0 is func_101BA0 (0x101BA0)(obj + 0x40, 0x68EDD0));
// func_19FF28 (0x19FF28)(+0x360, +0x2D90, 0). The player (asked of *0x6B45E0 with func_1FF460 (0x1FF460)) whose state
// name (+0x34/+0xC0) is not 0x68EDE8 (func_317258 (0x317258)) sets +0x2DBC; while it is set, a player not in
// +0x34/+0xF8
// or a +0x360->+0x810 above 15 plays the sound (19FF28(.., 1)) and clears it. A pending +0x2DAC goes to func_165AF8
// (0x165AF8)(*0x338668, ..). Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x13AA28, Update_13AA28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x70);
    const uint32_t msg = frame.at(0);
    call(rdram, ctx, runtime, 0x12A490u, {obj});
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x13ABE8u, {obj});
    const uint32_t name = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x360});
    if (call(rdram, ctx, runtime, 0x197160u, {name, 0x68EDC0u}) != 0 ||
        call(rdram, ctx, runtime, 0x197160u, {name, 0x68EDC8u}) != 0)
        g.st32(obj + 0x2DB8, 1);
    const uint32_t motion = g.ld32(obj + 0x1E0);
    const bool idle = motion == call(rdram, ctx, runtime, 0x101BA0u, {obj + 0x40, 0x68EDD0u});
    call(rdram, ctx, runtime, 0x13B3B0u, {obj, idle ? 1u : 0u});
    const uint32_t sounds = obj + 0x360, cue = obj + 0x2D90;
    call(rdram, ctx, runtime, 0x19FF28u, {sounds, cue, 0});
    const uint32_t to = g.ld32(0x6B45E0u);
    g.st32(msg + 0, to);
    g.st32(msg + 4, 0);
    if (to != g.ld32(0x701A70u) && g.ld32(to) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {msg});
    const uint32_t player = g.ld32(msg + 4);
    const uint32_t vtable = g.ld32(player + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xC0));
    const uint32_t method = g.ld32(vtable + 0xC4);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {player + delta});
    if (call(rdram, ctx, runtime, 0x317258u, {reg(ctx, 2), 0x68EDE8u}) == 0)
        g.st32(obj + 0x2DBC, 1);
    bool play = false;
    if (g.ld32(obj + 0x2DBC) != 0)
    {
        const uint32_t vtable2 = g.ld32(player + 0x34);
        const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0xF8));
        const uint32_t method2 = g.ld32(vtable2 + 0xFC);
        setReg(ctx, 3, vtable2);
        setReg(ctx, 2, method2);
        call(rdram, ctx, runtime, method2, {player + delta2});
        play = reg(ctx, 2) == 0;
    }
    if (!play)
    {
        ctx->f[1] = g.ldf(sounds + 0x810);
        ctx->f[0] = 15.0f;
        play = setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1]));
        if (!play)
            setReg(ctx, 4, sounds);
    }
    if (play)
    {
        call(rdram, ctx, runtime, 0x19FF28u, {sounds, cue, 1});
        g.st32(obj + 0x2DBC, 0);
    }
    const uint32_t pending = g.ld32(obj + 0x2DAC);
    if (pending == 0)
    {
        setReg(ctx, 5, 0);
        ret(ctx, 0x340000u);
        return;
    }
    const uint32_t v0 = call(rdram, ctx, runtime, 0x165AF8u, {g.ld32(0x338668u), pending});
    g.st32(obj + 0x2DAC, 0);
    ret(ctx, v0);
}
