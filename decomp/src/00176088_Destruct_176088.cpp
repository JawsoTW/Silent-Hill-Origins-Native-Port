// 0x176088 Destruct_176088(obj, flags): vtables +0x3C = 0x6962B0 and +0x34 = 0x6962D0; func_1FEC30 (0x1FEC30)(obj +
// 0x38, obj + 0x44), func_1FEB08 (0x1FEB08) on the members +0x44, +0x4C, +0x54 and destroys them (DeletingDtor
// (0x1FEFB0)(m, 2), last first); then the base func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x176088, Destruct_176088, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x6962B0u);
    g.st32(obj + 0x34, 0x6962D0u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    for (const uint32_t m : {0x44u, 0x4Cu, 0x54u})
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + m});
    for (const uint32_t m : {0x54u, 0x4Cu, 0x44u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + m, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
