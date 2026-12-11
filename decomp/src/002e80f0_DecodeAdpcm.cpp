// 0x2E80F0 DecodeAdpcm (src, dst, blocks): decodes 16-byte sound ADPCM blocks into 28 16-bit samples each: byte 0 holds the filter
// (high nibble, coefficient pairs at 0x6853D8) and shift (low nibble), the 14 data bytes give two 4-bit samples each (low
// nibble first); each sample = (prev1 * k0 + prev2 * k1 + (nibble << (28 - shift))) >> 16, history kept across blocks;
// returns the last sample
#include "decomp_d.h"

PS2X_DECOMP(0x2E80F0, DecodeAdpcm, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t src = arg(ctx, 0), dst = arg(ctx, 1);
    if (reg64(ctx, 6) == 0)
    {
        retVoid(ctx); // v0 is left as it came in
        return;
    }
    uint32_t blocks = arg(ctx, 2);
    int32_t prev1 = 0, prev2 = 0;
    do
    {
        const uint8_t head = g.ld8(src);
        const uint32_t k0 = g.ld32(0x6853D8u + (head >> 4) * 8), k1 = g.ld32(0x6853DCu + (head >> 4) * 8);
        const uint32_t shift = (28u - (head & 0xFu)) & 31u;
        src += 2;
        for (int i = 0; i < 14; i++)
        {
            const uint8_t data = g.ld8(src);
            const int32_t lo = static_cast<int32_t>(static_cast<uint32_t>(data) << 28) >> 28;
            int32_t s = static_cast<int32_t>(static_cast<uint32_t>(prev1) * k0 + static_cast<uint32_t>(prev2) * k1 +
                                             (static_cast<uint32_t>(lo) << shift)) >> 16;
            g.st16(dst, static_cast<uint16_t>(s));
            dst += 2;
            prev2 = prev1;
            prev1 = s;
            const int32_t hi = static_cast<int32_t>(static_cast<uint32_t>(data >> 4) << 28) >> 28;
            s = static_cast<int32_t>(static_cast<uint32_t>(prev1) * k0 + static_cast<uint32_t>(prev2) * k1 +
                                     (static_cast<uint32_t>(hi) << shift)) >> 16;
            src++;
            g.st16(dst, static_cast<uint16_t>(s));
            dst += 2;
            prev2 = prev1;
            prev1 = s;
        }
        blocks--;
    } while (blocks != 0);
    ret(ctx, static_cast<uint32_t>(prev1));
}
