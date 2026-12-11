// 0x216108 FontMeasureTextBox(font, text, width*, height*, size f12, box width f13): the measuring half of
// FontDrawTextBox (0x2157B8). Makes sure the glyphs are cached (0x216C70), then word-wraps the text (16-bit
// characters: a low byte, and a high byte at font+0x264 masked by font+0x25C, font+0x260 apart) at the box width:
// *width becomes the widest line and *height grows 1.75 * size per line. Widths are glyph advances times size / font
// height times 0.857 (0.643 with the global flag at [0x33830C]+0x198), plus kerning pairs (font+0x44, hashed by both
// characters at font+0x5C). Codes 1-4 take one argument: 1 colour, 2 ends the text, 3 an icon glyph at scale 1,
// 4 the alternative font of 0x5C02A4 (when 0x5C02A8 is set). A line may break after a space or '-', or (with
// 0x5C02AC set) between any two characters the line-breaking tables at 0x6A6530 / 0x6A6560 allow and anywhere once
// the line has width. Unlike drawing, a character is added before the width is checked. The font and colour the
// codes changed are put back. Leaves v0 = the last character read and f0 = 1.75 * size, as the game does.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x216108, FontMeasureTextBox, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t font = arg(ctx, 0), widthOut = arg(ctx, 2), heightOut = arg(ctx, 3);
    uint32_t text = arg(ctx, 1);
    const float size = ctx->f[12], boxWidth = ctx->f[13];
    const Frame frame(ctx, 0xC0);
    const int saves[9][2] = {{16, 0x90}, {17, 0x80}, {18, 0x70}, {19, 0x60}, {20, 0x50},
                             {21, 0x40}, {22, 0x30}, {23, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0xB0), ctx->f[22]);
    g.stf(frame.at(0xA0), ctx->f[20]);
    g.stf(frame.at(0xA8), ctx->f[21]);
    const uint32_t charAt = frame.at(0); // the current character
    constexpr uint32_t kGlobals = 0x33830Cu, kIconColour = 0x5C02A0u, kScratchGlyph = 0x702D40u;
    const auto smallScale = [&]() { return g.ld32(g.ld32(kGlobals) + 0x198u) != 0; };
    const auto lt = [](uint32_t a, uint32_t b) { return static_cast<int32_t>(a) < static_cast<int32_t>(b); };
    const auto finish = [&](uint32_t v0, float f0) {
        ctx->f[0] = f0;
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[22] = g.ldf(frame.at(0xB0));
        ctx->f[21] = g.ldf(frame.at(0xA8));
        ctx->f[20] = g.ldf(frame.at(0xA0));
        ret(ctx, v0);
    };

    g.st16(charAt, 0u);
    const uint32_t height = g.ld16(g.ld32(font + 0x18u) + 4u);
    // PS2RECOMP-QUIRK: div.s / mul.s / add.s / cvt.s.w / c.lt.s / c.le.s / c.eq.s with host float rules
    const float scale = mul_s(div_s(size, cvtsw(static_cast<int32_t>(height))),
                              fbits(smallScale() ? 0x3F24924Au : 0x3F5B6DB7u));
    g.st32(widthOut, 0u);
    g.st32(heightOut, 0u);
    setReg(ctx, 8, height); // t0
    call(rdram, ctx, runtime, 0x216C70u, {}); // cache the glyphs (font, text)
    const uint32_t cacheResult = static_cast<uint32_t>(reg64(ctx, 2));
    const uint32_t savedFont = g.ld32(font + 0x278u), savedColour = g.ld32(font + 0x284u);
    if (le_s(boxWidth, 0.0f))
        return finish(cacheResult, 0.0f);
    if (text == 0)
    {
        g.st32(font + 0x284u, savedColour);
        g.st32(font + 0x278u, savedFont);
        return finish(cacheResult, 0.0f);
    }

    uint32_t prev = 0; // the previous character, for kerning
    float f0 = 0.0f;
    for (;;) // one line
    {
        float width = 0.0f, widthAtBreak = width;
        uint32_t breakAt = 0;
        for (;;) // one character
        {
            if (g.ld32(0x5C02ACu) != 0 && !eq_s(width, 0.0f)) // break anywhere once the line has width
            {
                breakAt = text;
                widthAtBreak = width;
            }
            const uint32_t hiOff = g.ld32(font + 0x264u);
            float step = scale;
            const uint32_t hiMask = g.ld8(font + 0x25Cu);
            const auto readChar = [&](uint32_t p) { return g.ld8(p) | (g.ld8(p + hiOff) & hiMask) << 8; };
            const uint32_t c = readChar(text);
            g.st16(charAt, static_cast<uint16_t>(c));
            uint32_t glyph = 0, ch = c;
            if (c != 0)
            {
                const uint32_t stride = g.ld32(font + 0x260u);
                text += stride;
                if (c == 10)
                    ;
                else if (c < 5) // a control code and its argument
                {
                    const uint32_t argument = (readChar(text) - 1u) & 0xFFFFu;
                    text += stride;
                    const uint32_t code = g.ld16(charAt);
                    if (code == 2)
                        g.st16(charAt, 0u);
                    else if (code == 1) // colour
                    {
                        const uint32_t colour =
                            argument != 0 ? g.ld32(font + 0x50u) + argument * 4u : g.ld32(font + 0x27Cu);
                        g.st32(font + 0x280u, colour);
                        g.st32(font + 0x284u, colour);
                    }
                    else if (code == 3) // an icon, at scale 1
                    {
                        g.st32(font + 0x274u, g.ld32(font + 0x30u));
                        glyph = g.ld32(g.ld32(font + 0x3Cu) + argument * 4u);
                        g.st32(font + 0x280u, kIconColour);
                        step = mul_s(1.0f, fbits(smallScale() ? 0x3F24924Au : 0x3F5B6DB7u));
                    }
                    else if (code == 4 && g.ld32(0x5C02A8u) != 0) // the alternative font, or back
                    {
                        g.st32(font + 0x274u, g.ld32(0x5C02A4u));
                        if (argument == 0)
                            g.st32(font + 0x274u, g.ld32(font + 0x1Cu));
                        g.st32(font + 0x278u, g.ld32(font + 0x274u));
                    }
                    ch = g.ld16(charAt);
                }
                else // a glyph
                {
                    if (!(g.ld16(font + 0x2Cu) < c))
                        glyph = g.ld32(g.ld32(font + 0x28u) + c * 4u);
                    if (glyph != 0 && g.ld32(font + 0x274u) == g.ld32(0x5C02A4u))
                    {
                        // the alternative font: only its advance and kerning flag, in a scratch glyph
                        g.st8(kScratchGlyph + 6u, g.ld8(glyph + 6u));
                        g.st16(kScratchGlyph + 2u, g.ld16(glyph + 2u));
                        glyph = kScratchGlyph;
                    }
                    ch = g.ld16(charAt);
                }
            }
            ch &= 0xFFFFu;
            if (ch == 0 || ch == 10) // the end of the text or line
            {
                breakAt = text;
                break;
            }
            if (glyph != 0)
            {
                bool breakable = false;
                if (g.ld32(0x5C02ACu) != 0) // line-breaking rules between this character and the next
                {
                    uint32_t p = text;
                    uint32_t next = readChar(p);
                    const uint32_t cur = g.ld16(charAt);
                    if (next - 1u < 4u) // skip control codes and their arguments
                    {
                        const uint32_t stride = g.ld32(font + 0x260u);
                        p += stride;
                        for (;;)
                        {
                            p += stride;
                            next = readChar(p);
                            if (!(next - 1u < 4u))
                                break;
                            p += stride;
                        }
                    }
                    breakable = true;
                    if (cur - 0x30u < 0x4Bu) // '0'..'z'
                        breakable = false;
                    else
                    {
                        for (uint32_t q = 0x6A6530u; breakable && g.ld16(q) != 0; q += 2u) // may not start a line
                            if (next == g.ld16(q))
                                breakable = false;
                        for (uint32_t q = 0x6A6560u; breakable && g.ld16(q) != 0; q += 2u) // may not end a line
                            if (cur == g.ld16(q))
                                breakable = false;
                    }
                }
                if (breakable || ch == 0x20u || ch == 0x2Du) // a break after this character
                {
                    breakAt = text;
                    widthAtBreak = width;
                }
                f0 = cvtsw(static_cast<int16_t>(g.ld16(glyph + 2u)));
                float advance = mul_s(f0, step);
                if (static_cast<int8_t>(g.ld8(glyph + 6u)) != 0)
                {
                    const uint32_t cur = g.ld16(charAt);
                    float kern = 0.0f;
                    if (g.ld32(font + 0x44u) != 0)
                    {
                        const uint32_t bucket = font + ((cur + prev) & 0x3Fu) * 8u;
                        const uint32_t count = g.ld32(bucket + 0x60u);
                        uint32_t pair = g.ld32(bucket + 0x5Cu);
                        for (uint32_t i = 0; lt(0u, count) && lt(i, count); pair += 6u)
                        {
                            ++i;
                            if (g.ld16(pair) == cur && g.ld16(pair + 2u) == prev)
                            {
                                kern = cvtsw(static_cast<int16_t>(g.ld16(pair + 4u)));
                                break;
                            }
                        }
                    }
                    f0 = mul_s(kern, step);
                    advance = add_s(advance, f0);
                }
                width = add_s(width, advance);
            }
            if (lt_s(boxWidth, width)) // past the box's width: back to the break
            {
                if (breakAt != 0)
                    width = widthAtBreak;
                break;
            }
            prev = g.ld16(charAt);
            if (text == 0)
                break;
        }

        f0 = g.ldf(widthOut);
        if (lt_s(f0, width))
            g.stf(widthOut, width);
        f0 = mul_s(size, fbits(0x3FE00000u)); // 1.75
        g.stf(heightOut, add_s(g.ldf(heightOut), f0));
        const uint32_t last = g.ld16(charAt);
        if (last != 0)
            text = breakAt;
        if (last == 0 || text == 0)
        {
            g.st32(font + 0x284u, savedColour);
            g.st32(font + 0x278u, savedFont);
            return finish(last, f0);
        }
    }
}
