// 0x1B9658 DrawPicture_1B9658(obj, view): ForEach_1AF040(obj, view); without +0x20 that is all. Sets the texture
// (render hook *0x730FE8(1, +0x268)), fills the quad at +0x150 (SetSpriteQuad_1B38A8(quad, +0x250, 0, f12-f15 =
// rect +0..+0xC, f16 = z *0x730FE0, f17 = 1 / view+0x80, f18 / f19 = u, v +0x26C / +0x270, stack: +0x274 / +0x278)),
// turns it by +0x27C (RotateQuad_1B3490(quad, 0, angle, 0, 0)) unless that is 0, scales it to the screen
// (ScaleScreenPoints4) unless +0x2C is set, and draws it (CallHook730FF8_4(quad, 4)). With +0x28 it is drawn once
// more between the hook calls (0xA, 5) (0xB, 2) and (0xA, 5) (0xB, 6). Returns the last result.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1B9658, DrawPicture_1B9658, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60); // two float arguments at +0 and +8
    constexpr uint32_t kHooks = 0x730FD8u; // +8 z, +0x10 the render-state hook
    const uint32_t obj = arg(ctx, 0), view = arg(ctx, 1), quad = obj + 0x150u;
    call(rdram, ctx, runtime, 0x1AF040u);
    if (g.ld32(obj + 0x20u) == 0)
        return ret(ctx, 0x730000u); // v0: the hooks' address half, loaded in the branch's delay slot
    auto hook = [&](uint32_t a, uint32_t b) { call(rdram, ctx, runtime, g.ld32(kHooks + 0x10u), {a, b}); };
    hook(1, g.ld32(obj + 0x268u));
    ctx->f[17] = div_s(1.0f, g.ldf(view + 0x80u));
    ctx->f[12] = g.ldf(obj);
    ctx->f[13] = g.ldf(obj + 4u);
    ctx->f[14] = g.ldf(obj + 8u);
    ctx->f[15] = g.ldf(obj + 0xCu);
    ctx->f[16] = g.ldf(kHooks + 8u);
    ctx->f[18] = g.ldf(obj + 0x26Cu);
    ctx->f[19] = g.ldf(obj + 0x270u);
    g.st32(frame.at(0), g.ld32(obj + 0x274u));
    g.st32(frame.at(8), g.ld32(obj + 0x278u));
    call(rdram, ctx, runtime, 0x1B38A8u, {quad, obj + 0x250u, 0u});
    const float angle = g.ldf(obj + 0x27Cu);
    ctx->f[12] = angle;
    ctx->f[13] = 0.0f;
    if (!eq_s(angle, 0.0f))
    {
        ctx->f[14] = 0.0f;
        call(rdram, ctx, runtime, 0x1B3490u, {quad, 0u});
    }
    if (g.ld32(obj + 0x2Cu) == 0)
        call(rdram, ctx, runtime, 0x1B3EE0u, {quad});
    call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4u});
    if (g.ld32(obj + 0x28u) == 0)
        return ret(ctx, 0);
    hook(0xA, 5);
    hook(0xB, 2);
    call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4u});
    hook(0xA, 5);
    hook(0xB, 6);
    retVoid(ctx);
}
