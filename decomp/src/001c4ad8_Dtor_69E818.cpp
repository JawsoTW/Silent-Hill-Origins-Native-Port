// 0x1C4AD8 Dtor_69E818(obj, flags): destructor of the class with vtable 0x69E818 (+0x258): the buffers at +0x2EC and
// +0x2F0 are freed (0x2022E0) and cleared, then the base destructor 0x1B5C88(obj, flags) runs.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C4AD8, Dtor_69E818, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5); // passed on as the whole register
    g.st32(obj + 0x258u, 0x69E818u);
    for (const uint32_t at : {0x2ECu, 0x2F0u})
    {
        if (g.ld32(obj + at) == 0)
            continue;
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + at)});
        g.st32(obj + at, 0);
    }
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1B5C88u, {});
    retVoid(ctx);
}
