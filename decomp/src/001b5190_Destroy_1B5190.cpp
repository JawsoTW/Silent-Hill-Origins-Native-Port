// 0x1B5190 Destroy_1B5190(obj, free): vtable 0x69C4F8 at +0x258; the 14 pointers at +0x340..+0x374 are deleted
// (0x2022E0) and cleared; then the base destructor Destroy_1B8FE8(obj, free).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B5190, Destroy_1B5190, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint64_t objReg = reg64(ctx, 4), freeReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x258u, 0x69C4F8u);
    for (uint32_t slot = obj + 0x340u; slot <= obj + 0x374u; slot += 4u)
    {
        if (const uint32_t p = g.ld32(slot))
            call(rdram, ctx, runtime, 0x2022E0u, {p});
        g.st32(slot, 0);
    }
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, freeReg);
    call(rdram, ctx, runtime, 0x1B8FE8u);
    retVoid(ctx);
}
