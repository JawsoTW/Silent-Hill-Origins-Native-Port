// 0x2972F8 ZeroBytes(p, n): clears n bytes at p one at a time (bzero); returns -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2972F8, ZeroBytes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t p = arg(ctx, 0);
    int32_t left = static_cast<int32_t>(reg(ctx, 5)) - 1;
    if (reg64(ctx, 5) != 0)
    {
        setReg(ctx, 3, 0xFFFFFFFFu);
        do
        {
            g.st8(p, 0);
            left--;
            p++;
        } while (left != -1);
        setReg(ctx, 4, p);
    }
    return ret(ctx, static_cast<uint32_t>(left));
}
