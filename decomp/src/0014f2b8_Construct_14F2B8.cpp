// 0x14F2B8 Construct_14F2B8(obj): +0 = 1, the vtable 0x692268 (+4), +0x8 to +0x14 = 0 and the floats +0x20 to
// +0x28 = 0.0f; the classes 0x6BEFC0, 0x6BEFC8 and 0x6BEFB8 are registered (func_1FE690 (0x1FE690)), obj listens for
// 0x6BEFB8, 0x6B44C8, 0x6F8880, 0x6BF888, 0x6BF890 and 0x6BF8D0 (func_1FF260 (0x1FF260)(obj, id, handler, 0x8000)),
// then func_150190 (0x150190)(obj); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14F2B8, Construct_14F2B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = 0.0f;
    g.st32(obj + 8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0, 1);
    g.st32(obj + 4, 0x692268u);
    g.stf(obj + 0x20, ctx->f[0]);
    g.stf(obj + 0x28, ctx->f[0]);
    g.stf(obj + 0x24, ctx->f[0]);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEFC0u, 0x6921E0u, 0x6921F8u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEFC8u, 0x692210u, 0x6921F8u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEFB8u, 0x692228u, 0x692240u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6BEFB8u, 0x692240u, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6B44C8u, 0x692250u, 0x8000});
    const uint32_t ids[] = {0x6F8880u, 0x6BF888u, 0x6BF890u, 0x6BF8D0u};
    for (const uint32_t id : ids)
        call(rdram, ctx, runtime, 0x1FF260u, {obj, id, 0, 0x8000});
    call(rdram, ctx, runtime, 0x150190u, {obj});
    ret(ctx, obj);
}
