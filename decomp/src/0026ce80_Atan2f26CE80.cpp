// 0x26CE80 Atan2f26CE80(y, x) (C library atan2f wrapper, newlib's wf_atan2.c): z = 0x26F7F0 __ieee754_atan2f(y, x).
// With _LIB_VERSION (0x6ACB58) _IEEE_ (-1), x or y NaN (0x272CD0 isnanf), or x / y not both 0, z is the result.
// Else a DOMAIN exception {type 1, name "atan2f" (0x6ABB60), arg1 = y, arg2 = x as doubles (0x1F8150), retval 0,
// err 0} is raised: errno = EDOM (33, through 0x312268) under _POSIX_ (2) or when 0x2728C8 matherr gives 0; a
// non-zero err goes to errno; the result is retval as a float (0x1F7E60).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x26CE80, Atan2f26CE80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    g.stf(frame.at(0x58), ctx->f[21]);
    g.stf(frame.at(0x50), ctx->f[20]);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 16));
    g.stf(frame.at(0x60), ctx->f[22]);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    constexpr uint32_t kLibVersion = 0x6ACB58u, kName = 0x6ABB60u;
    constexpr int32_t kIeee = -1, kPosix = 2;
    constexpr uint32_t kEdom = 33;
    const float y = ctx->f[12], x = ctx->f[13];
    auto finish = [&](float result)
    {
        ctx->f[0] = result;
        setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0x30)));
        ctx->pc = reg(ctx, 31);
    };

    call(rdram, ctx, runtime, 0x26F7F0u, {});
    const float z = ctx->f[0];
    const int32_t version = static_cast<int32_t>(g.ld32(kLibVersion));
    setReg(ctx, 2, 0x6B0000u);
    if (version == kIeee)
        return finish(z);
    ctx->f[12] = x;
    if (call(rdram, ctx, runtime, 0x272CD0u, {}) != 0)
        return finish(z);
    ctx->f[12] = y;
    if (call(rdram, ctx, runtime, 0x272CD0u, {}) != 0)
        return finish(z);
    if (!eq_s(x, 0.0f) || !eq_s(y, 0.0f))
        return finish(z);

    // struct exception on the stack: type, name, arg1, arg2, retval (doubles at +8 / +0x10 / +0x18), err
    const uint32_t exc = frame.at(0);
    ctx->f[12] = y;
    call(rdram, ctx, runtime, 0x1F8150u, {});
    st<uint64_t>(rdram, exc + 8u, reg64(ctx, 2));
    ctx->f[12] = x;
    call(rdram, ctx, runtime, 0x1F8150u, {});
    st<uint64_t>(rdram, exc + 0x10u, reg64(ctx, 2));
    st<uint64_t>(rdram, exc + 0x18u, 0);
    g.st32(exc, 1);
    g.st32(exc + 4u, kName);
    g.st32(exc + 0x20u, 0);
    if (version == kPosix || call(rdram, ctx, runtime, 0x2728C8u, {exc}) == 0)
        g.st32(call(rdram, ctx, runtime, 0x312268u, {}), kEdom);
    if (g.ld32(exc + 0x20u) != 0)
        g.st32(call(rdram, ctx, runtime, 0x312268u, {}), g.ld32(exc + 0x20u));
    setReg64(ctx, 4, ld<uint64_t>(rdram, exc + 0x18u));
    call(rdram, ctx, runtime, 0x1F7E60u, {});
    finish(ctx->f[0]);
}
