// 0x215DD8 MeasureTextWidth(font, text, scale f12, limit f13): adds up the advance of each character of a 1- or
// 2-byte text (+0x260 stride, +0x264 offset of the second byte, +0x25C its mask) at scale / the font's size
// (+0x18: +4), times 0.857 (0.643 when the settings at 0x33830C have +0x198 set), with pair kerning (+0x44 on:
// 64 buckets of (pair list, count) from +0x5C, entries next / previous / signed amount). Codes: 0 ends, 10 and 1
// (colour select: +0x280 / +0x284 from +0x50 or +0x27C) only check the limit, 2 ends, 3 switches to a picture
// glyph (from +0x3C, at the fixed scale), 4 sets the palette (+0x274 / +0x278 from 0x5C02A4 / +0x1C). Glyphs
// come from +0x28 (count +0x2C; +2 advance, +6 kind, copied to 0x702D40 for palette 0x5C02A4). Stops once the
// width passes a non-zero limit. Returns the width in f0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x215DD8, MeasureTextWidth, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t font = arg(ctx, 0);
    uint32_t text = arg(ctx, 1);
    const float limit = ctx->f[13];
    const Frame frame(ctx, 0x10);
    const uint32_t codeSlot = frame.at(0);
    const uint32_t settingsPtr = 0x33830Cu, glyphCopy = 0x702D40u;
    const float k0 = fbits(0x3F5B6DB7u), k1 = fbits(0x3F24924Au); // 0.857, 0.643

    // PS2RECOMP-QUIRK: float math (cvt.s.w / div.s / mul.s / add.s) and compares (c.eq.s / c.lt.s) round and
    // compare by host IEEE rules here; the EE FPU chops and has no NaN / infinity / denormals.
    const uint32_t size = g.ld16(g.ld32(font + 0x18u) + 4u);
    uint64_t v0 = size;
    const bool small = g.ld32(g.ld32(settingsPtr) + 0x198u) != 0;
    float scale = div_s(ctx->f[12], cvtsw(static_cast<int32_t>(size)));
    scale = mul_s(scale, small ? k1 : k0);
    ctx->f[12] = scale;
    float width = 0.0f;
    const auto finish = [&]() {
        ctx->f[0] = width;
        setReg64(ctx, 2, v0);
        retVoid(ctx);
    };
    if (text == 0)
        return finish();

    uint32_t prev = 0;
    for (;;)
    {
        const uint32_t second = g.ld32(font + 0x264u);
        float step = scale;
        const uint32_t mask = g.ld8(font + 0x25Cu);
        uint32_t glyph = 0;
        v0 = sext(text + second);
        const uint32_t code = g.ld8(text) | ((g.ld8(text + second) & mask) << 8);
        g.st16(codeSlot, static_cast<uint16_t>(code));
        if (code == 0)
            return finish();
        const uint32_t stride = g.ld32(font + 0x260u);
        text += stride;
        if (code == 10)
            v0 = 10;
        else if (code < 5)
        {
            v0 = sext(text + second);
            const uint32_t param = g.ld8(text) | ((g.ld8(text + second) & mask) << 8);
            text += stride;
            v0 = sext(param - 1u);
            const uint32_t arg = (param - 1u) & 0xFFFFu;
            if (code == 2)
            {
                g.st16(codeSlot, 0);
                return finish();
            }
            if (code == 1)
            {
                v0 = sext(arg << 2);
                uint32_t colour;
                if (arg == 0)
                {
                    colour = g.ld32(font + 0x27Cu);
                    v0 = sext(colour);
                }
                else
                    colour = g.ld32(font + 0x50u) + (arg << 2);
                g.st32(font + 0x280u, colour);
                g.st32(font + 0x284u, colour);
            }
            else if (code == 3)
            {
                g.st32(font + 0x274u, g.ld32(font + 0x30u));
                glyph = g.ld32(g.ld32(font + 0x3Cu) + (arg << 2));
                g.st32(font + 0x280u, 0x5C02A0u);
                const uint32_t settings = g.ld32(settingsPtr);
                v0 = sext(settings);
                const uint32_t flag = g.ld32(settings + 0x198u);
                step = mul_s(1.0f, flag == 0 ? k0 : k1);
            }
            else // code 4
            {
                v0 = sext(g.ld32(0x5C02A4u));
                if (g.ld32(0x5C02A8u) != 0)
                {
                    g.st32(font + 0x274u, g.ld32(0x5C02A4u));
                    if (arg == 0)
                        g.st32(font + 0x274u, g.ld32(font + 0x1Cu));
                    v0 = sext(g.ld32(font + 0x274u));
                    g.st32(font + 0x278u, g.ld32(font + 0x274u));
                }
            }
        }
        else
        {
            v0 = sext(g.ld32(0x5C02A4u));
            if (!(g.ld16(font + 0x2Cu) < code))
            {
                glyph = g.ld32(g.ld32(font + 0x28u) + (code << 2));
                if (glyph != 0 && g.ld32(font + 0x274u) == g.ld32(0x5C02A4u))
                {
                    const uint32_t kind = g.ld8(glyph + 6u);
                    v0 = kind;
                    g.st8(glyphCopy + 6u, static_cast<uint8_t>(kind));
                    const uint32_t adv = g.ld16(glyph + 2u);
                    glyph = glyphCopy;
                    g.st16(glyphCopy + 2u, static_cast<uint16_t>(adv));
                }
            }
        }

        const uint32_t now = g.ld16(codeSlot);
        if (now == 0)
            return finish();
        if (glyph != 0)
        {
            const uint32_t adv = g.ld16(glyph + 2u);
            float kern = 0.0f;
            if (g.ld32(font + 0x44u) != 0)
            {
                const uint32_t bucket = font + (((now + prev) & 0x3Fu) << 3);
                const int32_t n = static_cast<int32_t>(g.ld32(bucket + 0x60u));
                uint32_t e = g.ld32(bucket + 0x5Cu);
                for (int32_t i = 0; i < n; ++i, e += 6u)
                    if (g.ld16(e) == now && g.ld16(e + 2u) == prev)
                    {
                        kern = cvtsw(static_cast<int16_t>(g.ld16(e + 4u)));
                        break;
                    }
            }
            const int32_t a = static_cast<int16_t>(static_cast<uint16_t>(adv));
            v0 = sext(static_cast<uint32_t>(a));
            width = add_s(width, mul_s(add_s(cvtsw(a), kern), step));
        }
        if (!eq_s(limit, 0.0f) && lt_s(limit, width))
            return finish();
        if (text == 0)
            return finish();
        prev = g.ld16(codeSlot);
    }
}
