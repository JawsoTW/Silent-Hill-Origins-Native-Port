// 0x25C730 RpWorldDestroy(world) (RenderWare): takes the world off the module's list (0x25C408), releases its
// sectors' data (0x25C498), clears its material list (+0x10, 0x2580C8), destroys its BSP tree from the root (+0x1C,
// if any) with 0x25BC40 when flags (+3) bit 1 is set, else with 0x25BD50, tears down its plugin data (0x24E5F8 on the
// world registry 0x5C1298) and frees it (memoryFuncs rwfree). Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25C730, RpWorldDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kWorldRegistry = 0x5C1298u;
    const uint64_t world = reg64(ctx, 4);
    const uint32_t w = static_cast<uint32_t>(world);
    call(rdram, ctx, runtime, 0x25C408u);
    setReg64(ctx, 4, world);
    call(rdram, ctx, runtime, 0x25C498u);
    call(rdram, ctx, runtime, 0x2580C8u, {w + 0x10u});
    const uint32_t root = g.ld32(w + 0x1Cu);
    setReg(ctx, 4, root);
    if (root != 0)
        call(rdram, ctx, runtime, (g.ld8(w + 3u) & 1u) ? 0x25BC40u : 0x25BD50u);
    setReg64(ctx, 5, world);
    call(rdram, ctx, runtime, 0x24E5F8u, {kWorldRegistry});
    setReg(ctx, 3, 0x730000u);
    setReg64(ctx, 4, world);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree));
    return ret(ctx, 1);
}
