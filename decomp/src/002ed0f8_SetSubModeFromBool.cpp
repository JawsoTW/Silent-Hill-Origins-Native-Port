// 0x2ED0F8 SetSubModeFromBool (obj, unused, &in): obj->+0x30->+0 = 2 if *in is non-zero, else 1; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2ED0F8, SetSubModeFromBool, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t sub = g.ld32(obj + 0x30);
    g.st32(sub, g.ld32(arg(ctx, 2)) != 0 ? 2u : 1u);
    ret(ctx, obj);
}
