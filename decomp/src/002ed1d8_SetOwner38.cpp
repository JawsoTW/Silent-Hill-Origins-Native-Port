// 0x2ED1D8 SetOwner38 (obj, unused, owner): when obj had an owner, sets the word obj->+0x30 points at to 1; when owner != 0,
// obj->+0xA0 = bit 1 of owner->+0x54; then obj->+0x38 = owner and sets bit 0x40 of the halfword obj->+0x58; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2ED1D8, SetOwner38, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), owner = arg(ctx, 2);
    if (g.ld32(obj + 0x38) != 0)
        g.st32(g.ld32(obj + 0x30), 1);
    if (reg64(ctx, 6) != 0)
        g.st32(obj + 0xA0, (g.ld32(owner + 0x54) >> 1) & 1u);
    g.st32(obj + 0x38, owner);
    g.st16(obj + 0x58, static_cast<uint16_t>(g.ld16(obj + 0x58) | 0x40u));
    ret(ctx, obj);
}
