// 0x2581A0 GetArrayEntry(obj, value): the index-th word of the array *obj points to.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2581A0, GetArrayEntry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    ret(ctx, g.ld32(g.ld32(obj) + (value << 2)));
}
