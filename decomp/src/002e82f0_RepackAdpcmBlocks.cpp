// 0x2E82F0 RepackAdpcmBlocks(src, size, dst): converts size bytes (rounded up to 16-byte blocks) of PS2 ADPCM: each
// block {shift/filter byte, flags byte, 14 data bytes} becomes two halves {header, 7 data bytes} with the header's
// shift turned into 12 - shift and each data byte's nibbles swapped (flags dropped). Returns the blocks * 16.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E82F0, RepackAdpcmBlocks, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t src = arg(ctx, 0), dst = arg(ctx, 2);
    const int32_t blocks = static_cast<int32_t>(arg(ctx, 1) + 15u) / 16; // (32-bit wrap, as the original)
    for (int32_t b = 0; b < blocks; ++b)
    {
        const uint32_t h = g.ld8(src);
        src += 2;
        const uint8_t hdr = static_cast<uint8_t>((h & 0xF0u) | (0xCu - (h & 0xFu)));
        for (int half = 0; half < 2; ++half)
        {
            g.st8(dst++, hdr);
            for (int i = 0; i < 7; ++i)
            {
                const uint32_t v = g.ld8(src++);
                g.st8(dst++, static_cast<uint8_t>((v >> 4) | (v << 4)));
            }
        }
    }
    ret(ctx, static_cast<uint32_t>(blocks) * 16);
}
