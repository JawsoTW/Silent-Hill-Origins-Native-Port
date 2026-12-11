// 0x16AD28 Construct_16AD28(obj): base constructor func_13C168 (0x13C168)(obj), vtables +0x3C = 0x6946B8 and
// +0x34 = 0x694670, the refs at +0x44 +0x4C +0x54 +0x5C +0x64 +0x6C cleared (ClearRef (0x1FEF98)), +0x74 = +0x78 =
// 0; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16AD28, Construct_16AD28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x6946B8u);
    g.st32(obj + 0x34, 0x694670u);
    for (uint32_t ref = 0x44; ref <= 0x6C; ref += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + ref});
    g.st32(obj + 0x74, 0);
    g.st32(obj + 0x78, 0);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
