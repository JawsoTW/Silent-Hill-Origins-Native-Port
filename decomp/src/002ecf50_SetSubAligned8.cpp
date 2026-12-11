// 0x2ECF50 SetSubAligned8 (obj, unused, &in): obj->+0x30->+8 = *in rounded down to 16, then flag 0x200 set in the halfword
// obj->+0x58; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2ECF50, SetSubAligned8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t value = g.ld32(arg(ctx, 2)) & ~0xFu;
    const uint32_t sub = g.ld32(obj + 0x30);
    g.st32(sub + 8, value);
    g.st16(obj + 0x58, g.ld16(obj + 0x58) | 0x200);
    ret(ctx, obj);
}
