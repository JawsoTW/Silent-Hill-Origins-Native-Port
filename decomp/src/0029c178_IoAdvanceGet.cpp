// 0x29C178 IoAdvanceGet(fp, n) (C++ library, libio): moves the read position on by n: the save area's base (+0x24)
// while reading from the backup area (flags +0 & 0x100), else gptr (+4).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C178, IoAdvanceGet, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0), n = arg(ctx, 1);
    const uint32_t field = fp + ((g.ld32(fp) & 0x100u) ? 0x24u : 4u);
    const uint32_t moved = g.ld32(field) + n;
    g.st32(field, moved);
    return ret(ctx, moved);
}
