// 0x280150 CreateMaskedTexture (mask, base): builds a new texture from base's raster image with mask's raster as its alpha (or a solid white
// mask when there is none): both rasters are read into 32-bit images (0x226DB0 / 0x226EC8 / 0x228130), the base image is
// resized to the mask's size when they differ (0x228F60), the mask applied (0x227030, 0x227140), a raster format found
// (0x228200; flag 0x9000 added when the source raster's +0x23 has bit 7) and a raster and texture made from it (0x2286C0,
// 0x228198, 0x22AD40). The texture gets the source's filter byte and its address modes when both nibbles agree (else
// 0), and a name that interleaves the two textures' names (base's twice without a mask), at most 30 characters
// (0x22AE08). Returns the texture
#include "decomp_d.h"

PS2X_DECOMP(0x280150, CreateMaskedTexture, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x100);
    const uint32_t mask = arg(ctx, 0), base = arg(ctx, 1);
    const uint32_t sp = frame.at(0);
    const auto result = [&]() { return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto newImage = [&](uint32_t w, uint32_t h) {
        jal(rdram, ctx, runtime, 0x226DB0u, {w, h, 0x20});
        const uint32_t image = result();
        jal(rdram, ctx, runtime, 0x226EC8u, {image});
        return image;
    };
    const uint32_t baseRaster = g.ld32(base);
    g.st32(sp + 0x40, 0);
    const uint32_t baseW = g.ld32(baseRaster + 0xC), baseH = g.ld32(baseRaster + 0x10);
    g.st32(sp + 0x44, baseW);
    g.st32(sp + 0x48, baseH);
    uint32_t colour = newImage(baseW, baseH);
    jal(rdram, ctx, runtime, 0x228130u, {colour, baseRaster});
    uint32_t w, h, alpha;
    const uint32_t baseName = base + 0x10;
    const auto pointFormat = [&]() {
        for (uint32_t k = 0; k < 4; ++k)
            g.st32(sp + 0x4C + k * 4, sp + 0x30 + k * 4);
    };
    if (mask != 0)
    {
        const uint32_t maskRaster = g.ld32(mask);
        g.st32(sp + 0x40, maskRaster);
        w = g.ld32(maskRaster + 0xC);
        h = g.ld32(maskRaster + 0x10);
        alpha = newImage(w, h);
        jal(rdram, ctx, runtime, 0x228130u, {alpha, g.ld32(sp + 0x40)});
        pointFormat();
    }
    else
    {
        h = g.ld32(baseRaster + 0x10);
        w = g.ld32(baseRaster + 0xC);
        alpha = newImage(w, h);
        pointFormat();
        for (int32_t row = 0; row < static_cast<int32_t>(h); ++row) // solid white
        {
            if (static_cast<int32_t>(w) <= 0)
                continue;
            const uint32_t pixels = g.ld32(alpha + 0x14);
            for (uint32_t col = 0; col < w; ++col)
                g.st32(g.ld32(alpha + 0x10) * row + pixels + col * 4, 0xFFFFFFFFu);
        }
    }
    if (w != g.ld32(sp + 0x44) || h != g.ld32(sp + 0x48))
    {
        const uint32_t resized = newImage(w, h);
        jal(rdram, ctx, runtime, 0x228F60u, {resized, colour});
        jal(rdram, ctx, runtime, 0x226E58u, {colour});
        colour = resized;
    }
    jal(rdram, ctx, runtime, 0x227030u, {colour});
    jal(rdram, ctx, runtime, 0x227140u, {alpha, colour});
    jal(rdram, ctx, runtime, 0x228200u, {alpha, 4, g.ld32(sp + 0x4C), g.ld32(sp + 0x50), g.ld32(sp + 0x54), g.ld32(sp + 0x58)});
    const uint32_t sourceFlags = mask != 0 ? g.ld8(g.ld32(sp + 0x40) + 0x23) : g.ld8(baseRaster + 0x23);
    const uint32_t format = g.ld32(sp + 0x3C);
    if ((sourceFlags << 8) & 0x8000)
        g.st32(sp + 0x3C, format | 0x9000);
    jal(rdram, ctx, runtime, 0x2286C0u, {g.ld32(sp + 0x30), g.ld32(sp + 0x34), g.ld32(sp + 0x38), g.ld32(sp + 0x3C)});
    const uint32_t raster = result();
    jal(rdram, ctx, runtime, 0x228198u, {raster, alpha});
    jal(rdram, ctx, runtime, 0x22AD40u, {raster});
    const uint32_t texture = result();
    // filter byte, and the address modes (+0x50 nibbles) only when u and v agree
    const uint32_t filtering = mask != 0 ? g.ld32(mask + 0x50) : g.ld32(base + 0x50);
    const uint32_t u = (filtering & 0xF00) >> 8, v = (filtering & 0xF000) >> 12;
    const uint32_t mode = (u ^ v) != 0 ? 0 : u;
    uint32_t bits = (g.ld32(texture + 0x50) & 0xFFFF00FFu) | (mode << 8) | (mode << 12);
    bits = (bits & 0xFFFFFF00u) | (filtering & 0xFF);
    g.st32(texture + 0x50, bits);
    setReg(ctx, 5, mode << 12); // left in a1 / a2 by the game
    setReg(ctx, 6, filtering & 0xFF);
    jal(rdram, ctx, runtime, 0x226E58u, {alpha});
    jal(rdram, ctx, runtime, 0x226E58u, {colour});
    jal(rdram, ctx, runtime, 0x3124F4u, {sp, 0, 0x20});
    // the name: one character from each name in turn
    const uint32_t names = sp + 0x20;
    if (mask != 0)
    {
        g.st32(names + 4, baseName);
        g.st32(names, mask + 0x10);
    }
    else
    {
        g.st32(names, baseName);
        g.st32(names + 4, baseName);
    }
    uint32_t out = sp;
    int32_t length = 0;
    while (length < 30 && (g.ld8(g.ld32(names)) != 0 || g.ld8(g.ld32(names + 4)) != 0))
    {
        for (uint32_t k = 0; k < 2; ++k)
        {
            const uint32_t p = g.ld32(names + k * 4);
            const uint32_t c = g.ld8(p);
            if (c != 0)
            {
                g.st8(out, c);
                g.st32(names + k * 4, p + 1);
                ++out;
                ++length;
            }
        }
    }
    g.st8(out, 0);
    setReg(ctx, 6, names); // left by the copy loop
    setReg(ctx, 7, out);
    setReg(ctx, 8, length);
    jal(rdram, ctx, runtime, 0x22AE08u, {texture, sp});
    ret(ctx, texture);
}
