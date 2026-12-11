// 0x2ECF80 GetSubSize (obj, unused, &out): sub = obj->+0x30; *out = sub->+8 when flag 0x200 of the halfword obj->+0x58 is set,
// else sub->+8 - sub->+4; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2ECF80, GetSubSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const bool aligned = (g.ld16(obj + 0x58) & 0x200) != 0;
    const uint32_t sub = g.ld32(obj + 0x30);
    uint32_t size;
    if (aligned)
        size = g.ld32(sub + 8);
    else
    {
        const uint32_t start = g.ld32(sub + 4);
        size = g.ld32(sub + 8) - start;
    }
    g.st32(arg(ctx, 2), size);
    ret(ctx, obj);
}
