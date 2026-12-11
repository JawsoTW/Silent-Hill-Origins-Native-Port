// 0x2E41F8 AllocFromSource (obj, size): by the flags at obj->+0xC: bit 6 = 0x2E0600(obj->+0x48, obj->+0x58, size), bit 7 =
// 0x2E12F0(obj->+0x48, size), else 0x2DC1D8(size, obj->+0x58); returns its v0
#include "decomp_d.h"

PS2X_DECOMP(0x2E41F8, AllocFromSource, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), size = arg(ctx, 1);
    const uint32_t flags = g.ld32(obj + 0xC);
    if (flags & 0x40u)
        jal(rdram, ctx, runtime, 0x2E0600u, {g.ld32(obj + 0x48), g.ld32(obj + 0x58), size});
    else if (flags & 0x80u)
        jal(rdram, ctx, runtime, 0x2E12F0u, {g.ld32(obj + 0x48), size, size});
    else
        jal(rdram, ctx, runtime, 0x2DC1D8u, {size, g.ld32(obj + 0x58), size});
    retVoid(ctx);
}
