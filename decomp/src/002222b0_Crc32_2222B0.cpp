// 0x2222B0 Crc32_2222B0(crc, data, length) (zlib's crc32, "BYFOUR" version with tables of 8-byte entries): crc = ~crc;
// single bytes until data is 4-byte aligned, then 32 bytes at a time, then 4 at a time, then the last bytes; gives back
// ~crc (zero-extended). The four 256-entry tables are at 0x6A66F0 (+0x800 each); each step on a word is
// crc = T3[crc & 0xFF] ^ T2[(crc >> 8) & 0xFF] ^ T1[(crc >> 16) & 0xFF] ^ T0[crc >> 24] (T0 at +0, T3 at +0x1800), a byte
// step crc = T0[(crc ^ byte) & 0xFF] ^ (crc >> 8). Only the low 32 bits of the entries count. The length is compared
// as the full 64-bit register (sltiu / beqz), and every step down keeps it as a sign-extended 32-bit value.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2222B0, Crc32_2222B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16); // s0 / s1 hold the tables in the game; saved and restored
    std::memcpy(&rdram[frame.at(0x00)], &ctx->r[17], 16);

    const uint32_t kTable = 0x6A66F0u;
    auto entry = [&](uint32_t table, uint32_t index) { return g.ld32(kTable + table * 0x800u + index * 8u); };
    auto down = [](uint64_t n, uint32_t by) // addiu: 32-bit result, sign-extended
    {
        return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(n) - by)));
    };
    uint32_t crc = ~reg(ctx, 4);
    uint32_t p = reg(ctx, 5);
    uint64_t length = reg64(ctx, 6);
    auto byteStep = [&]()
    {
        crc = entry(0, (crc ^ g.ld8(p)) & 0xFFu) ^ (crc >> 8);
        ++p;
        length = down(length, 1);
    };
    auto wordStep = [&]()
    {
        crc ^= g.ld32(p);
        p += 4;
        crc = entry(3, crc & 0xFFu) ^ entry(2, (crc >> 8) & 0xFFu) ^ entry(1, (crc >> 16) & 0xFFu) ^ entry(0, crc >> 24);
    };

    if (length != 0 && (p & 3u) != 0)
        do
            byteStep();
        while (length != 0 && (p & 3u) != 0);
    if (length >= 0x20u)
        do
        {
            length = down(length, 0x20);
            for (int i = 0; i < 8; ++i)
                wordStep();
        } while (length >= 0x20u);
    if (length >= 4u)
        do
        {
            length = down(length, 4);
            wordStep();
        } while (length >= 4u);
    while (length != 0)
        byteStep();

    std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x00)], 16);
    setReg64(ctx, 2, static_cast<uint64_t>(~crc));
    ctx->pc = reg(ctx, 31);
}
