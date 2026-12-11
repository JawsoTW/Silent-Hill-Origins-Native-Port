// 0x283170 RefreshMaterialMode(object): picks the object's mode: 2 when plugin 0x120 is registered (0x2257D8 gives
// its offset, -1 = none) and the object's byte at its offset (0x255F90) is set, else 1; then, when the object's
// +0x18 has the 0x67E6E8 plugin data (GetPluginSlot67E6E8), corrects the mode (mode 2 without plugin 0x120 becomes 1;
// otherwise mode 3 without plugin 0x12E becomes 1) and applies it (0x2839A8(object, mode)). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x283170, RefreshMaterialMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    auto pluginMissing = [&](uint32_t id)
    {
        call(rdram, ctx, runtime, 0x2257D8u, {id});
        return reg64(ctx, 2) == ~0ull;
    };
    uint32_t mode = 1;
    if (!pluginMissing(0x120))
    {
        const uint32_t offset = call(rdram, ctx, runtime, 0x255F90u, {0x120});
        if (g.ld8(object + offset) != 0)
            mode = 2;
    }
    const uint32_t data = g.ld32(object + 0x18u);
    if (data == 0)
        return ret(ctx, 1);
    if (call(rdram, ctx, runtime, 0x282E70u, {data}) == 0)
        return ret(ctx, 1);
    uint32_t use = mode;
    if (pluginMissing(0x120) && use == 2u)
        use = 1;
    else if (pluginMissing(0x12E))
        use = mode != 3u ? mode : 1u;
    call(rdram, ctx, runtime, 0x2839A8u, {object, use});
    return ret(ctx, 1);
}
