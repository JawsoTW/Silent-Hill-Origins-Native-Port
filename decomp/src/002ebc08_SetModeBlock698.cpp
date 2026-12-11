// 0x2EBC08 SetModeBlock698 (obj, unused, in): copies a mode block in: obj->+0x698 = in->+0, halfwords +0x69C / +0x69E = in->+4 / +6,
// +0x6A8 = in->+8, +0x6AC = in->+0xC; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2EBC08, SetModeBlock698, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), in = arg(ctx, 2);
    g.st32(obj + 0x698, g.ld32(in));
    g.st16(obj + 0x69C, g.ld16(in + 4));
    g.st16(obj + 0x69E, g.ld16(in + 6));
    g.st32(obj + 0x6A8, g.ld32(in + 8));
    g.st32(obj + 0x6AC, g.ld32(in + 0xC));
    ret(ctx, obj);
}
