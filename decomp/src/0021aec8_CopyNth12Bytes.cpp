// 0x21AEC8 CopyNth12Bytes(dst, list, n): node = word at list+4, then n times node = word at node+0x10; copies the
// node's first 12 bytes to dst (8 bytes unaligned, then a word). Returns dst (the whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21AEC8, CopyNth12Bytes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0);
    uint32_t node = g.ld32(arg(ctx, 1) + 4u);
    if (static_cast<int64_t>(reg64(ctx, 6)) > 0)
    {
        uint32_t n = arg(ctx, 2);
        do
        {
            --n;
            node = g.ld32(node + 0x10u);
        } while (static_cast<int32_t>(n) > 0);
    }
    const uint64_t lo = g.ldu64(node);
    const uint32_t w = g.ld32(node + 8u);
    g.stu64(dst, lo);
    g.st32(dst + 8u, w);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
