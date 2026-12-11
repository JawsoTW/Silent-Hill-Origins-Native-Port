// 0x11D820 Construct_11D820(obj, a1): a constructor: func_111890 (0x111890)(obj, a1, 1), vtables +0x3C =
// 0x68B408 and +0x34 = 0x68B428, +0x138 = 1.0f, +0x13C = 1, +0x140 = 0.5f, +0x144 = 1.5f, +0x134 = 1; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11D820, Construct_11D820, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    call(rdram, ctx, runtime, 0x111890u, {o, arg(ctx, 1), 1});
    ctx->f[1] = 1.0f;
    ctx->f[2] = 0.5f;
    ctx->f[0] = 1.5f;
    setReg(ctx, 5, 1);
    g.st32(o + 0x3C, 0x68B408u);
    g.st32(o + 0x34, 0x68B428u);
    g.stf(o + 0x138, 1.0f);
    g.st32(o + 0x13C, 1);
    g.stf(o + 0x140, 0.5f);
    g.stf(o + 0x144, 1.5f);
    g.st32(o + 0x134, 1);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
