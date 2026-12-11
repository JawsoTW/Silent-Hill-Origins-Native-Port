// 0x15CB28 Destroy_15CB28(obj, flags): frees its two buffers +0x1C and +0x20 (each with its arrays +0x10 and +0
// (OperatorDeleteArray (0x202350)), then itself (OperatorDelete (0x2022E0))), lets the list at 0x33870C drop its
// clump +0x24 (FindThenApply_17BA68 (0x17BA68)(list, clump)) and destroys it (func_2557E0 (0x2557E0)), frees the
// holder +0x28 (RwFreeWrapper276428 (0x276428) on its +8, then OperatorDelete), and with flags bit 0 frees obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15CB28, Destroy_15CB28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x40);
    for (const uint32_t off : {0x1Cu, 0x20u})
    {
        const uint32_t buffer = g.ld32(obj + off);
        if (buffer == 0)
            continue;
        if (const uint32_t a = g.ld32(buffer + 0x10); a != 0)
            call(rdram, ctx, runtime, 0x202350u, {a});
        if (const uint32_t a = g.ld32(buffer); a != 0)
            call(rdram, ctx, runtime, 0x202350u, {a});
        call(rdram, ctx, runtime, 0x2022E0u, {buffer});
    }
    call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), g.ld32(obj + 0x24)});
    call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(obj + 0x24)});
    if (const uint32_t holder = g.ld32(obj + 0x28); holder != 0)
    {
        call(rdram, ctx, runtime, 0x276428u, {g.ld32(holder + 8)});
        call(rdram, ctx, runtime, 0x2022E0u, {holder});
    }
    if ((flags & 1) == 0)
        return ret(ctx, 0u);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
