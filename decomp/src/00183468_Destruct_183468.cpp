// 0x183468 Destruct_183468(obj, flags): vtables +0x3C = 0x697EA8 and +0x34 = 0x697EC8; for the members +0x44 and +0x4C:
// func_1FEC30 (0x1FEC30)(obj + 0x38, m) and func_1FEB08 (0x1FEB08)(m); leaves the list 0x6F8918 (func_1FEC30(obj +
// 0x38, list)); destroys the members (DeletingDtor (0x1FEFB0)(m, 2), +0x4C first); then the base func_13C210
// (0x13C210)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x183468, Destruct_183468, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x697EA8u);
    g.st32(obj + 0x34, 0x697EC8u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x4C});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x4C});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8918u});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x4C, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x44, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
