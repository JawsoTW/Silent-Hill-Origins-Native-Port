// 0x119DF0 Construct_119DF0(obj, a1): a constructor: func_111890 (0x111890)(obj, a1, 1), vtables +0x34 =
// 0x68AE90 and +0x3C = 0x68AE70, +0x8C = 60.0f, +0x90 and +0x94 = 10.0f, the members at +0x98, +0xA0, +0xA8, +0xB0,
// +0xB8 set up (func_1FEF98 (0x1FEF98)); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x119DF0, Construct_119DF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    call(rdram, ctx, runtime, 0x111890u, {o, arg(ctx, 1), 1});
    ctx->f[1] = 10.0f;
    ctx->f[0] = 60.0f;
    g.st32(o + 0x34, 0x68AE90u);
    g.stf(o + 0x8C, 60.0f);
    g.stf(o + 0x94, 10.0f);
    g.stf(o + 0x90, 10.0f);
    g.st32(o + 0x3C, 0x68AE70u);
    for (uint32_t at = 0x98; at <= 0xB8; at += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
