// 0x2DF2B8 ReleaseBlock (obj): by the flags obj->+0x54: bit 0 = give it back to its pool (obj->+0xC->+0x3C, or 0x708068) with
// 0x2E07A8; else unless bit 2 is set 0x2DC200(obj); a1 = obj for all of them
#include "decomp_d.h"

PS2X_DECOMP(0x2DF2B8, ReleaseBlock, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flags = g.ld32(obj + 0x54);
    if (flags & 1u)
    {
        const uint32_t pool = g.ld32(g.ld32(obj + 0xC) + 0x3C);
        jal(rdram, ctx, runtime, 0x2E07A8u, {pool != 0 ? pool : 0x708068u, obj});
        retVoid(ctx);
        return;
    }
    if (flags & 4u)
    {
        ret(ctx, 4);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DC200u, {obj, obj});
    retVoid(ctx);
}
