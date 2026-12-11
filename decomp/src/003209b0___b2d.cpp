// 0x3209B0 __b2d (a, e) (newlib dtoa): the Bigint a as a double in [1, 2) (64-bit, returned in v0) from its top 53 bits: *e = 32 - the
// leading zero bits of the top word (hi0bits 0x320110); the next one or two words fill the low bits (0 past the start)
#include "decomp_d.h"

PS2X_DECOMP(0x3209B0, __b2d, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t a = arg(ctx, 0), e = arg(ctx, 1);
    const uint32_t x0 = a + 0x14;
    uint32_t xa = x0 + (g.ld32(a + 0x10) << 2) - 4;
    const uint32_t y = g.ld32(xa);
    const int32_t k = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x320110u, {y}));
    g.st32(e, 32u - static_cast<uint32_t>(k));
    uint32_t hi, lo;
    if (k < 11)
    {
        hi = (y >> ((11u - k) & 31)) | 0x3FF00000u;
        const uint32_t w = x0 < xa ? g.ld32(xa - 4) : 0u;
        lo = (y << ((k + 21u) & 31)) | (w >> ((11u - k) & 31));
    }
    else
    {
        uint32_t z = 0;
        if (x0 < xa)
        {
            xa -= 4;
            z = g.ld32(xa);
        }
        const uint32_t s = static_cast<uint32_t>(k - 11);
        if (s != 0)
        {
            hi = ((y << (s & 31)) | (z >> ((0u - s) & 31))) | 0x3FF00000u;
            const uint32_t w = x0 < xa ? g.ld32(xa - 4) : 0u;
            lo = (z << (s & 31)) | (w >> ((0u - s) & 31));
        }
        else
        {
            hi = y | 0x3FF00000u;
            lo = z;
        }
    }
    setReg64(ctx, 2, (static_cast<uint64_t>(hi) << 32) | lo);
    retVoid(ctx);
}
