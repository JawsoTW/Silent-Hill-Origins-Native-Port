// 0x1E08C0 WriteKeyBlock(block, stream): the writer for ReadKeyBlock (0x1E0B18). Null block or a type other than
// 0x1103 / 0x1104: returns 0. Writes the header (0x18 / 0x30 bytes from block+0x14, 0x249D70), then for each of the
// block+4 keys (stride = the type's +8 word, from block+0x10) the offset key - key+0 as a 4-byte value from sp
// (0x249E08) and the word at key+4 (0x249D70); then per type the word and four halves of each 0x1103 key, or the
// ten halves of each 0x1104 key (0x249E08 / 0x249E30). Returns 1.
// 0x80-byte frame: offset at +0, return address +0x10, s5 +0x20, s4 +0x30, s3 +0x40, s2 +0x50, s1 +0x60, s0 +0x70.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E08C0, WriteKeyBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t block = arg(ctx, 0), stream = arg(ctx, 1);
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
    setReg64(ctx, 19, block);

    uint32_t result = 0;
    if (block != 0)
    {
        const uint32_t type = g.ld32(g.ld32(block));
        int32_t size = -1;
        uint32_t src = 0;
        if (type == 0x1103u)
        {
            src = g.ld32(block + 0x14u);
            size = 0x18;
        }
        if (type == 0x1104u)
        {
            src = g.ld32(block + 0x14u);
            size = 0x30;
        }
        if (size >= 0)
        {
            call(rdram, ctx, runtime, 0x249D70u, {stream, src, static_cast<uint32_t>(size)});
            const int32_t count = static_cast<int32_t>(g.ld32(block + 4u));
            uint32_t k = g.ld32(block + 0x10u);
            const uint32_t stride = g.ld32(g.ld32(block) + 8u);
            for (int32_t i = 0; i < count; ++i)
            {
                g.st32(f.at(0), k - g.ld32(k));
                call(rdram, ctx, runtime, 0x249E08u, {stream, f.at(0), 4u});
                const uint32_t at = k + 4u;
                k += stride;
                call(rdram, ctx, runtime, 0x249D70u, {stream, at, 4u});
            }
            const uint32_t type2 = g.ld32(g.ld32(block));
            if (type2 == 0x1103u)
            {
                k = g.ld32(block + 0x10u);
                for (int32_t i = 0; i < count; ++i)
                {
                    call(rdram, ctx, runtime, 0x249E08u, {stream, k + 8u, 4u});
                    for (uint32_t h = 0xCu; h <= 0x12u; h += 2u)
                        call(rdram, ctx, runtime, 0x249E30u, {stream, k + h, 2u});
                    k += 0x14u;
                }
            }
            else if (type2 == 0x1104u)
            {
                k = g.ld32(block + 0x10u);
                for (int32_t i = 0; i < count; ++i)
                {
                    for (uint32_t h = 8u; h <= 0x1Au; h += 2u)
                        call(rdram, ctx, runtime, 0x249E30u, {stream, k + h, 2u});
                    k += 0x1Cu;
                }
            }
            result = 1;
        }
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, g.ldu64(f.at(0x10)));
    ret(ctx, result);
}
