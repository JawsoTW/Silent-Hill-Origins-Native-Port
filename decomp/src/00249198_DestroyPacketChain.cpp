// 0x249198 DestroyPacketChain(chain): NULL does nothing (v0 is left as it was). Otherwise releases each of its
// count (+4) 0x28-byte packets (array +8) with 0x248BE0(packet, chain), clears +8, frees the buffer at +0x20 (engine
// free hook) and clears +0x20 / +0x24, then returns chain to the free list in the engine-globals word at the offset
// in 0x6B4190 (RwFreeList free hook 0x7310E4), whose result it returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x249198, DestroyPacketChain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60);
    const uint32_t chain = arg(ctx, 0);
    if (chain == 0)
    {
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t count = g.ld32(chain + 4);
    uint32_t packet = g.ld32(chain + 8);
    if (count != 0)
    {
        uint32_t i = 0;
        do
        {
            call(rdram, ctx, runtime, 0x248BE0u, {packet, chain});
            ++i;
            packet += 0x28;
        } while (i < count);
    }
    const uint32_t buffer = g.ld32(chain + 0x20);
    g.st32(chain + 8, 0);
    if (buffer != 0)
    {
        const uint32_t fn = g.ld32(rw_engine::kFree);
        setReg(ctx, 3, rw_engine::kGlobals);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {buffer});
        g.st32(chain + 0x20, 0);
        g.st32(chain + 0x24, 0);
    }
    const uint32_t slot = g.ld32(0x6B4190u) + rw_engine::kGlobals;
    setReg(ctx, 3, slot);
    const uint32_t fn = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {g.ld32(slot), chain});
    ctx->pc = reg(ctx, 31);
}
