// 0x240750 UnpackPixelRgba(out, in, format): converts one pixel word *in to RGBA bytes out[0..3] by the raster
// format (format & 0xF00): 0 and 0x100 = 1555 (5-bit channels scaled by 8, alpha 0xFF when bit 15 is set);
// 0x500 = 8888 (alpha = (word & 0xFF000000) / 0x808080, the PS2 0..0x80 alpha scaled up); 0x600 = 888 (alpha
// 0xFF). Returns 1, or 0 for any other format.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x240750, UnpackPixelRgba240750, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0);
    const uint32_t format = arg(ctx, 2) & 0xF00u;
    const uint32_t pixel = g.ld32(arg(ctx, 1));
    if (format == 0x100 || format == 0) {
        g.st8(out + 2u, (pixel >> 7) & 0xF8u);
        g.st8(out + 1u, (pixel >> 2) & 0xF8u);
        g.st8(out, static_cast<uint8_t>(pixel << 3));
        g.st8(out + 3u, (pixel & 0x8000u) ? 0xFF : 0);
        return ret(ctx, 1);
    }
    if (format == 0x500) {
        const uint32_t alpha = pixel & 0xFF000000u;
        const uint32_t q = alpha / 0x808080u, r = alpha % 0x808080u; // divu: lo/hi
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(q)));
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(r)));
        g.st8(out + 2u, static_cast<uint8_t>(pixel >> 16));
        g.st8(out + 1u, static_cast<uint8_t>(pixel >> 8));
        g.st8(out, static_cast<uint8_t>(pixel));
        g.st8(out + 3u, static_cast<uint8_t>(q));
        return ret(ctx, 1);
    }
    if (format == 0x600) {
        g.st8(out + 1u, static_cast<uint8_t>(pixel >> 8));
        g.st8(out + 3u, 0xFF);
        g.st8(out + 2u, static_cast<uint8_t>(pixel >> 16));
        g.st8(out, static_cast<uint8_t>(pixel));
        return ret(ctx, 1);
    }
    return ret(ctx, 0);
}
