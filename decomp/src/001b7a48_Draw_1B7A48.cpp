// 0x1B7A48 Draw_1B7A48(obj, view) (a virtual method of the menu page of 0x1B76F8): after the base 0x1AF040, a screen
// fade +0x2DC (when set) is drawn as a full-screen 512x512 quad, grey at 255 * +0x2E0 with alpha 255 (texture hook
// *0x730FE8(1, +0x2DC), the quad built by 0x1B38A8 with u/v scale 1 / view+0x80 and depth *0x730FE0, drawn by
// 0x1B3FE0). Unless locked (+0x260), the title +0x268 (texture +0x288) is drawn by 0x2173B0 in the rect *0x6F86A0
// (pushed down by (10 - (+0x280 - +0x284)) * 14 * 0x216F08() * 0.5 while +0x280 and that are under 10), size 14, white
// with alpha 255 * +0x2E8; the result goes to +0x26C. The arrow parts +0x2A4 (shown while the title is) and +0x2A8
// (shown while there is history +0x270) get shown (method +0xFC with 1) and coloured (method +0xD4) with the colour
// *0x69CD70 at the title's alpha, or hidden (0, two counters zeroed and their offset reset from +0x2D8 / +0x2D4).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1B7A48, Draw_1B7A48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x1A0); // 1B38A8's stack args at +0 / +8, rect / colour at +0x10, quad / colour at +0x20,
                                   // the part colour at +0x30, f20 saved at +0x190
    constexpr uint32_t kHooks = 0x730FD8u;
    const uint32_t obj = arg(ctx, 0), view = arg(ctx, 1);
    const float savedF20 = ctx->f[20];
    call(rdram, ctx, runtime, 0x1AF040u, {obj});

    if (const uint32_t fade = g.ld32(obj + 0x2DCu))
    {
        call(rdram, ctx, runtime, g.ld32(kHooks + 0x10u), {1u, fade}); // set texture
        const uint32_t colour = frame.at(0x10u), quad = frame.at(0x20u);
        const uint8_t grey = static_cast<uint8_t>(cvtws(mul_s(g.ldf(obj + 0x2E0u), 255.0f)));
        call(rdram, ctx, runtime, 0x3124F4u, {colour, 0u, 4u}); // memset
        ctx->f[12] = 0.0f;
        ctx->f[13] = 0.0f;
        ctx->f[14] = 512.0f;
        ctx->f[15] = 512.0f;
        ctx->f[16] = g.ldf(kHooks + 8u);
        ctx->f[17] = div_s(1.0f, g.ldf(view + 0x80u));
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        g.st8(colour + 2u, grey);
        g.st8(colour + 3u, 0xFF);
        g.st8(colour + 0u, grey);
        g.st8(colour + 1u, grey);
        g.stf(frame.at(0), 1.0f);
        g.stf(frame.at(8), 1.0f);
        call(rdram, ctx, runtime, 0x1B38A8u, {quad, colour, 0u});
        call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4u});
    }
    if (const uint32_t locked = g.ld32(obj + 0x260u))
    {
        setReg(ctx, 2, locked);
        return retVoid(ctx);
    }

    const uint32_t rect = frame.at(0x10u), colour = frame.at(0x20u), partColour = frame.at(0x30u);
    constexpr uint32_t kRect = 0x6F86A0u;
    g.st64(rect, g.ld64(kRect));
    g.st64(rect + 8u, g.ld64(kRect + 8u));
    const int32_t shown = static_cast<int32_t>(g.ld32(obj + 0x280u));
    if (shown < 10)
    {
        const int32_t since = shown - static_cast<int32_t>(g.ld32(obj + 0x284u));
        if (since < 10)
        {
            // registers the game has here (0x216F08 sees them)
            setReg(ctx, 4, static_cast<uint32_t>(since));
            setReg64(ctx, 5, g.ld64(kRect + 8u));
            setReg(ctx, 7, kRect);
            ctx->f[20] = cvtsw(10 - since);
            call(rdram, ctx, runtime, 0x216F08u);
            ctx->f[20] = mul_s(mul_s(mul_s(ctx->f[20], 14.0f), ctx->f[0]), 0.5f);
            g.stf(rect + 4u, add_s(g.ldf(rect + 4u), ctx->f[20]));
        }
    }
    call(rdram, ctx, runtime, 0x3124F4u, {partColour, 0u, 4u}); // memset
    const float alphaF = mul_s(g.ldf(obj + 0x2E8u), 255.0f);
    g.st8(partColour + 2u, 0xFF);
    g.st8(partColour + 0u, 0xFF);
    g.st8(partColour + 1u, 0xFF);
    ctx->f[12] = 14.0f;
    g.st8(partColour + 3u, static_cast<uint8_t>(cvtws(alphaF)));
    g.st32(colour, g.ld32(partColour));
    const uint32_t title = call(rdram, ctx, runtime, 0x2173B0u,
                                {g.ld32(obj + 0x288u), g.ld32(obj + 0x268u), rect, colour, 0u});
    constexpr uint32_t kArrowColour = 0x69CD70u;
    g.st32(partColour, g.ld32(kArrowColour));
    g.st32(obj + 0x26Cu, title);
    g.st8(partColour + 3u, g.ld8(colour + 3u));
    setReg(ctx, 7, kArrowColour); // a3 as the game leaves it (the part methods see it)

    // a part's virtual method (this adjusted by the short before it), with a1 and a2 = the part
    auto partCall = [&](uint32_t part, uint32_t slot, uint32_t a1) {
        const uint32_t vt = g.ld32(part + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + slot + 4u),
             {part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + slot))), a1, part});
    };
    auto showOrHide = [&](uint32_t slot, bool on, uint32_t counterA, uint32_t counterB, uint32_t offsetFrom) {
        if (on)
        {
            partCall(g.ld32(obj + slot), 0xF8u, 1);           // show
            partCall(g.ld32(obj + slot), 0xD0u, partColour);  // colour
            return;
        }
        partCall(g.ld32(obj + slot), 0xF8u, 0); // hide
        const uint32_t part = g.ld32(obj + slot);
        ctx->f[0] = g.ldf(obj + offsetFrom);
        g.st32(obj + counterA, 0);
        g.st32(obj + counterB, 0);
        g.stf(part + 4u, ctx->f[0]);
        setReg(ctx, 2, part);
    };
    showOrHide(0x2A4u, title != 0, 0x2BCu, 0x2C4u, 0x2D8u);
    showOrHide(0x2A8u, g.ld32(obj + 0x270u) != 0, 0x2B8u, 0x2C0u, 0x2D4u);
    ctx->f[20] = savedF20;
    retVoid(ctx);
}
