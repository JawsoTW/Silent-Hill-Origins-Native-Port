// 0x1DA8A0 MakeMaterial_1DA8A0(a, b, c): m = 0x225270(); m+0x60 = 0x2286C0(a, b, 0, 2), m+0x64 = 0x2286C0(a, b, c,
// 1); t = 0x226248() goes through 0x226810(t) and 0x22B5A8(m, t); 0x2250D8(m, 1), 0x224EF0(m, 1.0f),
// 0x224F30(m, 5000.0f); with b set, 0x1DA998(0, m, f12 = 0x26C680(0.5236f), f13 = 0). Returns m.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DA8A0, MakeMaterial_1DA8A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2);
    const uint64_t b64 = reg64(ctx, 5);
    const uint32_t m = call(rdram, ctx, runtime, 0x225270u, {});
    const uint32_t first = call(rdram, ctx, runtime, 0x2286C0u, {a, b, 0, 2});
    setReg(ctx, 4, a);
    setReg(ctx, 5, b);
    setReg(ctx, 6, c);
    setReg(ctx, 7, 1);
    g.st32(m + 0x60u, first);
    const uint32_t second = call(rdram, ctx, runtime, 0x2286C0u, {});
    g.st32(m + 0x64u, second);
    const uint32_t t = call(rdram, ctx, runtime, 0x226248u, {});
    call(rdram, ctx, runtime, 0x226810u, {t});
    call(rdram, ctx, runtime, 0x22B5A8u, {m, t});
    call(rdram, ctx, runtime, 0x2250D8u, {m, 1});
    ctx->f[12] = 1.0f;
    call(rdram, ctx, runtime, 0x224EF0u, {m});
    ctx->f[12] = 5000.0f;
    call(rdram, ctx, runtime, 0x224F30u, {m});
    if (b64 != 0)
    {
        ctx->f[12] = asFloat(0x3F060A92u);
        call(rdram, ctx, runtime, 0x26C680u, {});
        ctx->f[13] = 0.0f;
        ctx->f[12] = ctx->f[0];
        call(rdram, ctx, runtime, 0x1DA998u, {0, m});
    }
    ret(ctx, m);
}
