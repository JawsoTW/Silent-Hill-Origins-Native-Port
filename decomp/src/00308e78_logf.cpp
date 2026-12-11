// 0x308E78 logf (x): newlib's wrapper w_logf.c: z = __ieee754_logf(x) (0x308FC8); with _LIB_VERSION (0x6ACB58) _IEEE_ (-1),
// x a NaN (0x272CD0) or x above 0 that is the answer; else a struct exception on the stack ("logf" 0x6B0E50, arg1 =
// arg2 = (double) x through 0x1F8150, retval -HUGE (0x6B0E58) for _SVID_ (0) or 0 - HUGE_VAL (0x1F7660, HUGE_VAL at
// 0x6ACB50), type SING (2) for 0 or DOMAIN (1)); _POSIX_ (2) sets errno (0x312268) to ERANGE (0x22) for SING and EDOM
// (0x21) for DOMAIN, otherwise matherr (0x2728C8) answering 0 sets EDOM; a set exc.err goes to errno; the answer is
// (float) retval (0x1F7E60). v0 is left as the game leaves it
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x308E78, logf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const float x = farg(ctx, 0);
    const Frame frame(ctx, 0x70);
    const uint32_t exc = frame.at(0);
    jal(rdram, ctx, runtime, 0x308FC8u);
    const float z = ctx->f[0];
    const uint32_t version = g.ld32(0x6ACB58u);
    auto answer = [&](uint32_t v0) {
        ctx->f[0] = z;
        ret(ctx, v0);
    };
    if (version == 0xFFFFFFFFu)
    {
        answer(0xFFFFFFFFu);
        return;
    }
    ctx->f[12] = x;
    const uint32_t nan = jal(rdram, ctx, runtime, 0x272CD0u);
    if (nan != 0)
    {
        answer(nan);
        return;
    }
    if (setCC(ctx, lt_s(0.0f, x)))
    {
        answer(0x6B0000u); // lui v0 in a delay slot
        return;
    }
    g.st32(exc + 0x20, 0);
    g.st32(exc + 4, 0x6B0E50u);
    ctx->f[12] = x;
    jal(rdram, ctx, runtime, 0x1F8150u); // (double) x, in v0
    const uint64_t xd = reg64(ctx, 2);
    g.st64(exc + 8, xd);
    g.st64(exc + 0x10, xd);
    if (version == 0)
        g.st64(exc + 0x18, g.ld64(0x6B0E58u));
    else
    {
        setReg64(ctx, 4, 0);
        setReg64(ctx, 5, g.ld64(0x6ACB50u));
        jal(rdram, ctx, runtime, 0x1F7660u);
        g.st64(exc + 0x18, reg64(ctx, 2));
    }
    auto setErrno = [&](uint32_t e) { g.st32(jal(rdram, ctx, runtime, 0x312268u), e); };
    bool viaMatherr;
    if (setCC(ctx, eq_s(x, 0.0f)))
    {
        g.st32(exc, 2);
        viaMatherr = g.ld32(0x6ACB58u) != 2;
        if (!viaMatherr)
            setErrno(0x22);
    }
    else
    {
        g.st32(exc, 1);
        viaMatherr = g.ld32(0x6ACB58u) != 2;
        setReg(ctx, 4, 2); // left in a0 by the _POSIX_ compare
        if (!viaMatherr)
            setErrno(0x21);
    }
    if (viaMatherr && jal(rdram, ctx, runtime, 0x2728C8u, {exc}) == 0)
        setErrno(0x21);
    if (const uint32_t err = g.ld32(exc + 0x20); err != 0)
        g.st32(jal(rdram, ctx, runtime, 0x312268u), g.ld32(exc + 0x20));
    setReg64(ctx, 4, g.ld64(exc + 0x18));
    jal(rdram, ctx, runtime, 0x1F7E60u);
    retVoid(ctx);
}
