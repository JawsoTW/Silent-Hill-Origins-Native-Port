// 0x226DB0 RwImageCreate(width, height, depth) (RenderWare): takes an image from the image module's free list
// (RwEngineInstance + the offset in 0x6B3E90, free list at +0; memoryFuncs freeListAlloc with hint 0x30018), sets
// width (+4), height (+8), depth (+0xC), no palette (+0x14) or pixels (+0x18) and flags (+0) 0, and sets up its
// plugin data (0x24E560 RwPluginRegistryInitObject on the image registry 0x5C0418). Returns it, or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x226DB0, RwImageCreate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kModuleOffset = 0x6B3E90u, kImageRegistry = 0x5C0418u;
    const uint32_t width = arg(ctx, 0), height = arg(ctx, 1), depth = arg(ctx, 2);
    const uint32_t module = g.ld32(kModuleOffset) + rw_engine::kGlobals;
    setReg(ctx, 3, module);
    setReg(ctx, 7, rw_engine::kGlobals);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(module), 0x30018u});
    const uint64_t image = reg64(ctx, 2);
    if (image == 0)
        return ret(ctx, 0);
    const uint32_t i = static_cast<uint32_t>(image);
    g.st32(i + 4u, width);
    g.st32(i + 8u, height);
    g.st32(i + 0xCu, depth);
    g.st32(i + 0x14u, 0);
    g.st32(i + 0x18u, 0);
    g.st32(i + 0u, 0);
    setReg64(ctx, 5, image);
    call(rdram, ctx, runtime, 0x24E560u, {kImageRegistry});
    setReg64(ctx, 2, image);
    ctx->pc = reg(ctx, 31);
}
