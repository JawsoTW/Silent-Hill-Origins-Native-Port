// 0x168240 Construct_168240(obj): base constructor Construct_13C168 (0x13C168), vtables 0x693FE8 (+0x3C) / 0x694008
// (+0x34), the default numbers (+0x4C 0.25, +0x50 10, +0x54 24, +0x58 0.25, +0x5C 5, +0x60 128, +0x64 33, +0x68 8,
// +0x6C 11, +0x70 93, +0x74 1; +0x44/+0x48/+0x78/+0x7C 0), registers for 0x6F8880 (Call1FECD8IfNot701A70
// (0x1FF260)(obj + 0x38, id, 0, 0x8000)), becomes 0x3386A0 when that is empty and clears the 6 words +0x134 -
// k * 0x24. Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x168240, Construct_168240, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    call(rdram, ctx, runtime, 0x13C168u);
    // the constants stay in f0-f9 as the game leaves them
    ctx->f[9] = 0.25f;
    ctx->f[6] = 10.0f;
    ctx->f[7] = 24.0f;
    ctx->f[8] = 5.0f;
    ctx->f[5] = 128.0f;
    ctx->f[4] = 33.0f;
    ctx->f[3] = 8.0f;
    ctx->f[2] = 11.0f;
    ctx->f[1] = 93.0f;
    ctx->f[0] = 1.0f;
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x48, 0);
    g.st32(obj + 0x78, 0);
    g.st32(obj + 0x7C, 0);
    g.st32(obj + 0x3C, 0x693FE8u);
    g.st32(obj + 0x34, 0x694008u);
    setReg(ctx, 2, 0x693FE8u);
    setReg(ctx, 3, 0x694008u);
    g.stf(obj + 0x50, 10.0f);
    g.stf(obj + 0x54, 24.0f);
    g.stf(obj + 0x58, 0.25f);
    g.stf(obj + 0x5C, 5.0f);
    g.stf(obj + 0x60, 128.0f);
    g.stf(obj + 0x64, 33.0f);
    g.stf(obj + 0x68, 8.0f);
    g.stf(obj + 0x6C, 11.0f);
    g.stf(obj + 0x70, 93.0f);
    g.stf(obj + 0x74, 1.0f);
    g.stf(obj + 0x4C, 0.25f);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000u});
    if (g.ld32(0x3386A0u) == 0)
        g.st32(0x3386A0u, obj);
    for (uint32_t k = 0; k < 6; ++k)
        g.st32(obj + 0x134 - k * 0x24, 0);
    setReg(ctx, 3, 0xFFFFFFFFu);
    ret(ctx, obj);
}
