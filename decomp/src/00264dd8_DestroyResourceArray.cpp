// 0x264DD8 DestroyResourceArray(array): the array is {count +0, entries from +4}. From the last entry to the first,
// each non-NULL entry that is idle (+0 and +4 both 0) is finished with 0x263888 and freed with 0x24CD58
// ResourceEntryFree; a busy one only has +0x10 cleared. Then the array is freed (memoryFuncs rwfree); returns what
// that returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x264DD8, DestroyResourceArray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t array = reg64(ctx, 4);
    const uint32_t a = static_cast<uint32_t>(array);
    const uint32_t count = g.ld32(a);
    setReg(ctx, 2, count);
    for (uint32_t i = count; i != 0; --i)
    {
        setReg(ctx, 2, i - 1u);
        const uint32_t entry = g.ld32(a + 4u * i);
        if (entry == 0)
            continue;
        if (g.ld32(entry) != 0 || g.ld32(entry + 4u) != 0)
        {
            g.st32(entry + 0x10u, 0);
            setReg(ctx, 2, i - 1u);
            continue;
        }
        call(rdram, ctx, runtime, 0x263888u, {entry});
        call(rdram, ctx, runtime, 0x24CD58u, {entry});
        setReg(ctx, 2, i - 1u);
    }
    setReg(ctx, 2, rw_engine::kGlobals);
    setReg64(ctx, 4, array);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree));
    ctx->pc = reg(ctx, 31);
}
