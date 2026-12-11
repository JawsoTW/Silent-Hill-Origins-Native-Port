// 0x282CB8 RegisterPlugin116(): registers RenderWare plugin 0x116 with its callbacks: on the engine (0x225798:
// size 0, constructor 0x282F28, destructor 0x283018; offset kept at 0x67E6E0), on atomics (0x255E78: 4 bytes,
// 0x283118 / 0x283130 / 0x283150; offset at 0x67E6E4) with stream callbacks (0x255F08: 0x2828D8 / 0x283370 /
// 0x283378), an always callback (0x255F40: 0x283170) and a rights callback (0x255F68: 0x283240), and on clumps
// (0x256C90: 4 bytes, 0x283088 / 0x2830A0 / 0x283110; offset at 0x67E6E8) with stream callbacks (0x256CD8: 0x282790
// / 0x282660 / 0x2832E0). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x282CB8, RegisterPlugin116, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kOffsets = 0x67E6E0u, kPlugin = 0x116u;
    g.st32(kOffsets, call(rdram, ctx, runtime, 0x225798u, {0, kPlugin, 0x282F28u, 0x283018u}));
    g.st32(kOffsets + 4u, call(rdram, ctx, runtime, 0x255E78u, {4, kPlugin, 0x283118u, 0x283130u, 0x283150u}));
    call(rdram, ctx, runtime, 0x255F08u, {kPlugin, 0x2828D8u, 0x283370u, 0x283378u});
    call(rdram, ctx, runtime, 0x255F40u, {kPlugin, 0x283170u});
    call(rdram, ctx, runtime, 0x255F68u, {kPlugin, 0x283240u});
    g.st32(kOffsets + 8u, call(rdram, ctx, runtime, 0x256C90u, {4, kPlugin, 0x283088u, 0x2830A0u, 0x283110u}));
    call(rdram, ctx, runtime, 0x256CD8u, {kPlugin, 0x282790u, 0x282660u, 0x2832E0u});
    return ret(ctx, 1);
}
