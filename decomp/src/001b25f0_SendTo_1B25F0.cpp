// 0x1B25F0 SendTo_1B25F0(obj, id): the first item of the list at obj+0xC (+0 item, +4 next) whose +0x4C is id gets
// its method 0x74 (vtable at +0x258) with id, and its result is returned; 0 when there is none.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B25F0, SendTo_1B25F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t id = reg64(ctx, 5);
    for (uint32_t node = g.ld32(arg(ctx, 0) + 0xCu); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t item = g.ld32(node);
        if (item == 0 || sext(g.ld32(item + 0x4Cu)) != id)
            continue;
        const uint32_t vt = g.ld32(item + 0x258u);
        const uint32_t self = item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x70u))));
        setReg(ctx, 6, item);
        call(rdram, ctx, runtime, g.ld32(vt + 0x74u), {self, static_cast<uint32_t>(id), item});
        retVoid(ctx);
        return;
    }
    ret(ctx, 0);
}
