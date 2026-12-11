// 0x188358 Destroy_188358(obj, flags): a destructor: vtable +0x30 = 0x698A30, func_188B68 (0x188B68)(the object
// at 0x338AC0, obj); when flags bit 0 is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x188358, Destroy_188358, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(obj + 0x30, 0x698A30u);
    call(rdram, ctx, runtime, 0x188B68u, {g.ld32(0x338AC0u), obj});
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
