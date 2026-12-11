// 0x2557E0 DestroyPluginObject2557E0(object): unlinks the object from the list at 0x5C11F8 (0x24E5F8), runs its
// three plugin destructor passes (0x255168 / 0x255260 / 0x2551E0, callbacks 0x2548E8 / 0x254850 / 0x254890), frees
// its +4 block (0x226498) when there is one and gives the object back to its free list (module offset at 0x6B3FA8,
// read as gp-0x70C8 when there was no block; +4). Always 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2557E0, DestroyPluginObject2557E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    const uint32_t object = arg(ctx, 0);
    const uint64_t object64 = reg64(ctx, 4); // the game passes its whole register copy on
    setReg(ctx, 4, 0x5C11F8u);
    setReg64(ctx, 5, object64);
    call(rdram, ctx, runtime, 0x24E5F8u, {});
    const uint32_t passes[][2] = {{0x255168u, 0x2548E8u}, {0x255260u, 0x254850u}, {0x2551E0u, 0x254890u}};
    for (const auto& pass : passes)
    {
        setReg64(ctx, 4, object64);
        setReg(ctx, 5, pass[1]);
        setReg(ctx, 6, 0);
        call(rdram, ctx, runtime, pass[0], {});
    }
    // the module offset: the same word, read through gp (gp-0x70C8, in the branch's delay slot) when there is no
    // block, by its address 0x6B3FA8 after freeing one
    const uint32_t block = g.ld32(object + 4u);
    uint32_t offset = g.ld32(reg(ctx, 28) - 0x70C8u);
    if (block != 0)
    {
        call(rdram, ctx, runtime, 0x226498u, {block});
        offset = g.ld32(0x6B3FA8u);
    }
    const uint32_t module = rw_engine::kGlobals + offset;
    setReg(ctx, 3, module);
    setReg(ctx, 4, g.ld32(module + 4u));
    setReg64(ctx, 5, object64);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {});
    return ret(ctx, 1);
}
