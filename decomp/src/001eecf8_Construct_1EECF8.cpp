// 0x1EECF8 Construct_1EECF8(obj): 0x1EE9F0(obj); +0 = 0x2552E0(), +4 = 0x226248(), 0x255FC0(+0, +4); +8 = (+4)+0x10 is
// set to the identity rotation (no translation) and its flags +0xC |= 0x20003; 0x17B9D8(*0x33870C, +0,
// (*0x33870C)+0xC), 0x1DCE70(+0, obj); +0xC = 0, +0x10 = 5, +0x14 = 1. Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EECF8, Construct_1EECF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1EE9F0u, {obj});
    const uint32_t model = call(rdram, ctx, runtime, 0x2552E0u, {});
    g.st32(obj, model);
    const uint32_t frame = call(rdram, ctx, runtime, 0x226248u, {});
    g.st32(obj + 4u, frame);
    call(rdram, ctx, runtime, 0x255FC0u, {g.ld32(obj), frame});
    const uint32_t base = g.ld32(obj + 4u);
    g.st32(obj + 8u, base + 0x10u);
    g.stf(base + 0x10u + 0x14u, 1.0f);
    g.stf(base + 0x10u + 0x28u, 1.0f);
    g.stf(base + 0x10u, 1.0f);
    uint32_t mtx = g.ld32(obj + 8u);
    for (uint32_t off : {0x4u, 0x10u, 0x8u})
        g.stf(mtx + off, 0.0f);
    mtx = g.ld32(obj + 8u);
    for (uint32_t off : {0x18u, 0x24u, 0x20u})
        g.stf(mtx + off, 0.0f);
    mtx = g.ld32(obj + 8u);
    for (uint32_t off : {0x30u, 0x38u, 0x34u})
        g.stf(mtx + off, 0.0f);
    mtx = g.ld32(obj + 8u);
    g.st32(mtx + 0xCu, g.ld32(mtx + 0xCu) | 0x20003u);
    const uint32_t view = g.ld32(0x33870Cu);
    call(rdram, ctx, runtime, 0x17B9D8u, {view, g.ld32(obj), g.ld32(view + 0xCu)});
    call(rdram, ctx, runtime, 0x1DCE70u, {g.ld32(obj), obj});
    ctx->f[0] = 5.0f;
    g.stf(obj + 0xCu, 0.0f);
    g.stf(obj + 0x14u, 1.0f);
    g.stf(obj + 0x10u, 5.0f);
    ret(ctx, obj);
}
