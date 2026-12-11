// 0x10FBA8 Destroy_10FBA8(obj, flags): a destructor: vtables +0x3C = 0x68A318 and +0x34 = 0x68A338, the
// messages 0x6F8880, 0x6F8898, 0x6BF8C0, 0x6B4318, 0x6B4320, 0x6B4370 unregistered from obj + 0x38 (func_1FEC30
// (0x1FEC30)), func_1FEB08 (0x1FEB08)(0x6B4370), frees +0x48, +0x4C, +0x50 (func_2022E0 (0x2022E0)), then the base
// destructor func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10FBA8, Destroy_10FBA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x68A318u);
    g.st32(obj + 0x34, 0x68A338u);
    for (const uint32_t msg : {0x6F8880u, 0x6F8898u, 0x6BF8C0u, 0x6B4318u, 0x6B4320u, 0x6B4370u})
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, msg});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6B4370u});
    for (const uint32_t at : {0x48u, 0x4Cu, 0x50u})
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + at)});
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
