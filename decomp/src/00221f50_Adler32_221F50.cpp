// 0x221F50 Adler32_221F50(adler, buf, len) (zlib's adler32, with 64-bit unsigned longs): one byte is added with the
// sums reduced by subtraction; a NULL buf returns 1; under 16 bytes the bytes are added one by one, the low sum
// reduced by subtraction and the high one by % 65521 (__umoddi3 at 0x3299C8); longer input goes in blocks of 5552
// bytes (16 at a time), both sums taken % 65521 after each block and after the rest. Returns low | high << 16.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x221F50, Adler32_221F50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    static const uint32_t kAt[4] = {0x40, 0x30, 0x20, 0x10}; // s0-s3
    for (int i = 0; i < 4; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint64_t v0)
    {
        for (int i = 0; i < 4; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    const uint64_t kBase = 0xFFF1u; // 65521
    auto mod = [&](uint64_t x) // __umoddi3(x, 65521) on the whole register
    {
        setReg64(ctx, 4, x);
        setReg64(ctx, 5, kBase);
        call(rdram, ctx, runtime, 0x3299C8u);
        return reg64(ctx, 2);
    };

    const uint64_t adler = reg64(ctx, 4);
    uint64_t low = adler & 0xFFFFu, high = (adler >> 16) & 0xFFFFu;
    uint64_t buf = reg64(ctx, 5);
    uint64_t len = reg64(ctx, 6);
    auto byte = [&]() { return static_cast<uint64_t>(g.ld8(static_cast<uint32_t>(buf++))); };

    if (len == 1)
    {
        low += byte();
        if (low > 0xFFF0u)
            low -= kBase;
        high += low;
        if (high > 0xFFF0u)
            high -= kBase;
        return finish(low | (high << 16));
    }
    if (buf == 0)
        return finish(1);
    if (len < 16)
    {
        while (len-- != 0)
        {
            low += byte();
            high += low;
        }
        if (low > 0xFFF0u)
            low -= kBase;
        return finish(low | (mod(high) << 16));
    }
    while (len >= 0x15B0u) // 5552 bytes: 347 blocks of 16
    {
        len -= 0x15B0u;
        for (int block = 0; block < 0x15B; ++block)
            for (int i = 0; i < 16; ++i)
            {
                low += byte();
                high += low;
            }
        low = mod(low);
        high = mod(high);
    }
    if (len != 0)
    {
        while (len >= 16)
        {
            len -= 16;
            for (int i = 0; i < 16; ++i)
            {
                low += byte();
                high += low;
            }
        }
        while (len-- != 0)
        {
            low += byte();
            high += low;
        }
        low = mod(low);
        high = mod(high);
    }
    finish(low | (high << 16));
}
