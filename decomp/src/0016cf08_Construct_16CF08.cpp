// 0x16CF08 Construct_16CF08(obj): base constructor func_13C168 (0x13C168)(obj), vtables +0x3C = 0x694C20 and +0x34 =
// 0x694BD8, the refs +0x44, +0x4C .. +0x94 (every 8), +0xB8 and +0xC0 cleared (ClearRef (0x1FEF98)), +0x9C .. +0xB0,
// +0xC8, +0xD0, +0xD4 = 0 and +0xD8 = 1; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16CF08, Construct_16CF08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x694C20u);
    g.st32(obj + 0x34, 0x694BD8u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x44});
    for (uint32_t ref = obj + 0x4C; ref != obj + 0x9C; ref += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    for (uint32_t off = 0x9C; off <= 0xB0; off += 4)
        g.st32(obj + off, 0);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xB8});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xC0});
    g.st32(obj + 0xD8, 1);
    g.st32(obj + 0xC8, 0);
    g.st32(obj + 0xD0, 0);
    g.st32(obj + 0xD4, 0);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
