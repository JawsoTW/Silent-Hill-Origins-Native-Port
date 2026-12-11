// 0x2360F8 SwizzleRows8Bit2360F8(image) (texture upload helper, the 8-bit sibling of 0x236340): reorders an 8-bit image
// in place, four rows at a time, for the GS memory layout. image: +0x04 pixels, +0x0C row bytes (w), +0x10 rows (h),
// +0x18 stride. For each group of rows r..r+3 and each 16-byte column c: the 32 bytes at 2c of row r and of row r + 2
// (lq, so 16-byte aligned) go to a 64-byte temp (sp + 0x1000); then each byte n of the temp goes to row idx >> 4,
// byte c + (idx & 0xF) of a 4 x 0x400-byte stack buffer, where idx is n's bits shuffled (bit 0 <- 2, 1 <- 3, 2 <- 4,
// 3 <- 1, 4 <- 5) xor (n bit 0) << 5 xor (n bit 0, inverted for rows with bit 2 set) << 2. Last, w bytes of each
// buffer row are copied back to rows r..r+3 (sq). Nothing stops a w over 0x400 from running past the buffer.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2360F8, SwizzleRows8Bit2360F8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x1080);
    auto sq = [&](uint32_t a, const uint64_t q[2]) { st<uint64_t>(rdram, a & ~15u, q[0]); st<uint64_t>(rdram, (a & ~15u) + 8u, q[1]); };
    auto lq = [&](uint32_t a, uint64_t q[2]) { q[0] = ld<uint64_t>(rdram, a & ~15u); q[1] = ld<uint64_t>(rdram, (a & ~15u) + 8u); };
    auto saveQ = [&](uint32_t at, int r) { std::memcpy(&rdram[frame.at(at)], &ctx->r[r], 16); };
    auto loadQ = [&](uint32_t at, int r) { std::memcpy(&ctx->r[r], &rdram[frame.at(at)], 16); };
    saveQ(0x1070, 16);
    saveQ(0x1060, 17);
    saveQ(0x1050, 18);
    saveQ(0x1040, 19);

    const uint32_t image = reg(ctx, 4);
    const uint32_t sp = frame.at(0);
    const uint32_t temp = sp + 0x1000u;
    auto width = [&]() { return static_cast<int32_t>(g.ld32(image + 0x0Cu)); };
    auto height = [&]() { return static_cast<int32_t>(g.ld32(image + 0x10u)); };
    auto rowAt = [&](int32_t row) // base + row * stride (mult keeps the low 32 bits)
    {
        return g.ld32(image + 0x04u) + static_cast<uint32_t>(row) * g.ld32(image + 0x18u);
    };

    int32_t h = height();
    uint64_t v0 = static_cast<uint64_t>(static_cast<int64_t>(h));
    for (int32_t row = 0; row < h; row += 4)
    {
        const int32_t w = width();
        if (w > 0)
        {
            const bool odd = (row & 4) != 0;
            const uint32_t row0 = rowAt(row), row2 = rowAt(row + 2);
            for (int32_t col = 0; col < w; col += 0x10)
            {
                const uint32_t src0 = row0 + static_cast<uint32_t>(col) * 2u;
                const uint32_t src2 = row2 + static_cast<uint32_t>(col) * 2u;
                uint64_t q[2];
                lq(src0, q);
                sq(temp, q);
                lq(src0 + 0x10u, q);
                sq(temp + 0x10u, q);
                lq(src2, q);
                sq(temp + 0x20u, q);
                lq(src2 + 0x10u, q);
                sq(temp + 0x30u, q);
                for (uint32_t n = 0; n < 0x40; ++n)
                {
                    const uint32_t shuffled = ((n & 2u) << 2) | ((n & 4u) >> 2) | ((n & 8u) >> 2) | ((n & 0x10u) >> 2) |
                                              ((n & 0x20u) >> 1);
                    const uint32_t low = n & 1u;
                    // the "inverted" bit comes from ~n, which at n's bit 0 is the same as low ^ 1
                    const uint32_t idx = shuffled ^ ((low << 5) | ((odd ? low ^ 1u : low) << 2));
                    const uint32_t at = sp + static_cast<uint32_t>(col) + (idx & 0xFu) + ((idx >> 4) << 10);
                    g.st8(at, g.ld8(temp + n));
                }
            }
        }
        for (int32_t k = 0; k < 4; ++k) // the buffer back to rows row..row+3
            for (int32_t col = 0; col < width(); col += 0x10)
            {
                uint64_t q[2];
                lq(sp + (static_cast<uint32_t>(k) << 10) + static_cast<uint32_t>(col), q);
                sq(rowAt(row + k) + static_cast<uint32_t>(col), q);
            }
        h = height();
        v0 = 0; // slt: row + 4 < h is false on the way out
    }
    loadQ(0x1070, 16);
    loadQ(0x1060, 17);
    loadQ(0x1050, 18);
    loadQ(0x1040, 19);
    setReg64(ctx, 2, v0);
    ctx->pc = reg(ctx, 31);
}
