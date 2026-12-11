// 0x24F7B0 ImageAlphaKind24F7B0(image): how an image uses alpha, from every pixel (the palette entry's alpha for 4-
// and 8-bit images, the pixel's own for 32-bit ones): 3 at the first in-between alpha (0x10..0xEF for paletted,
// 0x10..0xFE for 32-bit), else 2 when some are nearly clear (below 0x10), else 1. Other depths give 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24F7B0, ImageAlphaKind24F7B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t image = arg(ctx, 0), depth = g.ld32(image + 0xCu);
    const int32_t width = static_cast<int32_t>(g.ld32(image + 4u)), height = static_cast<int32_t>(g.ld32(image + 8u));
    const uint32_t stride = g.ld32(image + 0x10u);
    bool clear = false;
    if (depth == 4 || depth == 8)
    {
        const uint32_t palette = g.ld32(image + 0x18u);
        uint32_t row = g.ld32(image + 0x14u);
        for (int32_t y = 0; y < height; ++y, row += stride)
            for (int32_t x = 0; x < width; ++x)
            {
                const uint32_t alpha = g.ld8((static_cast<uint32_t>(g.ld8(row + static_cast<uint32_t>(x))) << 2) + palette + 3u);
                if (alpha >= 0xF0u)
                    continue;
                if (alpha >= 0x10u)
                    return ret(ctx, 3);
                clear = true;
            }
    }
    else if (depth == 32)
    {
        uint32_t row = g.ld32(image + 0x14u);
        for (int32_t y = 0; y < height; ++y, row += stride)
            for (int32_t x = 0; x < width; ++x)
            {
                const uint32_t alpha = g.ld8(row + 4u * static_cast<uint32_t>(x) + 3u);
                if (alpha == 0xFFu)
                    continue;
                if (alpha >= 0x10u)
                    return ret(ctx, 3);
                clear = true;
            }
    }
    return ret(ctx, clear ? 2u : 1u);
}
