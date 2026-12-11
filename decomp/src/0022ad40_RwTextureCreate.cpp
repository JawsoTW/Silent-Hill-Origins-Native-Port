// 0x22AD40 RwTextureCreate(raster) (RenderWare): takes a texture from the texture module's free list (module at
// RwEngineInstance + the offset in 0x6B3EA0, free list at +8; memoryFuncs freeListAlloc with hint 0x30006). If
// that works: raster (+0) = raster, dict (+4) = NULL, empty name (+0x10) and mask (+0x30), filterAddressing (+0x50)
// = 0x1101, refCount (+0x54) = 1, then its plugin data is set up (0x24E560 RwPluginRegistryInitObject on the
// texture registry 0x5C0448). Returns the texture or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x22AD40, RwTextureCreate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kModuleOffset = 0x6B3EA0u, kTextureRegistry = 0x5C0448u;
    const uint64_t raster = reg64(ctx, 4);
    const uint32_t module = g.ld32(kModuleOffset) + rw_engine::kGlobals;
    setReg(ctx, 3, module);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(module + 8u), 0x30006u});
    const uint64_t texture = reg64(ctx, 2);
    if (texture == 0)
        return ret(ctx, 0);
    const uint32_t t = static_cast<uint32_t>(texture);
    g.st32(t + 0u, static_cast<uint32_t>(raster));
    g.st32(t + 4u, 0);
    g.st8(t + 0x10u, 0);
    g.st8(t + 0x30u, 0);
    g.st32(t + 0x54u, 1);
    g.st32(t + 0x50u, 0x1101u);
    setReg(ctx, 2, 1);
    setReg(ctx, 3, 0x1101u);
    setReg64(ctx, 5, texture);
    call(rdram, ctx, runtime, 0x24E560u, {kTextureRegistry});
    setReg64(ctx, 2, texture);
    ctx->pc = reg(ctx, 31);
}
