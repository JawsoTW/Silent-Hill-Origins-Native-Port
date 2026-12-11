// 0x194FC8 FreeBuffersAndDelete_194FC8(obj): frees obj->+4, +0x24 and +0x28 when set (the free hook at the word
// 0x7310D4), then func_2022E0 (0x2022E0)(obj)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x194FC8, FreeBuffersAndDelete_194FC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    for (const uint32_t field : {4u, 0x24u, 0x28u})
    {
        const uint32_t buffer = g.ld32(obj + field);
        setReg(ctx, 3, 0x730000u);
        if (buffer != 0)
        {
            const uint32_t freeFn = g.ld32(0x7310D4u);
            setReg(ctx, 2, freeFn);
            call(rdram, ctx, runtime, freeFn, {buffer});
        }
    }
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
