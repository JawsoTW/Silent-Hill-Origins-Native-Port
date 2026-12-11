// 0x2385A0 RegisterPlugins2385A0(): registers three plugins (0x228478(0x5C, 0x40C) -> offset at 0x6B416C,
// 0x2251C0(0xD8, 0x40C) -> 0x6B4170, 0x22B1E8(0, 0x110) -> 0x6B3F28), then the stream callbacks for 0x110
// (0x223240(0x110, 0x231698, 0x231710, 0x231768), result again at 0x6B3F28). Stops at the first negative
// result. Returns 1 when all worked, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2385A0, RegisterPlugins2385A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x228478u, {0x5C, 0x40C, 0, 0, 0}));
    g.st32(0x6B416Cu, static_cast<uint32_t>(r));
    if (r < 0)
        return ret(ctx, 0);
    r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x2251C0u, {0xD8, 0x40C, 0, 0, 0}));
    g.st32(0x6B4170u, static_cast<uint32_t>(r));
    if (r < 0)
        return ret(ctx, 0);
    r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x22B1E8u, {0, 0x110, 0, 0, 0}));
    g.st32(0x6B3F28u, static_cast<uint32_t>(r));
    if (r < 0)
        return ret(ctx, 0);
    r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x223240u, {0x110, 0x231698u, 0x231710u, 0x231768u}));
    g.st32(0x6B3F28u, static_cast<uint32_t>(r));
    return ret(ctx, r >= 0 ? 1 : 0);
}
