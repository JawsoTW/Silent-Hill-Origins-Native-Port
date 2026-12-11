// 0x216678 FontInitGlyphCache(font): sets up a font's glyph cache. A 12-byte block (0x2023C0) takes the glyph
// count; the code map (0x202490) is sized by the largest code among the font's entries and cleared. The cache page
// is a raster of the screen size at 0x5C02B0 / 0x5C02B4 (cleared through RwRasterLock) with a 16-grey palette
// (entry n = 0x11 n, alpha 0xFF), turned into a texture. The page is cut into cells of the font's cell size: 24-byte
// cells (UVs as fractions of the page) and 20-byte slots (x, y, the cell, a link to the next slot, the last one
// ending the list). Finally the first 0x18 bytes are cleared and the size words set to 0x20 / 8.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x216678, FontInitGlyphCache, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t font64 = reg64(ctx, 4);
    const uint32_t font = static_cast<uint32_t>(font64);
    const Frame frame(ctx, 0x80);
    const int saves[7][2] = {{17, 0x60}, {21, 0x20}, {22, 0x10}, {16, 0x70}, {18, 0x50}, {19, 0x40}, {20, 0x30}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t pageWidth = 0x5C02B0u, pageHeight = 0x5C02B4u;
    const auto mult = [&](uint32_t a, uint32_t b) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };

    call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2u});
    const uint32_t info = static_cast<uint32_t>(reg64(ctx, 2));
    const uint32_t header = g.ld32(font + 0x54u);
    g.st32(font + 0x20u, info);
    g.st16(info + 8u, g.ld16(header + 8u));
    g.st16(font + 0x2Cu, g.ld16(header + 8u)); // the largest code, starting from the glyph count
    if (g.ld16(header + 8u) != 0)
    {
        uint32_t entry = g.ld32(font + 0x58u);
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld16(header + 8u)); ++i, entry += 0x10u)
        {
            uint32_t code = g.ld16(entry);
            if (code < g.ld16(font + 0x2Cu))
                code = g.ld16(font + 0x2Cu);
            g.st16(font + 0x2Cu, static_cast<uint16_t>(code));
        }
        setReg(ctx, 7, header);
    }
    call(rdram, ctx, runtime, 0x202490u, {(g.ld16(font + 0x2Cu) + 1u) << 2, 2u}); // the code map
    const uint32_t codeMap = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(font + 0x28u, codeMap);
    call(rdram, ctx, runtime, 0x3124F4u, {codeMap, 0u, (g.ld16(font + 0x2Cu) + 1u) << 2}); // memset

    // the cache page
    const int32_t pageW = cvtws(g.ldf(pageWidth)), pageH = cvtws(g.ldf(pageHeight));
    ctx->f[2] = std::bit_cast<float>(static_cast<uint32_t>(pageW));
    ctx->f[0] = std::bit_cast<float>(static_cast<uint32_t>(pageH));
    call(rdram, ctx, runtime, 0x2286C0u, {static_cast<uint32_t>(pageW), static_cast<uint32_t>(pageH), 4u, 0x4504u});
    const uint64_t raster64 = reg64(ctx, 2);
    g.st32(font + 0x290u, static_cast<uint32_t>(raster64));
    setReg64(ctx, 4, raster64);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 1u);
    call(rdram, ctx, runtime, 0x2287C8u, {}); // RwRasterLock(raster, 0, write)
    const uint64_t pixels64 = reg64(ctx, 2);
    const int32_t height = cvtws(g.ldf(pageHeight));
    ctx->f[1] = std::bit_cast<float>(static_cast<uint32_t>(height));
    const uint32_t bytes = mult(static_cast<uint32_t>(height), g.ld32(g.ld32(font + 0x290u) + 0x18u));
    setReg64(ctx, 4, pixels64);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, bytes);
    call(rdram, ctx, runtime, 0x3124F4u, {}); // clear the page
    call(rdram, ctx, runtime, 0x2282C0u, {g.ld32(font + 0x290u)}); // RwRasterUnlock
    call(rdram, ctx, runtime, 0x2284C0u, {g.ld32(font + 0x290u), 1u}); // RwRasterLockPalette
    const uint32_t palette = static_cast<uint32_t>(reg64(ctx, 2));
    if (palette != 0)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {palette, 0u, 0x40u});
        uint32_t grey = 0x11u;
        for (uint32_t e = palette + 4u; e < palette + 0x40u; e += 4u, grey += 0x11u)
        {
            g.st8(e + 2u, static_cast<uint8_t>(grey));
            g.st8(e + 1u, static_cast<uint8_t>(grey));
            g.st8(e, static_cast<uint8_t>(grey));
            g.st8(e + 3u, 0xFFu);
        }
        setReg(ctx, 5, 0xFFu); // a1 still holds the alpha
        call(rdram, ctx, runtime, 0x228340u, {g.ld32(font + 0x290u)}); // RwRasterUnlockPalette
    }
    else
        setReg(ctx, 5, 0u);
    call(rdram, ctx, runtime, 0x22AD40u, {g.ld32(font + 0x290u)}); // RwTextureCreate
    g.st32(font + 0x1Cu, static_cast<uint32_t>(reg64(ctx, 2)));

    // cells and slots
    const uint32_t cellW = g.ld16(g.ld32(font + 0x54u) + 0xAu), cellH = g.ld16(g.ld32(font + 0x54u) + 0xCu);
    // PS2RECOMP-QUIRK: float math (div.s / mul.s, cvt.w.s, cvt.s.w) rounds to nearest IEEE here; the EE FPU chops
    // and has no NaN / Inf / denormals
    const float rowsF = div_s(g.ldf(pageHeight), cvtsw(static_cast<int32_t>(cellH)));
    const float colsF = div_s(g.ldf(pageWidth), cvtsw(static_cast<int32_t>(cellW)));
    const int32_t rows = cvtws(rowsF), cols = cvtws(colsF);
    ctx->f[1] = std::bit_cast<float>(static_cast<uint32_t>(rows));
    ctx->f[0] = std::bit_cast<float>(static_cast<uint32_t>(cols));
    const uint32_t count = mult(static_cast<uint32_t>(cols), static_cast<uint32_t>(rows));
    const uint32_t cellBytes = mult(count, 0x18u);
    call(rdram, ctx, runtime, 0x202490u, {cellBytes, 2u});
    const uint32_t cells0 = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(font + 0x24u, cells0);
    call(rdram, ctx, runtime, 0x3124F4u, {cells0, 0u, cellBytes});
    call(rdram, ctx, runtime, 0x202490u, {mult(count, 0x14u), 2u});
    g.st32(font + 0x288u, static_cast<uint32_t>(reg64(ctx, 2)));
    g.st32(font + 0x28Cu, 0u);
    const float invW = div_s(1.0f, g.ldf(pageWidth)), invH = div_s(1.0f, g.ldf(pageHeight));
    ctx->f[3] = invW;
    ctx->f[2] = invH;

    uint32_t n = 0; // cells so far
    int32_t row = 0;
    for (; row < rows; ++row)
    {
        setReg(ctx, 10, 0u);
        if (cols <= 0)
            continue;
        uint32_t cellOff = mult(n, 0x18u), slotOff = mult(n, 0x14u), nextOff = n * 0x14u + 0x14u;
        for (int32_t col = 0; col < cols; ++col, ++n, cellOff += 0x18u, slotOff += 0x14u, nextOff += 0x14u)
        {
            const uint32_t slot = g.ld32(font + 0x288u) + slotOff;
            g.st16(slot, 0u);
            g.st32(g.ld32(font + 0x288u) + slotOff + 8u, g.ld32(font + 0x24u) + cellOff);
            g.st16(g.ld32(font + 0x288u) + slotOff + 2u,
                   static_cast<uint16_t>(mult(g.ld16(g.ld32(font + 0x54u) + 0xAu), static_cast<uint32_t>(col))));
            g.st16(g.ld32(font + 0x288u) + slotOff + 4u,
                   static_cast<uint16_t>(mult(g.ld16(g.ld32(font + 0x54u) + 0xCu), static_cast<uint32_t>(row))));
            g.st32(g.ld32(font + 0x288u) + slotOff + 0x10u, g.ld32(font + 0x288u) + nextOff); // next slot
            const uint32_t cell = g.ld32(font + 0x24u) + cellOff;
            g.st16(cell, 0u);
            g.st8(g.ld32(font + 0x24u) + cellOff + 6u, 0u);
            g.st8(g.ld32(font + 0x24u) + cellOff + 7u, 0u);
            g.stf(g.ld32(font + 0x24u) + cellOff + 8u,
                  mul_s(cvtsw(static_cast<int32_t>(g.ld16(g.ld32(font + 0x288u) + slotOff + 2u))), invW));
            g.stf(g.ld32(font + 0x24u) + cellOff + 0xCu,
                  mul_s(cvtsw(static_cast<int32_t>(g.ld16(g.ld32(font + 0x288u) + slotOff + 4u))), invH));
            g.st32(g.ld32(font + 0x24u) + cellOff + 0x10u, 0u);
            g.st32(g.ld32(font + 0x24u) + cellOff + 0x14u, 0u);
            setReg(ctx, 6, col + 1 < cols ? 1u : 0u);
            setReg(ctx, 7, nextOff + 0x14u);
            setReg(ctx, 8, cellOff + 0x18u);
            setReg(ctx, 9, slotOff + 0x14u);
        }
    }
    setReg(ctx, 11, static_cast<uint32_t>(rows > 0 ? rows : 0));
    if (rows > 0)
        setReg(ctx, 10, 0u);

    const uint32_t lastNext = g.ld32(font + 0x288u) + mult(count, 0x14u) - 4u;
    g.st32(lastNext, 0u); // the last slot ends the list
    g.st32(g.ld32(font + 0x28u) + 0x80u, font);
    setReg64(ctx, 4, font64);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x18u);
    call(rdram, ctx, runtime, 0x3124F4u, {});
    g.st16(font + 2u, 8u);
    g.st16(font, 0x20u);
    ret(ctx, 8u);
}
