// 0x17D520 Construct_17D520(obj): base constructor func_13C168 (0x13C168)(obj), +0x44 = 0, vtables +0x3C = 0x697468 and
// +0x34 = 0x697488, the ref at +0x48 cleared (ClearRef (0x1FEF98)), then func_1FE690 (0x1FE690)(0x6BF948, 0x697430,
// 0x697440) and func_1FE690(0x6BF950, 0x697448, 0x697458); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17D520, Construct_17D520, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x3C, 0x697468u);
    g.st32(obj + 0x34, 0x697488u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x48});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BF948u, 0x697430u, 0x697440u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BF950u, 0x697448u, 0x697458u});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
