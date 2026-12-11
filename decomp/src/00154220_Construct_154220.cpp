// 0x154220 Construct_154220(obj): base constructor Construct_13C168 (0x13C168), +0x48 = 1, +0x44 = 0, vtables
// 0x6927D0 (+0x3C) / 0x6927F0 (+0x34), sets up the ids 0x6BF050 / 0x6BF020 (func_1FE690 (0x1FE690)(id, name 0x692790
// / 0x6927A0, 0)) and registers +0x38 for them and for 0x6BFA18, 0x6BFA20, 0x6F8918 (flags 2) and 0x6F8880
// (Call1FECD8IfNot701A70 (0x1FF260)(obj + 0x38, id, 0, flags; 0x8000 unless said)). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x154220, Construct_154220, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t listener = obj + 0x38;
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x48, 1);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x3C, 0x6927D0u);
    g.st32(obj + 0x34, 0x6927F0u);
    setReg(ctx, 3, 0x6927D0u);
    setReg(ctx, 2, 0x6927F0u);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BF050u, 0x692790u, 0});
    call(rdram, ctx, runtime, 0x1FF260u, {listener, 0x6BF050u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BF020u, 0x6927A0u, 0});
    call(rdram, ctx, runtime, 0x1FF260u, {listener, 0x6BF020u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {listener, 0x6BFA18u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {listener, 0x6BFA20u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {listener, 0x6F8918u, 0, 2});
    call(rdram, ctx, runtime, 0x1FF260u, {listener, 0x6F8880u, 0, 0x8000u});
    ret(ctx, obj);
}
