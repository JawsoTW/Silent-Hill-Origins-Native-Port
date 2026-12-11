// 0x16A6C8 Destruct_16A6C8(obj, flags): vtables +0x3C = 0x6945F8 and +0x34 = 0x6945B0; releases the slot +0x54
// (DtorSlotOwner (0x1EF2D8)(it, 3), +0x54 = 0) when set; func_1FEC30 (0x1FEC30)(obj + 0x38, obj + 0x44),
// func_1FEB08 (0x1FEB08)(obj + 0x44), leaves the per-frame list (func_1FEC30(obj + 0x38, 0x6F8880)), destroys the
// member +0x44 (DeletingDtor (0x1FEFB0)(obj + 0x44, 2)); then the base func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16A6C8, Destruct_16A6C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x6945F8u);
    const uint32_t slot = g.ld32(obj + 0x54);
    g.st32(obj + 0x34, 0x6945B0u);
    if (slot != 0)
    {
        call(rdram, ctx, runtime, 0x1EF2D8u, {slot, 3});
        g.st32(obj + 0x54, 0);
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x44, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
