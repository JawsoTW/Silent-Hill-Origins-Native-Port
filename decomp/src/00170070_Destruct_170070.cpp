// 0x170070 Destruct_170070(obj, flags): vtables +0x3C = 0x695190 and +0x34 = 0x6951B0; func_1FEB08 (0x1FEB08) on the
// members +0x114 and +0x11C, destroys them (DeletingDtor (0x1FEFB0)(m, 2), +0x11C first) and +0xF0 (Delete_1969C0
// (0x1969C0)(obj + 0xF0, 2)); then the base func_170B40 (0x170B40)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x170070, Destruct_170070, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x695190u);
    g.st32(obj + 0x34, 0x6951B0u);
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x114});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x11C});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x11C, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x114, 2});
    call(rdram, ctx, runtime, 0x1969C0u, {obj + 0xF0, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x170B40u);
    retVoid(ctx);
}
