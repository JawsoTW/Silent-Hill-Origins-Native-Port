// 0x206A58 DecodeJpegToRaster(data): decodes a JPEG (libjpeg, the decompress struct on the stack) into a new 32-bit
// raster and returns it. Error manager 0x20D9F8 (at +0x1D0), create 0x2072A0 (version 62, size 0x1D0), +0x254/+0x258 =
// 1000/1007, the memory source 0x212290(cinfo, data), read header 0x207408(cinfo, 1), start 0x2076F8. A row-pointer
// array (new[] tagged 0x202490(height * 4, 2)) points into the raster's pixels (0x226DB0(width, height, 32), locked
// by 0x226EC8: pixels +0x14, stride +0x10); scanlines are read (0x207858) until output_scanline (+0x8C) reaches
// output_height (+0x74), then every pixel's alpha byte is set to 0xFF. Then delete[] 0x2022E0, finish 0x2074D0 and
// destroy 0x2073E8. Calls leave a1/a2 as the game's loops leave them.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x206A58, DecodeJpegToRaster, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x290);
    const uint32_t data = arg(ctx, 0);
    const uint32_t cinfo = frame.at(0), errorMgr = frame.at(0x1D0);
    auto width = [&] { return static_cast<int32_t>(g.ld32(cinfo + 0x1Cu)); };
    auto height = [&] { return static_cast<int32_t>(g.ld32(cinfo + 0x20u)); };

    g.st32(cinfo, call(rdram, ctx, runtime, 0x20D9F8u, {errorMgr})); // cinfo.err = jpeg_std_error(&err)
    call(rdram, ctx, runtime, 0x2072A0u, {cinfo, 0x3Eu, 0x1D0u});   // jpeg_CreateDecompress
    g.st32(cinfo + 0x258u, 0x3EFu);
    g.st32(cinfo + 0x254u, 0x3E8u);
    call(rdram, ctx, runtime, 0x212290u, {cinfo, data});
    call(rdram, ctx, runtime, 0x207408u, {cinfo, 1u}); // jpeg_read_header
    call(rdram, ctx, runtime, 0x2076F8u, {cinfo});     // jpeg_start_decompress
    const uint32_t rows = call(rdram, ctx, runtime, 0x202490u, {g.ld32(cinfo + 0x20u) << 2, 2u});
    const uint32_t raster = call(rdram, ctx, runtime, 0x226DB0u, {g.ld32(cinfo + 0x1Cu), g.ld32(cinfo + 0x20u), 0x20u});
    call(rdram, ctx, runtime, 0x226EC8u, {raster});

    const uint32_t stride = g.ld32(raster + 0x10u);
    uint32_t line = g.ld32(raster + 0x14u);
    if (height() > 0)
        for (uint32_t n = g.ld32(cinfo + 0x20u), at = rows; n != 0; --n, at += 4, line += stride)
            g.st32(at, line);

    uint32_t a2 = 0x20u;
    uint32_t scanline;
    while ((scanline = g.ld32(cinfo + 0x8Cu)) < g.ld32(cinfo + 0x74u))
    {
        a2 = g.ld32(cinfo + 0x20u);
        call(rdram, ctx, runtime, 0x207858u, {cinfo, rows + (scanline << 2), a2}); // jpeg_read_scanlines
    }
    uint32_t a1 = scanline << 2;

    for (int32_t y = 0; y < height(); ++y)
    {
        a2 = static_cast<uint32_t>(y + 1);
        a1 = g.ld32(rows + static_cast<uint32_t>(y) * 4u);
        for (int32_t x = 0; x < width(); ++x, a1 += 4)
            g.st8(a1 + 3u, 0xFFu); // opaque
    }
    call(rdram, ctx, runtime, 0x2022E0u, {rows, a1, a2}); // delete[]
    call(rdram, ctx, runtime, 0x2074D0u, {cinfo, a1, a2}); // jpeg_finish_decompress
    call(rdram, ctx, runtime, 0x2073E8u, {cinfo, a1, a2}); // jpeg_destroy_decompress
    ret(ctx, raster);
}
