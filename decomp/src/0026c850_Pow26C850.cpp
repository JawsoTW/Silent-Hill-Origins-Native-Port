// 0x26C850 Pow26C850(x, y) (C library pow wrapper, newlib's w_pow.c; doubles in 64-bit registers, soft float):
// z = 0x26DAD0 __ieee754_pow(x, y), given back for _LIB_VERSION (0x6ACB58) _IEEE_ (-1), y NaN (0x272890 isnan) and
// every case not below. A struct exception on the stack {type, name "pow" (0x6ABB30), arg1 = x, arg2 = y,
// retval, err 0} is raised for: pow(NaN, 0) (DOMAIN, retval x, 1.0 under _POSIX_), pow(0, 0) (DOMAIN, 1.0 unless
// _SVID_), 0 to a finite negative power (DOMAIN, 0 for _SVID_ else -HUGE_VAL), a NaN result from finite x, y
// (DOMAIN, 0 or the NaN at 0x6ABB38), an infinite one (OVERFLOW: +-HUGE (0x6ABB40 / 0x6ABB48) for _SVID_ else
// +-HUGE_VAL (0x6ACB50), negative when x < 0 and y / 2 is not whole (0x2728F0 rint)) and a 0 one (UNDERFLOW, 0).
// errno (0x312268) gets EDOM (33) / ERANGE (34) under _POSIX_ or when 0x2728C8 matherr gives 0 (pow(NaN, 0) and
// pow(0, 0) only take the matherr route); a non-zero err goes to errno; the result is retval. 0x272698 is finite,
// 0x1F7BF0 the double compare, 0x1F76C8 / 0x1F7660 multiply / subtract.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x26C850, Pow26C850, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    static const uint32_t kAt[6] = {0x30, 0x40, 0x50, 0x60, 0x70, 0x80}; // s0-s5
    for (int i = 0; i < 6; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, 16 + i));
    st<uint64_t>(rdram, frame.at(0x90), reg64(ctx, 31));
    constexpr uint32_t kLibVersion = 0x6ACB58u, kName = 0x6ABB30u, kHugeVal = 0x6ACB50u;
    constexpr int32_t kIeee = -1, kSvid = 0, kPosix = 2;
    constexpr uint32_t kDomain = 1, kOverflow = 3, kUnderflow = 4, kEdom = 33, kErange = 34;
    constexpr uint64_t kOne = 0x3FF0000000000000ull, kHalf = 0x3FE0000000000000ull;
    const uint64_t x = reg64(ctx, 4), y = reg64(ctx, 5);
    auto finish = [&](uint64_t result)
    {
        setReg64(ctx, 2, result);
        for (int i = 0; i < 6; ++i)
            setReg64(ctx, 16 + i, ld<uint64_t>(rdram, frame.at(kAt[i])));
        ctx->pc = reg(ctx, 31);
    };
    auto dcall = [&](uint32_t fn, uint64_t a, uint64_t b)
    {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    auto test = [&](uint32_t fn, uint64_t a) // isnan / finite / rint: one double
    {
        setReg64(ctx, 4, a);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    auto cmp = [&](uint64_t a, uint64_t b) { return static_cast<int32_t>(dcall(0x1F7BF0u, a, b)); };
    const uint32_t exc = frame.at(0); // type, name, arg1, arg2, retval (doubles at +8 / +0x10 / +0x18), err (+0x20)
    auto raise = [&](uint32_t type)
    {
        g.st32(exc, type);
        g.st32(exc + 4u, kName);
        st<uint64_t>(rdram, exc + 8u, x);
        st<uint64_t>(rdram, exc + 0x10u, y);
        g.st32(exc + 0x20u, 0);
    };
    auto retval = [&](uint64_t v) { st<uint64_t>(rdram, exc + 0x18u, v); };
    auto setErrno = [&](uint32_t value) { g.st32(call(rdram, ctx, runtime, 0x312268u, {}), value); };
    auto matherrFailed = [&]() { return call(rdram, ctx, runtime, 0x2728C8u, {exc}) == 0; };
    auto posixNow = [&]() { return static_cast<int32_t>(g.ld32(kLibVersion)) == kPosix; };
    auto end = [&]()
    {
        if (g.ld32(exc + 0x20u) != 0)
            setErrno(g.ld32(exc + 0x20u));
        finish(ld<uint64_t>(rdram, exc + 0x18u));
    };

    const uint64_t z = dcall(0x26DAD0u, x, y);
    const int32_t version = static_cast<int32_t>(g.ld32(kLibVersion));
    if (version == kIeee || test(0x272890u, y) != 0)
        return finish(z);
    if (test(0x272890u, x) != 0) // pow(NaN, y)
    {
        if (cmp(y, 0) != 0)
            return finish(z);
        raise(kDomain);
        retval(x);
        if (version == kPosix)
            retval(kOne);
        else if (matherrFailed())
            setErrno(kEdom);
        return end();
    }
    if (cmp(x, 0) == 0)
    {
        if (cmp(y, 0) == 0) // pow(0, 0)
        {
            raise(kDomain);
            retval(0);
            if (version != kSvid)
                retval(kOne);
            else if (matherrFailed())
                setErrno(kEdom);
            return end();
        }
        if (test(0x272698u, y) == 0 || cmp(y, 0) >= 0)
            return finish(z);
        raise(kDomain); // 0 to a negative power
        retval(version == kSvid ? 0ull : dcall(0x1F7660u, 0, ld<uint64_t>(rdram, kHugeVal)));
        if (posixNow() || matherrFailed())
            setErrno(kEdom);
        return end();
    }

    if (test(0x272698u, z) == 0 && test(0x272698u, x) != 0 && test(0x272698u, y) != 0)
    {
        if (test(0x272890u, z) != 0) // a negative to a non-whole power
        {
            raise(kDomain);
            retval(version == kSvid ? 0ull : ld<uint64_t>(rdram, 0x6ABB38u));
            if (posixNow() || matherrFailed())
                setErrno(kEdom);
            return end();
        }
        raise(kOverflow);
        const uint64_t huge = version == kSvid ? ld<uint64_t>(rdram, 0x6ABB40u) : ld<uint64_t>(rdram, kHugeVal);
        retval(huge);
        const uint64_t half = dcall(0x1F76C8u, y, kHalf); // y *= 0.5
        if (cmp(x, 0) < 0 && cmp(test(0x2728F0u, half), half) != 0)
            retval(version == kSvid ? ld<uint64_t>(rdram, 0x6ABB48u) : dcall(0x1F7660u, 0, huge));
        if (posixNow() || matherrFailed())
            setErrno(kErange);
        return end();
    }

    if (cmp(z, 0) != 0 || test(0x272698u, x) == 0 || test(0x272698u, y) == 0)
        return finish(z);
    raise(kUnderflow);
    retval(0);
    if (posixNow() || matherrFailed())
        setErrno(kErange);
    end();
}
