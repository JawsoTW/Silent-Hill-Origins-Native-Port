// 0x242130 UploadVuConstants242130(matrix, data, count): waits for packet room (0x22EF58(0, n + 3), result not
// used) and appends at the packet pointer (0x6B412C, moved on): a CNT DMA tag for n qwords, the qword at 0x5C10C0,
// a VIF STCYCL 4/4 + UNPACK V4-32 (num rows at VU address 0x3F0, or 0x3F6 when matrix is NULL), then for a
// matrix its 4 rows with the w word replaced by z (as the game packs them) and 2 zero qwords, the 5 qwords at
// 0x5C1070 ... 0x5C10B0, and count qwords copied from data. n = rows + count + 3, rows = 10 (4 without a matrix).
// Returns 1.
#include "ps2x_decomp.h"
#include <cstring>

namespace
{
void putQword(uint8_t *rdram, uint32_t addr, uint64_t lo, uint64_t hi)
{
    using namespace ps2x_decomp;
    st<uint64_t>(rdram, addr & ~15u, lo);
    st<uint64_t>(rdram, (addr & ~15u) + 8u, hi);
}
void copyQword(uint8_t *rdram, uint32_t to, uint32_t from)
{
    using namespace ps2x_decomp;
    uint8_t q[16];
    std::memcpy(q, mem(rdram, from & ~15u), 16);
    std::memcpy(mem(rdram, to & ~15u), q, 16);
}
}

PS2X_DECOMP(0x242130, UploadVuConstants242130, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t matrix = arg(ctx, 0);
    uint32_t data = arg(ctx, 1);
    const uint32_t count = arg(ctx, 2);
    const uint32_t rows = (matrix != 0 ? 6u : 0u) + 4u;
    const uint32_t vuAddr = matrix != 0 ? 0x3F0u : 0x3F6u;
    const uint32_t qwc = rows + count + 3u;
    call(rdram, ctx, runtime, 0x22EF58u, {0u, qwc + 2u});

    uint32_t p = g.ld32(0x6B412Cu);
    putQword(rdram, p, qwc | 0x10000000u, 0); // CNT tag
    p += 0x10u;
    copyQword(rdram, p, 0x5C10C0u);
    p += 0x10u;
    const uint64_t unpack = static_cast<uint64_t>((rows << 16) | vuAddr | 0x6C000000u) << 32;
    putQword(rdram, p, 0, unpack | 0x01000404u); // STCYCL 4/4, UNPACK V4-32
    p += 0x10u;
    if (matrix != 0)
    {
        for (uint32_t r = 0; r < 4; ++r)
        {
            const uint32_t row = matrix + 0x10u * r;
            const uint64_t z = g.ld32(row + 8u), y = g.ld32(row + 4u), x = g.ld32(row);
            putQword(rdram, p, x | (y << 32), z | (z << 32));
            p += 0x10u;
        }
        putQword(rdram, p, 0, 0);
        p += 0x10u;
        putQword(rdram, p, 0, 0);
        p += 0x10u;
    }
    for (uint32_t i = 0; i < 5; ++i)
    {
        copyQword(rdram, p, 0x5C1070u + 0x10u * i);
        if (i < 4)
            p += 0x10u;
    }
    p += 0x10u;
    for (uint32_t n = count; n != 0; --n)
    {
        copyQword(rdram, p, data);
        p += 0x10u;
        data += 0x10u;
    }
    g.st32(0x6B412Cu, p);
    return ret(ctx, 1);
}
