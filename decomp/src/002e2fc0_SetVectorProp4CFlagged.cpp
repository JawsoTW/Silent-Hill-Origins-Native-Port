// 0x2E2FC0 SetVectorProp4CFlagged (obj, unused, in): copies the 12-byte vector at in to obj + 0x4C, then sets flag 2 in obj->+0x88;
// returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2E2FC0, SetVectorProp4CFlagged, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), in = arg(ctx, 2);
    const uint64_t head = g.ldu64(in);
    const uint32_t tail = g.ld32(in + 8);
    g.stu64(obj + 0x4C, head);
    g.st32(obj + 0x54, tail);
    g.st32(obj + 0x88, g.ld32(obj + 0x88) | 2u);
    ret(ctx, obj);
}
