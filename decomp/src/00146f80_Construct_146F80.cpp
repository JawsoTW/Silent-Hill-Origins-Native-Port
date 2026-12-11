// 0x146F80 Construct_146F80(obj, x): a constructor: the words +4 .. +0x30 and +0x44, +0x50, +0x5C, +0x60 = 0,
// +0x20 = 0x68F7A8, vtables +0x34 = 0x691020 and +0x3C = 0x691000 (the game first writes 0x6A32D0 and 0x6A35D0 there,
// then the final ones), +0x38 = +0x40 = +0x48 = 1, +0x4C = 1.0f, +0x54 = func_200FB8 (0x200FB8)(x), the message
// 0x6F8888 registered on obj + 0x38 (func_1FF260 (0x1FF260)(.., 0, 0x8000)); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x146F80, Construct_146F80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), x = arg(ctx, 1);
    g.st32(o + 0x34, 0x6A32D0u);
    for (const uint32_t at : {4u, 0x10u, 8u, 0xCu})
        g.st32(o + at, 0);
    g.st32(o + 0x20, 0x68F7A8u);
    for (const uint32_t at : {0x14u, 0x1Cu, 0x18u, 0x24u, 0x30u, 0x28u, 0x2Cu})
        g.st32(o + at, 0);
    g.st32(o + 0x3C, 0x6A35D0u);
    ctx->f[0] = 1.0f;
    g.st32(o + 0x44, 0);
    g.st32(o + 0x50, 0);
    g.st32(o + 0x5C, 0);
    g.st32(o + 0x34, 0x691020u);
    g.stf(o + 0x4C, 1.0f);
    g.st32(o + 0x3C, 0x691000u);
    g.st32(o + 0x48, 1);
    g.st32(o + 0x38, 1);
    g.st32(o + 0x40, 1);
    setReg(ctx, 3, 0x691020u);
    const uint32_t r = call(rdram, ctx, runtime, 0x200FB8u, {x, x, 0x691000u, o + 0x24, 0x6A35D0u});
    g.st32(o + 0x60, 0);
    g.st32(o + 0x54, r);
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6F8888u, 0, 0x8000});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
