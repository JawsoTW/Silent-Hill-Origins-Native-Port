// 0x199780 Construct_199780(obj): clears the words +0x4..+0x30 (+0x20 = 0x68F7A8), +0x3C = 0x6A35D0 then the vtables
// 0x699DE0 (+0x34, over 0x6A32D0) / 0x699DC0 (+0x3C), +0x38 = 1, +0x40 = 30.0, +0x44 / +0x48 / +0x4C = 1.0, +0x58 = 0,
// +0x5C = 0.03, +0x70 = 0, clears the refs +0x50 / +0x60 / +0x68 / +0x74 (ClearRef 0x1FEF98) and registers 0x6F8880,
// 0x6F8898 and 0x6F8910 on the list +0x38 (Call1FECD8IfNot701A70 0x1FF260 with 0, 0x8000). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x199780, Construct_199780, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    g.st32(obj + 0x34, 0x6A32D0u);
    g.st32(obj + 0x4, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x20, 0x68F7A8u);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x30, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x2C, 0);
    g.st32(obj + 0x3C, 0x6A35D0u);
    g.st32(obj + 0x34, 0x699DE0u);
    g.stf(obj + 0x40, 30.0f);
    g.st32(obj + 0x3C, 0x699DC0u);
    g.stf(obj + 0x4C, 1.0f);
    g.stf(obj + 0x44, 1.0f);
    g.stf(obj + 0x48, 1.0f);
    g.st32(obj + 0x38, 1);
    setReg(ctx, 2, 1);
    setReg(ctx, 3, 0x699DE0u);
    setReg(ctx, 5, 0x699DC0u);
    setReg(ctx, 6, obj + 0x24);
    setReg(ctx, 7, 0x6A35D0u);
    ctx->f[1] = 30.0f;
    ctx->f[0] = 1.0f;
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x50});
    ctx->f[0] = std::bit_cast<float>(0x3CF5C28Fu); // 0.03
    g.st32(obj + 0x58, 0);
    g.stf(obj + 0x5C, ctx->f[0]);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x60});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x68});
    g.st32(obj + 0x70, 0);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x74});
    for (uint32_t name : {0x6F8880u, 0x6F8898u, 0x6F8910u})
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, name, 0, 0x8000u});
    ret(ctx, obj);
}
