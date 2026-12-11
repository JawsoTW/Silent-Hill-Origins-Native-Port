// 0x160978 Construct_160978(obj): base constructor Construct_13C168 (0x13C168), vtables 0x6936E8 (+0x34) / 0x6936C8
// (+0x3C), clears the refs +0x94 / +0x9C (ClearRef 0x1FEF98, then SetWord 0x1FEFE0 with 0), sets the fade defaults
// (+0x44 = 50, +0x4C = +0x50 = 0.4, +0x58 = 6.0, +0x60 = 1.5, +0x80 = 2, +0x84 = 4, +0x90 = 40, +0xA8 and six more
// 1.0s, zeros, +0xAC = 2) and pushes obj onto the chain 0x338648 (next +0xB4). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x160978, Construct_160978, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x34, 0x6936E8u);
    g.st32(obj + 0x3C, 0x6936C8u);
    setReg(ctx, 2, 0x6936C8u);
    setReg(ctx, 3, 0x6936E8u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x94});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x9C});
    const float point4 = std::bit_cast<float>(0x3ECCCCCDu);
    ctx->f[0] = point4;
    ctx->f[1] = 50.0f;
    ctx->f[2] = 6.0f;
    ctx->f[3] = 1.5f;
    ctx->f[4] = 2.0f;
    ctx->f[5] = 4.0f;
    ctx->f[6] = 40.0f;
    for (uint32_t off : {0x5Cu, 0x6Cu, 0x70u, 0x74u, 0x78u, 0x88u})
        g.stf(obj + off, 1.0f);
    for (uint32_t off : {0x48u, 0x54u, 0x64u, 0x68u, 0x7Cu, 0x8Cu})
        g.st32(obj + off, 0);
    g.stf(obj + 0x44, 50.0f);
    g.stf(obj + 0x50, point4);
    g.stf(obj + 0x58, 6.0f);
    g.stf(obj + 0x60, 1.5f);
    g.stf(obj + 0x80, 2.0f);
    g.stf(obj + 0x84, 4.0f);
    g.stf(obj + 0x90, 40.0f);
    g.stf(obj + 0x4C, point4);
    call(rdram, ctx, runtime, 0x1FEFE0u, {obj + 0x94, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {obj + 0x9C, 0});
    g.stf(obj + 0xA8, 1.0f);
    g.st32(obj + 0xAC, 2);
    g.st32(obj + 0xA4, 0);
    const uint32_t next = g.ld32(0x338648u);
    g.st32(obj + 0xB4, next);
    g.st32(0x338648u, obj);
    setReg(ctx, 3, next);
    setReg(ctx, 4, 0x340000u);
    ret(ctx, obj);
}
