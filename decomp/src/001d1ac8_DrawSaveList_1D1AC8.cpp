// 0x1D1AC8 DrawSaveList(view): draws the save-file list screen. Nothing without the list [0x339B18] (0x12C-byte
// entries, the current one [0x339B34]). With the text context of GetCurrent702D34 0x216EA0 (0) it fades the two text
// colours 0x6A0D60 / 0x6A0D68 by [0x339A60] (alpha * fade, truncated), saves the eight render states 9 14 6 8 2 12 10
// 11 into a stack table and sets them (the hooks [0x730FEC] / [0x730FE8]), draws a 512 x 512 backdrop in white with
// alpha 255 * fade (state 1 = [0x339B10], SetSpriteQuad_1B38A8, CallHook730FF8_4) at scale 1 / view+0x80. The layout
// is 0x339A70, or 0x339AC0 when [0x33830C]+0x198 is set. Two headers are formatted from the names [0x339B28] /
// [0x339B2C] (HashNameNoCase_1F36B8, sprintfWide 0x314E00 with 0x6A0D58), the current entry's +0x60 tag is shown
// (ApplyWithTag 0x2173B0, size 11) and its +0xA4 / +0xE4 texts added (StrCat16 0x317630). The title [0x339B14] (14),
// [0x339B24] and both headers (11) are drawn (DrawTextAt_2172B0), then the ten entries (ApplyWithTag, size 14, one
// line +0x14 apart; the current one as [0x339B20] in the second colour). When the current entry has a picture (+0x128)
// it is drawn at the layout's +0x40 rectangle. Returns what the last call returned (0 / the entry's address when
// there is nothing more to draw).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1D1AC8, DrawSaveList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t view = arg(ctx, 0);
    const Frame frame(ctx, 0x430);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{18, 0x3F0}, {30, 0x390}, {16, 0x410}, {17, 0x400}, {19, 0x3E0},
                              {20, 0x3D0}, {21, 0x3C0}, {22, 0x3B0}, {23, 0x3A0}, {31, 0x380}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0x428u), ctx->f[21]);
    g.stf(frame.at(0x420u), ctx->f[20]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[21] = g.ldf(frame.at(0x428u));
        ctx->f[20] = g.ldf(frame.at(0x420u));
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    const auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    constexpr uint32_t kList = 0x339B18u, kCurrent = 0x339B34u, kFade = 0x339A60u, kHooks = 0x730FD8u;
    constexpr uint32_t kHash = 0x1F3648u, kTag = 0x2173B0u, kText = 0x2172B0u, kQuad = 0x1B38A8u, kSend = 0x1B3FE0u;
    constexpr uint32_t kEntry = 0x12Cu;
    const auto entry = [&]() { return g.ld32(kList) + mult(g.ld32(kCurrent), kEntry); };
    const auto hash = [&](uint32_t name) {
        args({name, 0u});
        return callAt(kHash); // HashNameNoCase_1F36B8
    };

    if (g.ld32(kList) == 0)
        return finish(0u);
    args({0u});
    const uint32_t text = callAt(0x216EA0u); // GetCurrent702D34
    // the two colours, their alpha faded
    const float fade = g.ldf(kFade);
    const uint32_t colour = sp + 0x110u, current = sp + 0x120u;
    const uint32_t c0 = g.ld32(0x6A0D60u), c1 = g.ld32(0x6A0D68u);
    g.st32(colour, c0);
    g.st32(current, c1);
    // PS2RECOMP-QUIRK: cvt.s.w / mul.s / div.s (by a zero view+0x80) / cvt.w.s with host float rules
    const float scale = div_s(1.0f, g.ldf(view + 0x80u));
    const int32_t a0Faded = cvtws(mul_s(cvtsw(g.ld8(colour + 3u)), fade));
    const int32_t a1Faded = cvtws(mul_s(cvtsw(g.ld8(current + 3u)), fade));
    g.st8(colour + 3u, static_cast<uint8_t>(a0Faded));
    g.st8(current + 3u, static_cast<uint8_t>(a1Faded));
    args({9u, sp + 0x360u, static_cast<uint32_t>(a1Faded), 0x6A0D60u, c1});
    callAt(g.ld32(kHooks + 0x14u)); // get state 9
    const uint32_t states[7] = {0xEu, 6u, 8u, 2u, 0xCu, 0xAu, 0xBu};
    for (uint32_t k = 0; k < 7u; ++k)
    {
        args({states[k], sp + 0x364u + 4u * k});
        callAt(g.ld32(kHooks + 0x14u));
    }
    const uint32_t sets[7][2] = {{9u, 2u}, {0xEu, 0u}, {6u, 0u}, {8u, 0u}, {0xCu, 1u}, {0xAu, 5u}, {0xBu, 6u}};
    for (const auto &st : sets)
    {
        args({st[0], st[1]});
        callAt(g.ld32(kHooks + 0x10u));
    }
    // the backdrop
    args({sp + 0x140u, 0u, 4u});
    callAt(0x3124F4u); // memset
    g.st8(sp + 0x142u, 0xFFu);
    g.st8(sp + 0x140u, 0xFFu);
    g.st8(sp + 0x141u, 0xFFu);
    const int32_t back = cvtws(mul_s(g.ldf(kFade), 255.0f));
    g.st8(sp + 0x143u, static_cast<uint8_t>(back));
    g.st32(sp + 0x130u, g.ld32(sp + 0x140u));
    args({1u, g.ld32(0x339B10u)});
    callAt(g.ld32(kHooks + 0x10u));
    const auto quad = [&](float x, float y, float w, float h) {
        ctx->f[12] = x;
        ctx->f[13] = y;
        ctx->f[14] = w;
        ctx->f[15] = h;
        ctx->f[16] = g.ldf(kHooks + 8u);
        ctx->f[17] = scale;
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        g.stf(sp + 8u, 1.0f);
        g.stf(sp, 1.0f);
        args({sp + 0x10u, sp + 0x130u, 0u});
        callAt(kQuad); // SetSpriteQuad_1B38A8
        args({sp + 0x10u, 4u});
        return callAt(kSend); // CallHook730FF8_4
    };
    quad(0.0f, 0.0f, 512.0f, 512.0f);

    // the layout, the headers and the current entry's tag and texts
    const uint32_t layout = g.ld32(g.ld32(0x33830Cu) + 0x198u) != 0 ? 0x339AC0u : 0x339A70u;
    const uint32_t head0 = sp + 0x150u, head1 = sp + 0x250u;
    const uint32_t h0 = hash(g.ld32(0x339B28u));
    args({head0, 0x6A0D58u, h0});
    callAt(0x314E00u); // sprintfWide
    const uint32_t h1 = hash(g.ld32(0x339B2Cu));
    args({head1, 0x6A0D58u, h1});
    callAt(0x314E00u);
    const uint32_t tag = g.ld32(entry() + 0x60u);
    if (tag != 0)
    {
        ctx->f[12] = 11.0f;
        args({text, tag, layout + 0x20u, colour, 0u});
        callAt(kTag); // ApplyWithTag
        args({head0, entry() + 0xA4u});
        callAt(0x317630u); // StrCat16
        args({head1, entry() + 0xE4u});
        callAt(0x317630u);
    }
    const uint32_t title = hash(g.ld32(0x339B14u));
    ctx->f[12] = 14.0f;
    args({text, title, layout, colour});
    callAt(kText); // DrawTextAt_2172B0
    const uint32_t sub = hash(g.ld32(0x339B24u));
    ctx->f[12] = 11.0f;
    args({text, sub, layout + 0x18u, colour});
    callAt(kText);
    ctx->f[12] = 11.0f;
    args({text, head0, layout + 0x30u, colour});
    callAt(kText);
    ctx->f[12] = 11.0f;
    args({text, head1, layout + 0x38u, colour});
    callAt(kText);
    // the ten entries, one line apart
    const uint32_t at = sp + 0x350u;
    for (uint32_t k = 0; k < 16u; k += 4u)
        g.st32(at + k, g.ld32(layout + 8u + k));
    for (uint32_t i = 0; i < 10u; ++i)
    {
        uint32_t name = g.ld32(kList) + kEntry * i, col = colour;
        if (g.ld32(kCurrent) == i)
        {
            name = g.ld32(0x339B20u);
            col = current;
        }
        ctx->f[12] = 14.0f;
        args({text, name, at, col, 1u});
        callAt(kTag);
        // PS2RECOMP-QUIRK: add.s with host float rules
        ctx->f[0] = add_s(g.ldf(at + 4u), g.ldf(layout + 0x14u));
        g.stf(at + 4u, ctx->f[0]);
    }
    // the current entry's picture
    const uint32_t row = entry();
    const uint32_t picture = g.ld32(row + 0x128u);
    setReg(ctx, 7, 0x730000u);
    if (picture == 0)
        return finish(row);
    args({1u, picture});
    callAt(g.ld32(kHooks + 0x10u));
    ctx->f[0] = 1.0f;
    return finish(quad(g.ldf(layout + 0x40u), g.ldf(layout + 0x44u), g.ldf(layout + 0x48u), g.ldf(layout + 0x4Cu)));
}
