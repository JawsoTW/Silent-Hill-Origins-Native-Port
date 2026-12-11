// 0x1B2DF0 HandleMessage_1B2DF0(obj, msg): after the base handler (0x13C2F0, empty), by the message id msg+0:
//  - the start id +0x44: the owner part +0x38 takes the shared refs 0x6F8880 (0x1FF260(owner, ref, 0, 0x8000)) and
//    0x6F8918 (0x1FF260(owner, ref, 0, 0)) unless it holds them already (ListHasItem); +0x8C = GetCurrent702D34(0),
//    the time +0x88 = 0 and the alpha byte +0x77 = 0.
//  - the id +0x54: the time +0x88 is raised to at least +0x84.
//  - the tick 0x6F8880 (with data msg+4, its float +8 the step): time += step. Past the end +0x80 the fade is over:
//    alpha 0, both shared refs released (ReleaseRef) and the sound +0x4C plays (0x1FF460 on a stack pair {sound,
//    0}) unless it is the null sound *0x701A70 or has no data. Past the fade-out start +0x84 the alpha falls from 255
//    to 0; before the fade-in end +0x7C it rises from 0 to 255; in between it is 255.
//  - the draw 0x6F8918, with a name +0x5C, while 0x1D7688() is 0 and +0x8C is set: draws through 0x2173B0
//    (GetCurrent702D34(0), +0x5C, +0x60, +0x74, +0x70, f12 = +0x78) with the render states 6 and 8 (hooks
//    *0x730FEC get / *0x730FE8 set at 0x730FD8) set to 0 around it.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1B2DF0, HandleMessage_1B2DF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70); // the sound pair at +0, the two saved render states at +0x10 / +0x14
    constexpr uint32_t kTick = 0x6F8880u, kDraw = 0x6F8918u, kHooks = 0x730FD8u;
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1), owner = obj + 0x38u;
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0x44u))
    {
        if (call(rdram, ctx, runtime, 0x1FF338u, {owner, kTick}) == 0)
            call(rdram, ctx, runtime, 0x1FF260u, {owner, kTick, 0u, 0x8000u});
        if (call(rdram, ctx, runtime, 0x1FF338u, {owner, kDraw}) == 0)
            call(rdram, ctx, runtime, 0x1FF260u, {owner, kDraw, 0u, 0u});
        g.st32(obj + 0x8Cu, call(rdram, ctx, runtime, 0x216EA0u, {0u}));
        g.st32(obj + 0x88u, 0);
        g.st8(obj + 0x77u, 0);
        return retVoid(ctx);
    }
    if (id == g.ld32(obj + 0x54u))
    {
        const float time = g.ldf(obj + 0x88u), fadeOut = g.ldf(obj + 0x84u);
        ctx->f[0] = time;
        if (lt_s(time, fadeOut))
            g.stf(obj + 0x88u, fadeOut);
        return ret(ctx, id);
    }
    setReg(ctx, 6, kTick); // a2: the game sets it in a delay slot with the compare (callees see it)
    if (id == g.ld32(kTick))
    {
        const uint32_t data = g.ld32(msg + 4u);
        if (data == 0)
            return ret(ctx, id);
        const float before = g.ldf(obj + 0x88u), end = g.ldf(obj + 0x80u);
        const float time = add_s(before, g.ldf(data + 8u));
        g.stf(obj + 0x88u, time);
        if (lt_s(end, time))
        {
            ctx->f[0] = before;
            g.st8(obj + 0x77u, 0);
            call(rdram, ctx, runtime, 0x1FEC30u, {owner, kTick});
            call(rdram, ctx, runtime, 0x1FEC30u, {owner, kDraw});
            const uint32_t sound = g.ld32(obj + 0x4Cu), none = g.ld32(0x701A70u);
            if (sound == none)
                return ret(ctx, 0x700000u); // v0: the address half loaded for the null sound
            if (g.ld32(sound) == 0)
                return ret(ctx, 0);
            g.st32(frame.at(0), sound);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
            return retVoid(ctx);
        }
        const float fadeOut = g.ldf(obj + 0x84u);
        float alpha;
        if (lt_s(fadeOut, time))
            alpha = add_s(mul_s(div_s(sub_s(time, fadeOut), sub_s(end, fadeOut)), -255.0f), 255.0f);
        else
        {
            const float fadeIn = g.ldf(obj + 0x7Cu);
            ctx->f[0] = fadeOut;
            if (lt_s(fadeIn, time))
            {
                g.st8(obj + 0x77u, 0xFF);
                return ret(ctx, 0xFF);
            }
            alpha = add_s(mul_s(div_s(sub_s(time, 0.0f), sub_s(fadeIn, 0.0f)), 255.0f), 0.0f);
        }
        ctx->f[0] = alpha;
        const int32_t a = cvtws(alpha);
        g.st8(obj + 0x77u, static_cast<uint8_t>(a));
        return ret(ctx, static_cast<uint32_t>(a));
    }
    if (id != g.ld32(kDraw))
        return ret(ctx, 0x700000u); // v0: the address half the game loaded for the compare
    if (g.ld32(obj + 0x5Cu) == 0)
        return ret(ctx, 0);
    if (const uint32_t busy = call(rdram, ctx, runtime, 0x1D7688u, {id}))
        return ret(ctx, busy);
    if (g.ld32(obj + 0x8Cu) == 0)
        return ret(ctx, 0);
    const uint32_t saved6 = frame.at(0x10u), saved8 = frame.at(0x14u);
    auto hook = [&](uint32_t slot, uint32_t a, uint32_t b) { call(rdram, ctx, runtime, g.ld32(kHooks + slot), {a, b}); };
    hook(0x14u, 6, saved6);
    hook(0x14u, 8, saved8);
    hook(0x10u, 6, 0);
    hook(0x10u, 8, 0);
    const uint32_t current = call(rdram, ctx, runtime, 0x216EA0u, {0u});
    ctx->f[12] = g.ldf(obj + 0x78u);
    call(rdram, ctx, runtime, 0x2173B0u, {current, g.ld32(obj + 0x5Cu), obj + 0x60u, obj + 0x74u, g.ld32(obj + 0x70u)});
    hook(0x10u, 6, saved6);
    hook(0x10u, 8, saved8);
    retVoid(ctx);
}
