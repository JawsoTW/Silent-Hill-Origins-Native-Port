// 0x3125AC strcat (dst, src): newlib's strcat: finds dst's end (16 or 8 bytes at a time with the has-a-zero-byte test
// while dst is aligned, then byte by byte) and copies src there with strcpy (0x3129C8); returns dst. The scan leaves
// a2 (the first doubleword, or the chunk address the loop stopped at), a3 (0x0101...) and t0 (0x8080...) for that call
#include "decomp_d.h"

PS2X_DECOMP(0x3125AC, strcat, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t dstReg = reg64(ctx, 4);
    const uint32_t dst = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    const uint64_t ones = 0x0101010101010101ull, highs = 0x8080808080808080ull;
    auto hasZero = [&](uint64_t x) { return ((x - ones) & ~x & highs) != 0; };
    uint32_t end = dst;
    if ((dst & 7) == 0)
    {
        setReg64(ctx, 6, g.ld64(dst));
        setReg64(ctx, 7, ones);
        setReg64(ctx, 8, highs);
        const uint32_t step = (dst & 0xF) == 0 ? 16 : 8;
        auto chunkHasZero = [&](uint32_t p) {
            if (step == 8)
                return hasZero(g.ld64(p));
            p &= ~15u; // lq
            return hasZero(g.ld64(p)) || hasZero(g.ld64(p + 8));
        };
        if (!chunkHasZero(dst))
        {
            uint32_t p = dst + step;
            while (!chunkHasZero(p))
                p += step;
            setReg(ctx, 6, p);
            end = p;
        }
    }
    while (static_cast<int8_t>(g.ld8(end)) != 0)
        ++end;
    jal(rdram, ctx, runtime, 0x3129C8u, {end});
    setReg64(ctx, 2, dstReg);
    retVoid(ctx);
}
