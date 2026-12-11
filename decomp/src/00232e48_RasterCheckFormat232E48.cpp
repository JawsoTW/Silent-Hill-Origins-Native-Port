// 0x232E48 RasterCheckFormat232E48(?, raster, flags) (checks a new raster's type / format / depth and fills in the
// defaults): +0x20 = the type (flags & 7), +0x21 = flags & 0xF8. The format is flags & 0xF00, the mip bits
// flags & 0x9000 and the palette bits flags & 0x6000.
//   Normal (0, no mip or palette bits) and texture (4 / 5) rasters: with no format one is picked from the depth (+0x14:
//   4 = PAL4 1555, 8 = PAL8 1555, 24 = 888, 32 = 8888, else 1555), +0x23 = (format | mip | palette) >> 8, and the
//   format must match the depth (1555 -> 16, 888 -> 24, 8888 -> 32; PAL4 / PAL8 need 1555 or 8888 and depth 4 / 8);
//   depth 0 takes the format's own.
//   Camera rasters (2): no mip / palette bits, depth 0 (the video mode's, from gp - 0x7BD8 +8) or one of the two at
//   0x703C98 / 0x703CB0, format 0 (the default gp - 0x7154) or gp - 0x7154 / 0x703CA4 / 0x703CBC; then depth 32 needs
//   8888 and anything else 1555; +0x23 = format >> 8.
//   Z buffers (1): no mip / palette bits, depth 0 or the Z depth gp - 0x7B34 (stored), format 0 or the one for that
//   depth (0x700 for 16, 0x900 otherwise), +0x23 = 7 / 9 by the depth.
//   Type 3 and 6-7 return 0. A bad depth reports error 0x8000000C, any other mismatch 0x8000000D (0x24A120 /
//   0x24A068), and returns 0; otherwise 1.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x232E48, RasterCheckFormat232E48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t sp = frame.at(0);
    const uint32_t gp = reg(ctx, 28);
    const uint32_t raster = reg(ctx, 5);
    const uint32_t flags = reg(ctx, 6);
    const uint32_t depthAt = raster + 0x14u, formatAt = raster + 0x23u;
    // the game's registers: a3 the format, t0 the mip bits, a2 the palette bits (all mirrored for the error calls)
    uint32_t format = flags & 0xF00u, mip = flags & 0x9000u, palette = flags & 0x6000u;
    auto done = [&](uint32_t v0)
    {
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
        ret(ctx, v0);
    };
    auto error = [&](uint32_t code) // 0x8000000C bad depth, 0x8000000D bad format
    {
        g.st32(sp, 1);
        setReg(ctx, 6, palette);
        setReg(ctx, 7, format);
        setReg(ctx, 8, mip);
        const uint32_t e = static_cast<uint32_t>(call(rdram, ctx, runtime, 0x24A120u, {code}));
        g.st32(sp + 4u, e);
        call(rdram, ctx, runtime, 0x24A068u, {sp});
        done(0);
    };
    auto depthIs = [&](int32_t want) // depth 0 takes want; any other must be want
    {
        const int32_t d = static_cast<int32_t>(g.ld32(depthAt));
        if (d != 0 && d != want)
            return false;
        g.st32(depthAt, static_cast<uint32_t>(want));
        return true;
    };

    const uint32_t type = flags & 7u;
    g.st8(raster + 0x20u, static_cast<uint8_t>(type));
    g.st8(raster + 0x21u, static_cast<uint8_t>(flags & 0xF8u));
    if (type >= 6u || type == 3u)
        return done(0);

    if (type == 1u) // Z buffer
    {
        if (mip != 0 || palette != 0)
            return error(0x8000000Du);
        const int32_t d = static_cast<int32_t>(g.ld32(depthAt));
        if (d != 0 && static_cast<uint64_t>(sext(static_cast<uint32_t>(d))) != sext(g.ld32(gp - 0x7B34u)))
            return error(0x8000000Cu);
        g.st32(depthAt, g.ld32(gp - 0x7B34u));
        if (format != 0)
        {
            const uint32_t want = g.ld32(gp - 0x7B34u) == 0x10u ? 0x700u : 0x900u;
            if (format != want)
                return error(0x8000000Du);
        }
        format = g.ld32(gp - 0x7B34u) == 0x10u ? 0x700u : 0x900u;
        g.st8(formatAt, static_cast<uint8_t>(format >> 8));
        return done(1);
    }

    if (type == 2u) // camera
    {
        if (mip != 0 || palette != 0)
            return error(0x8000000Du);
        const uint64_t d = sext(g.ld32(depthAt));
        if (d != 0 && d != sext(g.ld32(0x703C98u)) && d != sext(g.ld32(0x703CB0u)))
            return error(0x8000000Cu);
        if (d == 0)
            g.st32(depthAt, g.ld32(g.ld32(gp - 0x7BD8u) + 8u));
        const uint32_t standard = g.ld32(gp - 0x7154u);
        if (format != 0 && format != standard && format != g.ld32(0x703CA4u) && format != g.ld32(0x703CBCu))
            return error(0x8000000Du);
        if (format == 0)
            format = standard;
        if (g.ld32(depthAt) == 0x20u ? format != 0x500u : format != 0x100u)
            return error(0x8000000Du);
        g.st8(formatAt, static_cast<uint8_t>(static_cast<int32_t>(format) >> 8));
        return done(1);
    }

    // normal (0) and texture (4 / 5)
    if (type == 0u && (palette != 0 || mip != 0))
        return error(0x8000000Du);
    if (format == 0) // from the depth
    {
        switch (static_cast<int32_t>(g.ld32(depthAt)))
        {
        case 4: format = 0x100u; palette = 0x4000u; break;
        case 8: format = 0x100u; palette = 0x2000u; break;
        case 24: format = 0x600u; break;
        case 32: format = 0x500u; break;
        default: format = 0x100u; break;
        }
    }
    g.st8(formatAt, static_cast<uint8_t>(static_cast<int32_t>(format | mip | palette) >> 8));
    if (palette == 0x2000u || palette == 0x4000u) // PAL8 / PAL4
    {
        const int32_t bits = palette == 0x2000u ? 8 : 4;
        const int32_t d = static_cast<int32_t>(g.ld32(depthAt));
        if (d != 0 && d != bits)
            return error(0x8000000Cu);
        palette = format & 0xF00u;
        g.st32(depthAt, static_cast<uint32_t>(bits));
        if (palette != 0x100u && palette != 0x500u)
            return error(0x8000000Du);
        return done(1);
    }
    if (palette != 0)
        return error(0x8000000Du);
    int32_t want;
    if (format == 0x500u)
        want = 0x20;
    else if (format == 0x600u)
        want = 0x18;
    else if (format == 0x100u)
        want = 0x10;
    else
        return error(0x8000000Du);
    if (!depthIs(want))
        return error(0x8000000Cu);
    done(1);
}
