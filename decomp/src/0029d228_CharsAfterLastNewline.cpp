// 0x29D228 CharsAfterLastNewline(base, buf, n): looking back from the end of the n bytes at buf, the number of bytes
// after the last '\n'. If there is none (or n is 0): base + n.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29D228, CharsAfterLastNewline, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t base = arg(ctx, 0), buf = arg(ctx, 1), n = arg(ctx, 2);
    const uint32_t end = buf + n;
    if (!(buf < end))
        return ret(ctx, base + n);
    uint32_t count = 0xFFFFFFFFu;
    for (uint32_t p = end - 1;; --p)
    {
        ++count;
        if (g.ld8(p) == '\n')
            return ret(ctx, count);
        if (!(buf < p))
            return ret(ctx, base + n);
    }
}
