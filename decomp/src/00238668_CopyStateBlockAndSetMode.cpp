// 0x238668 CopyStateBlockAndSetMode(dst, mode): copies the 0x38-byte block that 0x23A4B8 returns into dst (with
// unaligned 8-byte moves: four, then three), stores mode in 0x6B417C and returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x238668, CopyStateBlockAndSetMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t dst = arg(ctx, 0), mode = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x23A4B8u);
    const uint32_t src = reg(ctx, 2);
    uint64_t moved[4] = {};
    for (uint32_t part = 0, offset = 0; part < 2; ++part)
    {
        const uint32_t words = part == 0 ? 4u : 3u;
        for (uint32_t w = 0; w < words; ++w)
        {
            moved[w] = 0;
            for (int b = 7; b >= 0; --b)
                moved[w] = (moved[w] << 8) | g.ld8(src + offset + 8u * w + static_cast<uint32_t>(b));
        }
        for (uint32_t w = 0; w < words; ++w)
            for (uint32_t b = 0; b < 8; ++b)
                g.st8(dst + offset + 8u * w + b, static_cast<uint8_t>(moved[w] >> (8 * b)));
        if (part == 0)
            setReg64(ctx, 6, moved[3]);
        offset += 8u * words;
    }
    setReg64(ctx, 3, moved[0]);
    setReg64(ctx, 4, moved[1]);
    setReg64(ctx, 5, moved[2]);
    // a2 keeps the first part's fourth word: the second part only moves three
    g.st32(0x6B417Cu, mode);
    setReg(ctx, 1, 0x6B0000u);
    return ret(ctx, 1);
}
