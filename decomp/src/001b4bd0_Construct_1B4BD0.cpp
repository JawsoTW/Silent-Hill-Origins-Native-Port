// 0x1B4BD0 Construct_1B4BD0(obj): clears +0..+0xC and +0x14..+0x1C, +0x38 = 35.0f, vtable 0x69C380 at +0x3C, and
// 0xC bytes at +0x20 and at +0x2C (0x3124F4). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B4BD0, Construct_1B4BD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = 35.0f;
    for (uint32_t off : {0x0u, 0x4u, 0x8u, 0xCu, 0x14u, 0x18u, 0x1Cu})
        g.st32(obj + off, 0);
    g.stf(obj + 0x38u, 35.0f);
    g.st32(obj + 0x3Cu, 0x69C380u);
    setReg(ctx, 2, 0x69C380u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x20u, 0, 0xCu});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2Cu, 0, 0xCu});
    ret(ctx, obj);
}
