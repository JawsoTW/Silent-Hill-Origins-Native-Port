// 0x2368B8 UnswizzleRows4Bit2368B8(image) (texture helper, the inverse of 0x236340): puts a 4-bit image that is in
// the GS memory order back into plain rows, in place, four rows at a time. image: +0x04 pixels, +0x0C row bytes (w),
// +0x10 rows (h), +0x18 stride. For each group of rows r..r+3, w / 2 bytes of each row are copied (lq / sq) into a
// 4 x 0x200-byte stack buffer. Then for each 32-byte column c, each of the 128 nibbles n of a 64-byte temp
// (sp + 0x800) is fetched from buffer row idx >> 5, byte (c + (idx & 0x1F)) >> 1 (low nibble when idx is even, high
// when odd), idx being n's bits shuffled as in 0x236340 (bit 0 <- 2, 1 <- 3, 2 <- 4, 3 <- 1, 4 <- 5, 5 <- 6) xor
// (n bit 0) << 6 xor (n bit 0, inverted for rows with bit 2 set) << 2. Even nibbles set their temp byte, odd ones
// add the high half. The temp's 32 + 32 bytes go back to rows r and r + 2 at c. Nothing stops a wide w from running
// past the buffer into the temp and the saved s0 / s1; those come back from the stack as they then are.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2368B8, UnswizzleRows4Bit2368B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x860);
    auto sq = [&](uint32_t a, const uint64_t q[2]) { st<uint64_t>(rdram, a & ~15u, q[0]); st<uint64_t>(rdram, (a & ~15u) + 8u, q[1]); };
    auto lq = [&](uint32_t a, uint64_t q[2]) { q[0] = ld<uint64_t>(rdram, a & ~15u); q[1] = ld<uint64_t>(rdram, (a & ~15u) + 8u); };
    std::memcpy(&rdram[frame.at(0x850)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x840)], &ctx->r[17], 16);

    const uint32_t image = reg(ctx, 4);
    const uint32_t sp = frame.at(0), temp = sp + 0x800u;
    auto width = [&]() { return static_cast<int32_t>(g.ld32(image + 0x0Cu)); };
    auto height = [&]() { return static_cast<int32_t>(g.ld32(image + 0x10u)); };
    auto rowAt = [&](int32_t row) { return g.ld32(image + 0x04u) + static_cast<uint32_t>(row) * g.ld32(image + 0x18u); };

    uint64_t v0 = static_cast<uint64_t>(static_cast<int64_t>(height()));
    if (height() > 0)
    {
        for (int32_t row = 0; row < height(); row += 4)
        {
            const int32_t half = width() >> 1;
            for (int32_t k = 0; k < 4; ++k) // rows row..row+3 into the buffer
                if (half > 0)
                {
                    const uint32_t src = rowAt(row + k);
                    for (int32_t col = 0; col < half; col += 0x10)
                    {
                        uint64_t q[2];
                        lq(src + static_cast<uint32_t>(col), q);
                        sq(sp + (static_cast<uint32_t>(k) << 9) + static_cast<uint32_t>(col), q);
                    }
                }
            if (width() <= 0)
                continue;
            const bool odd = (row & 4) != 0;
            for (int32_t col = 0; col < width(); col += 0x20)
            {
                for (uint32_t n = 0; n < 0x80; ++n)
                {
                    const uint32_t shuffled = ((n & 2u) << 2) | ((n & 0x20u) >> 1) | ((n & 4u) >> 2) | ((n & 8u) >> 2) |
                                              ((n & 0x10u) >> 2) | ((n & 0x40u) >> 1);
                    const uint32_t low = n & 1u;
                    const uint32_t idx = shuffled ^ ((low << 6) | ((odd ? low ^ 1u : low) << 2));
                    const uint32_t from = sp + (static_cast<uint32_t>(col + static_cast<int32_t>(idx & 0x1Fu) +
                                                                      static_cast<int32_t>((idx >> 5) << 10)) >> 1);
                    const uint32_t to = temp + (n >> 1);
                    const uint8_t b = g.ld8(from);
                    const uint8_t nibble = (idx & 1u) ? static_cast<uint8_t>(b >> 4) : static_cast<uint8_t>(b & 0xFu);
                    if ((n & 1u) == 0) // the step inside the group of 32 is even: n's own parity
                        g.st8(to, nibble);
                    else
                        g.st8(to, static_cast<uint8_t>(g.ld8(to) | (nibble << 4)));
                }
                uint64_t q[2];
                lq(temp, q);
                sq(rowAt(row) + static_cast<uint32_t>(col), q);
                lq(temp + 0x10u, q);
                sq(rowAt(row) + static_cast<uint32_t>(col) + 0x10u, q);
                lq(temp + 0x20u, q);
                sq(rowAt(row + 2) + static_cast<uint32_t>(col), q);
                lq(temp + 0x30u, q);
                sq(rowAt(row + 2) + static_cast<uint32_t>(col) + 0x10u, q);
            }
        }
        v0 = 0; // slt: row + 4 < h is false on the way out
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x850)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x840)], 16);
    setReg64(ctx, 2, v0);
    ctx->pc = reg(ctx, 31);
}
