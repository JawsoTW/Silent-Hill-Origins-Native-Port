// 0x172C88 Construct_172C88(obj): base Construct_176030 (0x176030)(obj), vtables +0x3C = 0x695970 and +0x34 =
// 0x695990, the refs +0x5C, +0x64 .. +0x84 (every 8) and +0x8C cleared (ClearRef (0x1FEF98)), func_1727F0
// (0x1727F0)(obj), the 0x14 bytes at +0x94 cleared (memset (0x3124F4)), SetChildOn_15C (0x1B28A0)(the world at the
// word 0x339168, 0xF); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x172C88, Construct_172C88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x176030u);
    g.st32(obj + 0x3C, 0x695970u);
    g.st32(obj + 0x34, 0x695990u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x5C});
    for (uint32_t ref = obj + 0x64; ref != obj + 0x8C; ref += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x8C});
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x1727F0u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x94, 0, 0x14});
    call(rdram, ctx, runtime, 0x1B28A0u, {g.ld32(0x339168u), 0xF});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
