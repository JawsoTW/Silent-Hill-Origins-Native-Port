// 0x1E0B18 ReadKeyBlock(stream, block): reads a key block's data from the stream. Null block: returns 0. The block's
// type word (block+0 points to it) picks the header size: 0x1103 = 0x18 bytes, 0x1104 = 0x30 bytes (read to the
// pointer at block+0x14 with 0x249EA8); other types return 0. Then for each of the block+4 keys (stride = the
// type's +8 word, from block+0x10): reads a 4-byte offset to sp with 0x249EF8 and 4 bytes to key+4 with 0x249EA8,
// and stores key - offset at key+0. Then per type: 0x1103 keys (0x14 bytes) get a word at +8 and four halves at
// +0xC..+0x12; 0x1104 keys (0x1C bytes) ten halves at +8..+0x1A (0x249EF8 / 0x249E58). Returns the block.
// 0x80-byte frame: offset at +0, return address +0x10, s5 +0x20, s4 +0x30, s3 +0x40, s2 +0x50, s1 +0x60, s0 +0x70.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E0B18, ReadKeyBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), block = arg(ctx, 1);
    Frame f(ctx, 0x80);
    uint64_t s[12];
    std::memcpy(s, &ctx->r[16], sizeof s);
    const uint32_t slotOff[6] = {0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u};
    for (int i = 0; i < 6; ++i)
    {
        g.st64(f.at(slotOff[i]), s[2 * i]);
        g.st64(f.at(slotOff[i] + 8u), s[2 * i + 1]);
    }
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg64(ctx, 17, stream);
    setReg64(ctx, 20, block);

    uint32_t result = 0;
    if (block != 0)
    {
        const uint32_t type = g.ld32(g.ld32(block));
        int32_t size = -1;
        uint32_t dst = 0;
        if (type == 0x1103u)
        {
            dst = g.ld32(block + 0x14u);
            size = 0x18;
        }
        if (type == 0x1104u)
        {
            dst = g.ld32(block + 0x14u);
            size = 0x30;
        }
        if (size >= 0)
        {
            call(rdram, ctx, runtime, 0x249EA8u, {stream, dst, static_cast<uint32_t>(size)});
            const int32_t count = static_cast<int32_t>(g.ld32(block + 4u));
            uint32_t k = g.ld32(block + 0x10u);
            const uint32_t stride = g.ld32(g.ld32(block) + 8u);
            for (int32_t i = 0; i < count; ++i)
            {
                g.st32(f.at(0), 0u);
                call(rdram, ctx, runtime, 0x249EF8u, {stream, f.at(0), 4u});
                call(rdram, ctx, runtime, 0x249EA8u, {stream, k + 4u, 4u});
                g.st32(k, k - g.ld32(f.at(0)));
                k += stride;
            }
            const uint32_t type2 = g.ld32(g.ld32(block));
            if (type2 == 0x1103u)
            {
                k = g.ld32(block + 0x10u);
                for (int32_t i = 0; i < count; ++i)
                {
                    call(rdram, ctx, runtime, 0x249EF8u, {stream, k + 8u, 4u});
                    for (uint32_t h = 0xCu; h <= 0x12u; h += 2u)
                        call(rdram, ctx, runtime, 0x249E58u, {stream, k + h, 2u});
                    k += 0x14u;
                }
            }
            else if (type2 == 0x1104u)
            {
                k = g.ld32(block + 0x10u);
                for (int32_t i = 0; i < count; ++i)
                {
                    for (uint32_t h = 8u; h <= 0x1Au; h += 2u)
                        call(rdram, ctx, runtime, 0x249E58u, {stream, k + h, 2u});
                    k += 0x1Cu;
                }
            }
            result = block;
        }
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, g.ldu64(f.at(0x10)));
    ret(ctx, result);
}
