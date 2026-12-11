// 0x2ED828 Save12At686280 (p): copies the 12 bytes at p (8 unaligned + a word) to 0x686280; v0 = 0x680000 (left there)
#include "decomp_d.h"

PS2X_DECOMP(0x2ED828, Save12At686280, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    const uint64_t lo = g.ldu64(p);
    const uint32_t w = g.ld32(p + 8);
    g.stu64(0x686280u, lo);
    g.st32(0x686288u, w);
    ret(ctx, 0x680000u);
}
