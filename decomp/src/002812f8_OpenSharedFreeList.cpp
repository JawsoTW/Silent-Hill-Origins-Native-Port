// 0x2812F8 OpenSharedFreeList(instance): reference-counted open of a shared free list (globals 0x67E690: +4 count,
// +8 list). The first user creates it (0x24C338 RwFreeListCreate(0x90, gp - 0x77DC, 16, gp - 0x77D8, 0x705968,
// hint 0x40120)) and runs 0x281830; 0 when either fails. Returns instance.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2812F8, OpenSharedFreeList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kGlobals = 0x67E690u;
    const uint32_t instance = arg(ctx, 0);
    if (g.ld32(kGlobals + 4u) == 0)
    {
        const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                                   {0x90, g.ld32(reg(ctx, 28) - 0x77DCu), 0x10, g.ld32(reg(ctx, 28) - 0x77D8u),
                                    0x705968u, 0x40120});
        g.st32(kGlobals + 8u, list);
        if (list == 0)
            return ret(ctx, 0);
        if (call(rdram, ctx, runtime, 0x281830u) == 0)
            return ret(ctx, 0);
    }
    g.st32(kGlobals + 4u, g.ld32(kGlobals + 4u) + 1u);
    return ret(ctx, instance);
}
