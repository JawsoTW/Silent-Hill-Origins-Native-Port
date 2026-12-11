// 0x22A548 RasterSetFromImageMipmaps22A548(raster, image) (fills every mip level of a raster from one image; with
// no image, level 0 of the raster itself is the source). The source is made 32-bit at the raster's size first
// (0x226DB0 / 0x226EC8 and 0x228130(new, raster) for no image, 0x227DF8(new, image) for a non-32-bit one; a 32-bit
// image is used as it is); a failure returns 0 (a created image whose pixels failed is not freed).
// The raster's automipmap bit (+0x23 & 0x10) is cleared while this runs and put back at the end. For each further
// level i of 0x228568(raster): the level is locked (0x2287C8(raster, i, 2)) and images[i] = 0x229160(images[i - 1],
// level width, height) shrinks the one before, then it is unlocked (0x2282C0). A lock or shrink failing frees the
// images made so far (never the caller's) and returns 0.
// Then a palettised raster has all levels quantised together, with the caller's image passed too (0x2297D0(palette,
// image, images, levels, 4 for PAL4 / 8 for PAL8)) and only images[0] gamma corrected; when that quantise fails
// images[0] is freed and it returns 0 (with levels <= 0 it goes on). Otherwise each level is gamma corrected
// (0x227E98). Last each level is locked (0x2287C8(raster, i, 5)), filled (0x228198, result not used) and unlocked,
// and its image freed unless it is the caller's (a level that does not lock is only freed). Returns raster.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x22A548, RasterSetFromImageMipmaps22A548, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x4B0);
    static const uint32_t kSave[6] = {0x4A0, 0x490, 0x480, 0x470, 0x460, 0x450}; // s0-s5
    for (int i = 0; i < 6; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x440), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 6; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x440)));
        setReg(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    // the s registers as the game keeps them: callees save them where later stack reads can see them
    auto s = [&](int n, uint32_t v) { setReg64(ctx, 16 + n, sext(v)); };
    const uint32_t raster = reg(ctx, 4);
    const uint64_t image64 = reg64(ctx, 5);
    const uint32_t image = static_cast<uint32_t>(image64);
    const uint32_t images = frame.at(0), palette = frame.at(0x40);
    auto at = [&](int32_t i) { return images + 4u * static_cast<uint32_t>(i); };
    auto isCallers = [&](uint32_t p) { return sext(p) == image64; }; // beq on all 64 bits
    auto destroy = [&](uint32_t p) { call(rdram, ctx, runtime, 0x226E58u, {p}); };
    setReg64(ctx, 18, sext(raster));
    setReg64(ctx, 20, image64);

    const uint32_t w = g.ld32(raster + 0xCu), h = g.ld32(raster + 0x10u);
    if (image64 == 0)
    {
        const uint32_t made = call(rdram, ctx, runtime, 0x226DB0u, {w, h, 0x20});
        g.st32(images, made);
        if (made == 0 || call(rdram, ctx, runtime, 0x226EC8u, {made}) == 0)
            return finish(0);
        call(rdram, ctx, runtime, 0x228130u, {g.ld32(images), raster});
    }
    else if (g.ld32(image + 0xCu) == 0x20u)
        g.st32(images, image);
    else
    {
        setReg(ctx, 4, w);
        setReg(ctx, 5, h);
        const uint32_t made = call(rdram, ctx, runtime, 0x226DB0u, {w, h, 0x20});
        g.st32(images, made);
        if (made == 0 || call(rdram, ctx, runtime, 0x226EC8u, {made}) == 0)
            return finish(0);
        setReg64(ctx, 5, image64);
        call(rdram, ctx, runtime, 0x227DF8u, {g.ld32(images)});
    }
    if (g.ld32(images) == 0)
        return finish(0);

    s(1, 1);
    const uint8_t automip = g.ld8(raster + 0x23u) & 0x10u;
    s(5, automip);
    g.st8(raster + 0x23u, static_cast<uint8_t>(g.ld8(raster + 0x23u) & ~automip));
    auto restoreFlag = [&]() { g.st8(raster + 0x23u, static_cast<uint8_t>(g.ld8(raster + 0x23u) | automip)); };
    const int32_t levels = static_cast<int32_t>(call(rdram, ctx, runtime, 0x228568u, {raster}));
    const uint64_t levels64 = reg64(ctx, 2);
    setReg64(ctx, 19, levels64);

    for (int32_t i = 1; i < levels; ++i) // each level shrinks the one before
    {
        s(0, at(i));
        g.st32(at(i), 0);
        if (call(rdram, ctx, runtime, 0x2287C8u, {raster, static_cast<uint32_t>(i) & 0xFFu, 2}) != 0)
        {
            g.st32(at(i), call(rdram, ctx, runtime, 0x229160u,
                               {g.ld32(at(i - 1)), g.ld32(raster + 0xCu), g.ld32(raster + 0x10u)}));
            call(rdram, ctx, runtime, 0x2282C0u, {raster});
        }
        if (g.ld32(at(i)) == 0)
        {
            for (int32_t k = i - 1; k >= 0; --k)
            {
                s(1, static_cast<uint32_t>(k - 1));
                s(0, at(k));
                if (!isCallers(g.ld32(at(k))))
                    destroy(g.ld32(at(k)));
            }
            restoreFlag();
            return finish(0);
        }
        s(1, static_cast<uint32_t>(i + 1));
    }

    const uint32_t format = static_cast<uint32_t>(g.ld8(raster + 0x23u)) << 8;
    if ((format & 0x6000u) != 0) // palettised: one palette for all levels; only level 0 gets the gamma
    {
        setReg64(ctx, 5, image64);
        setReg64(ctx, 7, levels64);
        setReg(ctx, 8, (format & 0x4000u) ? 4u : 8u);
        setReg(ctx, 4, palette);
        setReg(ctx, 6, images);
        if (call(rdram, ctx, runtime, 0x2297D0u) == 0 && levels > 0)
        {
            if (!isCallers(g.ld32(images)))
                destroy(g.ld32(images));
            restoreFlag();
            return finish(0);
        }
        call(rdram, ctx, runtime, 0x227E98u, {g.ld32(images)});
    }
    else
        for (int32_t k = 0; k < levels; ++k)
        {
            s(1, static_cast<uint32_t>(levels - k - 1));
            s(0, at(k + 1));
            call(rdram, ctx, runtime, 0x227E98u, {g.ld32(at(k))});
        }

    s(1, 0);
    s(0, images);
    for (int32_t i = 0; i < levels; ++i)
    {
        if (call(rdram, ctx, runtime, 0x2287C8u, {raster, static_cast<uint32_t>(i) & 0xFFu, 5}) != 0)
        {
            call(rdram, ctx, runtime, 0x228198u, {raster, g.ld32(at(i))});
            call(rdram, ctx, runtime, 0x2282C0u, {raster});
        }
        s(1, static_cast<uint32_t>(i + 1));
        if (!isCallers(g.ld32(at(i))))
            destroy(g.ld32(at(i)));
        s(0, at(i + 1));
    }
    restoreFlag();
    finish(raster);
}
