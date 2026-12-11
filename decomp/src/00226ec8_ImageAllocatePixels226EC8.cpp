// 0x226EC8 ImageAllocatePixels226EC8(image) (RwImageAllocatePixels): works out the stride (bytes per pixel row from
// the depth +0xC and width +4, rounded up to 4) into +0x10, mallocs stride * height (+8) bytes plus a palette for
// 4- and 8-bit images (4 << depth bytes) with hint 0x30018, and points +0x14 at the pixels and +0x18 at the palette
// after them (NULL without one). Sets flag bit 0 (owns its pixels) and gives the image. Out of memory reports error
// 0x80000013 with the byte count and gives NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

namespace
{
int32_t multLo(R5900Context* ctx, int32_t a, int32_t b) // mult: rd, lo and hi
{
    const int64_t product = static_cast<int64_t>(a) * b;
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    return static_cast<int32_t>(product);
}
} // namespace

PS2X_DECOMP(0x226EC8, ImageAllocatePixels226EC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (the error report gets a pointer into it)
    for (int i = 0; i < 4; ++i) // s3 at +0x20 up to s0 at +0x50, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x20u + 0x10u * i)), &ctx->r[19 - i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t image = arg(ctx, 0);
    const uint32_t depth = g.ld32(image + 0xCu);
    const bool paletted = depth == 4 || depth == 8;
    const uint32_t paletteBytes = paletted ? static_cast<uint32_t>(4ull << (depth & 63u)) : 0u;
    const int32_t rowBytes = multLo(ctx, static_cast<int32_t>(g.ld32(image + 0xCu) + 7u) >> 3, static_cast<int32_t>(g.ld32(image + 4u)));
    const uint32_t stride = static_cast<uint32_t>(rowBytes + 3) & ~3u;
    const uint32_t pixelBytes = static_cast<uint32_t>(multLo(ctx, static_cast<int32_t>(stride), static_cast<int32_t>(g.ld32(image + 8u))));
    g.st32(image + 0x10u, stride);
    const uint32_t bytes = pixelBytes + paletteBytes;
    const uint32_t pixels = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {bytes, 0x30018u, 0xFFFFFFFCu, 0x730000u});
    g.st32(image + 0x14u, pixels);
    if (pixels == 0)
    {
        const uint32_t error = frame.at(0);
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, bytes}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    g.st32(image + 0x18u, paletted ? pixels + pixelBytes : 0u);
    g.st32(image, g.ld32(image) | 1u);
    return ret(ctx, image);
}
