// 0x26CFB0 Powf26CFB0(x, y) (C library powf wrapper, newlib's wf_pow.c): z = 0x26FAD8 __ieee754_powf(x, y), given
// back for _LIB_VERSION (0x6ACB58) _IEEE_ (-1), y NaN (0x272CD0 isnanf) and every case not below. A struct
// exception on the stack {type, name "powf" (0x6ABB78), arg1 = x, arg2 = y as doubles (0x1F8150), retval, err 0}
// is raised for: powf(NaN, 0) (DOMAIN, retval x, 1.0 under _POSIX_), powf(0, 0) (DOMAIN, 1.0 unless _SVID_),
// 0 to a finite negative power (DOMAIN, 0 for _SVID_ else -HUGE_VAL), a NaN result from finite x, y (DOMAIN, 0 or
// the NaN at 0x6ABB80), an infinite one (OVERFLOW: +-HUGE (0x6ABB88 / 0x6ABB90) for _SVID_ else +-HUGE_VAL (0x6ACB50),
// negative when x < 0 and y / 2 (made in double) is not whole (0x2728F0 rint)) and a 0 one (UNDERFLOW, 0). errno
// (0x312268) gets EDOM (33) / ERANGE (34) under _POSIX_ or when 0x2728C8 matherr gives 0 (but powf(NaN, 0) and
// powf(0, 0) only take the matherr route); a non-zero err goes to errno; the result is retval as a float (0x1F7E60).
// 0x272CA8 is finitef. v0 is left as each path leaves it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x26CFB0, Powf26CFB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    g.stf(frame.at(0x98), ctx->f[23]);
    g.stf(frame.at(0x80), ctx->f[20]);
    st<uint64_t>(rdram, frame.at(0x60), reg64(ctx, 19));
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 16));
    g.stf(frame.at(0x88), ctx->f[21]);
    st<uint64_t>(rdram, frame.at(0x70), reg64(ctx, 31));
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 18));
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 17));
    g.stf(frame.at(0x90), ctx->f[22]);
    constexpr uint32_t kLibVersion = 0x6ACB58u, kName = 0x6ABB78u, kHugeVal = 0x6ACB50u;
    constexpr int32_t kIeee = -1, kSvid = 0, kPosix = 2;
    constexpr uint32_t kDomain = 1, kOverflow = 3, kUnderflow = 4, kEdom = 33, kErange = 34;
    constexpr uint64_t kOne = 0x3FF0000000000000ull, kHalf = 0x3FE0000000000000ull;
    const float x = ctx->f[12], y = ctx->f[13];
    auto finish = [&](float result)
    {
        ctx->f[0] = result;
        static const uint32_t kAt[4] = {0x30, 0x40, 0x50, 0x60};
        for (int i = 0; i < 4; ++i)
            setReg64(ctx, 16 + i, ld<uint64_t>(rdram, frame.at(kAt[i])));
        ctx->pc = reg(ctx, 31);
    };
    auto fcall = [&](uint32_t fn, float a) // a float in f12; gives v0
    {
        ctx->f[12] = a;
        return call(rdram, ctx, runtime, fn, {});
    };
    auto toDouble = [&](float a)
    {
        fcall(0x1F8150u, a);
        return reg64(ctx, 2);
    };
    auto dcall = [&](uint32_t fn, uint64_t a, uint64_t b)
    {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    const uint32_t exc = frame.at(0); // type, name, arg1, arg2, retval (doubles at +8 / +0x10 / +0x18), err (+0x20)
    auto raise = [&](uint32_t type)
    {
        g.st32(exc, type);
        g.st32(exc + 4u, kName);
        g.st32(exc + 0x20u, 0);
        st<uint64_t>(rdram, exc + 8u, toDouble(x));
        st<uint64_t>(rdram, exc + 0x10u, toDouble(y));
    };
    auto setErrno = [&](uint32_t value) { g.st32(call(rdram, ctx, runtime, 0x312268u, {}), value); };
    auto matherrFailed = [&]() { return call(rdram, ctx, runtime, 0x2728C8u, {exc}) == 0; };
    auto end = [&]()
    {
        if (g.ld32(exc + 0x20u) != 0)
            setErrno(g.ld32(exc + 0x20u));
        setReg64(ctx, 4, ld<uint64_t>(rdram, exc + 0x18u));
        call(rdram, ctx, runtime, 0x1F7E60u, {});
        finish(ctx->f[0]);
    };

    ctx->f[12] = x;
    ctx->f[13] = y;
    call(rdram, ctx, runtime, 0x26FAD8u, {});
    const float z = ctx->f[0];
    const int32_t version = static_cast<int32_t>(g.ld32(kLibVersion));
    if (version == kIeee)
    {
        setReg(ctx, 2, static_cast<uint32_t>(kIeee));
        return finish(z);
    }
    if (fcall(0x272CD0u, y) != 0)
        return finish(z);

    if (fcall(0x272CD0u, x) != 0) // powf(NaN, y)
    {
        if (!eq_s(y, 0.0f))
        {
            setReg(ctx, 2, 0x6B0000u);
            return finish(z);
        }
        raise(kDomain);
        st<uint64_t>(rdram, exc + 0x18u, toDouble(x));
        if (version == kPosix)
            st<uint64_t>(rdram, exc + 0x18u, kOne);
        else if (matherrFailed())
            setErrno(kEdom);
        return end();
    }

    if (eq_s(x, 0.0f))
    {
        if (eq_s(y, 0.0f)) // powf(0, 0)
        {
            raise(kDomain);
            st<uint64_t>(rdram, exc + 0x18u, 0);
            if (version != kSvid)
                st<uint64_t>(rdram, exc + 0x18u, kOne);
            else if (matherrFailed())
                setErrno(kEdom);
            return end();
        }
        if (fcall(0x272CA8u, y) == 0)
            return finish(z);
        if (!lt_s(y, 0.0f))
        {
            setReg(ctx, 2, 0x6B0000u);
            return finish(z);
        }
        raise(kDomain); // 0 to a negative power
        st<uint64_t>(rdram, exc + 0x18u, version == kSvid ? 0ull : dcall(0x1F7660u, 0, ld<uint64_t>(rdram, kHugeVal)));
        if (static_cast<int32_t>(g.ld32(kLibVersion)) == kPosix || matherrFailed())
            setErrno(kEdom);
        return end();
    }

    uint32_t last = fcall(0x272CA8u, z);
    if (last == 0 && (last = fcall(0x272CA8u, x)) != 0 && (last = fcall(0x272CA8u, y)) != 0)
    {
        if (fcall(0x272CD0u, z) != 0) // a negative to a non-whole power
        {
            raise(kDomain);
            st<uint64_t>(rdram, exc + 0x18u, version == kSvid ? 0ull : ld<uint64_t>(rdram, 0x6ABB80u));
            if (static_cast<int32_t>(g.ld32(kLibVersion)) == kPosix || matherrFailed())
                setErrno(kEdom);
            return end();
        }
        raise(kOverflow);
        const uint64_t huge = version == kSvid ? ld<uint64_t>(rdram, 0x6ABB88u) : ld<uint64_t>(rdram, kHugeVal);
        st<uint64_t>(rdram, exc + 0x18u, huge);
        // y *= 0.5 (in double), then rint(y) != y for x < 0 makes it negative
        setReg64(ctx, 4, dcall(0x1F76C8u, toDouble(y), kHalf));
        call(rdram, ctx, runtime, 0x1F7E60u, {});
        const float half = ctx->f[0];
        if (static_cast<int32_t>(dcall(0x1F7BF0u, toDouble(x), 0)) < 0)
        {
            setReg64(ctx, 4, toDouble(half));
            call(rdram, ctx, runtime, 0x2728F0u, {});
            const uint64_t whole = reg64(ctx, 2);
            if (dcall(0x1F7BF0u, whole, toDouble(half)) != 0)
                st<uint64_t>(rdram, exc + 0x18u, version == kSvid ? ld<uint64_t>(rdram, 0x6ABB90u) : dcall(0x1F7660u, 0, huge));
        }
        if (static_cast<int32_t>(g.ld32(kLibVersion)) == kPosix || matherrFailed())
            setErrno(kErange);
        return end();
    }

    setReg(ctx, 2, last);
    if (!eq_s(z, 0.0f))
        return finish(z);
    if (fcall(0x272CA8u, x) == 0)
        return finish(z);
    const bool yFinite = fcall(0x272CA8u, y) != 0;
    setReg(ctx, 2, 0x6B0000u);
    if (!yFinite)
        return finish(z);
    raise(kUnderflow);
    st<uint64_t>(rdram, exc + 0x18u, 0);
    if (static_cast<int32_t>(g.ld32(kLibVersion)) == kPosix || matherrFailed())
        setErrno(kErange);
    end();
}
