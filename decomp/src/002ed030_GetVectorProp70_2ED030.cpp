// 0x2ED030 GetVectorProp70_2ED030 (obj, unused, out): copies the 12-byte vector at obj + 0x70 to out (8 unaligned, then a word); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2ED030, GetVectorProp70_2ED030, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    const uint64_t head = g.ldu64(obj + 0x70);
    const uint32_t tail = g.ld32(obj + 0x78);
    g.stu64(out, head);
    g.st32(out + 8, tail);
    ret(ctx, obj);
}
