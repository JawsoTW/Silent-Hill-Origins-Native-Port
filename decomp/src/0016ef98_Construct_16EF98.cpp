// 0x16EF98 Construct_16EF98(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x695068 and +0x34 = 0x695020, the members at +0x44, +0x4C set up (func_1FEF98 (0x1FEF98)); +0x54,
// +0x58, +0x60, +0x64 = 0; +0x5C = 1.0f; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16EF98, Construct_16EF98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x695068u);
    g.st32(o + 0x34, 0x695020u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x44});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x4C});
    ctx->f[0] = 1.0f;
    g.st32(o + 0x54, 0);
    g.st32(o + 0x58, 0);
    g.st32(o + 0x60, 0);
    g.st32(o + 0x64, 0);
    g.st32(o + 0x5C, 0x3F800000u); // 1.0f
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
