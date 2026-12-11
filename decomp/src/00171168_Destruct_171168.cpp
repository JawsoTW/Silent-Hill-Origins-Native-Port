// 0x171168 Destruct_171168(obj, flags): vtables +0x3C = 0x695448 and +0x34 = 0x695468; frees the ten buffers at
// +0x12C ... +0x150 that are set (func_2022E0 (0x2022E0)) and clears them; then the base func_171A28 (0x171A28)(obj,
// flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x171168, Destruct_171168, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x695448u);
    g.st32(obj + 0x34, 0x695468u);
    for (uint32_t i = 0; i < 10; ++i)
    {
        const uint32_t slot = obj + 0x12C + i * 4;
        const uint32_t buffer = g.ld32(slot);
        if (buffer != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {buffer});
            g.st32(slot, 0);
        }
    }
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x171A28u);
    retVoid(ctx);
}
