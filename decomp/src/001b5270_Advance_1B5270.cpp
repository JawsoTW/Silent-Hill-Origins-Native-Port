// 0x1B5270 Advance_1B5270(obj): more = 0x17E5F0(obj+0x264 - 1); method 0x124 (vtable at +0x258); with more: methods
// 0x11C and 0x114, 0x1B5310(obj) and +0x268 = 0; without: +0x268 = 1, 0x1B53D0(obj) and 0x1B87E0(obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B5270, Advance_1B5270, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    auto method = [&](uint32_t off)
    {
        const uint32_t vt = g.ld32(obj + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + off + 4u),
             {obj + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + off))))});
    };
    call(rdram, ctx, runtime, 0x17E5F0u, {g.ld32(obj + 0x264u) - 1u});
    const uint64_t more = reg64(ctx, 2);
    method(0x120u);
    if (more != 0)
    {
        method(0x118u);
        method(0x110u);
        call(rdram, ctx, runtime, 0x1B5310u, {obj});
        g.st32(obj + 0x268u, 0);
    }
    else
    {
        g.st32(obj + 0x268u, 1);
        call(rdram, ctx, runtime, 0x1B53D0u, {obj});
        call(rdram, ctx, runtime, 0x1B87E0u, {obj});
    }
    retVoid(ctx);
}
