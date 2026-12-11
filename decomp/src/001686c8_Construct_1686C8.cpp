// 0x1686C8 Construct_1686C8(obj): base constructor Construct_13C168 (0x13C168), ReturnArg0_1E4928 (0x1E4928)(obj +
// 0x44), vtables 0x694080 (+0x3C) and 0x6940A0 (+0x34), clears the refs +0x74 / +0x7C (ClearRef 0x1FEF98, SetWord
// 0x1FEFE0 with 0), sets +0x54..+0x64 to 1.0 and the rest to 0, puts obj at the front of the list at 0x3386AC (next
// +0x4C) and registers it twice (Call1FECD8IfNot701A70 (0x1FF260)(obj + 0x38, 0x6F8880 / 0x6F8898, 0, 0x8000)).
// Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1686C8, Construct_1686C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x13C168u);
    call(rdram, ctx, runtime, 0x1E4928u, {obj + 0x44});
    g.st32(obj + 0x3C, 0x694080u);
    setReg(ctx, 3, 0x694080u);
    setReg(ctx, 2, 0x6940A0u);
    g.st32(obj + 0x34, 0x6940A0u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x74});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x7C});
    g.st32(obj + 0x50, 0);
    g.st32(obj + 0x5C, 0);
    for (uint32_t off : {0x64u, 0x54u, 0x58u, 0x60u})
        g.stf(obj + off, 1.0f);
    ctx->f[0] = 1.0f;
    call(rdram, ctx, runtime, 0x1FEFE0u, {obj + 0x74, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {obj + 0x7C, 0});
    g.st32(obj + 0x68, 0);
    g.st32(obj + 0x6C, 0);
    g.st32(obj + 0x70, 0);
    const uint32_t head = g.ld32(0x3386ACu);
    g.st32(obj + 0x4C, head);
    g.st32(0x3386ACu, obj);
    setReg(ctx, 2, head);
    setReg(ctx, 3, 0x340000u);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8898u, 0, 0x8000u});
    ret(ctx, obj);
}
