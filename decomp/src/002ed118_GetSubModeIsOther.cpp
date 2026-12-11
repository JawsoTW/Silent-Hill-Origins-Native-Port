// 0x2ED118 GetSubModeIsOther (obj, unused, &out): mode = obj->+0x30->+0; *out = 0 for mode 3 or 1, else 1; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2ED118, GetSubModeIsOther, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t mode = g.ld32(g.ld32(obj + 0x30));
    g.st32(arg(ctx, 2), (mode == 3 || mode == 1) ? 0u : 1u);
    ret(ctx, obj);
}
