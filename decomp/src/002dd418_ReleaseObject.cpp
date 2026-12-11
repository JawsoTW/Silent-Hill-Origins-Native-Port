// 0x2DD418 ReleaseObject (obj): 0x2DF5D8(obj); then by the flags byte obj->+0x1B: bit 0 = give it back to the pool 0x708018
// (0x2E07A8), else unless bit 2 is set 0x2DC200(obj); v0 = the callee's, or 4
#include "decomp_d.h"

PS2X_DECOMP(0x2DD418, ReleaseObject, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2DF5D8u);
    const uint32_t flags = g.ld8(obj + 0x1B);
    if (flags & 1u)
    {
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x708018u, obj});
        retVoid(ctx);
        return;
    }
    if (flags & 4u)
    {
        ret(ctx, 4);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DC200u, {obj});
    retVoid(ctx);
}
