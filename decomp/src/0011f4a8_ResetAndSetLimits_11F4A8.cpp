// 0x11F4A8 ResetAndSetLimits_11F4A8(obj): func_12BB30 (0x12BB30)(obj), func_11F658 (0x11F658)(obj, 0), then
// obj->+0x2DA8 = 0xFF and obj->+0x2DA4 = 1; returns 0xFF
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11F4A8, ResetAndSetLimits_11F4A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x12BB30u);
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x11F658u);
    setReg(ctx, 3, 1);
    g.st32(static_cast<uint32_t>(obj) + 0x2DA8, 0xFF);
    g.st32(static_cast<uint32_t>(obj) + 0x2DA4, 1);
    ret(ctx, 0xFF);
}
