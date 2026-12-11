// 0x28ED88 MaterialFromStreamData(material, data, stream): copies the 0x60 bytes at data + 4 into the material, sets
// its colour bytes +0x60..+0x63 from the first four floats (truncated), copies +0x64 (flags) and the float at
// data + 0x68 to +0x70. When data + 0x6C says there is a texture, finds chunk 6 (0x249C28; 0 returned when missing)
// and reads it (0x2233D0); a texture whose raster is not a power of two in both sizes gets clamp addressing
// (+0x50 bits 8-15 = 0x33). The texture (or 0) goes to +0x68 and flag bit 1 is set. Returns the material.
// PS2RECOMP-QUIRK: cvt.w.s through f1-f3 (left as in the game) and the float through f0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x28ED88, MaterialFromStreamData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t material = arg(ctx, 0), data = arg(ctx, 1), stream = arg(ctx, 2);
    auto asFloat = [](int32_t v) { return std::bit_cast<float>(v); };

    for (uint32_t b = 0; b < 0x60u; ++b) // unaligned 8-byte copies (ldl / ldr, sdl / sdr)
        g.st8(material + b, g.ld8(data + 4u + b));
    const int32_t red = cvtws(fbits(g.ld32(material + 0u)));
    const int32_t green = cvtws(fbits(g.ld32(material + 4u)));
    const int32_t blue = cvtws(fbits(g.ld32(material + 8u)));
    const int32_t alpha = cvtws(fbits(g.ld32(material + 0xCu)));
    ctx->f[3] = asFloat(green);
    ctx->f[2] = asFloat(blue);
    ctx->f[1] = asFloat(alpha);
    g.st8(material + 0x60u, static_cast<uint8_t>(red));
    g.st8(material + 0x61u, static_cast<uint8_t>(green));
    g.st8(material + 0x62u, static_cast<uint8_t>(blue));
    g.st8(material + 0x63u, static_cast<uint8_t>(alpha));
    g.st32(material + 0x64u, g.ld32(data + 0x64u));
    ctx->f[0] = fbits(g.ld32(data + 0x68u));
    g.st32(material + 0x70u, g.ld32(data + 0x68u));
    if (g.ld32(data + 0x6Cu) == 0)
        return ret(ctx, material);

    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 6, 0, 0}) == 0)
        return ret(ctx, 0);
    const uint32_t texture = call(rdram, ctx, runtime, 0x2233D0u, {stream});
    if (texture != 0)
    {
        if (const uint32_t raster = g.ld32(texture); raster != 0)
        {
            const uint32_t width = g.ld32(raster + 0x10u), height = g.ld32(raster + 0xCu);
            const bool powersOfTwo = (width & (width - 1u)) == 0 && (height & (height - 1u)) == 0;
            if (!powersOfTwo)
                g.st32(texture + 0x50u, (g.ld32(texture + 0x50u) & 0xFFFF00FFu) | 0x3300u);
        }
    }
    g.st32(material + 0x68u, texture);
    g.st32(material + 0x64u, g.ld32(material + 0x64u) | 2u);
    return ret(ctx, material);
}
