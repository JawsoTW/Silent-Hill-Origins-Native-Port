// 0x236650 SwizzlePixels8_236650(raster): reorders an 8-bit raster's pixels in place into the GS 8-bit block order
// (+0x4 pixels, +0xC width in bytes, +0x10 height, +0x18 stride). Four rows at a time are copied into a stack buffer
// (rows 0x400 apart, whole quadwords: lq/sq ignore the low 4 address bits), then each 16-pixel column becomes 64
// shuffled bytes, written back as 32 bytes into row 0 and 32 bytes into row 2 of the group at twice the column offset.
// Rows past the height are read when the height is not a multiple of 4, as in the game.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x236650, SwizzlePixels8_236650, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x1070);
    std::memcpy(mem(rdram, frame.at(0x1060)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x1050)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x1040)), &ctx->r[18], 16);
    const uint32_t raster = arg(ctx, 0);
    const uint32_t buffer = frame.at(0), block = frame.at(0x1000);

    // lq/sq: a whole aligned quadword
    auto copyQuad = [&](uint32_t to, uint32_t from)
    {
        from &= ~0xFu;
        to &= ~0xFu;
        const uint64_t lo = g.ld64(from), hi = g.ld64(from + 8u);
        g.st64(to, lo);
        g.st64(to + 8u, hi);
    };
    auto rowAddress = [&](int32_t row)
    {
        return g.ld32(raster + 4u) + static_cast<uint32_t>(row) * g.ld32(raster + 0x18u);
    };

    int32_t height = static_cast<int32_t>(g.ld32(raster + 0x10u));
    if (height <= 0)
        return ret(ctx, static_cast<uint32_t>(height));
    for (int32_t row = 0; row < static_cast<int32_t>(g.ld32(raster + 0x10u)); row += 4)
    {
        const int32_t width = static_cast<int32_t>(g.ld32(raster + 0xCu));
        for (int32_t line = 0; line < 4; ++line)
            for (int32_t x = 0; width > 0 && x < width; x += 0x10)
                copyQuad(buffer + (static_cast<uint32_t>(line) << 10) + x, rowAddress(row + line) + x);

        for (int32_t column = 0; column < static_cast<int32_t>(g.ld32(raster + 0xCu)); column += 0x10)
        {
            for (uint32_t i = 0; i < 0x40u; ++i)
            {
                uint32_t index = ((i & 2u) << 2) | ((i & 4u) >> 2) | ((i & 8u) >> 2) | ((i & 0x10u) >> 2) | ((i & 0x20u) >> 1);
                if (row & 4)
                    index ^= ((i & 1u) << 5) | ((~i & 1u) << 2);
                else
                    index ^= ((i & 1u) << 5) | ((i & 1u) << 2);
                g.st8(block + i, g.ld8(buffer + column + (index & 0xFu) + ((index >> 4) << 10)));
            }
            const uint32_t to = static_cast<uint32_t>(column) * 2u;
            copyQuad(rowAddress(row) + to, block);
            copyQuad(rowAddress(row) + to + 0x10u, block + 0x10u);
            copyQuad(rowAddress(row + 2) + to, block + 0x20u);
            copyQuad(rowAddress(row + 2) + to + 0x10u, block + 0x30u);
        }
    }
    return ret(ctx, 0);
}
