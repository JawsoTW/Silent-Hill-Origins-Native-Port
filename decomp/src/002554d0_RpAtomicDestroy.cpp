// 0x2554D0 RpAtomicDestroy(atomic) (RenderWare): tears down the atomic's plugin data (0x24E5F8
// RwPluginRegistryDeInitObject on the atomic registry 0x5C11E0), destroys its geometry (+0x14) if it has one
// (0x24CD58), detaches it from its frame (0x255408(atomic, NULL, NULL)), runs 0x22B618(atomic), then gives it back
// to the atomic free list (RwEngineInstance + the offset in 0x6B3FA8) through memoryFuncs freeListFree. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2554D0, RpAtomicDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kAtomicRegistry = 0x5C11E0u, kFreeListOffset = 0x6B3FA8u;
    const uint64_t atomic = reg64(ctx, 4);
    const uint32_t a = static_cast<uint32_t>(atomic);
    setReg64(ctx, 5, atomic);
    call(rdram, ctx, runtime, 0x24E5F8u, {kAtomicRegistry});
    const uint32_t geometry = g.ld32(a + 0x14u);
    setReg64(ctx, 6, 0);
    if (geometry != 0)
    {
        call(rdram, ctx, runtime, 0x24CD58u, {geometry});
        setReg64(ctx, 6, 0);
    }
    setReg64(ctx, 4, atomic);
    setReg64(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x255408u);
    setReg64(ctx, 4, atomic);
    call(rdram, ctx, runtime, 0x22B618u);
    const uint32_t freeList = g.ld32(rw_engine::kGlobals + g.ld32(kFreeListOffset));
    setReg64(ctx, 5, atomic);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {freeList});
    return ret(ctx, 1);
}
