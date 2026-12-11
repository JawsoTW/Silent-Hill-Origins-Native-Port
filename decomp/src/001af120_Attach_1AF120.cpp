// 0x1AF120 Attach_1AF120(obj, other): other's method 0x34 (vtable at +0x258) when other is set, obj+0x10 = 1,
// then 0x1AF4F0(obj, 14).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AF120, Attach_1AF120, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), other = arg(ctx, 1);
    if (reg64(ctx, 5) != 0)
    {
        const uint32_t vt = g.ld32(other + 0x258u);
        const uint32_t self = other + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x30u))));
        call(rdram, ctx, runtime, g.ld32(vt + 0x34u), {self, other});
    }
    g.st32(obj + 0x10u, 1);
    call(rdram, ctx, runtime, 0x1AF4F0u, {obj, 0xEu});
    retVoid(ctx);
}
