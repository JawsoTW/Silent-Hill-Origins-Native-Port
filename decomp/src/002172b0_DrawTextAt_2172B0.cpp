// 0x2172B0 DrawTextAt_2172B0(font, x, y, text, scale f12): DrawTextAt with the other font state: when the font is
// ready (Set25C_216C70b = 0x2176F0(font, x)) it is set up (InitState25C), +0x278 = +0x1C, and unless the text's
// first 4 bytes equal those of the last text (+0x27C) the text is kept at +0x27C and +0x284. Then 0x215088(font, x, y, text, f12 = 0x215DD8(font, x, scale, 0), f13 = scale)
// draws it. Returns what that returns, or 0 when the font is not ready.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2172B0, DrawTextAt_2172B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t font = arg(ctx, 0), x = arg(ctx, 1), y = arg(ctx, 2), text = arg(ctx, 3);
    const float scale = farg(ctx, 0);
    const Frame frame(ctx, 0x60);

    if (call(rdram, ctx, runtime, 0x2176F0u, {font, x}) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x2175B8u, {font}); // InitState25C
    g.st32(font + 0x278u, g.ld32(font + 0x1Cu));
    const uint32_t last = g.ld32(font + 0x27Cu);
    bool same = false;
    if (text != 0 && last != 0 && g.ld8(text) == g.ld8(last) && g.ld8(text + 1u) == g.ld8(last + 1u) &&
        g.ld8(text + 2u) == g.ld8(last + 2u))
        same = g.ld8(text + 3u) == g.ld8(last + 3u);
    if (!same)
    {
        g.st32(font + 0x27Cu, text);
        g.st32(font + 0x284u, text);
    }
    ctx->f[12] = scale;
    ctx->f[13] = 0.0f;
    call(rdram, ctx, runtime, 0x215DD8u, {font, x});
    ctx->f[12] = ctx->f[0]; // the width it answers
    ctx->f[13] = scale;
    (static_cast<void>(call(rdram, ctx, runtime, 0x215088u, {font, x, y, text})), retVoid(ctx));
}
