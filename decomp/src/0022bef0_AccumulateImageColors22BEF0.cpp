// 0x22BEF0 AccumulateImageColors22BEF0(tree, image, f12 weight): adds every pixel of an image (+4 width, +8 height,
// +0xC depth, +0x10 stride, +0x14 pixels, +0x18 palette) to the colour tree used for palette building: for 4- and
// 8-bit images the byte picks a palette colour, for 32-bit ones the pixel is the colour; each colour goes through
// 0x22BD80, finds its node with 0x22BE00(tree, [tree+0x4000], that, [gp-0x7C08]) and is added there with
// 0x22B6E0(node, colour, weight). Other depths do nothing. (v0 is left as the game leaves it.)
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x22BEF0, AccumulateImageColors22BEF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tree = arg(ctx, 0), image = arg(ctx, 1), gp = reg(ctx, 28);
    const float weight = ctx->f[12];
    Frame frame(ctx, 0xC0);
    const int saved[] = {21, 23, 16, 17, 18, 19, 20, 22, 30};
    const uint32_t at[] = {0x50, 0x30, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x40, 0x20};
    for (int i = 0; i < 9; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    g.stf(frame.at(0xB0), ctx->f[20]);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const float savedF20 = ctx->f[20];
    ctx->f[20] = weight;
    g.st32(frame.at(0), g.ld32(image + 0x10u));
    const uint32_t depth = g.ld32(image + 0xCu), palette = g.ld32(image + 0x18u);
    uint32_t row = g.ld32(image + 0x14u), rows = g.ld32(image + 8u);
    auto addColour = [&](uint32_t colour)
    {
        const uint32_t key = call(rdram, ctx, runtime, 0x22BD80u, {colour});
        const uint32_t node = call(rdram, ctx, runtime, 0x22BE00u, {tree, g.ld32(tree + 0x4000u), key, g.ld32(gp - 0x7C08u)});
        ctx->f[12] = ctx->f[20];
        call(rdram, ctx, runtime, 0x22B6E0u, {node, colour});
    };
    uint32_t v0;
    if (depth == 4 || depth == 8 || depth == 32)
    {
        for (; rows != 0; --rows)
        {
            const uint32_t next = row + g.ld32(frame.at(0));
            uint32_t pixel = row;
            for (uint32_t columns = g.ld32(image + 4u); columns != 0; --columns)
            {
                if (depth == 32)
                {
                    addColour(pixel);
                    pixel += 4u;
                }
                else
                    addColour(palette + (static_cast<uint32_t>(g.ld8(pixel++)) << 2));
            }
            row = next;
        }
        v0 = 0;
    }
    else
        v0 = static_cast<int32_t>(depth) < 9 ? 4u : 0x20u; // the constant of the last depth test
    ctx->f[20] = savedF20;
    return ret(ctx, v0);
}
