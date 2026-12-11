// 0x227030 ImageMakeMask(image) (RenderWare RwImageMakeMask): sets each colour's alpha to its brightest channel
// (max of R, G, B): for 4- and 8-bit images over the 1 << depth palette entries (+0x18), for 32-bit images over
// every pixel (+0x14, rows of stride +0x10). Other depths are left alone. Returns image.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x227030, ImageMakeMask227030, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t image = arg(ctx, 0);
    const auto mask = [&](uint32_t c) {
        uint32_t m = g.ld8(c);
        m = m < g.ld8(c + 1u) ? g.ld8(c + 1u) : m;
        m = m < g.ld8(c + 2u) ? g.ld8(c + 2u) : m;
        g.st8(c + 3u, static_cast<uint8_t>(m));
    };
    const uint32_t depth = g.ld32(image + 0xCu);
    if (depth == 8 || depth == 4) {
        const int32_t entries = static_cast<int32_t>(1u << (depth & 31u));
        uint32_t c = g.ld32(image + 0x18u);
        for (int32_t n = entries; n > 0; --n, c += 4u)
            mask(c);
        return ret(ctx, image);
    }
    if (depth == 0x20) {
        uint32_t row = g.ld32(image + 0x14u);
        for (int32_t y = 0; y < static_cast<int32_t>(g.ld32(image + 8u)); ++y) {
            uint32_t c = row;
            for (int32_t x = 0; x < static_cast<int32_t>(g.ld32(image + 4u)); ++x, c += 4u)
                mask(c);
            row += g.ld32(image + 0x10u);
        }
    }
    return ret(ctx, image);
}
