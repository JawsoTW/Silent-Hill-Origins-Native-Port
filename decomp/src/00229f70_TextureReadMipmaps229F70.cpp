// 0x229F70 TextureReadMipmaps229F70(name, mask) (RenderWare's texture read when the texture module's mipmapping is
// on, *(0x6B3EA0) + 0x730FC8 + 0x1C). Like 0x229CF8 (names into 0x100-byte buffers, error 0x8000001E for one of
// 0x100 or more, the mask only when there is one and it is not empty), with the raster format 4, 0x8004 (mipmap)
// or 0x9004 (also automipmap, +0x20 set):
//   - 0x22B090(name, mask, 0, format); 0x2299D8 reads level 0 into images[0] (none: returns 0) and 0x2286C0 makes
//     the raster (none: the image goes, returns 0).
//   - No mipmap flag (0x8000) in the raster flags: gamma (0x227E98), 0x228198(raster, image), as 0x229CF8 does.
//     Automipmap (0x1000) skips the gamma. A failure destroys the raster and image and returns 0.
//   - Otherwise every further level i of 0x228568(raster) is read too: the names again, 0x22B090(name, mask, i,
//     format), the level's size and format taken from the raster (locked with 0x2287C8(raster, i, 5) and
//     0x2282C0) into 0x2299D8. A missing level frees the levels read so far and the raster; returns 0. Then a
//     palettised raster has all levels quantised together with a palette on the stack (0x2297D0(palette, 0,
//     images, levels, 4 / 8)) and only images[0] gamma corrected; otherwise each is gamma corrected. Each level is
//     locked and filled (0x228198) and unlocked; a lock failing just drops that image, a fill failing frees the
//     rest (that level stays locked) and the raster, returning 0.
//   - Last the texture: 0x22AD40(raster) (none: the raster goes), 0x22AE08 name, 0x22AEA8 mask name (or "" at
//     0x6B3448). Returns the texture.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x229F70, TextureReadMipmaps229F70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x710);
    static const uint32_t kSave[9] = {0x700, 0x6F0, 0x6E0, 0x6D0, 0x6C0, 0x6B0, 0x6A0, 0x690, 0x680}; // s0-s7, fp
    auto saved = [](int i) { return i < 8 ? 16 + i : 30; };
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[saved(i)], 16);
    st<uint64_t>(rdram, frame.at(0x670), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 9; ++i)
            std::memcpy(&ctx->r[saved(i)], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x670)));
        setReg(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    auto invoke = [&](uint32_t fn, std::initializer_list<uint64_t> args) // arguments as whole 64-bit registers
    {
        int r = 4;
        for (uint64_t a : args)
            setReg64(ctx, r++, a);
        return call(rdram, ctx, runtime, fn);
    };
    // the s registers as the game keeps them: callees save them where later stack reads can see them
    auto s = [&](int n, uint32_t v) { setReg64(ctx, 16 + n, sext(v)); };
    const uint32_t engine = 0x730FC8u;
    const uint64_t name = reg64(ctx, 4), mask = reg64(ctx, 5);
    const uint32_t images = frame.at(0), palette = frame.at(0x40), nameBuf = frame.at(0x440), maskBuf = frame.at(0x540);
    const uint32_t error = frame.at(0x640), sizes = frame.at(0x650), formatAt = frame.at(0x660);
    setReg64(ctx, 19, mask);
    setReg64(ctx, 20, name);
    s(0, engine);
    auto copyName = [&](uint32_t buf, uint64_t from)
    {
        invoke(g.ld32(engine + 0xD0u), {sext(buf), from, 0x100});
        invoke(g.ld32(engine + 0xF4u), {from});
        if (reg64(ctx, 2) >= 0x100u) // sltiu: all 64 bits
        {
            g.st32(error, 1);
            setReg64(ctx, 8, sext(static_cast<uint32_t>(static_cast<int8_t>(g.ld8(static_cast<uint32_t>(from) + 0xFFu)))));
            g.st32(error + 4u, invoke(0x24A120u, {sext(0x8000001Eu), from, 0x100, 0xFF}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            g.st8(buf + 0xFFu, 0);
        }
    };
    auto copyNames = [&]()
    {
        copyName(nameBuf, name);
        g.st8(maskBuf, 0);
        if (mask != 0 && g.ld8(static_cast<uint32_t>(mask)) != 0)
            copyName(maskBuf, mask);
    };
    auto destroy = [&](uint32_t image) { call(rdram, ctx, runtime, 0x226E58u, {image}); };
    auto readImage = [&](uint32_t at)
    {
        setReg(ctx, 8, sizes + 4u);
        setReg(ctx, 9, sizes + 8u);
        setReg(ctx, 10, sizes + 12u);
        const uint32_t image = call(rdram, ctx, runtime, 0x2299D8u, {nameBuf, maskBuf, g.ld32(formatAt), sizes});
        g.st32(at, image);
        return image;
    };

    s(1, 0x730000u);
    copyName(nameBuf, name);
    g.st8(maskBuf, 0);
    s(6, maskBuf);
    if (mask != 0 && g.ld8(static_cast<uint32_t>(mask)) != 0)
        copyName(maskBuf, mask);

    const uint32_t module = g.ld32(0x6B3EA0u) + engine;
    g.st32(formatAt, 4);
    if (g.ld32(module + 0x1Cu) != 0)
        g.st32(formatAt, g.ld32(module + 0x20u) != 0 ? 0x9004u : 0x8004u);
    call(rdram, ctx, runtime, 0x22B090u, {nameBuf, maskBuf, 0, g.ld32(formatAt)});
    g.st32(sizes, 0);
    g.st32(sizes + 4u, 0);
    if (readImage(images) == 0)
        return finish(0);
    const uint32_t raster =
        call(rdram, ctx, runtime, 0x2286C0u, {g.ld32(sizes), g.ld32(sizes + 4u), g.ld32(sizes + 8u), g.ld32(sizes + 12u)});
    s(2, raster);
    auto dropRaster = [&]()
    {
        call(rdram, ctx, runtime, 0x228388u, {raster});
        return finish(0);
    };
    if (raster == 0)
    {
        destroy(g.ld32(images));
        return finish(0);
    }
    const uint32_t flags = g.ld32(sizes + 12u);
    bool fill = (flags & 0x8000u) == 0, gamma = true; // one level, filled below
    if (!fill && (flags & 0x1000u) != 0)
    {
        fill = true;
        gamma = false;
    }
    if (fill)
    {
        if (gamma)
            call(rdram, ctx, runtime, 0x227E98u, {g.ld32(images)});
        if (call(rdram, ctx, runtime, 0x228198u, {raster, g.ld32(images)}) == 0)
        {
            call(rdram, ctx, runtime, 0x228388u, {raster});
            destroy(g.ld32(images));
            return finish(0);
        }
        destroy(g.ld32(images));
    }
    else
    {
        setReg64(ctx, 5, sext(g.ld32(images)));
        s(1, 1);
        const int32_t levels = static_cast<int32_t>(call(rdram, ctx, runtime, 0x228568u, {raster}));
        const uint64_t levels64 = reg64(ctx, 2);
        setReg64(ctx, 21, levels64);
        if (levels > 1)
            s(7, engine);
        for (int32_t i = 1; i < levels; ++i)
        {
            setReg64(ctx, 30, sext(images + 4u * static_cast<uint32_t>(i)));
            copyNames();
            s(0, static_cast<uint32_t>(i) & 0xFFu);
            call(rdram, ctx, runtime, 0x22B090u, {nameBuf, maskBuf, static_cast<uint32_t>(i) & 0xFFu, g.ld32(formatAt)});
            call(rdram, ctx, runtime, 0x2287C8u, {raster, static_cast<uint32_t>(i) & 0xFFu, 5});
            g.st32(sizes, g.ld32(raster + 0xCu));
            g.st32(sizes + 4u, g.ld32(raster + 0x10u));
            g.st32(sizes + 8u, g.ld32(raster + 0x14u));
            g.st32(sizes + 12u, (static_cast<uint32_t>(g.ld8(raster + 0x23u)) << 8) | g.ld8(raster + 0x20u));
            call(rdram, ctx, runtime, 0x2282C0u, {raster});
            if (readImage(images + 4u * static_cast<uint32_t>(i)) == 0)
            {
                for (int32_t k = i - 1; k >= 0; --k) // the levels read so far
                {
                    s(1, static_cast<uint32_t>(k - 1));
                    s(0, images + 4u * static_cast<uint32_t>(k) - 4u);
                    destroy(g.ld32(images + 4u * static_cast<uint32_t>(k)));
                }
                return dropRaster();
            }
            s(1, static_cast<uint32_t>(i + 1));
        }

        const uint32_t format = static_cast<uint32_t>(g.ld8(raster + 0x23u)) << 8;
        if ((format & 0x6000u) != 0) // palettised: all levels share a palette; only level 0 gets the gamma
        {
            setReg64(ctx, 7, levels64);
            setReg(ctx, 8, (format & 0x4000u) ? 4u : 8u);
            call(rdram, ctx, runtime, 0x2297D0u, {palette, 0, images});
            call(rdram, ctx, runtime, 0x227E98u, {g.ld32(images)});
        }
        else
            for (int32_t k = 0; k < levels; ++k)
            {
                s(1, static_cast<uint32_t>(levels - k - 1));
                s(0, images + 4u * static_cast<uint32_t>(k) + 4u);
                call(rdram, ctx, runtime, 0x227E98u, {g.ld32(images + 4u * static_cast<uint32_t>(k))});
            }
        s(1, 0);
        s(0, images);
        for (int32_t i = 0; i < levels; ++i)
        {
            const uint32_t at = images + 4u * static_cast<uint32_t>(i);
            if (call(rdram, ctx, runtime, 0x2287C8u, {raster, static_cast<uint32_t>(i) & 0xFFu, 5}) != 0)
            {
                if (call(rdram, ctx, runtime, 0x228198u, {raster, g.ld32(at)}) == 0)
                {
                    for (int32_t k = i; k < levels; ++k) // the rest go; this level stays locked
                    {
                        s(1, static_cast<uint32_t>(levels - k - 1));
                        s(0, images + 4u * static_cast<uint32_t>(k) + 4u);
                        destroy(g.ld32(images + 4u * static_cast<uint32_t>(k)));
                    }
                    return dropRaster();
                }
                call(rdram, ctx, runtime, 0x2282C0u, {raster});
            }
            s(1, static_cast<uint32_t>(i + 1));
            s(0, at + 4u);
            destroy(g.ld32(at));
        }
    }

    const uint32_t texture = call(rdram, ctx, runtime, 0x22AD40u, {raster});
    s(0, texture);
    setReg64(ctx, 5, name); // a1 (a delay-slot copy), seen by the raster destroy too
    if (texture == 0)
        return dropRaster();
    invoke(0x22AE08u, {sext(texture), name});
    if (mask != 0)
        invoke(0x22AEA8u, {sext(texture), mask});
    else
        call(rdram, ctx, runtime, 0x22AEA8u, {texture, 0x6B3448u});
    finish(texture);
}
