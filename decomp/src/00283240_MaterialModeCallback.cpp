// 0x283240 MaterialModeCallback(object, a1, a2, mode): when the object's +0x18 has the 0x67E6E8 plugin data, corrects
// the given mode the way RefreshMaterialMode (0x283170) does (2 without plugin 0x120 -> 1, else 3 without plugin
// 0x12E -> 1) and applies it (0x2839A8(object, mode)). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x283240, MaterialModeCallback, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const uint64_t mode = reg64(ctx, 7);
    auto pluginMissing = [&](uint32_t id)
    {
        call(rdram, ctx, runtime, 0x2257D8u, {id});
        return reg64(ctx, 2) == ~0ull;
    };
    const uint32_t data = g.ld32(object + 0x18u);
    if (data == 0)
        return ret(ctx, 1);
    if (call(rdram, ctx, runtime, 0x282E70u, {data}) == 0)
        return ret(ctx, 1);
    uint64_t use = mode;
    if (pluginMissing(0x120) && use == 2u)
        use = 1;
    else if (pluginMissing(0x12E))
        use = mode != 3u ? mode : 1u;
    setReg64(ctx, 5, use);
    call(rdram, ctx, runtime, 0x2839A8u, {object});
    return ret(ctx, 1);
}
