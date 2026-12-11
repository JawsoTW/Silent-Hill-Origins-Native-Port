// 0x2299D8 ImageReadMaskedSized2299D8(name, mask, format, width, height, a, b) (RenderWare: reads an image and
// its mask, then brings it to the size and depth a raster needs). RwEngine's string calls are at 0x730FC8: +0xD0
// strncpy, +0xF4 strlen, +0xD4 strcat.
//   - name and (when there is one, not empty) mask are copied to 0x100-byte buffers. A string of 0x100 or more
//     sets error 0x8000001E (0x24A120 / 0x24A068, with the string, 0x100, 0xFF and its last byte) and is cut at
//     0xFF. Each gets the default extension, 0x2278C8, appended when there is one.
//   - 0x227AA0(name, mask) reads the image; none returns 0.
//   - With *width or *height 0, 0x228200(image, format, width, height, a, b) picks the size; a failure frees the
//     image, sets error 0x80000009 and returns 0.
//   - An image already *width x *height is returned as it is. Otherwise a non-32-bit image is first copied into
//     a new 32-bit one (0x226DB0 / 0x226EC8 / 0x227DF8), then resampled into a new *width x *height 32-bit image
//     (0x228F60); the old ones are freed (0x226E58). A 4- or 8-bit original is quantised back to that depth
//     (0x2296D8(&image, depth)). Any failed create or pixel alloc frees what is held and returns 0.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2299D8, ImageReadMaskedSized2299D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x2B0);
    static const uint32_t kSave[8] = {0x2A0, 0x290, 0x280, 0x270, 0x260, 0x250, 0x240, 0x230}; // s0-s7
    for (int i = 0; i < 8; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x220), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 8; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x220)));
        setReg(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    // a call with its arguments as whole 64-bit registers (the game copies them with daddu)
    auto invoke = [&](uint32_t fn, std::initializer_list<uint64_t> args)
    {
        int r = 4;
        for (uint64_t a : args)
            setReg64(ctx, r++, a);
        return call(rdram, ctx, runtime, fn);
    };
    const uint32_t engine = 0x730FC8u;
    const uint64_t name = reg64(ctx, 4), mask = reg64(ctx, 5), format = reg64(ctx, 6);
    const uint64_t widthAt = reg64(ctx, 7), heightAt = reg64(ctx, 8), extraA = reg64(ctx, 9), extraB = reg64(ctx, 10);
    const uint32_t width = static_cast<uint32_t>(widthAt), height = static_cast<uint32_t>(heightAt);
    // the s registers hold what the game keeps in them, since callees save them where later stack reads see them
    setReg64(ctx, 16, name);
    setReg64(ctx, 17, mask);
    setReg64(ctx, 19, widthAt);
    setReg64(ctx, 20, heightAt);
    setReg64(ctx, 21, extraA);
    setReg64(ctx, 22, extraB);
    setReg64(ctx, 23, format);
    setReg64(ctx, 18, sext(engine));
    const uint32_t nameBuf = frame.at(0), maskBuf = frame.at(0x100), error = frame.at(0x200), imageAt = frame.at(0x210);
    auto setError = [&](uint32_t code)
    {
        g.st32(error, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {code}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
    };
    auto copyName = [&](uint32_t buf, uint64_t from) // strncpy, a too-long name is an error, then the extension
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
        return invoke(0x2278C8u, {from});
    };
    auto destroy = [&](uint32_t image) { call(rdram, ctx, runtime, 0x226E58u, {image}); };

    if (const uint32_t ext = copyName(nameBuf, name); ext != 0)
        call(rdram, ctx, runtime, g.ld32(engine + 0xD4u), {nameBuf, ext});
    g.st8(maskBuf, 0);
    setReg64(ctx, 16, sext(maskBuf));
    if (mask != 0 && g.ld8(static_cast<uint32_t>(mask)) != 0)
        if (const uint32_t ext = copyName(maskBuf, mask); ext != 0)
            call(rdram, ctx, runtime, g.ld32(engine + 0xD4u), {maskBuf, ext});

    uint32_t image = call(rdram, ctx, runtime, 0x227AA0u, {nameBuf, maskBuf});
    g.st32(imageAt, image);
    if (image == 0)
        return finish(0);
    if (g.ld32(width) != 0)
        setReg64(ctx, 16, sext(image));
    if (g.ld32(width) == 0 || g.ld32(height) == 0)
    {
        setReg64(ctx, 8, extraA);
        setReg64(ctx, 9, extraB);
        const uint32_t sized = invoke(0x228200u, {sext(image), format, widthAt, heightAt});
        setReg64(ctx, 16, sext(g.ld32(imageAt)));
        if (sized == 0)
        {
            destroy(g.ld32(imageAt));
            setError(0x80000009u);
            return finish(0);
        }
    }
    image = g.ld32(imageAt);
    setReg64(ctx, 16, sext(image));
    if (g.ld32(image + 4u) == g.ld32(width) && g.ld32(image + 8u) == g.ld32(height))
        return finish(g.ld32(imageAt));

    const uint32_t depth = g.ld32(image + 0xCu);
    setReg64(ctx, 17, sext(depth));
    if (depth != 0x20u) // to 32 bits first, at the same size
    {
        const uint32_t wide = call(rdram, ctx, runtime, 0x226DB0u, {g.ld32(image + 4u), g.ld32(image + 8u), 0x20});
        g.st32(imageAt, wide);
        if (wide == 0)
        {
            destroy(image);
            return finish(0);
        }
        if (call(rdram, ctx, runtime, 0x226EC8u, {wide}) == 0)
        {
            destroy(g.ld32(imageAt));
            destroy(image);
            return finish(0);
        }
        call(rdram, ctx, runtime, 0x227DF8u, {wide, image});
        destroy(image);
    }
    const uint32_t sized = call(rdram, ctx, runtime, 0x226DB0u, {g.ld32(width), g.ld32(height), 0x20});
    setReg64(ctx, 16, sext(sized));
    if (sized == 0)
    {
        destroy(g.ld32(imageAt));
        return finish(0);
    }
    const uint32_t allocated = call(rdram, ctx, runtime, 0x226EC8u, {sized});
    setReg(ctx, 5, g.ld32(imageAt)); // a1 (a delay-slot load), seen by the destroy below
    if (allocated == 0)
    {
        destroy(sized);
        destroy(g.ld32(imageAt));
        return finish(0);
    }
    call(rdram, ctx, runtime, 0x228F60u, {sized, g.ld32(imageAt)});
    destroy(g.ld32(imageAt));
    g.st32(imageAt, sized);
    if (depth == 4u || depth == 8u)
        call(rdram, ctx, runtime, 0x2296D8u, {imageAt, depth});
    finish(g.ld32(imageAt));
}
