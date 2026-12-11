// 0x2ECFB8 SetVectorProp64_2ECFB8 (obj, unused, in): copies the 12-byte vector at in to obj + 0x64 (8 unaligned, then a word); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2ECFB8, SetVectorProp64_2ECFB8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), in = arg(ctx, 2);
    const uint64_t head = g.ldu64(in);
    const uint32_t tail = g.ld32(in + 8);
    g.stu64(obj + 0x64, head);
    g.st32(obj + 0x6C, tail);
    ret(ctx, obj);
}
