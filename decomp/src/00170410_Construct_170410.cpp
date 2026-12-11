// 0x170410 Construct_170410(obj): base constructor Construct_13C168 (0x13C168), vtables 0x695328 (+0x3C) / 0x695348
// (+0x34), +0xD0 = 0, clears the refs +0xD4 / +0xDC (ClearRef 0x1FEF98), +0xE8 = +0xEC = 0, sets the two matrices
// +0x50 and +0x90 to identity (right / up / at diagonal 1.0, the rest 0, flags +0xC |= 0x20003) and registers the
// names 0x6BF880 / 0x6BF888 on the list +0x38 (Call1FECD8IfNot701A70 0x1FF260 with 0, 0x8000). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x170410, Construct_170410, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0xD0, 0);
    g.st32(obj + 0x3C, 0x695328u);
    g.st32(obj + 0x34, 0x695348u);
    setReg(ctx, 2, 0x695348u);
    setReg(ctx, 3, 0x695328u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xD4});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xDC});
    g.st32(obj + 0xE8, 0);
    g.st32(obj + 0xEC, 0);
    ctx->f[1] = 1.0f;
    ctx->f[0] = 0.0f;
    for (const uint32_t matrix : {obj + 0x50, obj + 0x90})
    {
        // RwMatrix: right +0, flags +0xC, up +0x10, at +0x20, pos +0x30
        g.stf(matrix + 0x28, 1.0f);
        g.stf(matrix + 0x14, 1.0f);
        g.stf(matrix + 0x00, 1.0f);
        for (uint32_t off : {0x10u, 0x08u, 0x04u, 0x24u, 0x20u, 0x18u, 0x34u, 0x38u, 0x30u})
            g.stf(matrix + off, 0.0f);
        const uint32_t flags = g.ld32(matrix + 0xC) | 0x20003u;
        g.st32(matrix + 0xC, flags);
        setReg(ctx, 2, flags);
        setReg(ctx, 3, matrix);
    }
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6BF880u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6BF888u, 0, 0x8000u});
    ret(ctx, obj);
}
