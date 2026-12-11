// 0x2B4A40 MemSet2B4A40 (dst, c, n): memset with the byte c, n & 3 bytes first, then 4 at a time; n is 64-bit (0: nothing, v0
// left as it was; negative: it would write on forever, as in the game). v0 = dst + n from 4 bytes up, else 1 for 1 or 2 bytes and 0 for 3
// (the compare results that picked the start)
#include "decomp_d.h"

PS2X_DECOMP(0x2B4A40, MemSet2B4A40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0);
    const uint8_t c = static_cast<uint8_t>(arg(ctx, 1));
    const uint64_t n = reg64(ctx, 6);
    if (n == 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t p = dst;
    uint64_t t = 0;
    if (static_cast<int64_t>(n) <= 0)
    {
        g.st8(p, c);
        t = 1;
        if (t >= n)
        {
            retVoid(ctx);
            return;
        }
        ++p;
    }
    else if ((n & 3) != 0)
    {
        const uint32_t pre = static_cast<uint32_t>(n & 3);
        for (uint32_t i = 0; i < pre; ++i)
            g.st8(p + i, c);
        t = pre;
        if (t >= n)
        {
            ret(ctx, pre < 3 ? 1u : 0u); // what the slti tests that picked the start left there
            return;
        }
        p += pre;
    }
    do
    {
        g.st8(p, c);
        g.st8(p + 1, c);
        g.st8(p + 2, c);
        g.st8(p + 3, c);
        t += 4;
        p += 4;
    } while (t < n);
    ret(ctx, p);
}
