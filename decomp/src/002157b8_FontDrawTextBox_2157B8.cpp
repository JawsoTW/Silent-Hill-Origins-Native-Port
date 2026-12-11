// 0x2157B8 FontDrawTextBox(font, text, rect, target, align, size f12): word-wraps text (16-bit characters: a low
// byte, and a high byte at font+0x264 masked by font+0x25C, font+0x260 apart) into the box rect {x, y, w, h}, line
// by line, and draws each line with 0x215088 (when target is not 0) aligned left (0), centred (1) or right (2).
// Widths are glyph advances times size / font height times 0.857 (0.643 with the global flag at [0x33830C]+0x198),
// plus kerning pairs (font+0x44, hashed by both characters at font+0x5C). Codes 1-4 take one argument: 1 colour,
// 2 nothing, 3 an icon glyph at scale 1, 4 the alternative font of 0x5C02A4 (when 0x5C02A8 is set). A line breaks
// after a space or '-', or (with 0x5C02AC set) between any two characters the line-breaking tables at 0x6A6530 /
// 0x6A6560 allow. Lines go 1.75 * size apart and stop when the box is full. Returns where the text stopped (0 at
// its end).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x2157B8, FontDrawTextBox, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t font = arg(ctx, 0), rect = arg(ctx, 2), target = arg(ctx, 3), align = arg(ctx, 4);
    uint32_t text = arg(ctx, 1);
    const float size = ctx->f[12];
    const Frame frame(ctx, 0xE0);
    const int saves[9][2] = {{16, 0xC0}, {17, 0xB0}, {18, 0xA0}, {20, 0x80}, {21, 0x70},
                             {22, 0x60}, {19, 0x90}, {23, 0x50}, {30, 0x40}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    g.stf(frame.at(0xD0), ctx->f[20]);
    g.stf(frame.at(0xD8), ctx->f[21]);
    const uint32_t pen = frame.at(0), charAt = frame.at(0x20); // locals: the pen {x, y}, the current character
    constexpr uint32_t kGlobals = 0x33830Cu, kIconColour = 0x5C02A0u, kScratchGlyph = 0x702D40u;
    const auto smallScale = [&]() { return g.ld32(g.ld32(kGlobals) + 0x198u) != 0; };
    const auto lt = [](uint32_t a, uint32_t b) { return static_cast<int32_t>(a) < static_cast<int32_t>(b); };

    g.st16(charAt, 0u);
    const uint32_t height = g.ld16(g.ld32(font + 0x18u) + 4u);
    // PS2RECOMP-QUIRK: div.s / mul.s / add.s / sub.s / cvt.s.w / c.lt.s / c.eq.s with host float rules
    float f0 = div_s(size, cvtsw(static_cast<int32_t>(height)));
    const float scale = mul_s(f0, fbits(smallScale() ? 0x3F24924Au : 0x3F5B6DB7u));
    setReg(ctx, 9, height); // t1
    call(rdram, ctx, runtime, 0x3124F4u, {frame.at(0x10), 0u, 8u}); // memset
    g.stf(frame.at(0x10), g.ldf(rect));
    g.stf(frame.at(0x14), g.ldf(rect + 4u));
    g.stu64(pen, g.ldu64(frame.at(0x10)));
    g.st32(font + 0x270u, 0u);
    f0 = add_s(g.ldf(pen + 4u), size);
    g.stf(pen + 4u, f0);

    uint32_t prev = 0; // the previous character, for kerning
    if (text != 0)
    {
        for (;;) // one line
        {
            g.st32(font + 0x270u, g.ld32(font + 0x270u) + 1u);
            const uint32_t lineStart = text;
            float width = 0.0f, widthAtBreak = width;
            uint32_t breakAt = 0;
            const uint32_t savedFont = g.ld32(font + 0x278u), savedColour = g.ld32(font + 0x284u);
            // the registers the game's loop leaves in t0-t3 (seen by the draw call)
            uint32_t t0 = 0, t1 = 0, t2 = static_cast<uint32_t>(reg64(ctx, 10)), t3 = 0;
            for (;;) // one character
            {
                const uint32_t hiOff = g.ld32(font + 0x264u);
                float step = scale;
                t0 = g.ld8(font + 0x25Cu);
                t1 = 0;
                const auto readChar = [&](uint32_t p) { return g.ld8(p) | (g.ld8(p + hiOff) & t0) << 8; };
                const uint32_t c = readChar(text);
                g.st16(charAt, static_cast<uint16_t>(c));
                uint32_t glyph = 0;
                if (c == 0)
                    t3 = c;
                else
                {
                    const uint32_t stride = g.ld32(font + 0x260u);
                    t3 = c;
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
                            const uint32_t colour = argument != 0 ? g.ld32(font + 0x50u) + argument * 4u : g.ld32(font + 0x27Cu);
                            g.st32(font + 0x280u, colour);
                            g.st32(font + 0x284u, colour);
                            t1 = 0;
                        }
                        else if (code == 3) // an icon, at scale 1
                        {
                            g.st32(font + 0x274u, g.ld32(font + 0x30u));
                            t1 = g.ld32(g.ld32(font + 0x3Cu) + argument * 4u);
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
                        t3 = g.ld16(charAt);
                        glyph = t1;
                    }
                    else // a glyph
                    {
                        if (!(g.ld16(font + 0x2Cu) < c))
                            t1 = g.ld32(g.ld32(font + 0x28u) + c * 4u);
                        if (t1 != 0 && g.ld32(font + 0x274u) == g.ld32(0x5C02A4u))
                        {
                            // the alternative font: only its advance and kerning flag, in a scratch glyph
                            g.st8(kScratchGlyph + 6u, g.ld8(t1 + 6u));
                            g.st16(kScratchGlyph + 2u, g.ld16(t1 + 2u));
                            t1 = kScratchGlyph;
                        }
                        t3 = g.ld16(charAt);
                        glyph = t1;
                    }
                }
                const uint32_t ch = t3 & 0xFFFFu;
                if (ch == 0 || ch == 10)
                {
                    breakAt = text;
                    break;
                }
                f0 = g.ldf(rect + 8u);
                if (glyph != 0)
                {
                    bool breakable;
                    if (g.ld32(0x5C02ACu) == 0)
                        breakable = false;
                    else // line-breaking rules between this character and the next (control codes skipped)
                    {
                        t1 = g.ld32(font + 0x264u);
                        t0 = g.ld8(font + 0x25Cu);
                        uint32_t p = text;
                        const auto charAtP = [&](uint32_t q) { return g.ld8(q) | (g.ld8(q + t1) & t0) << 8; };
                        uint32_t next = charAtP(p);
                        t2 = g.ld16(charAt);
                        if (next - 1u < 4u)
                        {
                            const uint32_t stride = g.ld32(font + 0x260u);
                            p += stride;
                            do
                            {
                                p += stride;
                                next = charAtP(p);
                            } while (next - 1u < 4u);
                        }
                        breakable = true;
                        if (t2 - 0x30u < 0x4Bu) // '0'..'z'
                            breakable = false;
                        else
                        {
                            for (uint32_t q = 0x6A6530u; g.ld16(q) != 0; q += 2u) // may not start a line
                                if (next == g.ld16(q))
                                    breakable = false;
                            if (breakable)
                                for (uint32_t q = 0x6A6560u; g.ld16(q) != 0; q += 2u) // may not end a line
                                    if (t2 == g.ld16(q))
                                        breakable = false;
                        }
                    }
                    if (breakable || ch == 0x20u || ch == 0x2Du) // a break after this character
                    {
                        breakAt = text;
                        widthAtBreak = width;
                    }
                }
                if (lt_s(f0, width)) // past the box's width: back to the break
                {
                    if (breakAt != 0)
                    {
                        width = widthAtBreak;
                        text = breakAt;
                    }
                    break;
                }
                const uint32_t cur = g.ld16(charAt);
                if (glyph != 0)
                {
                    f0 = cvtsw(static_cast<int16_t>(g.ld16(glyph + 2u)));
                    float advance = mul_s(f0, step);
                    if (static_cast<int8_t>(g.ld8(glyph + 6u)) != 0)
                    {
                        t0 = cur;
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
                prev = cur;
                if (text == 0)
                    break;
            }

            // where the line starts
            if (align == 1)
            {
                f0 = mul_s(sub_s(g.ldf(rect + 8u), width), 0.5f);
                g.stf(pen, add_s(g.ldf(rect), f0));
            }
            else if (lt(align, 2u))
                g.stf(pen, f0 = g.ldf(rect));
            else if (align == 2)
            {
                f0 = sub_s(g.ldf(rect + 8u), width);
                g.stf(pen, add_s(g.ldf(rect), f0));
            }
            else
                g.stf(pen, f0 = g.ldf(rect));
            if (target != 0)
            {
                g.st32(font + 0x278u, savedFont);
                g.st32(font + 0x284u, savedColour);
                setReg(ctx, 8, t0);
                setReg(ctx, 9, t1);
                setReg(ctx, 10, t2);
                setReg(ctx, 11, t3);
                ctx->f[12] = add_s(width, fbits(0x3A83126Fu));
                ctx->f[13] = size;
                call(rdram, ctx, runtime, 0x215088u, {font, lineStart, pen, target}); // draw the line
                f0 = ctx->f[0];
            }
            if (g.ld16(charAt) == 0)
                break;
            text = breakAt;
            f0 = mul_s(size, 1.75f);
            const float y = add_s(g.ldf(pen + 4u), f0);
            g.stf(pen + 4u, y);
            const float h = g.ldf(rect + 0xCu);
            if (!eq_s(h, 0.0f))
            {
                f0 = add_s(g.ldf(rect + 4u), h);
                if (lt_s(f0, y)) // the box is full
                    break;
            }
            if (text == 0)
                break;
        }
    }
    uint32_t result = text;
    if (text != 0 && g.ld8(text) == 0)
        result = 0;
    ctx->f[0] = f0;
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), 16);
    ctx->f[20] = g.ldf(frame.at(0xD0));
    ctx->f[21] = g.ldf(frame.at(0xD8));
    ret(ctx, result);
}
