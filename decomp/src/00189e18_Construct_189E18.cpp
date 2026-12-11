// 0x189E18 Construct_189E18(obj): vtable 0x698E58 at +4, +0 = 1, two empty lists at +0x28 / +0x38 (vtables 0x698E90
// / 0x698E78 at their +0xC), +0x90..+0x9C = 0, clears +8..+0x27 (memset 0x3124F4), resets the transform at +0x50
// (identity rows, the rest 0; flags 0x20003 in +0x5C) and registers for 0x6F86D0 and 0x6F86C8 (Call1FECD8IfNot701A70
// (0x1FF260)(obj, id, 0, 0x8000)). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x189E18, Construct_189E18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    g.st32(obj + 4, 0x698E58u);
    g.st32(obj + 0, 1);
    g.st32(obj + 0x34, 0x698E90u);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x30, 0);
    g.st32(obj + 0x2C, 0);
    g.st32(obj + 0x44, 0x698E78u);
    g.st32(obj + 0x38, 0);
    g.st32(obj + 0x40, 0);
    g.st32(obj + 0x3C, 0);
    g.st32(obj + 0x90, 0);
    g.st32(obj + 0x94, 0);
    g.st32(obj + 0x98, 0);
    g.st32(obj + 0x9C, 0);
    setReg(ctx, 2, obj + 0x28);
    setReg(ctx, 3, obj + 0x38);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 8, 0, 0x20});
    const uint32_t m = obj + 0x50;
    ctx->f[1] = 1.0f;
    ctx->f[0] = 0.0f;
    g.stf(m + 0x28, 1.0f);
    g.stf(m + 0x14, 1.0f);
    g.stf(m + 0x00, 1.0f);
    for (uint32_t off : {0x10u, 0x08u, 0x04u, 0x24u, 0x20u, 0x18u, 0x34u, 0x38u, 0x30u})
        g.stf(m + off, 0.0f);
    setReg(ctx, 3, m);
    g.st32(obj + 0x5C, g.ld32(obj + 0x5C) | 0x20003u);
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6F86D0u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6F86C8u, 0, 0x8000u});
    ret(ctx, obj);
}
