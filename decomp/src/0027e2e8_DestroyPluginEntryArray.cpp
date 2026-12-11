// 0x27E2E8 DestroyPluginEntryArray(object): the object's plugin slot (at the offset in gp-0x7810) holds a block
// {count +0, entries +4}. Releases each entry with 0x27E380(object, index) (count re-read each step), frees the
// entries and the block (memoryFuncs rwfree) and clears the slot. Returns object.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x27E2E8, DestroyPluginEntryArray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 4);
    const uint32_t slot = static_cast<uint32_t>(object) + g.ld32(reg(ctx, 28) - 0x7810u);
    const uint32_t block = g.ld32(slot);
    if (g.ld32(block) != 0)
    {
        uint32_t i = 0;
        do
        {
            setReg64(ctx, 4, object);
            setReg(ctx, 5, i);
            call(rdram, ctx, runtime, 0x27E380u);
            ++i;
        } while (i < g.ld32(block));
        setReg(ctx, 5, i); // a1 = the final index, as the game leaves it
    }
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {g.ld32(block + 4u)});
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {block});
    g.st32(slot, 0);
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
