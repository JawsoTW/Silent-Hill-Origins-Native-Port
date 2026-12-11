// 0x168358 Destruct_168358(obj, flags): vtables +0x3C = 0x693FE8 and +0x34 = 0x694008; clears the word 0x3386A0
// when it points at obj; func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6F8880); then the base func_13C210 (0x13C210)(obj,
// flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x168358, Destruct_168358, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x693FE8u);
    g.st32(obj + 0x34, 0x694008u);
    if (sext(g.ld32(0x3386A0u)) == objWhole)
        g.st32(0x3386A0u, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
