// 0x313AD0 fwrite (buf, size, count, fp): newlib fwrite: one iovec {buf, size * count} in a 0x60-byte stack frame for __sfvwrite
// (0x31F798(fp, &uio)); returns count when that works, else (total - what is left) / size
#include "decomp_d.h"

PS2X_DECOMP(0x313AD0, fwrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t buf = arg(ctx, 0), size = arg(ctx, 1), count = arg(ctx, 2), fp = arg(ctx, 3);
    const uint32_t total = count * size;
    const uint32_t uio = frame.at(0), iov = frame.at(0x10);
    g.st32(iov, buf);
    g.st32(uio, iov);
    g.st32(uio + 4, 1);
    g.st32(iov + 4, total);
    g.st32(uio + 8, total);
    jal(rdram, ctx, runtime, 0x31F798u, {fp, uio});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, count);
        return;
    }
    const uint32_t left = g.ld32(uio + 8);
    if (size == 0)
        divZeroBreak(rdram, ctx, runtime);
    ret(ctx, divuLo(ctx, total - left, size));
}
