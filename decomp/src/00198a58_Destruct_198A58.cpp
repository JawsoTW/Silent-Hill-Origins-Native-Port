// 0x198A58 Destruct_198A58(obj, flags): takes obj->+0x10C out of the table obj->+0 (TableRemove2AD940 (0x2AD940)) and
// destroys it (DestroyViaMethod04 (0x2A9C08)), +0x10C = 0; for the two slots i = 0, 1: destroys obj->+4i
// (DestroyObject2AD828 (0x2AD828)) and frees obj->+8+4i (CallFreeHookReturn1 (0x2B4A18)) where set, clearing them;
// deletes obj itself (OperatorDelete (0x2022E0)) when flags & 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x198A58, Destruct_198A58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x2AD940u, {g.ld32(obj), g.ld32(obj + 0x10C)});
    call(rdram, ctx, runtime, 0x2A9C08u, {g.ld32(obj + 0x10C)});
    g.st32(obj + 0x10C, 0);
    for (uint32_t slot = obj; slot != obj + 8; slot += 4)
    {
        if (const uint32_t object = g.ld32(slot); object != 0)
        {
            call(rdram, ctx, runtime, 0x2AD828u, {object});
            g.st32(slot, 0);
        }
        if (const uint32_t memory = g.ld32(slot + 8); memory != 0)
        {
            call(rdram, ctx, runtime, 0x2B4A18u, {memory});
            g.st32(slot + 8, 0);
        }
    }
    setReg64(ctx, 2, flags & 1);
    if (flags & 1)
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x2022E0u);
    }
    retVoid(ctx);
}
