// 0x14AD58 Construct_14AD58(obj, x): a constructor: the base constructor func_13C168 (0x13C168)(obj, x),
// vtables +0x3C = 0x691C08 and +0x34 = 0x691C28, the member at +0x5C set up (func_1FEF98 (0x1FEF98)), +0x44 = x,
// +0x48, +0x50, +0x54, +0x58, +0x64, +0x68 = 0, then func_107A18 (0x107A18)(0x691B70) when func_1FE2A8 (0x1FE2A8)(x)
// is nonzero; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14AD58, Construct_14AD58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), x = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(o + 0x3C, 0x691C08u);
    g.st32(o + 0x34, 0x691C28u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x5C});
    g.st32(o + 0x44, x);
    for (const uint32_t at : {0x48u, 0x50u, 0x54u, 0x58u, 0x64u, 0x68u})
        g.st32(o + at, 0);
    if (call(rdram, ctx, runtime, 0x1FE2A8u, {x}) != 0)
        call(rdram, ctx, runtime, 0x107A18u, {0x691B70u});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
