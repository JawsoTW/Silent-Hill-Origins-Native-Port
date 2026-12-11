// 0x152240 HasFlags120IfSlot(obj, flags): 1 if entry obj->+8 (12 bytes each) of the table at 0x338500 has its +8 set
// and flags has bit 5 or 8 set, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x152240, HasFlags120IfSlot, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t e = 0x338500u + g.ld32(arg(ctx, 0) + 8) * 12u;
    ret(ctx, g.ld32(e + 8) != 0 && (arg(ctx, 1) & 0x120u) != 0 ? 1 : 0);
}
