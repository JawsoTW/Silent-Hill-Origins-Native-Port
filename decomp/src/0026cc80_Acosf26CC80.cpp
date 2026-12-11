// 0x26CC80 Acosf26CC80(x) (C library acosf, the SVID / X/Open error wrapper): r = 0x26F020 __ieee754_acosf(x). Unless
// _LIB_VERSION (0x6ACB58) is -1 (IEEE), x is not NaN (0x272CD0 isnanf) and |x| > 1 (0x26C488 fabsf): fills a
// struct exception on the stack {type 1 = DOMAIN, name 0x6ABB50 "acosf", arg1 = arg2 = (double)x (0x1F8150),
// retval 0.0, err 0}; for _LIB_VERSION 2 (POSIX), or when 0x2728C8 matherr(&exc) returns 0, errno (0x312268
// __errno) = 33 (EDOM); a non-zero exc.err is then stored to errno too. Returns (float)exc.retval (0x1F7E60).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x26CC80, Acosf26CC80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    g.st64(stackFrame.at(0x30), reg64(ctx, 16)); // the game's save of s0 (inside the exception's 64 bytes)
    const float x = ctx->f[12];
    call(rdram, ctx, runtime, 0x26F020u, {});
    const float r = ctx->f[0];
    const uint32_t version = g.ld32(0x6ACB58u);
    setReg(ctx, 2, 0x6B0000);
    setReg64(ctx, 3, ~0ull);
    if (version == 0xFFFFFFFFu)
    {
        ctx->f[0] = r;
        return retVoid(ctx);
    }
    ctx->f[12] = x;
    if (call(rdram, ctx, runtime, 0x272CD0u, {}) != 0)
    {
        ctx->f[0] = r;
        return retVoid(ctx);
    }
    ctx->f[12] = x;
    call(rdram, ctx, runtime, 0x26C488u, {});
    ctx->f[1] = fbits(0x3F800000u);
    setReg(ctx, 2, 0x6B0000);
    if (!lt_s(1.0f, ctx->f[0]))
    {
        ctx->f[0] = r;
        return retVoid(ctx);
    }
    const uint32_t exc = stackFrame.at(0);
    g.st32(exc, 1);
    g.st32(exc + 4u, 0x6ABB50u);
    g.st32(exc + 0x20u, 0);
    setReg(ctx, 3, 1);
    setReg(ctx, 2, 0x6ABB50);
    ctx->f[12] = x;
    call(rdram, ctx, runtime, 0x1F8150u, {});
    const uint64_t dx = reg64(ctx, 2);
    g.st64(exc + 8u, dx);
    g.st64(exc + 0x18u, 0);
    g.st64(exc + 0x10u, dx);
    setReg(ctx, 3, 2);
    bool edom = version == 2;
    if (!edom)
        edom = call(rdram, ctx, runtime, 0x2728C8u, {exc}) == 0;
    if (edom)
    {
        const uint32_t errnoAt = call(rdram, ctx, runtime, 0x312268u, {});
        setReg(ctx, 3, 0x21);
        g.st32(errnoAt, 0x21);
    }
    if (g.ld32(exc + 0x20u) != 0)
    {
        const uint32_t errnoAt = call(rdram, ctx, runtime, 0x312268u, {});
        const uint32_t err = g.ld32(exc + 0x20u);
        setReg(ctx, 3, err);
        g.st32(errnoAt, err);
    }
    setReg64(ctx, 4, g.ld64(exc + 0x18u));
    call(rdram, ctx, runtime, 0x1F7E60u, {});
    ctx->pc = reg(ctx, 31);
}
