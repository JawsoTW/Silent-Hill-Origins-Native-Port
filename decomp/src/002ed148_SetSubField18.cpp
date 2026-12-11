// 0x2ED148 SetSubField18 (obj, unused, &in): sets flag 0x80 in the halfword obj->+0x58, then obj->+0x30->+0x18 = *in
// (the sub pointer read before the flag store); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2ED148, SetSubField18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint16_t flags = g.ld16(obj + 0x58) | 0x80;
    const uint32_t sub = g.ld32(obj + 0x30);
    g.st16(obj + 0x58, flags);
    g.st32(sub + 0x18, g.ld32(arg(ctx, 2)));
    ret(ctx, obj);
}
