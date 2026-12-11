// 0x15E268 Construct_15E268(obj): base constructor Construct_13C168 (0x13C168), vtables 0x6932C0 (+0x3C) / 0x6932E0
// (+0x34), clears +0x50 of the 20 0x60-byte entries from +0x60, the floats +0x7E0 = 2, +0x7E4 = 10, +0x7E8 = 6, +0x7EC
// = 2, +0x7F0 = 5, registers the names 0x6F8880, "StartFireRain" 0x6BF0C0 and "StopFireRain" 0x6BF0C8 on the list +0x38
// (func_1FE690 0x1FE690 makes the two names; Call1FECD8IfNot701A70 0x1FF260 with 0, 0x8000) and clears +0x7F8.
// Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15E268, Construct_15E268, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x6932C0u);
    g.st32(obj + 0x34, 0x6932E0u);
    for (uint32_t k = 0; k < 20; ++k)
        g.st32(obj + 0x60 + k * 0x60 + 0x50, 0);
    ctx->f[3] = 2.0f;
    ctx->f[1] = 10.0f;
    ctx->f[0] = 6.0f;
    ctx->f[2] = 5.0f;
    g.stf(obj + 0x7E4, 10.0f);
    g.stf(obj + 0x7E8, 6.0f);
    g.stf(obj + 0x7EC, 2.0f);
    g.stf(obj + 0x7F0, 5.0f);
    g.stf(obj + 0x7E0, 2.0f);
    setReg(ctx, 2, obj + 0x7E0);
    setReg(ctx, 3, 0xFFFFFFFFu);
    const uint32_t list = obj + 0x38;
    constexpr uint32_t kStart = 0x6BF0C0u, kStop = 0x6BF0C8u;
    call(rdram, ctx, runtime, 0x1FF260u, {list, 0x6F8880u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FE690u, {kStart, 0x693260u, 0}); // "StartFireRain"
    call(rdram, ctx, runtime, 0x1FE690u, {kStop, 0x693270u, 0});  // "StopFireRain"
    call(rdram, ctx, runtime, 0x1FF260u, {list, kStart, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {list, kStop, 0, 0x8000u});
    g.st32(obj + 0x7F8, 0);
    ret(ctx, obj);
}
