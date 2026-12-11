// 0x2677B0 FreeEntryArray14(array): the array holds entries of 0x14 bytes (data +0, count +4, re-read each step).
// For each entry with something at +0x10, releases it with 0x249198; then frees the data (memoryFuncs rwfree) and
// zeroes the four header words. Returns what the free returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2677B0, FreeEntryArray14, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t array = arg(ctx, 0);
    for (uint32_t i = 0; i < g.ld32(array + 4u); ++i)
    {
        const uint32_t held = g.ld32(g.ld32(array) + 0x14u * i + 0x10u);
        if (held != 0)
            call(rdram, ctx, runtime, 0x249198u, {held});
    }
    setReg(ctx, 2, rw_engine::kGlobals);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {g.ld32(array)});
    g.st32(array + 0xCu, 0);
    g.st32(array + 8u, 0);
    g.st32(array + 4u, 0);
    g.st32(array + 0u, 0);
    ctx->pc = reg(ctx, 31);
}
