// 0x288A98 FreeChunkChain(chunk): frees a chain of chunks (next at +0x14, read first): each one's buffer (+0), if
// any, goes back through 0x24A4C8 when its size field (+4) is -1, else through memoryFuncs rwfree; the buffer
// pointer is cleared and the chunk goes back to the free list at 0x7068D4 (memoryFuncs freeListFree); then the
// rest of the chain. Returns 1 for a chunk, 0 for NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x288A98, FreeChunkChain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kChunkFreeList = 0x7068D4u;
    const uint64_t chunk = reg64(ctx, 4);
    if (chunk == 0)
        return ret(ctx, 0);
    const uint32_t c = static_cast<uint32_t>(chunk);
    const uint32_t buffer = g.ld32(c), next = g.ld32(c + 0x14u);
    if (buffer != 0)
    {
        setReg(ctx, 4, buffer);
        if (g.ld32(c + 4u) == 0xFFFFFFFFu)
            call(rdram, ctx, runtime, 0x24A4C8u);
        else
            call(rdram, ctx, runtime, g.ld32(rw_engine::kFree));
    }
    setReg(ctx, 3, rw_engine::kGlobals);
    g.st32(c, 0);
    setReg64(ctx, 5, chunk);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {g.ld32(kChunkFreeList)});
    call(rdram, ctx, runtime, 0x288A98u, {next});
    return ret(ctx, 1);
}
