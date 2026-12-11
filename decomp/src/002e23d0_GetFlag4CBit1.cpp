// 0x2E23D0 GetFlag4CBit1 (obj, unused, &out): *out = bit 1 of obj->+0x4C; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2E23D0, GetFlag4CBit1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(arg(ctx, 2), (static_cast<int32_t>(g.ld32(obj + 0x4C)) >> 1) & 1);
    ret(ctx, obj);
}
