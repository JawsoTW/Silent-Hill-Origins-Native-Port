// 0x215088 FontDrawLine(font, text, pen, target, width f12, size f13): draws one line of text (the characters as
// FontDrawTextBox 0x2157B8 reads them) from pen {x, y} until a newline, the end, or x past pen.x + width. Each
// visible glyph is one 4-vertex Im2D strip (RwEngine at 0x730FD8: +0x10 SetRenderState, +0x20 Im2DRenderPrimitive)
// with the glyph's offsets / size (+4 / +5 / +6 / +7 bytes) and UVs (+8..+0x14) scaled by size / font height
// (times 0.857, or 0.643 with the global flag), z from 0x730FE0, 1 / the camera's near plane (0x1D8660 +0x80), the
// current colour (its alpha from font+0x27C); the raster is set again only when the font changes. Advances add
// kerning pairs (font+0x44, buckets at font+0x5C). Codes 1-4 as in FontDrawTextBox. Returns where it stopped (0 at
// the end of the text).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x215088, FontDrawLine, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t font = arg(ctx, 0), pen = arg(ctx, 2);
    uint32_t text = arg(ctx, 1);
    const float size = ctx->f[13];
    const Frame frame(ctx, 0x210);
    const int saves[9][2] = {{17, 0x190}, {18, 0x180}, {20, 0x160}, {21, 0x150}, {16, 0x1A0},
                             {19, 0x170}, {22, 0x140}, {23, 0x130}, {30, 0x120}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x110), reg64(ctx, 31));
    for (int f = 20; f < 32; ++f)
        g.stf(frame.at(0x1B0u + static_cast<uint32_t>(f - 20) * 8u), ctx->f[f]);
    const uint32_t verts = frame.at(0), charAt = frame.at(0x100), limitAt = frame.at(0x104);
    constexpr uint32_t kGlobals = 0x33830Cu, kEngine = 0x730FD8u, kScratchGlyph = 0x702D40u;
    const auto smallScale = [&]() { return g.ld32(g.ld32(kGlobals) + 0x198u) != 0; };
    const auto renderState = [&](uint32_t state, uint32_t value) {
        call(rdram, ctx, runtime, g.ld32(kEngine + 0x10u), {state, value});
    };

    // PS2RECOMP-QUIRK: div.s / mul.s / add.s / sub.s / cvt.s.w / cvt.w.s / c.lt.s with host float rules
    const float perPixel = div_s(size, cvtsw(static_cast<int32_t>(g.ld16(g.ld32(font + 0x18u) + 4u))));
    g.stf(limitAt, ctx->f[12]);
    const float scale = mul_s(perPixel, fbits(smallScale() ? 0x3F24924Au : 0x3F5B6DB7u));
    call(rdram, ctx, runtime, 0x1D8660u, {g.ld32(kGlobals)}); // the camera
    const uint32_t camera = static_cast<uint32_t>(reg64(ctx, 2));
    const int32_t sizeInt = cvtws(size);
    g.st8(kScratchGlyph + 5u, static_cast<uint8_t>(sizeInt));
    g.st8(kScratchGlyph + 7u, static_cast<uint8_t>(sizeInt));
    const float recipZ = div_s(1.0f, g.ldf(camera + 0x80u));
    const float penY = g.ldf(pen + 4u);
    float x = g.ldf(pen);
    renderState(9, 2);
    renderState(10, 3);
    renderState(11, 5);

    // the game's a2, a3, t0, t1 as the loop leaves them, which the calls see
    // (whole 64-bit registers: after a call they hold what the callee left)
    uint64_t regs[4];
    const auto reload = [&]() { for (int k = 0; k < 4; ++k) regs[k] = reg64(ctx, 6 + k); };
    const auto sync = [&]() { for (int k = 0; k < 4; ++k) setReg64(ctx, 6 + k, regs[k]); };
    uint64_t &a2 = regs[0], &a3 = regs[1], &t0 = regs[2], &t1 = regs[3];
    reload();
    uint32_t raster = 0, prev = 0;
    while (text != 0)
    {
        float stepX = scale, stepY = perPixel;
        const uint32_t savedFont = g.ld32(font + 0x278u);
        const uint32_t hiOff = g.ld32(font + 0x264u);
        g.st32(font + 0x280u, g.ld32(font + 0x284u));
        g.st32(font + 0x274u, savedFont);
        const uint32_t charMask = g.ld8(font + 0x25Cu);
        t1 = 0;
        a3 = charMask;
        t0 = sext(savedFont);
        const auto readChar = [&](uint32_t p) { return g.ld8(p) | (g.ld8(p + hiOff) & charMask) << 8; };
        const uint32_t c = readChar(text);
        g.st16(charAt, static_cast<uint16_t>(c));
        uint32_t glyph = 0;
        if (c != 0)
        {
            const uint32_t stride = g.ld32(font + 0x260u);
            a2 = sext(stride);
            text += stride;
            if (c == 10)
                ;
            else if (c < 5) // a control code and its argument
            {
                const uint32_t argument = (readChar(text) - 1u) & 0xFFFFu;
                text += stride;
                const uint32_t code = g.ld16(charAt);
                a2 = code;
                if (code == 2)
                    g.st16(charAt, 0u);
                else if (code == 1) // colour
                {
                    const uint32_t colour = argument != 0 ? g.ld32(font + 0x50u) + argument * 4u : g.ld32(font + 0x27Cu);
                    g.st32(font + 0x280u, colour);
                    g.st32(font + 0x284u, colour);
                }
                else if (code == 3) // an icon, unscaled vertically
                {
                    g.st32(font + 0x274u, g.ld32(font + 0x30u));
                    stepY = 1.0f;
                    glyph = g.ld32(g.ld32(font + 0x3Cu) + argument * 4u);
                    t1 = sext(glyph);
                    g.st32(font + 0x280u, 0x5C02A0u);
                    stepX = fbits(smallScale() ? 0x3F24924Au : 0x3F5B6DB7u);
                }
                else if (code == 4 && g.ld32(0x5C02A8u) != 0) // the alternative font, or back
                {
                    g.st32(font + 0x274u, g.ld32(0x5C02A4u));
                    if (argument == 0)
                        g.st32(font + 0x274u, g.ld32(font + 0x1Cu));
                    g.st32(font + 0x278u, g.ld32(font + 0x274u));
                }
            }
            else // a glyph
            {
                if (!(g.ld16(font + 0x2Cu) < c))
                {
                    glyph = g.ld32(g.ld32(font + 0x28u) + g.ld16(charAt) * 4u);
                    t1 = sext(glyph);
                }
                if (glyph != 0 && savedFont == g.ld32(0x5C02A4u))
                {
                    // the alternative font: its advance and width over the scratch glyph (offset / height = size)
                    g.st8(kScratchGlyph + 6u, g.ld8(glyph + 6u));
                    g.st16(kScratchGlyph + 2u, g.ld16(glyph + 2u));
                    glyph = kScratchGlyph;
                    t1 = glyph;
                }
            }
        }
        if (lt_s(add_s(g.ldf(pen), g.ldf(limitAt)), x)) // past the width
            break;
        const uint32_t cur = g.ld16(charAt);
        if (cur == 0 || cur == 10)
            break;
        if (glyph != 0)
        {
            float advance = mul_s(cvtsw(static_cast<int16_t>(g.ld16(glyph + 2u))), stepX);
            const int8_t w = static_cast<int8_t>(g.ld8(glyph + 6u));
            if (w != 0) // a visible glyph: one quad
            {
                a3 = cur;
                const float qw = mul_s(cvtsw(w), stepX);
                const float qh = mul_s(cvtsw(static_cast<int8_t>(g.ld8(glyph + 7u))), stepY);
                const float x0 = add_s(x, mul_s(cvtsw(static_cast<int8_t>(g.ld8(glyph + 4u))), stepX));
                const float y0 = sub_s(penY, mul_s(cvtsw(static_cast<int8_t>(g.ld8(glyph + 5u))), stepY));
                const uint32_t fontRaster = g.ld32(font + 0x274u);
                float kern = 0.0f;
                if (g.ld32(font + 0x44u) != 0)
                {
                    const uint32_t bucket = font + ((cur + prev) & 0x3Fu) * 8u;
                    const uint32_t count = g.ld32(bucket + 0x60u);
                    a2 = sext(count);
                    uint32_t pair = g.ld32(bucket + 0x5Cu);
                    for (uint32_t i = 0; static_cast<int32_t>(count) > 0 && static_cast<int32_t>(i) < static_cast<int32_t>(count); pair += 6u)
                    {
                        ++i;
                        if (g.ld16(pair) == cur && g.ld16(pair + 2u) == prev)
                        {
                            kern = cvtsw(static_cast<int16_t>(g.ld16(pair + 4u)));
                            break;
                        }
                    }
                }
                const float x1 = add_s(x0, qw), y1 = add_s(y0, qh);
                advance = add_s(advance, mul_s(kern, stepX));
                if (fontRaster != 0 && raster != fontRaster)
                {
                    sync();
                    renderState(1, g.ld32(fontRaster)); // the raster
                    reload();
                    raster = g.ld32(font + 0x274u);
                }
                const uint32_t colour = g.ld32(font + 0x280u);
                g.st8(colour + 3u, g.ld8(g.ld32(font + 0x27Cu) + 3u)); // the font's alpha
                const float z = g.ldf(0x730FC8u + 0x18u);
                const uint32_t uv[4][2] = {{8, 0xC}, {8, 0x14}, {0x10, 0xC}, {0x10, 0x14}};
                const float xy[4][2] = {{x0, y0}, {x0, y1}, {x1, y0}, {add_s(x0, qw), add_s(y0, qh)}};
                for (uint32_t k = 0; k < 4; ++k) // x y z, u v, 1 / near, r g b a
                {
                    const uint32_t v = verts + k * 0x40u;
                    g.stf(v, xy[k][0]);
                    g.stf(v + 4u, xy[k][1]);
                    g.stf(v + 8u, z);
                    g.stf(v + 0x10u, g.ldf(glyph + uv[k][0]));
                    g.stf(v + 0x14u, g.ldf(glyph + uv[k][1]));
                    g.stf(v + 0x18u, recipZ);
                    for (uint32_t ch = 0; ch < 4; ++ch)
                        g.stf(v + 0x20u + ch * 4u, cvtsw(g.ld8(colour + ch)));
                }
                sync();
                call(rdram, ctx, runtime, g.ld32(kEngine + 0x20u), {4u, verts, 4u}); // Im2DRenderPrimitive
                reload();
            }
            x = add_s(x, advance);
        }
        prev = g.ld16(charAt);
    }
    if (text != 0 && g.ld8(text) == 0)
        text = 0;
    sync();
    renderState(10, 5);
    renderState(11, 5);
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), 16);
    for (int f = 20; f < 32; ++f)
        ctx->f[f] = g.ldf(frame.at(0x1B0u + static_cast<uint32_t>(f - 20) * 8u));
    ret(ctx, text);
}
