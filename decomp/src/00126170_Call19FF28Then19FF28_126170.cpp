// 0x126170 Call19FF28Then19FF28_126170(obj): 0x19FF28(obj + 0x320, obj + 0xD2C, 0), then 0x19FF28(obj + 0x320, obj +
// 0xD34, 0), then 0x19FF28(obj + 0x320, obj + 0xD3C, 0), then 0x19FF28(obj + 0x320, obj + 0xD44, 0), then f12 =
// obj->+0xB30 (float), then 0x1A00B8(obj + 0x320, obj + 0xD4C), then f12 = 0.0f, then 0x1A00B8(obj + 0x320, obj +
// 0xD54), then f12 = 0.0f, then 0x1A00B8(obj + 0x320, obj + 0xD5C), then 0x19FF28(obj + 0x320, obj + 0xD7C, 0), then
// 0x19FF28(obj + 0x320, obj + 0xD84, 0), then 0x19FF28(obj + 0x320, obj + 0xDB4, obj->+0xDEC); returns what the last
// call returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126170, Call19FF28Then19FF28_126170, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xD2C, 0});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xD34, 0});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xD3C, 0});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xD44, 0});
    const float t1 = g.ldf(obj + 0xB30);
    ctx->f[12] = t1;
    call(rdram, ctx, runtime, 0x1A00B8u, {obj + 0x320, obj + 0xD4C});
    ctx->f[12] = 0.0f;
    call(rdram, ctx, runtime, 0x1A00B8u, {obj + 0x320, obj + 0xD54});
    ctx->f[12] = 0.0f;
    call(rdram, ctx, runtime, 0x1A00B8u, {obj + 0x320, obj + 0xD5C});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xD7C, 0});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xD84, 0});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xDB4, g.ld32(obj + 0xDEC)});
    retVoid(ctx);
}
