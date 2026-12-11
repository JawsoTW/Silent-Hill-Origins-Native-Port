// 0x2E6068 ConvertImage(header, data, size, format, buffer, sizeOut): converts image data from header's format (a
// 0x1C-byte record: +0 the layout, +8 the size, the bytes +0xC / +0xD depth and channels, bit 0 of +0x18) to format's.
// sizeOut (or a word on the frame) gets size first. With differing depth and layout and a buffer given, a block of the
// converted size (size * (depth / depth) * (channels / channels) * (layout / layout), as unsigned floats, rounded up
// to whole pixels) comes from 0x2DC230(bytes, 1, 0x10806); none returns 0. A depth or bit-0 change runs
// 0x2E5A18(header copy, data, size, format, buffer, sizeOut), whose result becomes the size; a layout change then
// runs 0x2E54E8 on that (from the block when there is one, into buffer). The block is freed (0x2DC200).
// Returns the last size (header +8 when nothing changed). 0xE0-byte frame: the header copy +0 and +0x20, the word
// +0x40, ra +0x50, s7..s0 +0x60..+0xD0. Reached only through a pointer.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2E6068, ConvertImage, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t header = reg(ctx, 4);
    uint64_t data = reg64(ctx, 5), size = reg64(ctx, 6), buffer = reg64(ctx, 8), sizeOut = reg64(ctx, 9);
    const uint64_t formatReg = reg64(ctx, 7), bufferIn = buffer;
    const uint32_t format = static_cast<uint32_t>(formatReg);
    Frame f(ctx, 0xE0);
    const uint32_t sp = f.at(0);
    uint64_t saved[16]; // s0-s7
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[8] = {0xD0u, 0xC0u, 0xB0u, 0xA0u, 0x90u, 0x80u, 0x70u, 0x60u}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x50u, reg64(ctx, 31));
    g.st32(sp + 0x40u, static_cast<uint32_t>(size));
    uint64_t result = sext(g.ld32(header + 8u));
    {
        uint8_t b[0x18];
        for (uint32_t i = 0; i < 0x18u; ++i)
            b[i] = g.ld8(header + i);
        const uint32_t w = g.ld32(header + 0x18u);
        for (uint32_t i = 0; i < 0x18u; ++i)
            g.st8(sp + i, b[i]);
        g.st32(sp + 0x18u, w);
    }
    if (static_cast<uint32_t>(sizeOut) == 0)
        sizeOut = sp + 0x40u;
    else
        g.st32(static_cast<uint32_t>(sizeOut), g.ld32(sp + 0x40u));
    const auto ufloat = [](uint32_t v) {
        if (static_cast<int32_t>(v) >= 0)
            return cvtsw(static_cast<int32_t>(v));
        const float h = cvtsw(static_cast<int32_t>((v >> 1) | (v & 1u)));
        return add_s(h, h);
    };
    uint32_t block = 0;
    const uint32_t depth = g.ld8(format + 0xCu), layout = g.ld32(format);
    bool failed = false;
    if (g.ld8(sp + 0xCu) != depth && g.ld32(sp) != layout && static_cast<uint32_t>(buffer) != 0)
    {
        // the converted size, worked out on a second copy of the header
        const uint32_t pixel = depth >> 3;
        for (uint32_t i = 0; i < 16u; ++i)
            g.st8(sp + 0x20u + i, g.ld8(sp + i));
        g.st64(sp + 0x30u, g.ld64(sp + 0x10u));
        g.st32(sp + 0x38u, g.ld32(sp + 0x18u));
        const uint32_t bytes = g.ld32(sp + 0x28u);
        g.st32(sp + 0x20u, layout);
        const float total = ufloat(bytes);
        const float depthRatio = div_s(cvtsw(g.ld8(format + 0xCu)), cvtsw(g.ld8(sp + 0x2Cu)));
        const float channelRatio = div_s(cvtsw(g.ld8(format + 0xDu)), cvtsw(g.ld8(sp + 0x2Du)));
        const float scale = mul_s(depthRatio, channelRatio);
        const float layoutRatio = div_s(ufloat(g.ld32(format)), ufloat(g.ld32(sp + 0x20u)));
        const float converted = mul_s(total, mul_s(scale, layoutRatio));
        const uint32_t rounded = (static_cast<uint32_t>(cvtws(converted)) - 1u + pixel) & (0u - pixel);
        setReg(ctx, 4, static_cast<uint32_t>(cvtws(ufloat(rounded))));
        setReg(ctx, 5, 1);
        setReg(ctx, 6, 0x10806u);
        setReg(ctx, 7, layout);
        call(rdram, ctx, runtime, 0x2DC230u);
        block = reg(ctx, 2);
        if (block == 0)
        {
            result = 0;
            failed = true;
        }
        else
            buffer = reg64(ctx, 2);
    }
    if (!failed)
    {
        if (g.ld8(sp + 0xCu) != g.ld8(format + 0xCu) || (g.ld8(sp + 0x18u) & 1u) != (g.ld8(format + 0x18u) & 1u))
        {
            setReg64(ctx, 4, reg64(ctx, 29));
            setReg64(ctx, 5, data);
            setReg64(ctx, 6, size);
            setReg64(ctx, 7, formatReg);
            setReg64(ctx, 8, buffer);
            setReg64(ctx, 9, sizeOut);
            call(rdram, ctx, runtime, 0x2E5A18u);
            result = reg64(ctx, 2);
            g.st32(sp + 8u, static_cast<uint32_t>(result));
            g.st8(sp + 0xCu, g.ld8(format + 0xCu));
            size = sext(g.ld32(static_cast<uint32_t>(sizeOut)));
        }
        if (block != 0)
        {
            buffer = bufferIn;
            data = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(block)));
        }
        setReg64(ctx, 5, data); // a1 is set on the way past the layout check
        if (g.ld32(sp) != g.ld32(format))
        {
            setReg64(ctx, 4, reg64(ctx, 29));
            setReg64(ctx, 5, data);
            setReg64(ctx, 6, size);
            setReg64(ctx, 7, formatReg);
            setReg64(ctx, 8, buffer);
            setReg64(ctx, 9, sizeOut);
            call(rdram, ctx, runtime, 0x2E54E8u);
            result = reg64(ctx, 2);
        }
        if (block != 0)
        {
            setReg(ctx, 4, block);
            call(rdram, ctx, runtime, 0x2DC200u);
        }
    }
    setReg64(ctx, 2, result);
    for (int i = 0; i < 8; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp + 0x50u));
    retVoid(ctx);
}
