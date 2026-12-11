// 0x214A90 FontCreate(font, stream): sets up a font object from a stream. Allocates the 0x28-byte header
// (0x2023C0) and reads it, clears the font's lists and counters, then reads the header's entry count of 8-byte
// chunk headers; types 0-4 go to their readers (0x214D00, 0x214E40, 0x216F90, 0x216FC0, 0x216FF0, the game's jump
// table at 0x6A6500), others are skipped. After 0x2149F0, the shared white 4x4 texture (0x5C02A4) is made the
// first time: a 4x4 raster filled with 0xFF and a 16-entry white palette, with the 0x702D40 state reset (0.5
// scales). The font points at 0x5C02A0 twice and is sorted (0x214F80). Returns the font.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x214A90, FontCreate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t font64 = reg64(ctx, 4), stream64 = reg64(ctx, 5);
    const uint32_t font = static_cast<uint32_t>(font64);
    const Frame frame(ctx, 0x60);
    const int saves[4][2] = {{16, 0x50}, {17, 0x40}, {18, 0x30}, {19, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t whiteTexture = 0x5C02A4u, drawState = 0x702D40u;

    g.st32(font + 0x298u, 0x6A6518u);
    call(rdram, ctx, runtime, 0x2023C0u, {0x28u, 2u}); // allocate the header
    const uint64_t header64 = reg64(ctx, 2);
    g.st32(font + 0x18u, static_cast<uint32_t>(header64));
    setReg64(ctx, 4, stream64);
    setReg64(ctx, 5, header64);
    setReg(ctx, 6, 0x28u);
    setReg(ctx, 7, 1u);
    call(rdram, ctx, runtime, 0x205F68u, {}); // read the header
    call(rdram, ctx, runtime, 0x3124F4u, {font + 0x1Cu, 0u, 0x14u}); // memset
    call(rdram, ctx, runtime, 0x3124F4u, {font + 0x30u, 0u, 0x14u});
    for (uint32_t off = 0x44u; off <= 0x58u; off += 4u)
        g.st32(font + off, 0u);
    g.st32(font + 0x288u, 0u);
    g.st32(font + 0x28Cu, 0u);
    g.st32(font + 0x290u, 0u);

    if (g.ld16(g.ld32(font + 0x18u) + 2u) != 0)
    {
        const uint32_t chunk = frame.at(0);
        static const uint32_t readers[5] = {0x214D00u, 0x214E40u, 0x216F90u, 0x216FC0u, 0x216FF0u};
        int32_t i = 0;
        do
        {
            setReg64(ctx, 4, stream64);
            setReg(ctx, 5, chunk);
            setReg(ctx, 6, 8u);
            setReg(ctx, 7, 1u);
            call(rdram, ctx, runtime, 0x205F68u, {}); // read the chunk header
            const uint32_t type = g.ld16(chunk);
            if (type < 5u)
            {
                setReg64(ctx, 4, font64);
                setReg(ctx, 5, chunk);
                setReg64(ctx, 6, stream64);
                call(rdram, ctx, runtime, readers[type], {});
            }
            ++i;
        } while (i < static_cast<int32_t>(g.ld16(g.ld32(font + 0x18u) + 2u)));
    }

    setReg64(ctx, 4, font64);
    call(rdram, ctx, runtime, 0x2149F0u, {});
    if (g.ld32(whiteTexture) == 0)
    {
        call(rdram, ctx, runtime, 0x2286C0u, {4u, 4u, 4u, 0x4504u}); // RwRasterCreate(4, 4, 4, type)
        const uint64_t raster64 = reg64(ctx, 2);
        const uint32_t raster = static_cast<uint32_t>(raster64);
        setReg64(ctx, 4, raster64);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 1u);
        call(rdram, ctx, runtime, 0x2287C8u, {}); // RwRasterLock(raster, 0, write)
        const uint64_t pixels64 = reg64(ctx, 2);
        setReg64(ctx, 4, pixels64);
        setReg(ctx, 5, 0xFFu);
        setReg(ctx, 6, g.ld32(raster + 0x18u) << 2);
        call(rdram, ctx, runtime, 0x3124F4u, {}); // memset(pixels, 0xFF, stride * 4)
        setReg64(ctx, 4, raster64);
        call(rdram, ctx, runtime, 0x2282C0u, {}); // RwRasterUnlock
        setReg64(ctx, 4, raster64);
        setReg(ctx, 5, 1u);
        call(rdram, ctx, runtime, 0x2284C0u, {}); // RwRasterLockPalette(raster, write)
        uint32_t palette = static_cast<uint32_t>(reg64(ctx, 2));
        for (int32_t k = 15; k >= 0; --k, palette += 4u)
        {
            g.st8(palette + 3u, 0xFFu);
            g.st8(palette + 2u, 0xFFu);
            g.st8(palette + 1u, 0xFFu);
            g.st8(palette, 0xFFu);
        }
        setReg64(ctx, 4, raster64);
        call(rdram, ctx, runtime, 0x228340u, {}); // RwRasterUnlockPalette
        setReg64(ctx, 4, raster64);
        call(rdram, ctx, runtime, 0x22AD40u, {}); // RwTextureCreate
        g.st32(whiteTexture, static_cast<uint32_t>(reg64(ctx, 2)));
        ctx->f[0] = 0.5f;
        g.stf(drawState + 0x14u, 0.5f);
        g.st8(drawState + 4u, 0u);
        g.st32(drawState + 8u, 0u);
        g.st32(drawState + 0xCu, 0u);
        g.stf(drawState + 0x10u, 0.5f);
    }
    g.st32(font + 0x27Cu, 0x5C02A0u);
    g.st32(font + 0x284u, 0x5C02A0u);
    setReg64(ctx, 4, font64);
    call(rdram, ctx, runtime, 0x214F80u, {}); // sort
    setReg64(ctx, 2, font64);
    retVoid(ctx);
}
