// 0x15EE50 Construct_15EE50(obj): base constructor Construct_13C168 (0x13C168), ReturnArg0_1E4928 (0x1E4928)(obj +
// 0x44), vtables 0x693400 (+0x3C) and 0x693420 (+0x34), clears the refs +0x90 / +0x98 (ClearRef 0x1FEF98, SetWord
// 0x1FEFE0 with 0), sets the defaults (+0x78 = 0.3, many 1.0s, +0x80 = +0x88 = 1, +0x4C/+0x58/+0x60 = 0), calls
// Nothing_1E4918 (0x1E4918)(0) and Call1FECD8IfNot701A70 (0x1FF260)(obj + 0x38, 0x6F8880, 0, 0x8000). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15EE50, Construct_15EE50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x13C168u);
    call(rdram, ctx, runtime, 0x1E4928u, {obj + 0x44});
    g.st32(obj + 0x3C, 0x693400u);
    setReg(ctx, 3, 0x693400u);
    setReg(ctx, 2, 0x693420u);
    g.st32(obj + 0x34, 0x693420u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x90});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x98});
    g.st32(obj + 0x4C, 0);
    g.st32(obj + 0x60, 0);
    g.st32(obj + 0x58, 0);
    g.st32(obj + 0x78, 0x3E99999Au);
    for (uint32_t off : {0x8Cu, 0x50u, 0x54u, 0x5Cu, 0x64u, 0x68u, 0x6Cu, 0x70u, 0x84u})
        g.stf(obj + off, 1.0f);
    g.st32(obj + 0x88, 1);
    g.st32(obj + 0x80, 1);
    ctx->f[0] = 1.0f;
    ctx->f[1] = 0.3f; // 0x3E99999A
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x1FEFE0u, {obj + 0x90, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {obj + 0x98, 0});
    call(rdram, ctx, runtime, 0x1E4918u, {0});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000u});
    ret(ctx, obj);
}
