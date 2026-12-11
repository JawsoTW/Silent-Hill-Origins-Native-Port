// 0x2A8E78 CopyBounds20 (unused, src, unused, dst): copies 12 bytes from src + 0x20 to dst (8 unaligned, then a word); returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2A8E78, CopyBounds20, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 1), dst = arg(ctx, 3);
    const uint64_t head = g.ldu64(src + 0x20);
    const uint32_t tail = g.ld32(src + 0x28);
    g.stu64(dst, head);
    g.st32(dst + 8, tail);
    ret(ctx, 1);
}
