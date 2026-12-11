// 0x236340 SwizzleRows4Bit236340(image) (texture upload helper): reorders a 4-bit image in place, four rows at a time,
// for the GS memory layout. image: +0x04 pixels, +0x0C row bytes (w), +0x10 rows (h), +0x18 stride. For each group of
// rows r..r+3 and each 32-byte column c: the 32 bytes of row r and the 32 of row r + 2 at c (lq, so 16-byte aligned)
// go to a 64-byte temp (sp + 0x800); the 4 x 16 bytes at c / 2 in a 4 x 0x200-byte stack buffer are cleared; then
// each of the 128 nibbles n of the temp goes to buffer row idx >> 5, byte (c + (idx & 0x1F)) >> 1, low nibble when idx
// is even, high when odd, where idx is n's bits shuffled (bit 0 <- 2, 1 <- 3, 2 <- 4, 3 <- 1, 4 <- 5, 5 <- 6) xor
// (n bit 0) << 6 xor (n bit 0, inverted for rows with bit 2 set) << 2. The nibble taken is the low one of temp byte
// n / 2 for even nibble steps, the high one for odd. Last, w / 2 bytes of each buffer row are copied back to rows r..r+3
// (sq). Nothing stops a wide w from running past the buffer into the temp and the saved registers; that is copied too.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x236340, SwizzleRows4Bit236340, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x880);
    auto sq = [&](uint32_t a, const uint64_t q[2]) { st<uint64_t>(rdram, a & ~15u, q[0]); st<uint64_t>(rdram, (a & ~15u) + 8u, q[1]); };
    auto lq = [&](uint32_t a, uint64_t q[2]) { q[0] = ld<uint64_t>(rdram, a & ~15u); q[1] = ld<uint64_t>(rdram, (a & ~15u) + 8u); };
    auto saveQ = [&](uint32_t at, int r) { std::memcpy(&rdram[frame.at(at)], &ctx->r[r], 16); };
    auto loadQ = [&](uint32_t at, int r) { std::memcpy(&ctx->r[r], &rdram[frame.at(at)], 16); };
    saveQ(0x870, 16);
    saveQ(0x860, 17);
    saveQ(0x850, 18);
    saveQ(0x840, 19);

    const uint32_t image = reg(ctx, 4);
    const uint32_t sp = frame.at(0);
    const uint32_t temp = sp + 0x800u;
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
        if (width() > 0)
        {
            const uint32_t row0 = rowAt(row), row2 = rowAt(row + 2);
            const bool odd = (row & 4) != 0;
            for (int32_t col = 0; col < width(); col += 0x20)
            {
                uint64_t q[2];
                lq(row0 + static_cast<uint32_t>(col), q);
                sq(temp, q);
                lq(row0 + static_cast<uint32_t>(col) + 0x10u, q);
                sq(temp + 0x10u, q);
                lq(row2 + static_cast<uint32_t>(col), q);
                sq(temp + 0x20u, q);
                lq(row2 + static_cast<uint32_t>(col) + 0x10u, q);
                sq(temp + 0x30u, q);
                const uint32_t clear = sp + static_cast<uint32_t>(col >> 1);
                for (uint32_t o : {0x608u, 0x000u, 0x008u, 0x200u, 0x208u, 0x400u, 0x408u, 0x600u})
                    st<uint64_t>(rdram, clear + o, 0);
                for (uint32_t n = 0; n < 0x80; ++n)
                {
                    const uint32_t step = n & 0x1Fu; // the nibble step inside each 32-step group
                    const uint32_t shuffled = ((n & 2u) << 2) | ((n & 0x20u) >> 1) | ((n & 4u) >> 2) | ((n & 8u) >> 2) |
                                              ((n & 0x10u) >> 2) | ((n & 0x40u) >> 1);
                    const uint32_t low = n & 1u;
                    const uint32_t idx = shuffled ^ ((low << 6) | ((odd ? low ^ 1u : low) << 2));
                    const uint32_t at = sp + (static_cast<uint32_t>(col + static_cast<int32_t>(idx & 0x1Fu) +
                                                                    static_cast<int32_t>((idx >> 5) << 10)) >> 1);
                    const uint8_t old = g.ld8(at);
                    const uint8_t src = g.ld8(temp + (n >> 1));
                    uint8_t nibble;
                    if (idx & 1u)
                        nibble = (step & 1u) ? static_cast<uint8_t>(src & 0xF0u) : static_cast<uint8_t>((src & 0xFu) << 4);
                    else
                        nibble = (step & 1u) ? static_cast<uint8_t>(src >> 4) : static_cast<uint8_t>(src & 0xFu);
                    g.st8(at, static_cast<uint8_t>(old | nibble));
                }
            }
        }
        for (int32_t k = 0; k < 4; ++k) // the buffer back to rows row..row+3
            for (int32_t col = 0; col < (width() >> 1); col += 0x10)
            {
                uint64_t q[2];
                lq(sp + (static_cast<uint32_t>(k) << 9) + static_cast<uint32_t>(col), q);
                sq(rowAt(row + k) + static_cast<uint32_t>(col), q);
            }
        h = height();
        v0 = 0; // slt: row + 4 < h is false on the way out
    }
    loadQ(0x870, 16);
    loadQ(0x860, 17);
    loadQ(0x850, 18);
    loadQ(0x840, 19);
    setReg64(ctx, 2, v0);
    ctx->pc = reg(ctx, 31);
}
