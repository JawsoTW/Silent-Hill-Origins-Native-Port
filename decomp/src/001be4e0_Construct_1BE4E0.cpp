// 0x1BE4E0 Construct_1BE4E0(obj): clears +0, +4, +0x2C..+0x34 and +0x50..+0x68, vtable 0x69D6E8 at +0x6C, 0x10
// bytes at +0x1C set to 6, 0x14 bytes at +8 and 0xA at +0x3C cleared (0x3124F4). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BE4E0, Construct_1BE4E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t off : {0x0u, 0x4u, 0x2Cu, 0x30u, 0x34u, 0x50u, 0x54u, 0x58u, 0x5Cu, 0x60u, 0x64u, 0x68u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x6Cu, 0x69D6E8u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x1Cu, 6, 0x10u});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 8u, 0, 0x14u});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x3Cu, 0, 0xAu});
    ret(ctx, obj);
}
