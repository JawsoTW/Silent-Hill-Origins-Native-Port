// 0x140288 DetachAndRemove_140288(obj): owner = GetAtGpOffset_25E8F8 (0x25E8F8)(obj->+0x44); when set,
// func_25E898 (0x25E898)(owner, obj->+0x44) and RemoveFromTable734FE0_141108 (0x141108)(obj->+0x44); returns what the
// last call returned, else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x140288, DetachAndRemove_140288, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x25E8F8u, {g.ld32(obj + 0x44)});
    const uint64_t owner = reg64(ctx, 2);
    if (owner != 0)
    {
        setReg(ctx, 5, g.ld32(obj + 0x44));
        setReg64(ctx, 4, owner);
        call(rdram, ctx, runtime, 0x25E898u);
        call(rdram, ctx, runtime, 0x141108u, {g.ld32(obj + 0x44)});
    }
    retVoid(ctx);
}
