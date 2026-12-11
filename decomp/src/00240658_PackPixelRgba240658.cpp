// 0x240658 PackPixelRgba(out, rgba, format): the reverse of 0x240750: packs RGBA bytes rgba[0..3] into the pixel
// word *out by the raster format (format & 0xF00): 0 and 0x100 = 1555 (top 5 bits of each channel, bit 15 from
// alpha bit 7); 0x500 = 8888 (alpha byte * 0x808081, top byte kept: the 0..0xFF alpha scaled to PS2 0..0x80);
// 0x600 = 888 with bit 31 set. Returns 1, or 0 for any other format.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x240658, PackPixelRgba240658, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), rgba = arg(ctx, 1);
    const uint32_t format = arg(ctx, 2) & 0xF00u;
    const uint32_t r = g.ld8(rgba), gr = g.ld8(rgba + 1u), b = g.ld8(rgba + 2u), a = g.ld8(rgba + 3u);
    if (format == 0x100 || format == 0) {
        const uint32_t word = ((b << 7) & 0x7C00u) | ((gr << 2) & 0x3E0u) | (r >> 3) | ((a << 8) & 0x8000u);
        g.st32(out, word);
        return ret(ctx, 1);
    }
    if (format == 0x500) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * 0x808081; // mult: lo/hi
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
        g.st32(out, (b << 16) | (gr << 8) | r | (static_cast<uint32_t>(product) & 0xFF000000u));
        return ret(ctx, 1);
    }
    if (format == 0x600) {
        g.st32(out, r | (gr << 8) | 0x80000000u | (b << 16));
        return ret(ctx, 1);
    }
    return ret(ctx, 0);
}
