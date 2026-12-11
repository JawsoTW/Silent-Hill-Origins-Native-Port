// 0x229CF8 TextureRead229CF8(name, mask) (RenderWare's RwTextureRead: makes a texture from image files). The
// names go to 0x100-byte buffers as in 0x2299D8 (strncpy / strlen at 0x730FC8 + 0xD0 / 0xF4; one of 0x100 or more
// sets error 0x8000001E and is cut at 0xFF), the mask only when there is one and it is not empty. 0x22B090(name,
// mask, 0, 4) is called and what it returns is not used. Then:
//   - 0x2299D8(name, mask, 4, &w, &h, &depth, &flags) reads the image (w, h zero first); none returns 0.
//   - 0x2286C0(w, h, depth, flags) makes the raster; none frees the image and returns 0.
//   - A palettised raster (+0x23 << 8 & 0x6000) gets the image quantised with a palette in a 0x400-byte stack
//     buffer: 0x2297D0(buffer, 0, &image, 1, 4 for PAL4 (0x4000) / 8 for PAL8), the image's +0x18 pointed at it.
//   - 0x227E98(image), then 0x228198(raster, image) fills the raster; a failure destroys both (0x228388 /
//     0x226E58) and returns 0. The image is freed either way.
//   - 0x22AD40(raster) makes the texture (none: the raster goes, returns 0), 0x22AE08 sets its name and 0x22AEA8
//     its mask name (the mask, or "" at 0x6B3448 without one). Returns the texture.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x229CF8, TextureRead229CF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x690);
    static const uint32_t kSave[5] = {0x680, 0x670, 0x660, 0x650, 0x640}; // s0-s4
    for (int i = 0; i < 5; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x630), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 5; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x630)));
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
    const uint32_t engine = 0x730FC8u;
    const uint64_t name = reg64(ctx, 4), mask = reg64(ctx, 5);
    const uint32_t palette = frame.at(0), nameBuf = frame.at(0x400), maskBuf = frame.at(0x500), error = frame.at(0x600);
    const uint32_t sizes = frame.at(0x610), imageAt = frame.at(0x620);
    // the s registers as the game keeps them: callees save them where later stack reads can see them
    setReg64(ctx, 18, mask);
    setReg64(ctx, 19, name);
    setReg64(ctx, 17, sext(engine));
    setReg64(ctx, 20, sext(nameBuf));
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

    copyName(nameBuf, name);
    g.st8(maskBuf, 0);
    setReg64(ctx, 16, sext(maskBuf));
    if (mask != 0 && g.ld8(static_cast<uint32_t>(mask)) != 0)
        copyName(maskBuf, mask);
    call(rdram, ctx, runtime, 0x22B090u, {nameBuf, maskBuf, 0, 4});

    g.st32(sizes, 0);
    g.st32(sizes + 4u, 0);
    setReg(ctx, 8, sizes + 4u);
    setReg(ctx, 9, sizes + 8u);
    setReg(ctx, 10, sizes + 12u);
    const uint32_t image = call(rdram, ctx, runtime, 0x2299D8u, {nameBuf, maskBuf, 4, sizes});
    g.st32(imageAt, image);
    if (image == 0)
        return finish(0);
    const uint32_t raster =
        call(rdram, ctx, runtime, 0x2286C0u, {g.ld32(sizes), g.ld32(sizes + 4u), g.ld32(sizes + 8u), g.ld32(sizes + 12u)});
    setReg64(ctx, 17, sext(raster));
    if (raster == 0)
    {
        call(rdram, ctx, runtime, 0x226E58u, {g.ld32(imageAt)});
        return finish(0);
    }
    const uint32_t format = static_cast<uint32_t>(g.ld8(raster + 0x23u)) << 8;
    if ((format & 0x6000u) != 0) // PAL4 / PAL8: quantise with the palette on the stack
    {
        setReg(ctx, 8, (format & 0x4000u) ? 4u : 8u);
        call(rdram, ctx, runtime, 0x2297D0u, {palette, 0, imageAt, 1});
        g.st32(g.ld32(imageAt) + 0x18u, palette);
    }
    call(rdram, ctx, runtime, 0x227E98u, {g.ld32(imageAt)});
    if (call(rdram, ctx, runtime, 0x228198u, {raster, g.ld32(imageAt)}) == 0)
    {
        call(rdram, ctx, runtime, 0x228388u, {raster});
        call(rdram, ctx, runtime, 0x226E58u, {g.ld32(imageAt)});
        return finish(0);
    }
    call(rdram, ctx, runtime, 0x226E58u, {g.ld32(imageAt)});
    const uint32_t texture = call(rdram, ctx, runtime, 0x22AD40u, {raster});
    setReg64(ctx, 16, sext(texture));
    setReg64(ctx, 5, name); // a1 (a delay-slot copy), seen by the raster destroy too
    if (texture == 0)
    {
        call(rdram, ctx, runtime, 0x228388u, {raster});
        return finish(0);
    }
    invoke(0x22AE08u, {sext(texture), name});
    if (mask != 0)
        invoke(0x22AEA8u, {sext(texture), mask});
    else
        call(rdram, ctx, runtime, 0x22AEA8u, {texture, 0x6B3448u});
    finish(texture);
}
