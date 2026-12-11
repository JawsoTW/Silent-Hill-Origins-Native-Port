// 0x17E910 Destruct_17E910(obj, flags): vtable +0x30 = 0x697A18; takes obj off its registry list (RemoveFromList3389EC (0x180660)(obj)),
// frees the buffers +0x3C, +0x40, +0x44, +0x48 (OperatorDelete (0x2022E0)) where set and clears them; then the base func_1FC470
// (0x1FC470)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17E910, Destruct_17E910, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x30, 0x697A18u);
    call(rdram, ctx, runtime, 0x180660u);
    for (const uint32_t off : {0x3Cu, 0x40u, 0x44u, 0x48u})
    {
        if (const uint32_t buffer = g.ld32(obj + off); buffer != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {buffer});
            g.st32(obj + off, 0);
        }
    }
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FC470u);
    retVoid(ctx);
}
