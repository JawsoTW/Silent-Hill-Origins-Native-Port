// 0x257D20 RpMaterialDestroy(material) (RenderWare): drops one reference (refCount, halfword +0x18). The last one
// tears down its plugin data (0x24E5F8 RwPluginRegistryDeInitObject on the material registry 0x5C1240), clears its
// texture (0x257DA8 RpMaterialSetTexture(material, NULL)) and gives it back to the material free list
// (RwEngineInstance + the offset in 0x6B3FC8) through memoryFuncs freeListFree. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x257D20, RpMaterialDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kMaterialRegistry = 0x5C1240u, kFreeListOffset = 0x6B3FC8u;
    const uint64_t material = reg64(ctx, 4);
    const uint32_t m = static_cast<uint32_t>(material);
    const uint16_t refCount = g.ld16(m + 0x18u);
    if (static_cast<int16_t>(refCount) != 1)
    {
        g.st16(m + 0x18u, static_cast<uint16_t>(refCount - 1u));
        setReg(ctx, 3, 1);
        return ret(ctx, 1);
    }
    setReg64(ctx, 5, material);
    call(rdram, ctx, runtime, 0x24E5F8u, {kMaterialRegistry});
    setReg64(ctx, 4, material);
    setReg64(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x257DA8u);
    const uint32_t freeListSlot = g.ld32(kFreeListOffset) + rw_engine::kGlobals;
    setReg64(ctx, 5, material);
    setReg(ctx, 6, freeListSlot);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {g.ld32(freeListSlot)});
    return ret(ctx, 1);
}
