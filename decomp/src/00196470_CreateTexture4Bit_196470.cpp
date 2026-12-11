// 0x196470 CreateTexture4Bit(pixels, width, height, alphaFromColour, palette): makes a 4-bit palettised raster
// (RasterCreate2286C0 (width, height, 4, 0x4504)) and fills its pixels (QueryDeviceWord (raster, 0, 1)) from
// pixels stored in 32 x 8 blocks of 16-byte rows. The 16-colour palette (RwRasterLockPalette) is copied from
// palette (MemCopy1D7F70, 0x40 bytes) and its alphas set to -0x80 - min(r, g, b) / 2 with alphaFromColour, else
// 0x80. Then the palette is unlocked and the texture made (RwTextureCreate). Answers the raster; leaves the
// registers and lo / hi as the game does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x196470, CreateTexture4Bit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t pixels = reg64(ctx, 4), width = reg64(ctx, 5), height = reg64(ctx, 6);
    const uint64_t alphaFromColour = reg64(ctx, 7), palette = reg64(ctx, 8);
    const Frame frame(ctx, 0x70);
    const int saves[7][2] = {{16, 0x60}, {17, 0x50}, {18, 0x40}, {21, 0x10}, {20, 0x20}, {19, 0x30}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4], &t1 = r[5], &t2 = r[6], &t3 = r[7];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return reg64(ctx, 2);
    };
    const auto low = [](uint64_t v) { return static_cast<uint32_t>(v); };
    reload();

    a0 = width;
    a1 = height;
    a2 = 4;
    a3 = 0x4504;
    const uint64_t raster = callAt(0x2286C0u); // RasterCreate2286C0
    a0 = raster;
    a1 = 0;
    a2 = 1;
    const uint32_t dest = low(callAt(0x2287C8u)); // QueryDeviceWord
    // blocks across / down, rounded toward 0 as sra does
    a1 = static_cast<int64_t>(height) > -1 ? 1 : 0;
    const uint32_t wAdj = static_cast<int64_t>(width) > -1 ? low(width) : low(width) + 0x1Fu;
    const uint32_t hAdj = static_cast<int64_t>(height) > -1 ? low(height) : low(height) + 7u;
    const int32_t across = static_cast<int32_t>(wAdj) >> 5, down = static_cast<int32_t>(hAdj) >> 3;
    a0 = sext(static_cast<uint32_t>(across));
    uint32_t src = low(pixels);
    if (down > 0)
    {
        a1 = sext(low(width) + (low(width) >> 31));
        const uint32_t pitch = static_cast<uint32_t>(static_cast<int32_t>(low(a1)) >> 1);
        for (int32_t by = 0; by < down; ++by)
        {
            a2 = 0;
            t3 = sext(static_cast<uint32_t>(by + 1));
            if (across <= 0)
                continue;
            t2 = sext(static_cast<uint32_t>(by) << 3);
            t1 = sext(pitch);
            for (int32_t bx = 0; bx < across; ++bx)
            {
                t0 = sext(static_cast<uint32_t>(bx + 1));
                for (uint32_t row = 0; row < 8; ++row)
                {
                    a3 = row + 1u;
                    const int64_t p = static_cast<int64_t>(static_cast<int32_t>((static_cast<uint32_t>(by) << 3) + row)) *
                                      static_cast<int32_t>(pitch);
                    ctx->lo = sext(static_cast<uint32_t>(p));
                    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
                    const uint32_t to = static_cast<uint32_t>(p) + static_cast<uint32_t>(bx) * 16u + dest;
                    for (uint32_t k = 0; k < 16; ++k)
                        g.st8(to + k, g.ld8(src + k));
                    src += 16u;
                }
                a2 = sext(static_cast<uint32_t>(bx + 1));
            }
            a2 = 0;
        }
    }
    a2 = down > 0 ? 0 : a2;

    a0 = raster;
    callAt(0x2282C0u); // RwRasterUnlock
    a0 = raster;
    a1 = 1;
    const uint64_t colours = callAt(0x2284C0u); // RwRasterLockPalette
    a0 = colours;
    a1 = palette;
    a2 = 0x40;
    callAt(0x1D7F70u); // MemCopy1D7F70
    a3 = colours;
    if (alphaFromColour != 0)
    {
        t1 = sext(0xFFFFFF80u);
        uint32_t at = low(colours);
        for (int32_t k = 15; k >= 0; --k, at += 4u)
        {
            t0 = sext(static_cast<uint32_t>(k - 1));
            uint32_t red = g.ld8(at);
            const uint32_t green = g.ld8(at + 1u), blue = g.ld8(at + 2u);
            if (green < red)
                red = green;
            const bool less = blue < red;
            a1 = red;
            a2 = green;
            a0 = less ? 1 : 0;
            const uint32_t least = less ? blue : red;
            g.st8(at + 3u, static_cast<uint8_t>(0xFFFFFF80u - (least >> 1)));
        }
        a3 = sext(at);
    }
    else
    {
        a0 = 0x80;
        for (uint32_t k = 0; k < 16; ++k)
            g.st8(low(colours) + 0x3Fu - k * 4u, 0x80u);
    }
    a0 = raster;
    callAt(0x228340u); // RwRasterUnlockPalette
    a0 = raster;
    callAt(0x22AD40u); // RwTextureCreate
    setReg64(ctx, 2, raster);

    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    retVoid(ctx);
}
