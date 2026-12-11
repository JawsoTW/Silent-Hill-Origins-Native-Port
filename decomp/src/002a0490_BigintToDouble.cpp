// 0x2A0490 BigintToDouble (b, &e): the top 53 bits of big number b (word count +0x10, words from +0x14) as a double's bits (returned as
// a 64-bit value, exponent field 0x3FF), using 0x29FC50 for the leading zero count k of the top word; e = 32 - k
#include "decomp_d.h"

PS2X_DECOMP(0x2A0490, BigintToDouble, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t b = arg(ctx, 0), e = arg(ctx, 1);
    const uint32_t first = b + 0x14;
    uint32_t at = first + g.ld32(b + 0x10) * 4 - 4;
    const uint32_t top = g.ld32(at);
    setReg(ctx, 4, top);
    jal(rdram, ctx, runtime, 0x29FC50u);
    const int64_t k64 = static_cast<int64_t>(reg64(ctx, 2));
    const uint32_t k = static_cast<uint32_t>(k64);
    g.st32(e, 32u - k);
    uint32_t hi, lo;
    if (k64 < 11)
    {
        hi = (top >> ((11u - k) & 31)) | 0x3FF00000u;
        const uint32_t next = first < at ? g.ld32(at - 4) : 0;
        lo = (top << ((k + 21u) & 31)) | (next >> ((11u - k) & 31));
    }
    else
    {
        uint32_t z = 0;
        if (first < at)
        {
            at -= 4;
            z = g.ld32(at);
        }
        const uint32_t sh = k - 11u;
        if (sh != 0)
        {
            hi = (top << (sh & 31)) | ((z >> ((0u - sh) & 31)) | 0x3FF00000u);
            const uint32_t y = first < at ? g.ld32(at - 4) : 0;
            lo = (z << (sh & 31)) | (y >> ((0u - sh) & 31));
        }
        else
        {
            hi = top | 0x3FF00000u;
            lo = z;
        }
    }
    setReg64(ctx, 2, (static_cast<uint64_t>(hi) << 32) | lo);
    retVoid(ctx);
}
