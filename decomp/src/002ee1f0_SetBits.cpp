// 0x2EE1F0 SetBits (map, first, count, on): sets (on != 0) or clears bits first .. first + count - 1 of the byte bitmap at
// map->+0 (bit 0 = the lowest of each byte), whole bytes at once; the bitmap pointer is read again for every byte
// touched. As in the game the last byte is always visited (count 0 still looks at one byte). v0 is left as (last byte + 1) ^ first byte, or 1 when no byte is visited
#include "decomp_d.h"

PS2X_DECOMP(0x2EE1F0, SetBits, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t map = arg(ctx, 0), first = arg(ctx, 1), count = arg(ctx, 2);
    const uint32_t on = reg64(ctx, 7) != 0 ? 1u : 0u;
    const uint32_t firstByte = first >> 3, end = first + count, lastByte = end >> 3;
    for (uint32_t byte = firstByte; byte <= lastByte; ++byte)
    {
        const uint32_t lo = byte == firstByte ? (first & 7u) : 0u;
        const uint32_t hi = byte == lastByte ? (end & 7u) : 8u;
        if (lo == 0 && hi == 8) // a whole byte
        {
            g.st8(g.ld32(map) + byte, static_cast<uint8_t>(~(on - 1)));
            continue;
        }
        for (uint32_t bit = lo; bit < hi; ++bit)
        {
            const uint32_t p = g.ld32(map) + byte;
            g.st8(p, static_cast<uint8_t>(g.ld8(p) & ~(1u << bit)));
            const uint32_t q = g.ld32(map) + byte;
            g.st8(q, static_cast<uint8_t>(g.ld8(q) | (on << bit)));
        }
    }
    // v0 is left by the loop's delay slot: (lastByte + 1) ^ firstByte, or 1 if the loop never ran
    ret(ctx, lastByte < firstByte ? 1u : ((lastByte + 1u) ^ firstByte));
}
