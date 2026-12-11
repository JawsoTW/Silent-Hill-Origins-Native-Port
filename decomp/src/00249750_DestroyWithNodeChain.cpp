// 0x249750 DestroyWithNodeChain(object): NULL does nothing. Otherwise frees the object's buffer (+0xC, memoryFuncs
// rwfree) if it has one and clears it, destroys each node on its chain (first +4, next at node+8, read before
// each call) with 0x249400, then frees the object itself; returns what that free returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x249750, DestroyWithNodeChain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(object);
    if (object == 0)
    {
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t buffer = g.ld32(o + 0xCu);
    if (buffer != 0)
    {
        setReg(ctx, 2, rw_engine::kGlobals);
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {buffer});
        g.st32(o + 0xCu, 0);
    }
    for (uint32_t node = g.ld32(o + 4u); node != 0;)
    {
        const uint32_t next = g.ld32(node + 8u);
        call(rdram, ctx, runtime, 0x249400u, {node});
        node = next;
    }
    setReg64(ctx, 4, object);
    setReg(ctx, 3, rw_engine::kGlobals);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree));
    ctx->pc = reg(ctx, 31);
}
