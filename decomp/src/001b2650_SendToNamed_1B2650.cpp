// 0x1B2650 SendToNamed_1B2650(obj, name): id = 0x197100(name, -1); the first item of the list at obj+0xC (+0 item,
// +4 next) whose +0x4C is id gets its method 0x74 (vtable at +0x258), and its result is returned; 0 when none.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B2650, SendToNamed_1B2650, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x197100u, {arg(ctx, 1), 0xFFFFFFFFu});
    const uint64_t id = reg64(ctx, 2);
    setReg64(ctx, 4, id);
    for (uint32_t node = g.ld32(obj + 0xCu); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t item = g.ld32(node);
        if (item == 0 || sext(g.ld32(item + 0x4Cu)) != id)
            continue;
        const uint32_t vt = g.ld32(item + 0x258u);
        const uint32_t self = item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x70u))));
        call(rdram, ctx, runtime, g.ld32(vt + 0x74u), {self, item});
        retVoid(ctx);
        return;
    }
    ret(ctx, 0);
}
