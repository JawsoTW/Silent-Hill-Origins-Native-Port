// 0x19B0A8 Construct_19B0A8(obj): Construct_19BDD8 (0x19BDD8)(obj), then the holder obj+0x44 {1, 0x69A168} (its
// vtable first set to 0x6A35D0), the vtable +0x34 = 0x69A188, cleared refs +0x4C / +0x54 / +0x5C / +0x78 / +0x80 /
// +0x8C (ClearRef (0x1FEF98)), +0x70 = 1, +0x64 = +0x6C = 0, the rate +0x68 = 48000.0, +0x74 = 0.03, +0x88 = 0,
// +0x98 = +0x9C = 0, +0x94 = -1. Sets the static names 0x6F8110 / 0x6F8118 / 0x6F8128 / 0x6F8120 (func_1FE690
// (0x1FE690)(name, text, 0x69A0A0)) and takes them and 0x6F8880 into the holder (Call1FECD8IfNot701A70 (0x1FF260)
// (obj+0x44, name, 0, 0x8000)). v0 = obj.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x19B0A8, Construct_19B0A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    static const uint32_t kNames[4][2] = {
        {0x6F8110u, 0x69A080u}, {0x6F8118u, 0x69A0B0u}, {0x6F8128u, 0x69A0D0u}, {0x6F8120u, 0x69A0F0u}};
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t holder = obj + 0x44;
    call(rdram, ctx, runtime, 0x19BDD8u);
    g.st32(holder + 4, 0x6A35D0u);
    g.st32(obj + 0x44, 1);
    g.st32(obj + 0x48, 0x69A168u);
    g.st32(obj + 0x34, 0x69A188u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x4C, 0x69A188u});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x54});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x5C});
    ctx->f[1] = fbits(0x473B8000u); // 48000.0
    ctx->f[0] = fbits(0x3CF5C28Fu); // 0.03
    g.st32(obj + 0x70, 1);
    g.st32(obj + 0x64, 0);
    g.st32(obj + 0x6C, 0);
    g.stf(obj + 0x68, ctx->f[1]);
    g.stf(obj + 0x74, ctx->f[0]);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x78});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x80});
    g.st32(obj + 0x88, 0);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x8C});
    g.st32(obj + 0x98, 0);
    g.st32(obj + 0x9C, 0);
    g.st32(obj + 0x94, 0xFFFFFFFFu);
    for (const auto &name : kNames)
    {
        call(rdram, ctx, runtime, 0x1FE690u, {name[0], name[1], 0x69A0A0u});
        call(rdram, ctx, runtime, 0x1FF260u, {holder, name[0], 0, 0x8000});
    }
    call(rdram, ctx, runtime, 0x1FF260u, {holder, 0x6F8880u, 0, 0x8000});
    ret(ctx, obj);
}
