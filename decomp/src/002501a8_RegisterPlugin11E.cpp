// 0x2501A8 RegisterPlugin11E(): registers plugin 0x11E: 0x225798(0, 0x11E, 0x24FAE8, 0x24FBC0), then
// 0x226890(8, 0x11E, 0x24FC00, 0x24FC20, 0x24FCB8) whose result (the plugin offset) goes to 0x6B41A0, then
// 0x222E58(0x11E, 0x24FF28, 0x24FDC0, 0x250138). Returns 1 when all worked (offset not negative), else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2501A8, RegisterPlugin11E, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x225798u, {0, 0x11E, 0x24FAE8u, 0x24FBC0u});
    setReg(ctx, 6, 0x250000);
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
        return ret(ctx, 0);
    const uint32_t offset = call(rdram, ctx, runtime, 0x226890u, {8, 0x11E, 0x24FC00u, 0x24FC20u, 0x24FCB8u});
    g.st32(0x6B41A0u, offset);
    call(rdram, ctx, runtime, 0x222E58u, {0x11E, 0x24FF28u, 0x24FDC0u, 0x250138u});
    setReg(ctx, 3, 0);
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
        return ret(ctx, 0);
    const uint32_t ok = static_cast<int32_t>(g.ld32(0x6B41A0u)) < 0 ? 0 : 1;
    setReg(ctx, 3, ok);
    ret(ctx, ok);
}
