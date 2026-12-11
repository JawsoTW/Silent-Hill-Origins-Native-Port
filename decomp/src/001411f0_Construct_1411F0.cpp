// 0x1411F0 Construct_1411F0(obj): the base constructor func_13C168 (0x13C168)(obj), the vtables 0x690BD0 (+0x3C)
// and 0x690B88 (+0x34), func_1FEF98 (0x1FEF98) for +0xB8, +0xC0 and +0xC8, the defaults (5.0f, 25.0f, 1, the scales
// 1.0f, the matrix at +0x60 to identity-like 1.0f / 0.0f, +0x6C |= 0x20003), obj goes on the front of the list
// *0x338468
// (next at +0xB4, count *0x338470); the first one (*0x33846C) also listens with func_1FF260 (0x1FF260)(obj + 0x38,
// 0x6F8880, 0, 0x8000); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1411F0, Construct_1411F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    g.st32(obj + 0x3C, 0x690BD0u);
    g.st32(obj + 0x34, 0x690B88u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xB8});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xC0});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xC8});
    ctx->f[1] = 1.0f;
    ctx->f[0] = 5.0f;
    ctx->f[2] = 25.0f;
    g.stf(obj + 0x44, ctx->f[0]);
    g.stf(obj + 0x48, ctx->f[2]);
    g.st32(obj + 0xD0, 1);
    g.stf(obj + 0xA0, 1.0f);
    g.stf(obj + 0xA4, 1.0f);
    g.stf(obj + 0xA8, 1.0f);
    g.st32(obj + 0xD4, 0);
    g.st32(obj + 0xD8, 0);
    g.st32(obj + 0xDC, 0);
    g.stf(obj + 0xAC, 1.0f);
    g.stf(obj + 0xB0, 1.0f);
    ctx->f[0] = 0.0f;
    const uint32_t m = obj + 0x60;
    g.stf(m + 0x28, 1.0f);
    g.stf(m + 0x14, 1.0f);
    g.stf(m + 0x00, 1.0f);
    g.stf(m + 0x10, 0.0f);
    g.stf(m + 0x08, 0.0f);
    g.stf(m + 0x04, 0.0f);
    g.stf(m + 0x24, 0.0f);
    g.stf(m + 0x20, 0.0f);
    g.stf(m + 0x18, 0.0f);
    g.stf(m + 0x34, 0.0f);
    g.stf(m + 0x38, 0.0f);
    g.stf(m + 0x30, 0.0f);
    g.st32(obj + 0x6C, g.ld32(obj + 0x6C) | 0x20003u);
    g.st32(obj + 0xB4, g.ld32(0x338468u));
    g.st32(0x338468u, obj);
    g.st32(0x338470u, g.ld32(0x338470u) + 1);
    setReg(ctx, 4, 0x340000u);
    setReg(ctx, 6, 0x340000u);
    if (g.ld32(0x33846Cu) == 0)
    {
        g.st32(0x33846Cu, obj);
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    }
    ret(ctx, obj);
}
