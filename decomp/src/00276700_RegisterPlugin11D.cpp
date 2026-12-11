// 0x276700: registers plugin 0x11D (its offsets go to gp-0x7834 / -0x7830 / -0x7828 / -0x782C): 0x225798(4, 0x11D,
// 0x276868, 0x276890) (must be > 0), 0x255E78(4, 0x11D, 0x276B30, 0, 0) (> 0), 0x25B7A8(4, 0x11D, 0x2768F0,
// 0x2768A8, 0) (>= 0), 0x25B7F0(0x11D, 0x2769A8, 0x276930, 0x276900) (>= 0), 0x256C90(4, 0x11D, 0x2768F0, 0x2768A8,
// 0) (>= 0), then gives 1 when 0x256CD8(0x11D, 0x2769A8, 0x276930, 0x276900) is >= 0. Any failure gives 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x276700, RegisterPlugin11D, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kId = 0x11Du;
    const uint32_t gp = reg(ctx, 28);
    int32_t v = static_cast<int32_t>(call(rdram, ctx, runtime, 0x225798u, {4, kId, 0x276868u, 0x276890u}));
    g.st32(gp - 0x7834u, static_cast<uint32_t>(v));
    if (v <= 0)
        return ret(ctx, 0);
    v = static_cast<int32_t>(call(rdram, ctx, runtime, 0x255E78u, {4, kId, 0x276B30u, 0, 0}));
    g.st32(gp - 0x7830u, static_cast<uint32_t>(v));
    if (v <= 0)
        return ret(ctx, 0);
    v = static_cast<int32_t>(call(rdram, ctx, runtime, 0x25B7A8u, {4, kId, 0x2768F0u, 0x2768A8u, 0}));
    g.st32(gp - 0x7828u, static_cast<uint32_t>(v));
    if (v < 0)
        return ret(ctx, 0);
    if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x25B7F0u, {kId, 0x2769A8u, 0x276930u, 0x276900u})) < 0)
        return ret(ctx, 0);
    v = static_cast<int32_t>(call(rdram, ctx, runtime, 0x256C90u, {4, kId, 0x2768F0u, 0x2768A8u, 0}));
    g.st32(gp - 0x782Cu, static_cast<uint32_t>(v));
    if (v < 0)
        return ret(ctx, 0);
    v = static_cast<int32_t>(call(rdram, ctx, runtime, 0x256CD8u, {kId, 0x2769A8u, 0x276930u, 0x276900u}));
    return ret(ctx, v >= 0 ? 1u : 0u);
}
