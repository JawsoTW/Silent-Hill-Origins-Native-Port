// 0x225A70 StartEngine225A70(): sends event 2 to the device (0x225678(engine globals + 0x10, 2, 0, 0, 0)); if that
// fails returns 0. Then 0x24E560(0x5C02E8, engine globals): on failure sends event 3 and returns 0; on success calls
// 0x227FD8(globals + 0x10) with f12 = the float at globals + 0x10, sends event 0x11, sets the engine state (globals
// + 0x124) to 3 and returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x225A70, StartEngine225A70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint32_t device = rw_engine::kGlobals + 0x10;
    call(rdram, ctx, runtime, 0x225678u, {device, 2, 0, 0, 0});
    if (reg64(ctx, 2) == 0)
    {
        setReg(ctx, 4, 0x5C0000);
        return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x24E560u, {0x5C02E8u, rw_engine::kGlobals});
    if (reg64(ctx, 2) == 0)
    {
        call(rdram, ctx, runtime, 0x225678u, {device, 3, 0, 0, 0});
        return ret(ctx, 0);
    }
    ctx->f[12] = g.ldf(rw_engine::kGlobals + 0x10);
    call(rdram, ctx, runtime, 0x227FD8u, {device});
    call(rdram, ctx, runtime, 0x225678u, {device, 0x11, 0, 0, 0});
    setReg(ctx, 3, 3);
    g.st32(rw_engine::kGlobals + 0x124, 3);
    ret(ctx, 1);
}
