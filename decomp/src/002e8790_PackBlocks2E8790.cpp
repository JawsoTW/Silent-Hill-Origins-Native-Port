// 0x2E8790 PackBlocks2E8790 (src, dst, n): packs n 16-bit samples into blocks of 64 ((n + 63) / 64 blocks, 0x24 bytes each, the
// returned size): a word of the first sample's low half | the stack state's +4 << 16, then 63 more samples through
// 0x2E8678(sample, &state[0], &state[1]) whose nibbles (<< 28 into a shifting word) make 8 words. Past the last sample
// (and for the 64th slot of each block, whose sample is never read) it feeds 0
#include "decomp_d.h"

PS2X_DECOMP(0x2E8790, PackBlocks2E8790, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t src = arg(ctx, 0), dst = arg(ctx, 1);
    const uint32_t blocks = (arg(ctx, 2) + 0x3Fu) >> 6;
    const uint32_t size = blocks * 0x24u;
    int32_t left = static_cast<int32_t>(arg(ctx, 2));
    const Frame frame(ctx, 0xB0);
    const uint32_t sp = frame.at(0);
    g.st32(sp + 4, 0);
    auto lh = [&](uint32_t p) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(g.ld16(p)))); };
    for (uint32_t b = blocks; b != 0; --b)
    {
        g.st32(sp, static_cast<uint32_t>(lh(src)));
        src += 2;
        --left;
        g.st32(dst, g.ld16(sp) | (g.ld32(sp + 4) << 16));
        dst += 4;
        uint32_t bits = 0;
        for (uint32_t i = 0; i < 0x40; ++i)
        {
            bits >>= 4;
            if (left > 0 && i < 0x3F)
            {
                setReg64(ctx, 4, lh(src));
                --left;
                src += 2;
            }
            else
                setReg64(ctx, 4, 0);
            setReg64(ctx, 5, sp);
            setReg64(ctx, 6, sp + 4);
            bits |= jal(rdram, ctx, runtime, 0x2E8678u) << 28;
            if ((i & 7) == 7)
            {
                g.st32(dst, bits);
                dst += 4;
                bits = 0;
            }
        }
    }
    ret(ctx, size);
}
