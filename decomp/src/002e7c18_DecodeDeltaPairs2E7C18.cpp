// 0x2E7C18 DecodeDeltaPairs2E7C18 (src, dst, groups): unpacks `groups` groups of 64 (x, y) u16 pairs. Each group starts with two words: the low
// halves are the first x / y, bits 16-22 the starting step indices (both must be below 0x59, else it returns 0). Then 8
// rows of two words (x nibbles, y nibbles), each nibble stepped through 0x2E8490(nibble, &value, &step); the last row
// gives only 7, so a group is 1 + 63 pairs. Returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2E7C18, DecodeDeltaPairs2E7C18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t src = arg(ctx, 0), dst = arg(ctx, 1);
    const uint32_t groups = arg(ctx, 2);
    const Frame frame(ctx, 0xB0);
    const uint32_t x = frame.at(0), xStep = frame.at(4), y = frame.at(8), yStep = frame.at(0xC);
    auto emit = [&]() {
        g.st16(dst, g.ld16(x));
        dst += 2;
        g.st16(dst, g.ld16(y));
        dst += 2;
    };
    for (uint32_t left = groups; left != 0; --left)
    {
        uint32_t xs = g.ld32(src);
        src += 4;
        uint32_t ys = g.ld32(src);
        src += 4;
        const uint32_t xi = (xs >> 16) & 0x7F, yi = (ys >> 16) & 0x7F;
        g.st32(x, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(xs))));
        g.st32(y, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(ys))));
        g.st32(xStep, xi);
        g.st32(yStep, yi);
        if (xi >= 0x59 || yi >= 0x59)
        {
            ret(ctx, 0);
            return;
        }
        emit();
        for (int row = 0; row < 8; ++row)
        {
            xs = g.ld32(src);
            src += 4;
            ys = g.ld32(src);
            src += 4;
            for (int k = 0; k < (row == 7 ? 7 : 8); ++k)
            {
                jal(rdram, ctx, runtime, 0x2E8490u, {xs & 0xF, x, xStep});
                xs >>= 4;
                jal(rdram, ctx, runtime, 0x2E8490u, {ys & 0xF, y, yStep});
                ys >>= 4;
                emit();
            }
        }
    }
    ret(ctx, 1);
}
