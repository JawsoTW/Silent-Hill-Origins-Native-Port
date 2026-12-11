// 0x1D2B10 BuildCrcTable_1D2B10(table): the 256-word CRC-32 table (polynomial 0x04C11DB7, bit-reflected in and out):
// entry i = reflect32(8 shift steps of reflect8(i) << 24).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D2B10, BuildCrcTable_1D2B10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0);
    constexpr uint32_t kPoly = 0x04C11DB7u;
    auto reflect = [](uint32_t v, int bits)
    {
        uint32_t r = 0;
        for (int b = 1; b <= bits; ++b, v >>= 1)
            if (v & 1u)
                r |= 1u << (bits - b);
        return r;
    };
    for (uint32_t i = 0; i < 0x100u; ++i)
    {
        uint32_t v = reflect(i, 8) << 24;
        for (int k = 0; k < 8; ++k)
            v = (v & 0x80000000u) ? (v << 1) ^ kPoly : v << 1;
        g.st32(table + (i << 2), reflect(v, 32));
    }
    ret(ctx, 0);
}
