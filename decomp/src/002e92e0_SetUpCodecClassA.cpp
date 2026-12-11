// 0x2E92E0 SetUpCodecClassA(codec): sets up a codec class record: its id (0x2E3E48(codec, the 16-byte id at
// 0x6AFDD0, 0)), flags +0x40 = 0x2040 with log2 of the lowest set bit of 0x40 in the top nibble (the game works that
// out with LowestBitIndex 0x2E1120(0x40) and the bit-length table at 0x5C0300, calling it again for every use, as
// an expanded macro does), the handlers +0x28 0x2E9450, +0x30 0x2E96E0, +0x34 0x2E9E58, +0x3C 0x2E9EB0, +0x2C = 0
// and the halfword +0x44 = 0xC. Returns 0xC.
// 0x50-byte frame: ra +0, s3..s0 +0x10..+0x40. Reached only through a pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E92E0, SetUpCodecClassA, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t codec = reg(ctx, 4);
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    uint64_t saved[8]; // s0-s3
    std::memcpy(saved, &ctx->r[16], 8 * sizeof(uint64_t));
    const int slotOf[4] = {0x40, 0x30, 0x20, 0x10}; // s0..s3
    for (int i = 0; i < 4; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);

    setReg(ctx, 5, 0x6AFDD0u);
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x2E3E48u);
    const uint32_t flags = 0x2040u;
    g.st32(codec + 0x40u, flags);
    // 1 << LowestBitIndex(0x40), as a halfword (each use calls it again)
    const auto lowBit = [&]() {
        setReg(ctx, 4, 0x40);
        call(rdram, ctx, runtime, 0x2E1120u);
        return (1u << (reg(ctx, 2) & 31u)) & 0xFFFFu;
    };
    constexpr uint32_t kBitLength = 0x5C0300u; // bit length of each byte value
    const auto bitLength = [&](uint32_t x) { return static_cast<int32_t>(static_cast<int8_t>(g.ld8(kBitLength + x))); };
    if (lowBit() != 0)
        lowBit();
    int32_t log2;
    if (lowBit() != 0 && (lowBit() & 0xFF00u) != 0)
        log2 = bitLength(lowBit() == 0 ? 0u : lowBit() >> 8) + 7;
    else
        log2 = bitLength(lowBit() == 0 ? 1u : lowBit()) - 1;
    g.st32(codec + 0x40u, flags | static_cast<uint32_t>(log2) << 28);
    g.st32(codec + 0x28u, 0x2E9450u);
    g.st32(codec + 0x34u, 0x2E9E58u);
    g.st32(codec + 0x2Cu, 0);
    g.st32(codec + 0x30u, 0x2E96E0u);
    g.st32(codec + 0x3Cu, 0x2E9EB0u);
    g.st16(codec + 0x44u, 0xC);
    setReg(ctx, 2, 0xC);
    std::memcpy(&ctx->r[16], saved, 8 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
