// 0x171A28 Destruct_171A28(obj, flags): vtables +0x3C = 0x695650 and +0x34 = 0x695670; frees the buffers +0x100 and
// +0x108 (OperatorDelete (0x2022E0)); func_1FEB08 (0x1FEB08) on the members +0xF0 and +0xF8 and destroys them
// (DeletingDtor (0x1FEFB0)(m, 2), +0xF8 first); then the base SetVtables_171B18 (0x171B18)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x171A28, Destruct_171A28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x695650u);
    const uint32_t first = g.ld32(obj + 0x100);
    g.st32(obj + 0x34, 0x695670u);
    call(rdram, ctx, runtime, 0x2022E0u, {first});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x108)});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xF0});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xF8});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xF8, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xF0, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x171B18u);
    retVoid(ctx);
}
