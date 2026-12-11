// 0x1B5C88 Destroy_1B5C88(obj, flags): vtable 0x69C7F8 at +0x258, frees (0x2022E0) and clears +0x270, +0x268 and
// +0x26C when set, then the base destructor 0x1AEEA0(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B5C88, Destroy_1B5C88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x258u, 0x69C7F8u);
    for (uint32_t off : {0x270u, 0x268u, 0x26Cu})
        if (const uint32_t p = g.ld32(obj + off))
        {
            call(rdram, ctx, runtime, 0x2022E0u, {p});
            g.st32(obj + off, 0);
        }
    call(rdram, ctx, runtime, 0x1AEEA0u, {obj, flags});
    retVoid(ctx);
}
