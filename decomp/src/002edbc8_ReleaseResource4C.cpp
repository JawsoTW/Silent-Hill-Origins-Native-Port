// 0x2EDBC8 ReleaseResource4C (obj): when bit 0 of the byte obj->+0x29 is set and 0x2DF450(obj->+0x14, 0x6AF0F0) says so,
// 0x2DC200(obj->+0x4C); else 0x2ED9B0(obj->+0x4C) (a1 = 0x6B0000 when the bit is clear, as the game leaves it)
#include "decomp_d.h"

PS2X_DECOMP(0x2EDBC8, ReleaseResource4C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if ((g.ld8(obj + 0x29) & 1u) == 0)
    {
        jal(rdram, ctx, runtime, 0x2ED9B0u, {g.ld32(obj + 0x4C), 0x6B0000u});
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(obj + 0x14), 0x6AF0F0u});
    if (reg64(ctx, 2) != 0)
        jal(rdram, ctx, runtime, 0x2DC200u, {g.ld32(obj + 0x4C)});
    else
        jal(rdram, ctx, runtime, 0x2ED9B0u, {g.ld32(obj + 0x4C)});
    retVoid(ctx);
}
