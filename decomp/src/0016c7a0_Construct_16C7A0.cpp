// 0x16C7A0 Construct_16C7A0(obj): base constructor func_13C168 (0x13C168)(obj), +0x44 = 0, vtables +0x3C =
// 0x694A08 and +0x34 = 0x694A28, the refs at +0x48, +0x50, +0xFC, +0x104 cleared (ClearRef (0x1FEF98)),
// +0xF4 = +0xF0 = 1; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16C7A0, Construct_16C7A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x3C, 0x694A08u);
    g.st32(obj + 0x34, 0x694A28u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x48});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x50});
    g.st32(obj + 0xF4, 1);
    g.st32(obj + 0xF0, 1);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xFC});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x104});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
