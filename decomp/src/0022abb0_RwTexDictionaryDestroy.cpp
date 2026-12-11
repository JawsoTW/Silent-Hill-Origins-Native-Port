// 0x22ABB0 RwTexDictionaryDestroy(dict) (RenderWare): stops it being the current dictionary (module +0x10, module
// at RwEngineInstance + the offset in 0x6B3EA0) if it is, destroys all its textures (0x22AC58
// RwTexDictionaryForAllTextures with the callback 0x22ADD0), tears down its plugin data (0x24E5F8 on the dictionary
// registry 0x5C0460), takes it off the module's list (link next +0x10, prev +0x14) and gives it back to the
// dictionary free list (module +0xC) through memoryFuncs freeListFree. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x22ABB0, RwTexDictionaryDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kModuleOffset = 0x6B3EA0u, kDictRegistry = 0x5C0460u;
    const uint64_t dict = reg64(ctx, 4);
    const uint32_t d = static_cast<uint32_t>(dict);
    const uint32_t module = g.ld32(kModuleOffset) + rw_engine::kGlobals;
    setReg(ctx, 2, module);
    setReg(ctx, 3, g.ld32(module + 0x10u));
    if (g.ld32(module + 0x10u) == d)
        g.st32(module + 0x10u, 0);
    setReg64(ctx, 4, dict);
    call(rdram, ctx, runtime, 0x22AC58u, {d, 0x22ADD0u, 0u});
    setReg64(ctx, 5, dict);
    call(rdram, ctx, runtime, 0x24E5F8u, {kDictRegistry});
    g.st32(g.ld32(d + 0x14u), g.ld32(d + 0x10u));
    g.st32(g.ld32(d + 0x10u) + 4u, g.ld32(d + 0x14u));
    const uint32_t freeList = g.ld32(g.ld32(kModuleOffset) + rw_engine::kGlobals + 0xCu);
    setReg64(ctx, 5, dict);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {freeList});
    return ret(ctx, 1);
}
