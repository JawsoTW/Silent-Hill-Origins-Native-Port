// 0x1D3BC8 FindLargest56_6F8834(): among the count (0x6F883C) records of 0x38 bytes at (0x6F8834), the index of the
// one with the largest 56-bit value at +9 (u16 at +0xE high, then bytes +0xD..+9), compared with the best so far kept
// on the stack (cleared with memset(sp, 0, 8)); -1 if none is above 0. (0x30-byte frame: best at +0, return address
// +0x10, s0 +0x20.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D3BC8, FindLargest56_6F8834, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x20), q[0]);
        g.st64(f.at(0x28), q[1]);
    }
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.st64(f.at(0), 0);
    setReg(ctx, 4, f.at(0));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 8);
    call(rdram, ctx, runtime, 0x3124F4u);
    uint32_t best = 0xFFFFFFFFu;
    const int32_t n = static_cast<int32_t>(g.ld32(0x6F883Cu));
    if (n > 0)
    {
        uint32_t r = g.ld32(0x6F8834u);
        for (int32_t k = 0; k < n; ++k, r += 0x38u)
        {
            uint64_t v = g.ld16(r + 0xEu);
            v = (v << 8) | g.ld8(r + 0xDu);
            v = (v << 8) | g.ld8(r + 0xCu);
            v = (v << 8) | g.ld8(r + 0xBu);
            v = (v << 8) | g.ld8(r + 0xAu);
            v = (v << 8) | g.ld8(r + 9u);
            if (g.ld64(f.at(0)) < v)
            {
                g.st64(f.at(0), v);
                best = static_cast<uint32_t>(k);
            }
        }
    }
    ret(ctx, best);
}
