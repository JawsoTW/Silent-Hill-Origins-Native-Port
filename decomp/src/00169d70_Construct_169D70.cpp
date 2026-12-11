// 0x169D70 Construct_169D70(obj): base constructor func_13C168 (0x13C168)(obj), vtables +0x3C = 0x694490 and
// +0x34 = 0x694448, the refs at +0x44, +0x4C, +0x54 cleared (ClearRef (0x1FEF98)), +0x5C = 2, +0x68 = 1,
// +0x60 = +0x64 = 0; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x169D70, Construct_169D70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x694490u);
    g.st32(obj + 0x34, 0x694448u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x4C});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x54});
    g.st32(obj + 0x5C, 2);
    g.st32(obj + 0x68, 1);
    g.st32(obj + 0x60, 0);
    g.st32(obj + 0x64, 0);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
