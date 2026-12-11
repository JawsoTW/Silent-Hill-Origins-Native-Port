// 0x237820 StreamWriteRaster237820(stream, raster): writes a raster as chunk 1 (version 0x37002, 0x249BD0): a
// 0x40-byte header (width, height, depth +0xC ... +0x14, format bytes +0x20 / +0x23, a palette flag, then the
// extension's words +8 ... +0x30, the byte +0x16 and the half +0x14), then a second chunk 1 of palette + pixel
// bytes (extension +0x28 + +0x2C) with the data (0x24D6A8). The palette flag is 1 for an 8-bit raster whose
// extension type (+0x36) is 2 and 2 when that type has bit 0; with flag 2 the palette ([raster+0x24]+4, +0x28
// bytes) goes first and, for a raster with bit 6 of +0x21 whose palette pixels are elsewhere, the pixel block
// (+0x2C - 0x50 bytes) is first copied in place by quadwords; then the pixels from raster+8 - 0x50. Flags 0 / 1
// write raster+4 directly. Returns the raster, or 0 when it is locked (+0x22 & 0x1E), a write fails or the flag
// is above 2.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x237820, StreamWriteRaster237820, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[22], 16);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), raster = arg(ctx, 1);

    if (g.ld8(raster + 0x22u) & 0x1Eu)
        return ret(ctx, 0);
    const uint32_t ext = raster + g.ld32(0x6B416Cu);
    const uint32_t dataSize = g.ld32(ext + 0x28u) + g.ld32(ext + 0x2Cu);
    const uint32_t header = frame.at(0);
    g.st32(header, g.ld32(raster + 0xCu));
    g.st32(header + 4u, g.ld32(raster + 0x10u));
    g.st16(header + 0xCu, static_cast<uint16_t>(g.ld8(raster + 0x20u) | (g.ld8(raster + 0x23u) << 8)));
    g.st32(header + 8u, g.ld32(raster + 0x14u));
    g.st16(header + 0xEu, 0);
    if (g.ld8(ext + 0x36u) == 2 && g.ld32(raster + 0x14u) == 8)
        g.st16(header + 0xEu, 1);
    if (g.ld8(ext + 0x36u) & 1u)
        g.st16(header + 0xEu, 2);
    static const uint32_t kWords[] = {0x8u, 0xCu, 0x10u};
    for (uint32_t i = 0; i < 3; ++i)
        g.st32(header + 0x10u + 4u * i, g.ld32(ext + kWords[i]));
    g.st32(header + 0x1Cu, g.ld8(ext + 0x16u));
    for (uint32_t o = 0x18u; o <= 0x30u; o += 4u)
        g.st32(header + o + 8u, g.ld32(ext + o));
    g.st32(header + 0x3Cu, g.ld16(ext + 0x14u));

    setReg64(ctx, 8, 0x65u);
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 1u, 0x40u, 0x37002u}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, header, 0x40u}) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 8, 0x65u);
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 1u, dataSize, 0x37002u}) == 0)
        return ret(ctx, 0);

    const uint32_t flag = g.ld16(header + 0xEu);
    if (flag < 2)
        return ret(ctx, call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(raster + 4u), dataSize}) ? raster : 0);
    if (flag != 2)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(g.ld32(raster + 0x24u) + 4u), g.ld32(ext + 0x28u)}) == 0)
        return ret(ctx, 0);
    if (g.ld8(raster + 0x21u) & 0x40u)
    {
        const uint32_t palette = g.ld32(raster + 0x24u);
        uint32_t from = g.ld32(raster + 8u);
        uint32_t to = g.ld32(palette + (g.ld32(palette) << 6) + 4u);
        if (to != from)
        {
            // copies (+0x2C - 0x50) bytes by quadwords
            for (uint32_t left = g.ld32(ext + 0x2Cu) - 0x50u; left != 0; left -= 0x10u, from += 0x10u, to += 0x10u)
            {
                uint8_t q[16];
                std::memcpy(q, mem(rdram, from & ~15u), 16);
                std::memcpy(mem(rdram, to & ~15u), q, 16);
            }
        }
    }
    const uint32_t pixels = g.ld32(ext + 0x2Cu);
    if (pixels == 0)
        return ret(ctx, raster);
    return ret(ctx, call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(raster + 8u) - 0x50u, pixels}) ? raster : 0);
}
