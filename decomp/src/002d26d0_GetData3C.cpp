// 0x2D26D0 GetData3C (obj, out): copies 16 bytes from obj->+0x40 + 0x3C to out (two unaligned doublewords, both read first); returns out
#include "decomp_d.h"

PS2X_DECOMP(0x2D26D0, GetData3C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = g.ld32(arg(ctx, 0) + 0x40) + 0x3C, out = arg(ctx, 1);
    const uint64_t lo = g.ldu64(src), hi = g.ldu64(src + 8);
    g.stu64(out, lo);
    g.stu64(out + 8, hi);
    ret(ctx, out);
}
