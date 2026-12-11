// 0x2E2430 GetValue60 (obj, unused, &out): when obj->+0x48 is set and bit 1 of obj->+0x4C, obj->+0x60 = 0x2D9E38(that, 7, 2, 0);
// then out = obj->+0x60; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2E2430, GetValue60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    const uint32_t target = g.ld32(obj + 0x48);
    uint32_t value;
    if (target != 0 && (g.ld32(obj + 0x4C) & 2u) != 0)
        value = jal(rdram, ctx, runtime, 0x2D9E38u, {target, 7u, 2u, 0u});
    else
        value = g.ld32(obj + 0x60);
    g.st32(obj + 0x60, value);
    g.st32(out, value);
    ret(ctx, obj);
}
