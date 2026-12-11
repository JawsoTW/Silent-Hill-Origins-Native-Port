// 0x17DD80 Destruct_17DD80(obj, flags): vtables +0x3C = 0x697600 and +0x34 = 0x697620; func_1FEB08 (0x1FEB08)(0x6BF950);
// func_1FEC30 (0x1FEC30)(obj + 0x38, obj + 0x44); func_1FEB08(obj + 0x44); DeletingDtor_1FEFB0 (0x1FEFB0)(obj + 0x44, 2);
// then the base func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17DD80, Destruct_17DD80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t member = obj + 0x44;
    g.st32(obj + 0x3C, 0x697600u);
    g.st32(obj + 0x34, 0x697620u);
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BF950u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, member});
    call(rdram, ctx, runtime, 0x1FEB08u, {member});
    call(rdram, ctx, runtime, 0x1FEFB0u, {member, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
