// 0x216A80 UnpackGlyph(font, glyph): places a glyph's metrics and unpacks its run-length bitmap into the font's
// raster. The info (+8) gets its drawing offsets (+0x10 / +0x14): its origin (+8 / +0xC) plus its signed byte
// bearings (+6 / +7) over the global scales 0x5C02B0 / 0x5C02B4. The bitmap (+0xC: width +6, data +8, length +0xC)
// is a run per signed byte (negative: the next byte 1-128 times; otherwise that many literal bytes), written at
// half of (x +2 + y +4 * the integer x scale) into the raster pixels (+0x294) in rows of width / 2 bytes (stride
// raster +0x18). The glyph is then appended to the font's list (+0x288, linked through +0x10). Returns 0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x216A80, UnpackGlyph, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t font = arg(ctx, 0), glyph = arg(ctx, 1);

    // PS2RECOMP-QUIRK: float math (div.s / mul.s / add.s / cvt.s.w / cvt.w.s) rounds by host IEEE rules here; the
    // EE FPU chops and has no NaN / infinity / denormals.
    const float one = fbits(0x3F800000u);
    const uint32_t info = g.ld32(glyph + 8u);
    const float bx = cvtsw(static_cast<int8_t>(g.ld8(info + 6u)));
    const float by = cvtsw(static_cast<int8_t>(g.ld8(info + 7u)));
    g.stf(info + 0x10u, add_s(g.ldf(info + 8u), mul_s(div_s(one, g.ldf(0x5C02B0u)), bx)));
    g.stf(info + 0x14u, add_s(g.ldf(info + 0xCu), mul_s(div_s(one, g.ldf(0x5C02B4u)), by)));
    const float scaleX = g.ldf(0x5C02B0u);
    ctx->f[0] = scaleX;
    const int32_t scaleInt = cvtws(scaleX);

    const uint32_t bitmap = g.ld32(glyph + 0xCu);
    const int64_t yRow = static_cast<int64_t>(static_cast<int32_t>(g.ld16(glyph + 4u))) * scaleInt; // mult
    ctx->lo = sext(static_cast<uint32_t>(yRow));
    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(yRow) >> 32));
    const uint32_t rowBytes = g.ld8(bitmap + 6u) >> 1;
    const uint32_t skip = g.ld32(g.ld32(font + 0x290u) + 0x18u) - rowBytes; // raster stride less a row
    uint32_t src = g.ld32(bitmap + 8u);
    const uint32_t end = src + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(bitmap + 0xCu))));
    const int32_t at = static_cast<int32_t>(g.ld16(glyph + 2u) + static_cast<uint32_t>(yRow));
    uint32_t dst = g.ld32(font + 0x294u) + static_cast<uint32_t>(at / 2);
    uint32_t left = rowBytes;
    const auto put = [&](uint8_t b) {
        g.st8(dst++, b);
        if (--left == 0)
        {
            dst += skip;
            left = rowBytes;
        }
    };
    while (src != end)
    {
        const int8_t run = static_cast<int8_t>(g.ld8(src++));
        if (run < 0)
        {
            const uint8_t b = g.ld8(src++);
            const int8_t n1 = static_cast<int8_t>(-run - 1); // count less one, as a byte
            if (n1 == -1)
                continue;
            for (int32_t k = 0; k <= static_cast<uint8_t>(n1); ++k)
                put(b);
        }
        else
        {
            const int8_t n1 = static_cast<int8_t>(run - 1);
            if (n1 == -1)
                continue;
            for (int32_t k = 0; k <= n1; ++k)
                put(g.ld8(src++));
        }
    }

    const uint32_t head = g.ld32(font + 0x288u);
    if (head == 0)
        g.st32(font + 0x288u, glyph);
    else
    {
        uint32_t last = head;
        while (g.ld32(last + 0x10u) != 0)
            last = g.ld32(last + 0x10u);
        g.st32(last + 0x10u, glyph);
    }
    g.st32(glyph + 0x10u, 0u);
    ret(ctx, 0u);
}
