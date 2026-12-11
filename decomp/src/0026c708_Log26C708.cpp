// 0x26C708 Log26C708(x) (C library log wrapper, newlib's w_log.c; doubles in 64-bit registers, soft float):
// z = 0x26D5E0 __ieee754_log(x). With _LIB_VERSION (0x6ACB58) _IEEE_ (-1), x NaN (0x272890 isnan) or x > 0
// (0x1F7BF0 compare with 0) z is the result. Else an exception {name "log" (0x6ABB20), arg1 = arg2 = x, err 0,
// retval -HUGE (0x6ABB28) for _SVID_ (0), else 0 - HUGE_VAL (0x1F7660 with the infinity at 0x6ACB50)}: x == 0
// is SING (2: errno = ERANGE (34) under _POSIX_), x < 0 DOMAIN (1: errno = EDOM (33) under _POSIX_); otherwise
// EDOM when 0x2728C8 matherr gives 0. A non-zero err goes to errno (0x312268); the result is retval.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x26C708, Log26C708, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x60), reg64(ctx, 19));
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 18));
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 17));
    st<uint64_t>(rdram, frame.at(0x80), reg64(ctx, 31));
    st<uint64_t>(rdram, frame.at(0x70), reg64(ctx, 20));
    constexpr uint32_t kLibVersion = 0x6ACB58u, kName = 0x6ABB20u, kMinusHuge = 0x6ABB28u, kHugeVal = 0x6ACB50u;
    constexpr int32_t kIeee = -1, kSvid = 0, kPosix = 2;
    constexpr uint32_t kDomain = 1, kSing = 2, kEdom = 33, kErange = 34;
    const uint64_t x = reg64(ctx, 4);
    auto finish = [&](uint64_t result)
    {
        setReg64(ctx, 2, result);
        static const uint32_t kAt[5] = {0x30, 0x40, 0x50, 0x60, 0x70};
        for (int i = 0; i < 5; ++i)
            setReg64(ctx, 16 + i, ld<uint64_t>(rdram, frame.at(kAt[i])));
        ctx->pc = reg(ctx, 31);
    };
    // a double argument in a register pair's 64-bit register
    auto callD = [&](uint32_t fn, uint64_t a0, uint64_t a1, bool twoArgs)
    {
        setReg64(ctx, 4, a0);
        if (twoArgs)
            setReg64(ctx, 5, a1);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };

    const uint64_t z = callD(0x26D5E0u, x, 0, false);
    const int32_t version = static_cast<int32_t>(g.ld32(kLibVersion));
    if (version == kIeee)
        return finish(z);
    if (callD(0x272890u, x, 0, false) != 0)
        return finish(z);
    if (static_cast<int32_t>(callD(0x1F7BF0u, x, 0, true)) > 0)
        return finish(z);

    // struct exception on the stack: type, name, arg1, arg2, retval (doubles at +8 / +0x10 / +0x18), err
    const uint32_t exc = frame.at(0);
    g.st32(exc + 0x20u, 0);
    st<uint64_t>(rdram, exc + 8u, x);
    g.st32(exc + 4u, kName);
    st<uint64_t>(rdram, exc + 0x10u, x);
    if (version == kSvid)
        st<uint64_t>(rdram, exc + 0x18u, ld<uint64_t>(rdram, kMinusHuge));
    else
        st<uint64_t>(rdram, exc + 0x18u, callD(0x1F7660u, 0, ld<uint64_t>(rdram, kHugeVal), true));
    if (callD(0x1F7BF0u, x, 0, true) == 0)
    {
        g.st32(exc, kSing);
        if (static_cast<int32_t>(g.ld32(kLibVersion)) == kPosix)
            g.st32(call(rdram, ctx, runtime, 0x312268u, {}), kErange);
        else if (call(rdram, ctx, runtime, 0x2728C8u, {exc}) == 0)
            g.st32(call(rdram, ctx, runtime, 0x312268u, {}), kEdom);
    }
    else
    {
        g.st32(exc, kDomain);
        if (static_cast<int32_t>(g.ld32(kLibVersion)) == kPosix || call(rdram, ctx, runtime, 0x2728C8u, {exc}) == 0)
            g.st32(call(rdram, ctx, runtime, 0x312268u, {}), kEdom);
    }
    if (g.ld32(exc + 0x20u) != 0)
        g.st32(call(rdram, ctx, runtime, 0x312268u, {}), g.ld32(exc + 0x20u));
    finish(ld<uint64_t>(rdram, exc + 0x18u));
}
