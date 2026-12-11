// 0x22A820 TextureDestroyInternal(texture) (RenderWare): destroys a texture outright. Holds an extra reference
// (refCount +0x54) while it tears down its plugin data (0x24E5F8 on the texture registry 0x5C0448), takes it out
// of its dictionary (+4; link next +8, prev +0xC) and destroys its raster (+0, 0x228388 RwRasterDestroy) and clears
// it, then drops that reference and gives the texture back to the texture free list (module at RwEngineInstance +
// the offset in 0x6B3EA0, free list +8) through memoryFuncs freeListFree. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x22A820, TextureDestroyInternal, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kModuleOffset = 0x6B3EA0u, kTextureRegistry = 0x5C0448u;
    const uint64_t texture = reg64(ctx, 4);
    const uint32_t t = static_cast<uint32_t>(texture);
    g.st32(t + 0x54u, g.ld32(t + 0x54u) + 1u);
    setReg64(ctx, 5, texture);
    call(rdram, ctx, runtime, 0x24E5F8u, {kTextureRegistry});
    if (g.ld32(t + 4u) != 0)
    {
        g.st32(g.ld32(t + 0xCu), g.ld32(t + 8u));
        g.st32(g.ld32(t + 8u) + 4u, g.ld32(t + 0xCu));
    }
    const uint32_t raster = g.ld32(t);
    if (raster != 0)
    {
        call(rdram, ctx, runtime, 0x228388u, {raster});
        g.st32(t, 0);
    }
    g.st32(t + 0x54u, g.ld32(t + 0x54u) - 1u);
    const uint32_t freeList = g.ld32(g.ld32(kModuleOffset) + rw_engine::kGlobals + 8u);
    setReg64(ctx, 5, texture);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {freeList});
    return ret(ctx, 1);
}
