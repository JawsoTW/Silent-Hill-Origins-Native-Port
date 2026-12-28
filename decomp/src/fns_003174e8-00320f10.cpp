// Hand-written game functions 0x3174E8 to 0x320F10 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x3174E8 Call317510WithReent
//   0x317510 strtok_r
//   0x3175B0 strupr
//   0x317630 StrCat16
//   0x3176A8 StrCmp16
//   0x317700 StrLen16
//   0x317740 RoundDigits
//   0x3177B0 strrev
//   0x317828 itoa
//   0x3178C8 FormatDouble
//   0x317E88 BufferedWrite728FE8
//   0x317F90 vfprintf
//   0x318060 vfprintf_r
//   0x3190A8 GroupDigits
//   0x319258 BufferedWrite729068
//   0x319360 vfiprintf_r
//   0x31A268 RoundDigits16
//   0x31A2D8 StrRev16
//   0x31A350 itoa16
//   0x31A3F8 FormatDoubleWide
//   0x31AA80 vfwprintf
//   0x31AB48 BufferedWrite729238
//   0x31AC50 WriteWideText
//   0x31AD58 vfwprintf_r
//   0x31BDA0 GroupDigitsWide
//   0x31BF58 vfiwprintf_r
//   0x31CE70 malloc_extend_top
//   0x31D0D8 _malloc_r
//   0x31D808 _free_r
//   0x31DB00 _malloc_trim_r
//   0x31DC70 _realloc_r
//   0x31E1F0 _calloc_r
//   0x31E2B0 _memalign_r
//   0x31E480 _strtol_r
//   0x31E6B0 ReentWrapper31E480
//   0x31E6E8 tolower
//   0x31E708 toupper
//   0x31E728 Addr6B2240
//   0x31E740 CallWithReent31E728
//   0x31E768 floor
//   0x31E958 __ieee754_fmod
//   0x31EDA0 __ieee754_log
//   0x31F3B8 __ieee754_log10
//   0x31F560 close_r
//   0x31F5B8 fstat_r
//   0x31F618 Reent3_321A10
//   0x31F678 SyscallErrno321968
//   0x31F6D8 SyscallErrno321A18
//   0x31F738 SyscallErrno3218E8
//   0x31F798 __sfvwrite
//   0x31FB60 ungetc
//   0x31FCF8 swsetup
//   0x31FDE0 Nothing31FDE0
//   0x31FDE8 Nothing31FDE8
//   0x31FDF0 Balloc
//   0x31FE98 Bfree31FE98
//   0x31FED0 multadd
//   0x31FFD8 __s2b
//   0x320110 hi0bits
//   0x320198 Lo0Bits2
//   0x320258 CreateWithValue
//   0x320290 __multiply
//   0x320498 pow5mult
//   0x320598 __lshift
//   0x3206F0 BigintCompare2
//   0x320758 __mdiff
//   0x3208E8 Ulp2
//   0x3209B0 __b2d
//   0x320B48 __d2b
//   0x320CC8 ratio320CC8
//   0x320D90 StrCpy16
//   0x320DF0 FindChar16N
//   0x320EA8 CopyHalfwords
//   0x320F00 RFU000_320F00
//   0x320F10 ResetEE

// ===== 0x3174E8 Call317510WithReent (was 003174e8_Call317510WithReent.cpp) =====
// 0x3174E8 Call317510WithReent (a, b): returns 0x317510(a, b, &reent->+0x5C) (reent pointer at 0x686CCC)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_003174e8 {
PS2X_DECOMP(0x3174E8, Call317510WithReent, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    (static_cast<void>(jal(rdram, ctx, runtime, 0x317510u, {arg(ctx, 0), arg(ctx, 1), g.ld32(0x686CCCu) + 0x5C})), retVoid(ctx));
}
} // namespace fn_003174e8

// ===== 0x317510 strtok_r (was 00317510_strtok_r.cpp) =====
// 0x317510 strtok_r (s, delim, &last): newlib's __strtok_r: s = *last when null (null there too: 0); skips leading delimiter
// characters (signed char compares), none left: *last = 0 and 0; else the token runs to the next delimiter, which
// becomes a 0 (*last = the character after it), or to the end of the string (*last = 0). Returns the token
#include "decomp_d.h"
namespace fn_00317510 {
PS2X_DECOMP(0x317510, strtok_r, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t delim = arg(ctx, 1), last = arg(ctx, 2);
    auto ch = [&](uint32_t p) { return static_cast<int8_t>(g.ld8(p)); };
    uint32_t s = arg(ctx, 0);
    if (reg64(ctx, 4) == 0)
    {
        s = g.ld32(last);
        if (s == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    int8_t c;
    bool isDelim;
    do // skip the delimiters in front
    {
        c = ch(s++);
        isDelim = false;
        for (uint32_t d = delim; ch(d) != 0; ++d)
            if (ch(d) == c)
            {
                isDelim = true;
                break;
            }
    } while (isDelim);
    if (c == 0)
    {
        g.st32(last, 0);
        ret(ctx, 0);
        return;
    }
    const uint32_t token = s - 1;
    for (;;)
    {
        c = ch(s++);
        for (uint32_t d = delim;; ++d)
        {
            const int8_t sc = ch(d);
            if (sc == c)
            {
                if (c == 0)
                    s = 0;
                else
                    g.st8(s - 1, 0);
                g.st32(last, s);
                ret(ctx, token);
                return;
            }
            if (sc == 0)
                break;
        }
    }
}
} // namespace fn_00317510

// ===== 0x3175B0 strupr (was 003175b0_strupr.cpp) =====
// 0x3175B0 strupr (s): newlib's strupr: every lower-case (ctype bit 2) char (newlib ctype table 0x6B11D1, indexed by the
// signed char) goes through toupper (0x31E708); returns s
#include "decomp_d.h"
namespace fn_003175b0 {
PS2X_DECOMP(0x3175B0, strupr, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    for (uint32_t p = s; g.ld8(p) != 0; ++p)
    {
        const uint32_t c = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(p))));
        if ((g.ld8(c + 0x6B11D1u) & 2u) != 0)
            g.st8(p, static_cast<uint8_t>(jal(rdram, ctx, runtime, 0x31E708u, {c})));
    }
    ret(ctx, s);
}
} // namespace fn_003175b0

// ===== 0x317630 StrCat16 (was 00317630_StrCat16.cpp) =====
// 0x317630 StrCat16 (dst, src): appends the 16-bit string src to dst (lengths from 0x317700, copy with 0x1D7F70) and ends it;
// returns dst
#include "decomp_d.h"
namespace fn_00317630 {
PS2X_DECOMP(0x317630, StrCat16, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t end = (jal(rdram, ctx, runtime, 0x317700u, {dst}) << 1) + dst;
    const uint32_t bytes = jal(rdram, ctx, runtime, 0x317700u, {src}) << 1;
    jal(rdram, ctx, runtime, 0x1D7F70u, {end, src, bytes});
    g.st16(bytes + end, 0);
    ret(ctx, dst);
}
} // namespace fn_00317630

// ===== 0x3176A8 StrCmp16 (was 003176a8_StrCmp16.cpp) =====
// 0x3176A8 StrCmp16(a, b): compares two strings of 16-bit characters (wcscmp): the difference of the first pair that
// differs, or 0.
#include "ps2x_decomp.h"
namespace fn_003176a8 {
PS2X_DECOMP(0x3176A8, StrCmp16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    for (;;)
    {
        if (g.ld16(a) == 0 && g.ld16(b) == 0)
            return ret(ctx, 0);
        const uint32_t ca = g.ld16(a), cb = g.ld16(b);
        if (ca != 0)
            a += 2;
        if (cb != 0)
            b += 2;
        if (ca != cb)
            return ret(ctx, ca - cb);
    }
}
} // namespace fn_003176a8

// ===== 0x317700 StrLen16 (was 00317700_StrLen16.cpp) =====
// 0x317700 StrLen16(s): the number of 16-bit characters before the ending 0 (a wide-string strlen).
#include "ps2x_decomp.h"
namespace fn_00317700 {
PS2X_DECOMP(0x317700, StrLen16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    uint32_t n = 0;
    while (g.ld16(s + n * 2) != 0)
        ++n;
    ret(ctx, n);
}
} // namespace fn_00317700

// ===== 0x317740 RoundDigits (was 00317740_RoundDigits.cpp) =====
// 0x317740 RoundDigits(digits, n): rounds the n ASCII digits at digits to n - 1: if the last is '5' or more (as a
// signed char) it becomes '0' and the carry runs back over '9's (each made '0'). Returns 1, or 0 when the carry
// reaches a '9' at the first digit. Quirks of the original: that first '9' is left as it is, and with n = 1 the carry
// lands on the byte before digits.
#include "ps2x_decomp.h"
namespace fn_00317740 {
PS2X_DECOMP(0x317740, RoundDigits, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t digits = arg(ctx, 0);
    int32_t i = static_cast<int32_t>(arg(ctx, 1));
    if (i <= 0)
        return ret(ctx, 1);
    --i;
    if (static_cast<int8_t>(g.ld8(digits + i)) < '5')
        return ret(ctx, 1);
    g.st8(digits + i, '0');
    while (--i > 0 && g.ld8(digits + i) == '9')
        g.st8(digits + i, '0');
    const uint32_t p = digits + static_cast<uint32_t>(i);
    const uint8_t c = g.ld8(p);
    if (c == '9')
        return ret(ctx, 0);
    g.st8(p, static_cast<uint8_t>(c + 1));
    ret(ctx, 1);
}
} // namespace fn_00317740

// ===== 0x3177B0 strrev (was 003177b0_strrev.cpp) =====
// 0x3177B0 strrev(s): reverses the string s in place. Returns s.
#include "ps2x_decomp.h"
namespace fn_003177b0 {
PS2X_DECOMP(0x3177B0, strrev, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    uint32_t len = 0;
    if (g.ld8(s) != 0)
        for (len = 1; g.ld8(s + len) != 0;)
            ++len;
    int32_t j = static_cast<int32_t>(len) - 1;
    if (j <= 0)
        return ret(ctx, s);
    int32_t i = 0;
    uint32_t a = s, b = s + static_cast<uint32_t>(j);
    do
    {
        const uint8_t cb = g.ld8(b);
        ++i;
        const uint8_t ca = g.ld8(a);
        --j;
        g.st8(a, cb);
        g.st8(b, ca);
        ++a;
        --b;
    } while (i < j);
    ret(ctx, s);
}
} // namespace fn_003177b0

// ===== 0x317828 itoa (was 00317828_itoa.cpp) =====
// 0x317828 itoa (v, buf, base): newlib-style itoa: for a negative v only base 10 negates it; digits (from the table at 0x687038)
// low first by unsigned division, a '-' after them for any negative v (any base, as the game does), a 0 end, then
// reversed in place by 0x3177B0, whose result it returns (base 0: the game's break 7 and the EE's division results)
#include "decomp_d.h"
namespace fn_00317828 {
PS2X_DECOMP(0x317828, itoa, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t v = arg(ctx, 0);
    const uint32_t buf = arg(ctx, 1), base = arg(ctx, 2);
    const bool neg = (v >> 31) != 0;
    if (neg && base == 10)
        v = 0u - v;
    uint32_t n = 0;
    divuLo(ctx, v, base);
    for (;;)
    {
        if (base == 0)
            divZeroBreak(rdram, ctx, runtime);
        const uint32_t at = buf + n++;
        const uint32_t rem = static_cast<uint32_t>(ctx->hi);
        v = static_cast<uint32_t>(ctx->lo);
        g.st8(at, g.ld8(rem + 0x687038u));
        if (base == 0)
            divZeroBreak(rdram, ctx, runtime);
        if (v == 0)
            break;
        divuLo(ctx, v, base);
    }
    if (neg)
        g.st8(buf + n++, '-');
    g.st8(buf + n, 0);
    jal(rdram, ctx, runtime, 0x3177B0u, {buf});
    retVoid(ctx);
}
} // namespace fn_00317828

// ===== 0x3178C8 FormatDouble (was 003178c8_FormatDouble.cpp) =====
// 0x3178C8 FormatDouble (value as a 64-bit double, precision, format 'f' or 'e', strip, signOut): writes the number into the
// static buffer 0x728F40 and returns it, all in soft float (__cmpdf2 0x1F7BF0, __subdf3 0x1F7660, __muldf3 0x1F76C8,
// __fixdfsi 0x1F7CF8, __floatsidf 0x1F7C40, floor 0x31E768, fmod 0x31E958): NaN / infinity copy "nan" / "inf" / "-inf"
// (0x6B1860..0x6B1870); a minus goes to signOut or the buffer; the integer digits (at most 0xA3) come from repeated fmod
// 10, the value is scaled to one digit for 'e' (exponent in s3), then precision digits more are taken while they are
// above the error bound (2^-54, times 10 each digit), the last rounded at 0.5 and the carry run through by 0x317740 (a
// new leading 1 when it overflows); a "." goes in, strip drops trailing zeros (and a lone "."), 'e' adds e+NN / e-NN
// (0x317828 writes the exponent)
#include "decomp_d.h"
namespace fn_003178c8 {
PS2X_DECOMP(0x3178C8, FormatDouble, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t buffer = 0x728F40u;
    const uint64_t value0 = reg64(ctx, 4);
    const int32_t precision = static_cast<int32_t>(arg(ctx, 1));
    const int32_t format = static_cast<int8_t>(static_cast<uint8_t>(arg(ctx, 2)));
    const uint32_t strip = arg(ctx, 3), signOut = arg(ctx, 4);
    const Frame frame(ctx, 0xB0);
    const uint32_t high = static_cast<uint32_t>(value0 >> 32), low = static_cast<uint32_t>(value0);
    const uint64_t one = 0x3FF0000000000000ull, ten = 0x4024000000000000ull, tenth = 0x3FB999999999999Aull;
    const uint64_t half = 0x3FE0000000000000ull;
    auto d2 = [&](uint32_t fn, uint64_t a, uint64_t b) { // a soft-float call on two doubles
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        jal(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    auto d1 = [&](uint32_t fn, uint64_t a) {
        setReg64(ctx, 4, a);
        jal(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    auto cmp = [&](uint64_t a, uint64_t b) { return static_cast<int32_t>(static_cast<uint32_t>(d2(0x1F7BF0u, a, b))); };
    if (((high >> 20) & 0x7FF) == 0x7FF)
    {
        if ((high & 0xFFFFF) != 0 || low != 0)
            g.st32(buffer, g.ld32(0x6B1870u)); // "nan"
        else if ((high & 0x80000000u) != 0)
        {
            g.st32(buffer, g.ld32(0x6B1860u)); // "-inf"
            g.st8(buffer + 4, g.ld8(0x6B1864u));
        }
        else
            g.st32(buffer, g.ld32(0x6B1868u)); // "inf"
        ret(ctx, buffer);
        return;
    }
    int32_t digitsMore = precision; // s5
    int32_t n = 0;                  // digits written (s4)
    uint64_t value = value0;
    uint32_t out;                   // the digits start here (s6)
    setReg(ctx, 6, low);
    if (cmp(value, 0) < 0)
    {
        if (signOut != 0)
        {
            g.st8(signOut, '-');
            out = buffer;
        }
        else
        {
            g.st8(buffer, '-');
            out = buffer + 1;
        }
        value = d2(0x1F7660u, 0, value);
    }
    else
        out = buffer;
    int32_t exponent = 0; // s3
    if (cmp(value, one) >= 0)
    {
        // the integer digits, last first, then turned round
        uint64_t ipart = d1(0x31E768u, value);
        value = d2(0x1F7660u, value, ipart);
        for (;;)
        {
            if (!(n < 0xA3))
                break;
            setReg(ctx, 7, static_cast<uint32_t>(n - 1));
            const int32_t digit = static_cast<int32_t>(static_cast<uint32_t>(d1(0x1F7CF8u, d2(0x31E958u, ipart, ten))));
            g.st8(out + n, static_cast<uint8_t>(digit + 0x30));
            const uint64_t asDouble = d1(0x1F7C40u, static_cast<uint64_t>(static_cast<int64_t>(digit)));
            ++n;
            ipart = d2(0x1F76C8u, d2(0x1F7660u, ipart, asDouble), tenth);
            if (cmp(ipart, one) < 0)
                break;
        }
        int32_t j = n - 1;
        if (j > 0)
        {
            uint32_t a1 = out, a2 = out + static_cast<uint32_t>(j);
            int32_t i = 0;
            do
            {
                const uint8_t hi = g.ld8(a2), lo = g.ld8(a1);
                ++i;
                --j;
                g.st8(a1, hi);
                g.st8(a2, lo);
                ++a1;
                --a2;
            } while (i < j);
            setReg(ctx, 6, a2);
        }
        setReg(ctx, 7, static_cast<uint32_t>(j));
        exponent = n;
    }
    if (exponent == 0)
    {
        if (format == 'f')
        {
            g.st8(out, '0');
            n = 1;
        }
        else
        {
            if (cmp(value, 0) != 0)
                for (;;)
                {
                    // scale up to one digit before the point
                    value = d2(0x1F76C8u, value, ten);
                    if (cmp(value, one) >= 0 || exponent < -0x3FC)
                    {
                        --exponent;
                        break;
                    }
                    --exponent;
                }
            if (cmp(value, one) >= 0)
            {
                digitsMore = precision + 1;
                value = d2(0x1F76C8u, value, tenth);
            }
        }
    }
    int32_t last; // s1
    if (exponent < 0)
        last = digitsMore;
    else if (format != 'f')
        last = digitsMore + 1;
    else
        last = digitsMore + (exponent > 0 ? exponent : 1);
    const int32_t length = last + 1; // fp
    uint64_t bound = 0x3C90000000000000ull; // 2^-54
    int32_t digit;
    for (;;)
    {
        value = d2(0x1F76C8u, value, ten);
        digit = static_cast<int32_t>(static_cast<uint32_t>(d1(0x1F7CF8u, value)));
        const uint64_t asDouble = d1(0x1F7C40u, static_cast<uint64_t>(static_cast<int64_t>(digit)));
        value = d2(0x1F7660u, value, asDouble);
        bound = d2(0x1F76C8u, bound, ten);
        if (!(n < last) || cmp(value, bound) < 0 || cmp(value, d2(0x1F7660u, one, bound)) > 0)
            break;
        g.st8(out + n, static_cast<uint8_t>(digit + 0x30));
        ++n;
    }
    if (!(cmp(value, half) < 0))
        ++digit;
    g.st8(out + n, static_cast<uint8_t>(digit + 0x30));
    ++n;
    while (!(last < n))
    {
        g.st8(out + n, '0');
        ++n;
    }
    if (jal(rdram, ctx, runtime, 0x317740u, {out, static_cast<uint32_t>(length)}) == 0)
    {
        g.st8(out, '1'); // the carry ran off the front
        last = length;
        ++exponent;
    }
    if (precision != 0)
    {
        int32_t point = 1;
        if (format == 'f' && !(exponent < 1))
            point = exponent;
        for (int32_t k = last; point < k; --k)
            g.st8(out + k, g.ld8(out + k - 1));
        g.st8(out + point, '.');
    }
    else
        --last;
    if (strip != 0)
    {
        while (last != 0 && static_cast<int8_t>(g.ld8(out + last)) == '0')
            --last;
        if (static_cast<int8_t>(g.ld8(out + last)) == '.')
            --last;
    }
    if (format == 'f')
    {
        g.st8(out + last + 1, 0);
        ret(ctx, buffer);
        return;
    }
    ++last;
    g.st8(out + last, static_cast<uint8_t>(format));
    ++last;
    if (exponent >= 0)
    {
        if (exponent != 0)
            --exponent;
        g.st8(out + last, '+');
        if (exponent < 10)
        {
            ++last;
            g.st8(out + last, '0');
        }
    }
    else
    {
        g.st8(out + last, '-');
        if (!(exponent < -9))
        {
            ++last;
            g.st8(out + last, '0');
        }
        exponent = -exponent;
    }
    ++last;
    jal(rdram, ctx, runtime, 0x317828u, {static_cast<uint32_t>(exponent), out + last, 10});
    ret(ctx, buffer);
}
} // namespace fn_003178c8

// ===== 0x317E88 BufferedWrite728FE8 (was 00317e88_BufferedWrite728FE8.cpp) =====
// 0x317E88 BufferedWrite728FE8 (fd, data, n, flush): a 0x80-byte write buffer at 0x728FE8 (count word 0x687060, write pointer 0x687064): with flush
// == 1 the buffered bytes are written out (0x3218E8(fd, buffer, count)), the buffer emptied and that result returned; else
// the n bytes of data are added one by one, writing the buffer out each time it holds 0x80 bytes (0 when that write
// returns 0); returns n
#include "decomp_d.h"
namespace fn_00317e88 {
PS2X_DECOMP(0x317E88, BufferedWrite728FE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t fd = arg(ctx, 0), data = arg(ctx, 1);
    const uint64_t n = reg64(ctx, 6);
    const uint32_t buffer = 0x728FE8u, countAt = 0x687060u, writeAt = 0x687064u;
    if (reg64(ctx, 7) == 1)
    {
        jal(rdram, ctx, runtime, 0x3218E8u, {fd, buffer, g.ld32(countAt)});
        g.st32(countAt, 0);
        g.st32(writeAt, buffer);
        retVoid(ctx);
        return;
    }
    uint64_t i = 0;
    for (; i < n; ++i)
    {
        g.st8(g.ld32(writeAt), g.ld8(data + static_cast<uint32_t>(i)));
        const uint32_t count = g.ld32(countAt) + 1;
        const uint32_t next = g.ld32(writeAt) + 1;
        g.st32(countAt, count);
        g.st32(writeAt, next);
        if (static_cast<int32_t>(count) >= 0x80)
        {
            jal(rdram, ctx, runtime, 0x3218E8u, {fd, buffer, count});
            g.st32(writeAt, buffer);
            g.st32(countAt, 0);
            if (reg64(ctx, 2) == 0)
            {
                ret(ctx, 0);
                return;
            }
        }
    }
    setReg64(ctx, 2, i);
    retVoid(ctx);
}
} // namespace fn_00317e88

// ===== 0x317F90 vfprintf (was 00317f90_vfprintf.cpp) =====
// 0x317F90 vfprintf (fp, fmt, ap) (newlib's vfprintf front end): scans fmt for a float conversion (%e %f %g %E %G or the L size)
// and prints with 0x318060 (_vfprintf_r with floats) when it finds one, else with 0x319360 (the integer-only one), both
// as (fp->_data at +0x54, fp, fmt, ap); returns what the printer returns
#include "decomp_d.h"
namespace fn_00317f90 {
PS2X_DECOMP(0x317F90, vfprintf, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0), fmt = arg(ctx, 1), ap = arg(ctx, 2);
    // the game's jump table at 0x6B1880 sends these conversions to the printer that knows floats
    auto isFloat = [](uint32_t c) { return c == 'E' || c == 'G' || c == 'L' || c == 'e' || c == 'f' || c == 'g'; };
    auto belowA = [](uint8_t c) { return static_cast<int8_t>(c) < 0x41; };
    uint32_t printer = 0x319360u; // no float conversion in fmt: the smaller integer-only printer
    for (uint32_t p = fmt; g.ld8(p) != 0; p += 1)
    {
        if (g.ld8(p) != '%')
            continue;
        p += 1;
        if (g.ld8(p) == 0)
            break;
        // skip flags, width and precision (anything below 'A') up to the conversion letter
        while (belowA(g.ld8(p)) && g.ld8(p + 1) != 0)
            p += 1;
        if (isFloat(g.ld8(p)))
        {
            printer = 0x318060u;
            break;
        }
    }
    setReg(ctx, 8, fmt); // t0 still holds fmt, as in the game
    jal(rdram, ctx, runtime, printer, {g.ld32(fp + 0x54), fp, fmt, ap});
    retVoid(ctx);
}
} // namespace fn_00317f90

// ===== 0x318060 vfprintf_r (was 00318060_vfprintf_r.cpp) =====
// 0x318060 vfprintf_r (reent, fp, fmt, ap): the printf core. The format goes through mbtowc (0x315260; _impure_ptr 0x686CCC,
// MB_CUR_MAX 0x687520) up to each '%'; flags # ' * - + space . 0 width h l ll L q, conversions c d i D o O u U x X p s n e E f
// g G (doubles through 0x3178C8 cvt, %g picks e or f with log10 0x31F3B8), "(null)" for a null %s. ap slots are 8 bytes.
// Output: a string FILE (flags 0x200) is filled in place (_p +0, _w +8; memcpy 0x1D7F70, or inline copies for 1, 2 and 16
// bytes); any other FILE goes to the write helper 0x317E88(file, buf, n, 0) (file +0xE, set to 1 when +0xC is all 0), and
// 0x317E88(file, 0, 0, 1) at the end. Padding comes in 16-byte pieces of blanks 0x6B1910 / zeroes 0x6B1920. The ' flag groups
// digits with 0x3190A8. Returns the count
#include "decomp_d.h"
#include "ps2x_br64_10804.h" // port 10804
namespace fn_00318060 {
PS2X_DECOMP(0x318060, vfprintf_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 1), fmt = arg(ctx, 2);
    uint32_t ap = arg(ctx, 3);
    const Frame frame(ctx, 0x250);
    const uint32_t sp = frame.at(0);
    const uint32_t buf = sp + 0x10, bufEnd = sp + 0x16C, oxP = sp + 0x170, wcP = sp + 0x180, signP = sp + 0x182;
    const uint32_t stateP = sp + 0x184, sizeP = sp + 0x188; // in memory: callees get pointers to them
    constexpr uint32_t kMemcpy = 0x1D7F70u, kWrite = 0x317E88u, kStrlen = 0x312AE0u, kGroup = 0x3190A8u, kCmp = 0x1F7BF0u;
    constexpr uint32_t kBlanks = 0x6B1910u, kZeroes = 0x6B1920u, kLower = 0x6B1930u, kUpper = 0x6B1950u;
    jal(rdram, ctx, runtime, 0x31E740u); // (sees nothing)
    g.st32(stateP, 0);
    auto sx = [](uint8_t b) { return static_cast<int32_t>(static_cast<int8_t>(b)); };
    auto file = [&] { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(fp + 0xE)))); };
    auto sub = [](int32_t a, int32_t b) { return static_cast<int32_t>(static_cast<uint32_t>(a) - static_cast<uint32_t>(b)); };
    auto size = [&] { return static_cast<int32_t>(g.ld32(sizeP)); };
    // n bytes out: into a string FILE as far as it has room (small pieces copied inline when they fit), else written
    auto emit = [&](uint32_t src, int32_t n, bool inlineCopy) {
        if (g.ld16(fp + 0xC) & 0x200)
        {
            const int32_t w = static_cast<int32_t>(g.ld32(fp + 8));
            if (n < w && inlineCopy)
            {
                uint8_t bytes[16];
                for (int32_t k = 0; k < n; ++k)
                    bytes[k] = g.ld8(src + k);
                const uint32_t p = g.ld32(fp);
                for (int32_t k = 0; k < n; ++k)
                    g.st8(p + k, bytes[k]);
                g.st32(fp, g.ld32(fp) + n);
                g.st32(fp + 8, g.ld32(fp + 8) - n);
            }
            else if (n < w)
            {
                jal(rdram, ctx, runtime, kMemcpy, {g.ld32(fp), src, static_cast<uint32_t>(n)});
                g.st32(fp, g.ld32(fp) + n);
                g.st32(fp + 8, g.ld32(fp + 8) - n);
            }
            else
            {
                jal(rdram, ctx, runtime, kMemcpy, {g.ld32(fp), src, static_cast<uint32_t>(w)});
                const uint32_t p = g.ld32(fp), left = g.ld32(fp + 8);
                g.st32(fp + 8, 0);
                g.st32(fp, p + left);
            }
        }
        else
        {
            if (g.ld32(fp + 0xC) == 0)
                g.st16(fp + 0xE, 1);
            jal(rdram, ctx, runtime, kWrite, {file(), src, static_cast<uint32_t>(n), 0});
        }
    };
    auto pad = [&](uint32_t with, int32_t n) {
        if (n <= 0)
            return;
        for (; n > 16; n -= 16)
            emit(with, 16, true);
        emit(with, n, false);
    };
    uint32_t s = fmt, count = 0; // characters out so far
    for (;;)
    {
        // copy up to the next '%'
        const uint32_t start = s;
        int32_t n;
        for (;;)
        {
            n = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x315260u, {g.ld32(0x686CCCu), wcP, s, g.ld32(0x687520u), stateP}));
            if (n <= 0)
                break;
            s += n;
            if (g.ld16(wcP) == '%')
            {
                --s;
                break;
            }
        }
        if (const int32_t m = static_cast<int32_t>(s - start))
        {
            emit(start, m, false);
            count += m;
        }
        if (n <= 0)
            break;
        if (static_cast<int32_t>(g.ld32(fp + 8)) <= 0 && (g.ld16(fp + 0xC) & 0x200))
        {
            ret(ctx, count); // a full string
            return;
        }
        g.st8(signP, 0);
        ++s;
        uint32_t flags = 0, cp = 0, digits = 0;
        int32_t width = 0, prec = -1, dprec = 0, base = 0;
        uint64_t v = 0;
        int32_t c;
    rflag:
        c = sx(g.ld8(s++));
    reswitch:
        switch (c)
        {
        case ' ':
            if (!g.ld8(signP))
                g.st8(signP, ' ');
            goto rflag;
        case '#':
            flags |= 1;
            goto rflag;
        case '\'':
            flags |= 0x200; // group the digits
            goto rflag;
        case '*':
            ap += 8;
            width = static_cast<int32_t>(g.ld32(ap - 8));
            if (width < 0)
            {
                width = sub(0, width);
                flags |= 4;
            }
            goto rflag;
        case '-':
            flags |= 4;
            goto rflag;
        case '+':
            g.st8(signP, '+');
            goto rflag;
        case '.':
        {
            c = sx(g.ld8(s++));
            if (c == '*')
            {
                ap += 8;
                const int32_t p = static_cast<int32_t>(g.ld32(ap - 8));
                prec = p > -2 ? p : -1;
                goto rflag;
            }
            uint32_t p = 0;
            while (static_cast<uint32_t>(c - '0') < 10)
            {
                p = p * 10 + static_cast<uint32_t>(c - '0');
                c = sx(g.ld8(s++));
            }
            prec = static_cast<int32_t>(p) > -2 ? static_cast<int32_t>(p) : -1;
            goto reswitch;
        }
        case '0':
            flags |= 0x80;
            goto rflag;
        case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
        {
            uint32_t w = 0;
            do
            {
                w = w * 10 + static_cast<uint32_t>(c - '0');
                c = sx(g.ld8(s++));
            } while (static_cast<uint32_t>(c - '0') < 10);
            width = static_cast<int32_t>(w);
            goto reswitch;
        }
        case 'L':
            flags |= 8;
            goto rflag;
        case 'h':
            flags |= 0x40;
            goto rflag;
        case 'l':
            if (g.ld8(s) == 'l')
            {
                ++s;
                flags |= 0x20;
            }
            else
                flags |= 0x10;
            goto rflag;
        case 'q':
            flags |= 0x20;
            goto rflag;
        case 'c':
            ap += 8;
            g.st8(buf, g.ld8(ap - 8));
            cp = buf;
            g.st32(sizeP, 1);
            g.st8(signP, 0);
            goto field;
        case 'D':
            flags |= 0x10;
            [[fallthrough]];
        case 'd': case 'i':
            ap += 8;
            if (flags & 0x30)
                v = g.ld64(ap - 8);
            else if (flags & 0x40)
                v = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(g.ld16(ap - 8))));
            else
                v = sext(g.ld32(ap - 8));
            base = 1;
            // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) bgez on v (64-bit) tests only its low 32 bits here; the real EE tests all 64 (%lld)
            if (br64(v) < 0)
            {
                v = 0 - v;
                g.st8(signP, '-');
            }
            goto number;
        case 'e': case 'E': case 'f': case 'g': case 'G':
        {
            if (prec == -1)
                prec = 6;
            ap += 8;
            const uint64_t d = g.ld64(ap - 8);
            uint32_t gStyle = 0;
            if (c == 'g' || c == 'G')
            {
                // %g: e style for exponents below -4 or from the precision on
                setReg64(ctx, 4, d);
                setReg(ctx, 5, 0);
                uint64_t mag;
                if (jal(rdram, ctx, runtime, kCmp) == 0)
                    mag = 0x3FF0000000000000ull; // log10 of 0 taken as 1.0
                else
                {
                    mag = d;
                    setReg64(ctx, 4, d);
                    setReg(ctx, 5, 0);
                    if (static_cast<int32_t>(jal(rdram, ctx, runtime, kCmp)) < 0)
                    {
                        setReg(ctx, 4, 0);
                        setReg64(ctx, 5, d);
                        jal(rdram, ctx, runtime, 0x1F7660u); // 0 - d
                        mag = reg64(ctx, 2);
                    }
                    setReg64(ctx, 4, mag);
                    jal(rdram, ctx, runtime, 0x31F3B8u); // log10
                    mag = reg64(ctx, 2);
                }
                bool eStyle;
                setReg64(ctx, 4, mag);
                setReg64(ctx, 5, 0xC010000000000000ull); // -4.0
                if (static_cast<int32_t>(jal(rdram, ctx, runtime, kCmp)) < 0)
                    eStyle = true;
                else
                {
                    setReg(ctx, 4, static_cast<uint32_t>(prec));
                    jal(rdram, ctx, runtime, 0x1F7C40u); // (double)prec
                    setReg64(ctx, 5, reg64(ctx, 2));
                    setReg64(ctx, 4, mag);
                    eStyle = static_cast<int32_t>(jal(rdram, ctx, runtime, kCmp)) >= 0;
                }
                c = eStyle ? (c == 'g' ? 'e' : 'E') : 'f';
                gStyle = 1;
            }
            if (flags & 1)
            {
                gStyle = 0;
                if (prec == 0)
                    prec = 1;
            }
            setReg64(ctx, 4, d);
            setReg(ctx, 5, static_cast<uint32_t>(prec));
            setReg(ctx, 6, static_cast<uint32_t>(c));
            setReg(ctx, 7, gStyle);
            setReg(ctx, 8, signP);
            cp = jal(rdram, ctx, runtime, 0x3178C8u); // the digits (the sign through signP)
            g.st32(sizeP, jal(rdram, ctx, runtime, kStrlen, {cp}));
            if (flags & 0x200)
                cp = jal(rdram, ctx, runtime, kGroup, {cp, cp, cp + g.ld32(sizeP), sizeP});
            goto field;
        }
        case 'n':
        {
            ap += 8;
            const uint32_t p = g.ld32(ap - 8);
            if (flags & 0x30)
                g.st64(p, sext(count));
            else if (flags & 0x40)
                g.st16(p, static_cast<uint16_t>(count));
            else
                g.st32(p, count);
            continue;
        }
        case 'O':
            flags |= 0x10;
            [[fallthrough]];
        case 'o':
            base = 0;
            goto unsigned_arg;
        case 'p':
            digits = kLower;
            ap += 8;
            base = 2;
            flags |= 2;
            c = 'x';
            v = sext(g.ld32(ap - 8));
            goto unsigned_number;
        case 's':
            ap += 8;
            cp = g.ld32(ap - 8);
            if (!cp)
                cp = 0x6B1948u; // "(null)"
            if (prec >= 0)
            {
                const uint32_t p = jal(rdram, ctx, runtime, 0x312278u, {cp, 0, static_cast<uint32_t>(prec)}); // memchr
                const int32_t len = static_cast<int32_t>(p - cp);
                g.st32(sizeP, static_cast<uint32_t>(p && !(prec < len) ? len : prec));
            }
            else
                g.st32(sizeP, jal(rdram, ctx, runtime, kStrlen, {cp}));
            g.st8(signP, 0);
            goto field;
        case 'U':
            flags |= 0x10;
            [[fallthrough]];
        case 'u':
            base = 1;
            goto unsigned_arg;
        case 'X':
            digits = kUpper;
            base = 2;
            goto unsigned_arg;
        case 'x':
            digits = kLower;
            base = 2;
            goto unsigned_arg;
        default:
            if (c == 0)
                goto done;
            g.st8(buf, static_cast<uint8_t>(c)); // any other character: printed as itself
            cp = buf;
            g.st32(sizeP, 1);
            g.st8(signP, 0);
            goto field;
        }
    unsigned_arg:
        ap += 8;
        if (flags & 0x30)
            v = g.ld64(ap - 8);
        else if (flags & 0x40)
            v = g.ld16(ap - 8);
        else
            v = g.ld32(ap - 8);
        if (base == 2 && (flags & 1) && v != 0)
            flags |= 2; // "0x"
    unsigned_number:
        g.st8(signP, 0);
    number:
        dprec = prec;
        if (prec >= 0)
            flags &= ~0x80u;
        cp = bufEnd;
        if (v != 0 || dprec != 0)
        {
            if (base == 0)
            {
                uint8_t ch;
                do
                {
                    ch = static_cast<uint8_t>((v & 7) + '0');
                    g.st8(--cp, ch);
                    v >>= 3;
                } while (v != 0);
                if ((flags & 1) && ch != '0')
                    g.st8(--cp, '0');
            }
            else if (base == 1)
            {
                while (v >= 10)
                {
                    setReg64(ctx, 4, v);
                    setReg(ctx, 5, 10);
                    g.st8(--cp, static_cast<uint8_t>(jal(rdram, ctx, runtime, 0x3299C8u) + '0')); // v % 10
                    setReg64(ctx, 4, v);
                    setReg(ctx, 5, 10);
                    jal(rdram, ctx, runtime, 0x1F6C28u); // v / 10
                    v = reg64(ctx, 2);
                }
                g.st8(--cp, static_cast<uint8_t>(v + '0'));
            }
            else if (base == 2)
            {
                do
                {
                    g.st8(--cp, g.ld8(digits + static_cast<uint32_t>(v & 15)));
                    v >>= 4;
                } while (v != 0);
            }
            else
            {
                cp = 0x6B1968u; // "bug in vfprintf: bad base"
                g.st32(sizeP, jal(rdram, ctx, runtime, kStrlen, {cp}));
                goto field;
            }
        }
        if (base == 1 && (flags & 0x200))
            cp = jal(rdram, ctx, runtime, kGroup, {buf, cp, bufEnd, sizeP});
        else
            g.st32(sizeP, bufEnd - cp);
    field:
        {
            // the field: [blanks] [sign or 0x] [zeroes] [precision zeroes] digits [blanks]
            int32_t realsz = dprec > size() ? dprec : size();
            if (g.ld8(signP))
                ++realsz;
            else
                realsz += flags & 2;
            const bool narrow = realsz < width;
            const uint32_t padMode = flags & 0x84, left = flags & 4;
            if (padMode == 0)
                pad(kBlanks, sub(width, realsz));
            if (g.ld8(signP))
                emit(signP, 1, true);
            else if (flags & 2)
            {
                g.st8(oxP, '0');
                g.st8(oxP + 1, static_cast<uint8_t>(c));
                emit(oxP, 2, true);
            }
            if (padMode == 0x80)
                pad(kZeroes, sub(width, realsz));
            pad(kZeroes, sub(dprec, size()));
            emit(cp, size(), false);
            if (left)
                pad(kBlanks, sub(width, realsz));
            count += static_cast<uint32_t>(narrow ? width : realsz);
        }
    }
    done:
    if (!(g.ld16(fp + 0xC) & 0x200))
        jal(rdram, ctx, runtime, kWrite, {file(), 0, 0, 1}); // flush
    ret(ctx, count);
}
} // namespace fn_00318060

// ===== 0x3190A8 GroupDigits (was 003190a8_GroupDigits.cpp) =====
// 0x3190A8 GroupDigits (dst, start, end, &len): printf's ' flag: copies the number text start .. end into dst with a comma before every third
// digit left of the point, built backwards in a stack buffer and copied with 0x1D7F70 (memcpy); *len = the new length;
// returns dst (0 for a missing pointer); text with an exponent (E / e) is left as it is and start returned
#include "decomp_d.h"
namespace fn_003190a8 {
PS2X_DECOMP(0x3190A8, GroupDigits, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t fp = reg(ctx, 29), dst = arg(ctx, 0), start = arg(ctx, 1), end = arg(ctx, 2), lenOut = arg(ctx, 3);
    const uint64_t dst64 = reg64(ctx, 4), start64 = reg64(ctx, 5), end64 = reg64(ctx, 6);
    // a buffer on the stack below the frame (alloca) for the text with the commas, built from its end
    const uint32_t len = end - start;
    const uint32_t sp = fp - ((((end - start) + 0x19) >> 4) << 4);
    setReg(ctx, 29, sp);
    uint32_t count = len + 0xA;
    uint32_t out = sp + count - 1;
    if (dst64 == 0 || start64 == 0 || end64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(fp, 0);     // state: 0 digits, 1 after the point, 2 an exponent (then the text is left alone)
    g.st32(fp + 4, end); // where the point is
    if (!(end64 < start64))
    {
        uint32_t p = start;
        for (;;)
        {
            const uint32_t c = g.ld8(p);
            if (c == 'E' || c == 'e')
                g.st32(fp, 2);
            else if (c == '.')
            {
                const uint32_t state = g.ld32(fp);
                g.st32(fp + 4, p);
                if (state == 0)
                    g.st32(fp, 1);
            }
            p += 1;
            if (end64 < sext(p) || g.ld32(fp) == 2)
                break;
        }
    }
    if (g.ld32(fp) == 2)
    {
        setReg64(ctx, 2, start64);
        retVoid(ctx);
        return;
    }
    uint32_t q = end;
    const uint32_t point = g.ld32(fp + 4);
    if (start64 < end64)
    {
        int32_t digits = 0;
        do
        {
            g.st8(out, g.ld8(q));
            out -= 1;
            if (!(point < q)) // left of the point: a comma before every third digit
            {
                divLo(ctx, static_cast<uint32_t>(digits), 3);
                if (static_cast<int32_t>(ctx->hi) != 0 || digits == 0)
                    digits++;
                else
                {
                    digits++;
                    g.st8(out, ',');
                    count++;
                    out -= 1;
                }
            }
            q -= 1;
        } while (start < q);
    }
    g.st8(out, g.ld8(q));
    count -= 0xA;
    jal(rdram, ctx, runtime, 0x1D7F70u, {dst, out, count});
    g.st32(lenOut, count);
    setReg64(ctx, 2, dst64);
    retVoid(ctx);
}
} // namespace fn_003190a8

// ===== 0x319258 BufferedWrite729068 (was 00319258_BufferedWrite729068.cpp) =====
// 0x319258 BufferedWrite729068 (fd, data, n, flush): a 0x80-byte write buffer at 0x729068 (count word 0x687068, write pointer 0x68706C): with flush
// == 1 the buffered bytes are written out (0x3218E8(fd, buffer, count)), the buffer emptied and that result returned; else
// the n bytes of data are added one by one, writing the buffer out each time it holds 0x80 bytes (0 when that write
// returns 0); returns n
#include "decomp_d.h"
namespace fn_00319258 {
PS2X_DECOMP(0x319258, BufferedWrite729068, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t fd = arg(ctx, 0), data = arg(ctx, 1);
    const uint64_t n = reg64(ctx, 6);
    const uint32_t buffer = 0x729068u, countAt = 0x687068u, writeAt = 0x68706Cu;
    if (reg64(ctx, 7) == 1)
    {
        jal(rdram, ctx, runtime, 0x3218E8u, {fd, buffer, g.ld32(countAt)});
        g.st32(countAt, 0);
        g.st32(writeAt, buffer);
        retVoid(ctx);
        return;
    }
    uint64_t i = 0;
    for (; i < n; ++i)
    {
        g.st8(g.ld32(writeAt), g.ld8(data + static_cast<uint32_t>(i)));
        const uint32_t count = g.ld32(countAt) + 1;
        const uint32_t next = g.ld32(writeAt) + 1;
        g.st32(countAt, count);
        g.st32(writeAt, next);
        if (static_cast<int32_t>(count) >= 0x80)
        {
            jal(rdram, ctx, runtime, 0x3218E8u, {fd, buffer, count});
            g.st32(writeAt, buffer);
            g.st32(countAt, 0);
            if (reg64(ctx, 2) == 0)
            {
                ret(ctx, 0);
                return;
            }
        }
    }
    setReg64(ctx, 2, i);
    retVoid(ctx);
}
} // namespace fn_00319258

// ===== 0x319360 vfiprintf_r (was 00319360_vfiprintf_r.cpp) =====
// 0x319360 vfiprintf_r (reent, fp, fmt, ap): the integer-only printf core, the twin of vfprintf_r (0x318060) without
// floats and without the L flag (e E f g G L are printed as themselves) and without its first call. Output as there, with the
// write helper 0x319258(file, buf, n, 0) and the tables at 0x6B1B00 (blanks, zeroes 0x6B1B10, digits 0x6B1B20 / 0x6B1B40,
// "(null)" 0x6B1B38). Returns the count
#include "decomp_d.h"
#include "ps2x_br64_10804.h" // port 10804
namespace fn_00319360 {
PS2X_DECOMP(0x319360, vfiprintf_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 1), fmt = arg(ctx, 2);
    uint32_t ap = arg(ctx, 3);
    const Frame frame(ctx, 0x110);
    const uint32_t sp = frame.at(0);
    const uint32_t buf = sp, bufEnd = sp + 0x28, oxP = sp + 0x30, wcP = sp + 0x40, signP = sp + 0x42;
    const uint32_t stateP = sp + 0x44, sizeP = sp + 0x48; // in memory: callees get pointers to them
    constexpr uint32_t kMemcpy = 0x1D7F70u, kWrite = 0x319258u, kStrlen = 0x312AE0u, kGroup = 0x3190A8u;
    constexpr uint32_t kBlanks = 0x6B1B00u, kZeroes = 0x6B1B10u, kLower = 0x6B1B20u, kUpper = 0x6B1B40u;
    g.st32(stateP, 0);
    auto sx = [](uint8_t b) { return static_cast<int32_t>(static_cast<int8_t>(b)); };
    auto file = [&] { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(fp + 0xE)))); };
    auto sub = [](int32_t a, int32_t b) { return static_cast<int32_t>(static_cast<uint32_t>(a) - static_cast<uint32_t>(b)); };
    auto size = [&] { return static_cast<int32_t>(g.ld32(sizeP)); };
    // n bytes out: into a string FILE as far as it has room (small pieces copied inline when they fit), else written
    auto emit = [&](uint32_t src, int32_t n, bool inlineCopy) {
        if (g.ld16(fp + 0xC) & 0x200)
        {
            const int32_t w = static_cast<int32_t>(g.ld32(fp + 8));
            if (n < w && inlineCopy)
            {
                uint8_t bytes[16];
                for (int32_t k = 0; k < n; ++k)
                    bytes[k] = g.ld8(src + k);
                const uint32_t p = g.ld32(fp);
                for (int32_t k = 0; k < n; ++k)
                    g.st8(p + k, bytes[k]);
                g.st32(fp, g.ld32(fp) + n);
                g.st32(fp + 8, g.ld32(fp + 8) - n);
            }
            else if (n < w)
            {
                jal(rdram, ctx, runtime, kMemcpy, {g.ld32(fp), src, static_cast<uint32_t>(n)});
                g.st32(fp, g.ld32(fp) + n);
                g.st32(fp + 8, g.ld32(fp + 8) - n);
            }
            else
            {
                jal(rdram, ctx, runtime, kMemcpy, {g.ld32(fp), src, static_cast<uint32_t>(w)});
                const uint32_t p = g.ld32(fp), left = g.ld32(fp + 8);
                g.st32(fp + 8, 0);
                g.st32(fp, p + left);
            }
        }
        else
        {
            if (g.ld32(fp + 0xC) == 0)
                g.st16(fp + 0xE, 1);
            jal(rdram, ctx, runtime, kWrite, {file(), src, static_cast<uint32_t>(n), 0});
        }
    };
    auto pad = [&](uint32_t with, int32_t n) {
        if (n <= 0)
            return;
        for (; n > 16; n -= 16)
            emit(with, 16, true);
        emit(with, n, false);
    };
    uint32_t s = fmt, count = 0; // characters out so far
    for (;;)
    {
        // copy up to the next '%'
        const uint32_t start = s;
        int32_t n;
        for (;;)
        {
            n = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x315260u, {g.ld32(0x686CCCu), wcP, s, g.ld32(0x687520u), stateP}));
            if (n <= 0)
                break;
            s += n;
            if (g.ld16(wcP) == '%')
            {
                --s;
                break;
            }
        }
        if (const int32_t m = static_cast<int32_t>(s - start))
        {
            emit(start, m, false);
            count += m;
        }
        if (n <= 0)
            break;
        if (static_cast<int32_t>(g.ld32(fp + 8)) <= 0 && (g.ld16(fp + 0xC) & 0x200))
        {
            ret(ctx, count); // a full string
            return;
        }
        g.st8(signP, 0);
        ++s;
        uint32_t flags = 0, cp = 0, digits = 0;
        int32_t width = 0, prec = -1, dprec = 0, base = 0;
        uint64_t v = 0;
        int32_t c;
    rflag:
        c = sx(g.ld8(s++));
    reswitch:
        switch (c)
        {
        case ' ':
            if (!g.ld8(signP))
                g.st8(signP, ' ');
            goto rflag;
        case '#':
            flags |= 1;
            goto rflag;
        case '\'':
            flags |= 0x200; // group the digits
            goto rflag;
        case '*':
            ap += 8;
            width = static_cast<int32_t>(g.ld32(ap - 8));
            if (width < 0)
            {
                width = sub(0, width);
                flags |= 4;
            }
            goto rflag;
        case '-':
            flags |= 4;
            goto rflag;
        case '+':
            g.st8(signP, '+');
            goto rflag;
        case '.':
        {
            c = sx(g.ld8(s++));
            if (c == '*')
            {
                ap += 8;
                const int32_t p = static_cast<int32_t>(g.ld32(ap - 8));
                prec = p > -2 ? p : -1;
                goto rflag;
            }
            uint32_t p = 0;
            while (static_cast<uint32_t>(c - '0') < 10)
            {
                p = p * 10 + static_cast<uint32_t>(c - '0');
                c = sx(g.ld8(s++));
            }
            prec = static_cast<int32_t>(p) > -2 ? static_cast<int32_t>(p) : -1;
            goto reswitch;
        }
        case '0':
            flags |= 0x80;
            goto rflag;
        case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
        {
            uint32_t w = 0;
            do
            {
                w = w * 10 + static_cast<uint32_t>(c - '0');
                c = sx(g.ld8(s++));
            } while (static_cast<uint32_t>(c - '0') < 10);
            width = static_cast<int32_t>(w);
            goto reswitch;
        }
        case 'h':
            flags |= 0x40;
            goto rflag;
        case 'l':
            if (g.ld8(s) == 'l')
            {
                ++s;
                flags |= 0x20;
            }
            else
                flags |= 0x10;
            goto rflag;
        case 'q':
            flags |= 0x20;
            goto rflag;
        case 'c':
            ap += 8;
            g.st8(buf, g.ld8(ap - 8));
            cp = buf;
            g.st32(sizeP, 1);
            g.st8(signP, 0);
            goto field;
        case 'D':
            flags |= 0x10;
            [[fallthrough]];
        case 'd': case 'i':
            ap += 8;
            if (flags & 0x30)
                v = g.ld64(ap - 8);
            else if (flags & 0x40)
                v = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(g.ld16(ap - 8))));
            else
                v = sext(g.ld32(ap - 8));
            base = 1;
            // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) bgez on v (64-bit) tests only its low 32 bits here; the real EE tests all 64 (%lld)
            if (br64(v) < 0)
            {
                v = 0 - v;
                g.st8(signP, '-');
            }
            goto number;
        case 'n':
        {
            ap += 8;
            const uint32_t p = g.ld32(ap - 8);
            if (flags & 0x30)
                g.st64(p, sext(count));
            else if (flags & 0x40)
                g.st16(p, static_cast<uint16_t>(count));
            else
                g.st32(p, count);
            continue;
        }
        case 'O':
            flags |= 0x10;
            [[fallthrough]];
        case 'o':
            base = 0;
            goto unsigned_arg;
        case 'p':
            digits = kLower;
            ap += 8;
            base = 2;
            flags |= 2;
            c = 'x';
            v = sext(g.ld32(ap - 8));
            goto unsigned_number;
        case 's':
            ap += 8;
            cp = g.ld32(ap - 8);
            if (!cp)
                cp = 0x6B1B38u; // "(null)"
            if (prec >= 0)
            {
                const uint32_t p = jal(rdram, ctx, runtime, 0x312278u, {cp, 0, static_cast<uint32_t>(prec)}); // memchr
                const int32_t len = static_cast<int32_t>(p - cp);
                g.st32(sizeP, static_cast<uint32_t>(p && !(prec < len) ? len : prec));
            }
            else
                g.st32(sizeP, jal(rdram, ctx, runtime, kStrlen, {cp}));
            g.st8(signP, 0);
            goto field;
        case 'U':
            flags |= 0x10;
            [[fallthrough]];
        case 'u':
            base = 1;
            goto unsigned_arg;
        case 'X':
            digits = kUpper;
            base = 2;
            goto unsigned_arg;
        case 'x':
            digits = kLower;
            base = 2;
            goto unsigned_arg;
        default:
            if (c == 0)
                goto done;
            g.st8(buf, static_cast<uint8_t>(c)); // any other character: printed as itself
            cp = buf;
            g.st32(sizeP, 1);
            g.st8(signP, 0);
            goto field;
        }
    unsigned_arg:
        ap += 8;
        if (flags & 0x30)
            v = g.ld64(ap - 8);
        else if (flags & 0x40)
            v = g.ld16(ap - 8);
        else
            v = g.ld32(ap - 8);
        if (base == 2 && (flags & 1) && v != 0)
            flags |= 2; // "0x"
    unsigned_number:
        g.st8(signP, 0);
    number:
        dprec = prec;
        if (prec >= 0)
            flags &= ~0x80u;
        cp = bufEnd;
        if (v != 0 || dprec != 0)
        {
            if (base == 0)
            {
                uint8_t ch;
                do
                {
                    ch = static_cast<uint8_t>((v & 7) + '0');
                    g.st8(--cp, ch);
                    v >>= 3;
                } while (v != 0);
                if ((flags & 1) && ch != '0')
                    g.st8(--cp, '0');
            }
            else if (base == 1)
            {
                while (v >= 10)
                {
                    setReg64(ctx, 4, v);
                    setReg(ctx, 5, 10);
                    g.st8(--cp, static_cast<uint8_t>(jal(rdram, ctx, runtime, 0x3299C8u) + '0')); // v % 10
                    setReg64(ctx, 4, v);
                    setReg(ctx, 5, 10);
                    jal(rdram, ctx, runtime, 0x1F6C28u); // v / 10
                    v = reg64(ctx, 2);
                }
                g.st8(--cp, static_cast<uint8_t>(v + '0'));
            }
            else if (base == 2)
            {
                do
                {
                    g.st8(--cp, g.ld8(digits + static_cast<uint32_t>(v & 15)));
                    v >>= 4;
                } while (v != 0);
            }
            else
            {
                cp = 0x6B1B58u; // "bug in vfprintf: bad base"
                g.st32(sizeP, jal(rdram, ctx, runtime, kStrlen, {cp}));
                goto field;
            }
        }
        if (base == 1 && (flags & 0x200))
            cp = jal(rdram, ctx, runtime, kGroup, {buf, cp, bufEnd, sizeP});
        else
            g.st32(sizeP, bufEnd - cp);
    field:
        {
            // the field: [blanks] [sign or 0x] [zeroes] [precision zeroes] digits [blanks]
            int32_t realsz = dprec > size() ? dprec : size();
            if (g.ld8(signP))
                ++realsz;
            else
                realsz += flags & 2;
            const bool narrow = realsz < width;
            const uint32_t padMode = flags & 0x84, left = flags & 4;
            if (padMode == 0)
                pad(kBlanks, sub(width, realsz));
            if (g.ld8(signP))
                emit(signP, 1, true);
            else if (flags & 2)
            {
                g.st8(oxP, '0');
                g.st8(oxP + 1, static_cast<uint8_t>(c));
                emit(oxP, 2, true);
            }
            if (padMode == 0x80)
                pad(kZeroes, sub(width, realsz));
            pad(kZeroes, sub(dprec, size()));
            emit(cp, size(), false);
            if (left)
                pad(kBlanks, sub(width, realsz));
            count += static_cast<uint32_t>(narrow ? width : realsz);
        }
    }
    done:
    if (!(g.ld16(fp + 0xC) & 0x200))
        jal(rdram, ctx, runtime, kWrite, {file(), 0, 0, 1}); // flush
    ret(ctx, count);
}
} // namespace fn_00319360

// ===== 0x31A268 RoundDigits16 (was 0031a268_RoundDigits16.cpp) =====
// 0x31A268 RoundDigits16(digits, n): 0x317740 RoundDigits for 16-bit characters (compares unsigned), same quirks.
#include "ps2x_decomp.h"
namespace fn_0031a268 {
PS2X_DECOMP(0x31A268, RoundDigits16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t digits = arg(ctx, 0);
    int32_t i = static_cast<int32_t>(arg(ctx, 1));
    if (i <= 0)
        return ret(ctx, 1);
    --i;
    if (g.ld16(digits + (static_cast<uint32_t>(i) << 1)) < '5')
        return ret(ctx, 1);
    g.st16(digits + (static_cast<uint32_t>(i) << 1), '0');
    while (--i > 0 && g.ld16(digits + (static_cast<uint32_t>(i) << 1)) == '9')
        g.st16(digits + (static_cast<uint32_t>(i) << 1), '0');
    const uint32_t p = digits + (static_cast<uint32_t>(i) << 1);
    const uint16_t c = g.ld16(p);
    if (c == '9')
        return ret(ctx, 0);
    g.st16(p, static_cast<uint16_t>(c + 1));
    ret(ctx, 1);
}
} // namespace fn_0031a268

// ===== 0x31A2D8 StrRev16 (was 0031a2d8_StrRev16.cpp) =====
// 0x31A2D8 StrRev16(s): reverses the string of 16-bit characters s in place (0x3177B0 strrev's twin). Returns s.
#include "ps2x_decomp.h"
namespace fn_0031a2d8 {
PS2X_DECOMP(0x31A2D8, StrRev16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    uint32_t len = 0;
    if (g.ld16(s) != 0)
        for (uint32_t p = s;;)
        {
            p += 2;
            ++len;
            if (g.ld16(p) == 0)
                break;
        }
    int32_t j = static_cast<int32_t>(len) - 1;
    if (j <= 0)
        return ret(ctx, s);
    int32_t i = 0;
    uint32_t a = s, b = s + (static_cast<uint32_t>(j) << 1);
    do
    {
        const uint16_t cb = g.ld16(b);
        ++i;
        const uint16_t ca = g.ld16(a);
        --j;
        g.st16(a, cb);
        g.st16(b, ca);
        a += 2;
        b -= 2;
    } while (i < j);
    ret(ctx, s);
}
} // namespace fn_0031a2d8

// ===== 0x31A350 itoa16 (was 0031a350_itoa16.cpp) =====
// 0x31A350 itoa16 (v, buf, base): itoa (0x317828) for 16-bit chars: digits from the 16-bit table at 0x687070, the same
// negative handling (only base 10 negates, '-' for any negative v), a 0 end, reversed by 0x31A2D8 (its result returned)
#include "decomp_d.h"
namespace fn_0031a350 {
PS2X_DECOMP(0x31A350, itoa16, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t v = arg(ctx, 0);
    const uint32_t buf = arg(ctx, 1), base = arg(ctx, 2);
    const bool neg = (v >> 31) != 0;
    if (neg && base == 10)
        v = 0u - v;
    uint32_t n = 0, p = buf;
    do
    {
        divuLo(ctx, v, base);
        if (base == 0)
            divZeroBreak(rdram, ctx, runtime);
        ++n;
        const uint32_t rem = static_cast<uint32_t>(ctx->hi);
        v = static_cast<uint32_t>(ctx->lo);
        g.st16(p, g.ld16((rem << 1) + 0x687070u));
        if (base == 0)
            divZeroBreak(rdram, ctx, runtime);
        p += 2;
    } while (v != 0);
    if (neg)
        g.st16((n++ << 1) + buf, '-');
    g.st16((n << 1) + buf, 0);
    jal(rdram, ctx, runtime, 0x31A2D8u, {buf});
    retVoid(ctx);
}
} // namespace fn_0031a350

// ===== 0x31A3F8 FormatDoubleWide (was 0031a3f8_FormatDoubleWide.cpp) =====
// 0x31A3F8 FormatDoubleWide (value as a 64-bit double, precision, format 'f' or 'e', strip, signOut): FormatDouble 0x3178C8 for
// 16-bit characters: writes into the static buffer 0x7290E8 (the digits start at the pointer kept in 0x729230) and
// returns it; NaN / infinity copy L"nan" / L"-inf" / L"inf" (0x6B1D08 / 0x6B1CF0 / 0x6B1D00, wcscpy 0x320D90); the
// carry is run through by 0x31A268 and the exponent written by 0x31A350
#include "decomp_d.h"
namespace fn_0031a3f8 {
PS2X_DECOMP(0x31A3F8, FormatDoubleWide, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t buffer = 0x7290E8u, outAt = 0x729230u;
    const uint64_t value0 = reg64(ctx, 4);
    const int32_t precision = static_cast<int32_t>(arg(ctx, 1));
    const uint32_t format = arg(ctx, 2) & 0xFFFF;
    const uint32_t strip = arg(ctx, 3), signOut = arg(ctx, 4);
    const Frame frame(ctx, 0xB0);
    const uint32_t high = static_cast<uint32_t>(value0 >> 32), low = static_cast<uint32_t>(value0);
    const uint64_t one = 0x3FF0000000000000ull, ten = 0x4024000000000000ull, tenth = 0x3FB999999999999Aull;
    const uint64_t half = 0x3FE0000000000000ull;
    auto d2 = [&](uint32_t fn, uint64_t a, uint64_t b) { // a soft-float call on two doubles
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        jal(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    auto d1 = [&](uint32_t fn, uint64_t a) {
        setReg64(ctx, 4, a);
        jal(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    auto cmp = [&](uint64_t a, uint64_t b) { return static_cast<int32_t>(static_cast<uint32_t>(d2(0x1F7BF0u, a, b))); };
    auto at = [&](int32_t i) { return g.ld32(outAt) + static_cast<uint32_t>(i) * 2; }; // a character of the digits
    setReg(ctx, 6, low);
    if (((high >> 20) & 0x7FF) == 0x7FF)
    {
        uint32_t text;
        if ((high & 0xFFFFF) != 0 || low != 0)
            text = 0x6B1D08u; // L"nan"
        else if ((high & 0x80000000u) != 0)
            text = 0x6B1CF0u; // L"-inf"
        else
            text = 0x6B1D00u; // L"inf"
        jal(rdram, ctx, runtime, 0x320D90u, {buffer, text});
        ret(ctx, buffer);
        return;
    }
    int32_t digitsMore = precision; // s5
    int32_t n = 0;                  // digits written (s4)
    uint64_t value = value0;
    if (cmp(value, 0) < 0)
    {
        if (signOut != 0)
        {
            g.st16(signOut, '-');
            g.st32(outAt, buffer);
        }
        else
        {
            g.st16(buffer, '-');
            g.st32(outAt, buffer + 2);
        }
        value = d2(0x1F7660u, 0, value);
    }
    else
        g.st32(outAt, buffer);
    int32_t exponent = 0; // s3
    if (cmp(value, one) >= 0)
    {
        // the integer digits, last first, then turned round
        uint64_t ipart = d1(0x31E768u, value);
        value = d2(0x1F7660u, value, ipart);
        for (;;)
        {
            if (!(n < 0xA3))
                break;
            setReg(ctx, 8, static_cast<uint32_t>(n - 1));
            const int32_t digit = static_cast<int32_t>(static_cast<uint32_t>(d1(0x1F7CF8u, d2(0x31E958u, ipart, ten))));
            g.st16(at(n), static_cast<uint16_t>(digit + 0x30));
            ++n;
            const uint64_t asDouble = d1(0x1F7C40u, static_cast<uint64_t>(static_cast<int64_t>(digit)));
            ipart = d2(0x1F76C8u, d2(0x1F7660u, ipart, asDouble), tenth);
            if (cmp(ipart, one) < 0)
                break;
        }
        int32_t j = n - 1;
        if (j > 0)
        {
            int32_t i = 0;
            uint16_t a1 = 0, a2 = 0;
            do
            {
                const uint32_t pj = at(j), pi = at(i);
                --j;
                a2 = g.ld16(pj);
                ++i;
                a1 = g.ld16(pi);
                g.st16(pi, a2);
                g.st16(pj, a1);
            } while (i < j);
            setReg(ctx, 6, a2);
            setReg(ctx, 7, 0);
            setReg(ctx, 9, 0x730000u);
        }
        setReg(ctx, 8, static_cast<uint32_t>(j));
        exponent = n;
    }
    if (exponent == 0)
    {
        if (format == 'f')
        {
            n = 1;
            g.st16(at(0), '0');
        }
        else
        {
            if (cmp(value, 0) != 0)
                for (;;)
                {
                    // scale up to one digit before the point
                    value = d2(0x1F76C8u, value, ten);
                    if (cmp(value, one) >= 0 || exponent < -0x3FC)
                    {
                        --exponent;
                        break;
                    }
                    --exponent;
                }
            if (cmp(value, one) >= 0)
            {
                digitsMore = precision + 1;
                value = d2(0x1F76C8u, value, tenth);
            }
        }
    }
    int32_t last; // s1
    if (exponent < 0)
        last = digitsMore;
    else if (format != 'f')
        last = digitsMore + 1;
    else
        last = digitsMore + (exponent > 0 ? exponent : 1);
    const int32_t length = last + 1; // s7
    uint64_t bound = 0x3C90000000000000ull; // 2^-54
    int32_t digit;
    for (;;)
    {
        value = d2(0x1F76C8u, value, ten);
        digit = static_cast<int32_t>(static_cast<uint32_t>(d1(0x1F7CF8u, value)));
        const uint64_t asDouble = d1(0x1F7C40u, static_cast<uint64_t>(static_cast<int64_t>(digit)));
        value = d2(0x1F7660u, value, asDouble);
        bound = d2(0x1F76C8u, bound, ten);
        if (!(n < last) || cmp(value, bound) < 0 || cmp(value, d2(0x1F7660u, one, bound)) > 0)
            break;
        g.st16(at(n), static_cast<uint16_t>(digit + 0x30));
        ++n;
    }
    if (!(cmp(value, half) < 0))
        ++digit;
    g.st16(at(n), static_cast<uint16_t>(digit + 0x30));
    ++n;
    if (!(last < n))
    {
        setReg(ctx, 6, 0x730000u);
        while (!(last < n))
        {
            g.st16(at(n), '0');
            ++n;
        }
    }
    if (jal(rdram, ctx, runtime, 0x31A268u, {g.ld32(outAt), static_cast<uint32_t>(length)}) == 0)
    {
        last = length; // the carry ran off the front
        ++exponent;
        g.st16(at(0), '1');
    }
    if (precision != 0)
    {
        int32_t point = 1;
        if (format == 'f' && !(exponent < 1))
            point = exponent;
        setReg(ctx, 7, static_cast<uint32_t>(point) * 2);
        if (point < last)
        {
            setReg(ctx, 6, 0x730000u);
            for (int32_t k = last; point < k; --k)
                g.st16(at(k), g.ld16(at(k) - 2));
        }
        g.st16(at(point), '.');
    }
    else
        --last;
    if (strip != 0)
    {
        while (last != 0 && g.ld16(at(last)) == '0')
            --last;
        if (g.ld16(at(last)) == '.')
            --last;
    }
    if (format == 'f')
    {
        g.st16(at(last) + 2, 0);
        ret(ctx, buffer);
        return;
    }
    ++last;
    g.st16(at(last), static_cast<uint16_t>(format));
    ++last;
    if (exponent >= 0)
    {
        if (exponent != 0)
            --exponent;
        g.st16(at(last), '+');
        if (exponent < 10)
        {
            ++last;
            g.st16(at(last), '0');
        }
    }
    else
    {
        g.st16(at(last), '-');
        if (!(exponent < -9))
        {
            ++last;
            g.st16(at(last), '0');
        }
        exponent = -exponent;
    }
    ++last;
    jal(rdram, ctx, runtime, 0x31A350u, {static_cast<uint32_t>(exponent), at(last), 10});
    ret(ctx, buffer);
}
} // namespace fn_0031a3f8

// ===== 0x31AA80 vfwprintf (was 0031aa80_vfwprintf.cpp) =====
// 0x31AA80 vfwprintf (fp, fmt, ap): the same front end for a 16-bit character format: a float conversion goes to 0x31AD58, the rest
// to 0x31BF58, both as (fp->_data at +0x54, fp, fmt, ap)
#include "decomp_d.h"
namespace fn_0031aa80 {
PS2X_DECOMP(0x31AA80, vfwprintf, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0), fmt = arg(ctx, 1), ap = arg(ctx, 2);
    // the game's jump table at 0x6B1D10 sends these conversions to the printer that knows floats
    auto isFloat = [](uint32_t c) { return c == 'E' || c == 'G' || c == 'L' || c == 'e' || c == 'f' || c == 'g'; };
    auto belowA = [](uint16_t c) { return c < 0x41; };
    uint32_t printer = 0x31BF58u; // no float conversion in fmt: the smaller integer-only printer
    for (uint32_t p = fmt; g.ld16(p) != 0; p += 2)
    {
        if (g.ld16(p) != '%')
            continue;
        p += 2;
        if (g.ld16(p) == 0)
            break;
        // skip flags, width and precision (anything below 'A') up to the conversion letter
        while (belowA(g.ld16(p)) && g.ld16(p + 2) != 0)
            p += 2;
        if (isFloat(g.ld16(p)))
        {
            printer = 0x31AD58u;
            break;
        }
    }
    setReg(ctx, 8, fmt); // t0 still holds fmt, as in the game
    jal(rdram, ctx, runtime, printer, {g.ld32(fp + 0x54), fp, fmt, ap});
    retVoid(ctx);
}
} // namespace fn_0031aa80

// ===== 0x31AB48 BufferedWrite729238 (was 0031ab48_BufferedWrite729238.cpp) =====
// 0x31AB48 BufferedWrite729238 (fd, data, n, flush): a 0x80-byte write buffer at 0x729238 (count word 0x6870BC, write pointer 0x6870C0): with flush
// == 1 the buffered bytes are written out (0x3218E8(fd, buffer, count)), the buffer emptied and that result returned; else
// the n bytes of data are added one by one, writing the buffer out each time it holds 0x80 bytes (0 when that write
// returns 0); returns n
#include "decomp_d.h"
namespace fn_0031ab48 {
PS2X_DECOMP(0x31AB48, BufferedWrite729238, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t fd = arg(ctx, 0), data = arg(ctx, 1);
    const uint64_t n = reg64(ctx, 6);
    const uint32_t buffer = 0x729238u, countAt = 0x6870BCu, writeAt = 0x6870C0u;
    if (reg64(ctx, 7) == 1)
    {
        jal(rdram, ctx, runtime, 0x3218E8u, {fd, buffer, g.ld32(countAt)});
        g.st32(countAt, 0);
        g.st32(writeAt, buffer);
        retVoid(ctx);
        return;
    }
    uint64_t i = 0;
    for (; i < n; ++i)
    {
        g.st8(g.ld32(writeAt), g.ld8(data + static_cast<uint32_t>(i)));
        const uint32_t count = g.ld32(countAt) + 1;
        const uint32_t next = g.ld32(writeAt) + 1;
        g.st32(countAt, count);
        g.st32(writeAt, next);
        if (static_cast<int32_t>(count) >= 0x80)
        {
            jal(rdram, ctx, runtime, 0x3218E8u, {fd, buffer, count});
            g.st32(writeAt, buffer);
            g.st32(countAt, 0);
            if (reg64(ctx, 2) == 0)
            {
                ret(ctx, 0);
                return;
            }
        }
    }
    setReg64(ctx, 2, i);
    retVoid(ctx);
}
} // namespace fn_0031ab48

// ===== 0x31AC50 WriteWideText (was 0031ac50_WriteWideText.cpp) =====
// 0x31AC50 WriteWideText (fd, text, n): for fd 1 or 2 writes the n 16-bit characters as bytes (their low byte), up to 32 at a time
// through a stack buffer, with 0x31AB48(fd, buf, count, 0), stopping early when a write gives 0 or less; returns the sum
// of the results; any other fd gets the raw 2n bytes and the result over n, times 2
#include "decomp_d.h"
namespace fn_0031ac50 {
PS2X_DECOMP(0x31AC50, WriteWideText, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t sp = reg(ctx, 29), text = arg(ctx, 1);
    const uint64_t fd = reg64(ctx, 4), n = reg64(ctx, 2 + 4);
    if (static_cast<uint32_t>(fd) - 1 >= 2)
    {
        setReg64(ctx, 4, fd); // (the whole register, as the game passes it)
        setReg(ctx, 5, text);
        setReg(ctx, 6, static_cast<uint32_t>(n) << 1);
        setReg(ctx, 7, 0);
        jal(rdram, ctx, runtime, 0x31AB48u);
        if (n == 0)
            divZeroBreak(rdram, ctx, runtime); // (divu by the low word; the break tests the whole register)
        ret(ctx, divuLo(ctx, reg(ctx, 2), static_cast<uint32_t>(n)) << 1);
        return;
    }
    uint32_t total = 0;
    int64_t from = 0, to = n > 31 ? 32 : static_cast<int64_t>(n);
    for (;;)
    {
        uint32_t count = 0;
        for (int64_t i = from; i < to; i++)
            g.st8(sp + count++, g.ld8(text + static_cast<uint32_t>(i) * 2));
        from = to;
        setReg64(ctx, 4, fd);
        setReg(ctx, 5, sp);
        setReg(ctx, 6, count);
        setReg(ctx, 7, 0);
        jal(rdram, ctx, runtime, 0x31AB48u);
        const uint32_t done = reg(ctx, 2);
        total += done;
        if (static_cast<uint64_t>(to) == n || static_cast<int32_t>(done) <= 0)
            break;
        to = static_cast<int64_t>(sext(static_cast<uint32_t>(to) + 32));
        if (n < static_cast<uint64_t>(to))
            to = static_cast<int64_t>(n);
    }
    ret(ctx, total);
}
} // namespace fn_0031ac50

// ===== 0x31AD58 vfwprintf_r (was 0031ad58_vfwprintf_r.cpp) =====
// 0x31AD58 vfwprintf_r (reent, fp, fmt, ap): the wide-character printf core, the twin of vfprintf_r (0x318060) with 16-bit
// characters: the format is scanned for '%' directly, conversions as there (cvt 0x31A3F8, wcslen 0x317700, wmemchr 0x320DF0,
// the ' grouping 0x31BDA0; tables of 16-bit characters: blanks 0x6B1DA0, zeroes 0x6B1DC0, digits 0x6B1DE0 / 0x6B1E18,
// "(null)" 0x6B1E08). A string FILE (flags 0x200) takes characters while their bytes are below _w (an unsigned compare;
// _w then counts down by characters) through wmemcpy 0x320EA8; any other FILE goes to 0x31AC50(file, buf, n), and
// 0x31AB48(file, 0, 0, 1) at the end. Returns the count
#include "decomp_d.h"
#include "ps2x_br64_10804.h" // port 10804
namespace fn_0031ad58 {
PS2X_DECOMP(0x31AD58, vfwprintf_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 1);
    uint32_t s = arg(ctx, 2), ap = arg(ctx, 3);
    const Frame frame(ctx, 0x3A0);
    const uint32_t sp = frame.at(0);
    const uint32_t buf = sp, bufEnd = sp + 0x2B8, oxP = sp + 0x2C0, signP = sp + 0x2D0, sizeP = sp + 0x2D4; // callees get pointers
    constexpr uint32_t kWmemcpy = 0x320EA8u, kWcslen = 0x317700u, kGroup = 0x31BDA0u, kCmp = 0x1F7BF0u;
    constexpr uint32_t kBlanks = 0x6B1DA0u, kZeroes = 0x6B1DC0u, kLower = 0x6B1DE0u, kUpper = 0x6B1E18u;
    jal(rdram, ctx, runtime, 0x31E740u); // (sees nothing)
    auto file = [&] { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(fp + 0xE)))); };
    auto sub = [](int32_t a, int32_t b) { return static_cast<int32_t>(static_cast<uint32_t>(a) - static_cast<uint32_t>(b)); };
    auto size = [&] { return static_cast<int32_t>(g.ld32(sizeP)); };
    // n characters out: into a string FILE as far as it has room, else written
    auto emit = [&](uint32_t src, uint32_t n) {
        if (g.ld16(fp + 0xC) & 0x200)
        {
            const uint32_t w = g.ld32(fp + 8);
            if (n * 2 < w) // bytes against _w, unsigned
            {
                jal(rdram, ctx, runtime, kWmemcpy, {g.ld32(fp), src, n});
                g.st32(fp, g.ld32(fp) + n * 2);
                g.st32(fp + 8, g.ld32(fp + 8) - n);
            }
            else
            {
                jal(rdram, ctx, runtime, kWmemcpy, {g.ld32(fp), src, w});
                const uint32_t left = g.ld32(fp + 8), p = g.ld32(fp);
                g.st32(fp + 8, 0);
                g.st32(fp, p + left * 2);
            }
        }
        else
        {
            if (g.ld32(fp + 0xC) == 0)
                g.st16(fp + 0xE, 1);
            jal(rdram, ctx, runtime, 0x31AC50u, {file(), src, n});
        }
    };
    auto pad = [&](uint32_t with, int32_t n) {
        if (n <= 0)
            return;
        for (; n > 16; n -= 16)
            emit(with, 16);
        emit(with, static_cast<uint32_t>(n));
    };
    uint32_t count = 0; // characters out so far
    for (;;)
    {
        // copy up to the next '%'
        const uint32_t start = s;
        uint32_t n = 0;
        if (g.ld16(s) != 0 && g.ld16(s) != '%')
            for (uint32_t q = s + 2;; q += 2)
            {
                const uint16_t ch = g.ld16(q);
                ++n;
                if (ch == 0 || ch == '%')
                    break;
            }
        s += n * 2;
        bool more; // a '%' follows
        if (g.ld16(s) == 0)
            more = false;
        else
            more = g.ld16(s) == '%' || n != 0;
        if (const uint32_t m = static_cast<uint32_t>(static_cast<int32_t>(s - start) >> 1))
        {
            emit(start, m);
            count += m;
        }
        if (!more)
            break;
        if (static_cast<int32_t>(g.ld32(fp + 8)) <= 0 && (g.ld16(fp + 0xC) & 0x200))
        {
            ret(ctx, count); // a full string
            return;
        }
        g.st16(signP, 0);
        s += 2;
        uint32_t flags = 0, cp = 0, digits = 0;
        int32_t width = 0, prec = -1, dprec = 0, base = 0;
        uint64_t v = 0;
        uint32_t c;
    rflag:
        c = g.ld16(s);
        s += 2;
    reswitch:
        switch (c)
        {
        case ' ':
            if (!g.ld16(signP))
                g.st16(signP, ' ');
            goto rflag;
        case '#':
            flags |= 1;
            goto rflag;
        case '\'':
            flags |= 0x200; // group the digits
            goto rflag;
        case '*':
            ap += 8;
            width = static_cast<int32_t>(g.ld32(ap - 8));
            if (width < 0)
            {
                width = sub(0, width);
                flags |= 4;
            }
            goto rflag;
        case '-':
            flags |= 4;
            goto rflag;
        case '+':
            g.st16(signP, '+');
            goto rflag;
        case '.':
        {
            c = g.ld16(s);
            s += 2;
            if (c == '*')
            {
                ap += 8;
                const int32_t p = static_cast<int32_t>(g.ld32(ap - 8));
                prec = p > -2 ? p : -1;
                goto rflag;
            }
            uint32_t p = 0;
            while (c - '0' < 10)
            {
                p = p * 10 + (c - '0');
                c = g.ld16(s);
                s += 2;
            }
            prec = static_cast<int32_t>(p) > -2 ? static_cast<int32_t>(p) : -1;
            goto reswitch;
        }
        case '0':
            flags |= 0x80;
            goto rflag;
        case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
        {
            uint32_t w = 0;
            do
            {
                w = w * 10 + (c - '0');
                c = g.ld16(s);
                s += 2;
            } while (c - '0' < 10);
            width = static_cast<int32_t>(w);
            goto reswitch;
        }
        case 'L':
            flags |= 8;
            goto rflag;
        case 'h':
            flags |= 0x40;
            goto rflag;
        case 'l':
            if (g.ld16(s) == 'l')
            {
                s += 2;
                flags |= 0x20;
            }
            else
                flags |= 0x10;
            goto rflag;
        case 'q':
            flags |= 0x20;
            goto rflag;
        case 'c':
            ap += 8;
            g.st16(buf, g.ld16(ap - 8));
            cp = buf;
            g.st32(sizeP, 1);
            g.st16(signP, 0);
            goto field;
        case 'D':
            flags |= 0x10;
            [[fallthrough]];
        case 'd': case 'i':
            ap += 8;
            if (flags & 0x30)
                v = g.ld64(ap - 8);
            else if (flags & 0x40)
                v = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(g.ld16(ap - 8))));
            else
                v = sext(g.ld32(ap - 8));
            base = 1;
            // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) bgez on v (64-bit) tests only its low 32 bits here; the real EE tests all 64 (%lld)
            if (br64(v) < 0)
            {
                v = 0 - v;
                g.st16(signP, '-');
            }
            goto number;
        case 'e': case 'E': case 'f': case 'g': case 'G':
        {
            if (prec == -1)
                prec = 6;
            ap += 8;
            const uint64_t d = g.ld64(ap - 8);
            uint32_t gStyle = 0;
            if (c == 'g' || c == 'G')
            {
                // %g: e style for exponents below -4 or from the precision on
                setReg64(ctx, 4, d);
                setReg(ctx, 5, 0);
                uint64_t mag;
                if (jal(rdram, ctx, runtime, kCmp) == 0)
                    mag = 0x3FF0000000000000ull; // log10 of 0 taken as 1.0
                else
                {
                    mag = d;
                    setReg64(ctx, 4, d);
                    setReg(ctx, 5, 0);
                    if (static_cast<int32_t>(jal(rdram, ctx, runtime, kCmp)) < 0)
                    {
                        setReg(ctx, 4, 0);
                        setReg64(ctx, 5, d);
                        jal(rdram, ctx, runtime, 0x1F7660u); // 0 - d
                        mag = reg64(ctx, 2);
                    }
                    setReg64(ctx, 4, mag);
                    jal(rdram, ctx, runtime, 0x31F3B8u); // log10
                    mag = reg64(ctx, 2);
                }
                bool eStyle;
                setReg64(ctx, 4, mag);
                setReg64(ctx, 5, 0xC010000000000000ull); // -4.0
                if (static_cast<int32_t>(jal(rdram, ctx, runtime, kCmp)) < 0)
                    eStyle = true;
                else
                {
                    setReg(ctx, 4, static_cast<uint32_t>(prec));
                    jal(rdram, ctx, runtime, 0x1F7C40u); // (double)prec
                    setReg64(ctx, 5, reg64(ctx, 2));
                    setReg64(ctx, 4, mag);
                    eStyle = static_cast<int32_t>(jal(rdram, ctx, runtime, kCmp)) >= 0;
                }
                c = eStyle ? (c == 'g' ? 'e' : 'E') : 'f';
                gStyle = 1;
            }
            if (flags & 1)
            {
                gStyle = 0;
                if (prec == 0)
                    prec = 1;
            }
            setReg64(ctx, 4, d);
            setReg(ctx, 5, static_cast<uint32_t>(prec));
            setReg(ctx, 6, c);
            setReg(ctx, 7, gStyle);
            setReg(ctx, 8, signP);
            cp = jal(rdram, ctx, runtime, 0x31A3F8u); // the digits (the sign through signP)
            g.st32(sizeP, jal(rdram, ctx, runtime, kWcslen, {cp}));
            if (flags & 0x200)
                cp = jal(rdram, ctx, runtime, kGroup, {cp, cp, cp + g.ld32(sizeP) * 2, sizeP});
            goto field;
        }
        case 'n':
        {
            ap += 8;
            const uint32_t p = g.ld32(ap - 8);
            if (flags & 0x30)
                g.st64(p, sext(count));
            else if (flags & 0x40)
                g.st16(p, static_cast<uint16_t>(count));
            else
                g.st32(p, count);
            continue;
        }
        case 'O':
            flags |= 0x10;
            [[fallthrough]];
        case 'o':
            base = 0;
            goto unsigned_arg;
        case 'p':
            digits = kLower;
            ap += 8;
            base = 2;
            flags |= 2;
            c = 'x';
            v = sext(g.ld32(ap - 8));
            goto unsigned_number;
        case 's':
            ap += 8;
            cp = g.ld32(ap - 8);
            if (!cp)
                cp = 0x6B1E08u; // L"(null)"
            if (prec >= 0)
            {
                const uint32_t p = jal(rdram, ctx, runtime, 0x320DF0u, {cp, 0, static_cast<uint32_t>(prec)}); // wmemchr
                const int32_t len = static_cast<int32_t>(p - cp) >> 1;
                g.st32(sizeP, static_cast<uint32_t>(p && !(prec < len) ? len : prec));
            }
            else
                g.st32(sizeP, jal(rdram, ctx, runtime, kWcslen, {cp}));
            g.st16(signP, 0);
            goto field;
        case 'U':
            flags |= 0x10;
            [[fallthrough]];
        case 'u':
            base = 1;
            goto unsigned_arg;
        case 'X':
            digits = kUpper;
            base = 2;
            goto unsigned_arg;
        case 'x':
            digits = kLower;
            base = 2;
            goto unsigned_arg;
        default:
            if (c == 0)
                goto done;
            g.st16(buf, static_cast<uint16_t>(c)); // any other character: printed as itself
            cp = buf;
            g.st32(sizeP, 1);
            g.st16(signP, 0);
            goto field;
        }
    unsigned_arg:
        ap += 8;
        if (flags & 0x30)
            v = g.ld64(ap - 8);
        else if (flags & 0x40)
            v = g.ld16(ap - 8);
        else
            v = g.ld32(ap - 8);
        if (base == 2 && (flags & 1) && v != 0)
            flags |= 2; // "0x"
    unsigned_number:
        g.st16(signP, 0);
    number:
        dprec = prec;
        if (prec >= 0)
            flags &= ~0x80u;
        cp = bufEnd;
        if (v != 0 || dprec != 0)
        {
            if (base == 0)
            {
                uint16_t ch;
                do
                {
                    ch = static_cast<uint16_t>((v & 7) + '0');
                    cp -= 2;
                    g.st16(cp, ch);
                    v >>= 3;
                } while (v != 0);
                if ((flags & 1) && ch != '0')
                {
                    cp -= 2;
                    g.st16(cp, '0');
                }
            }
            else if (base == 1)
            {
                while (v >= 10)
                {
                    setReg64(ctx, 4, v);
                    setReg(ctx, 5, 10);
                    const uint16_t ch = static_cast<uint16_t>(jal(rdram, ctx, runtime, 0x3299C8u) + '0'); // v % 10
                    cp -= 2;
                    g.st16(cp, ch);
                    setReg64(ctx, 4, v);
                    setReg(ctx, 5, 10);
                    jal(rdram, ctx, runtime, 0x1F6C28u); // v / 10
                    v = reg64(ctx, 2);
                }
                cp -= 2;
                g.st16(cp, static_cast<uint16_t>(v + '0'));
            }
            else if (base == 2)
            {
                do
                {
                    cp -= 2;
                    g.st16(cp, g.ld16(digits + static_cast<uint32_t>(v & 15) * 2));
                    v >>= 4;
                } while (v != 0);
            }
            else
            {
                cp = 0x6B1E40u; // L"bug in vfprintf: bad base"
                g.st32(sizeP, jal(rdram, ctx, runtime, kWcslen, {cp}));
                goto field;
            }
        }
        if (base == 1 && (flags & 0x200))
            cp = jal(rdram, ctx, runtime, kGroup, {buf, cp, bufEnd, sizeP});
        else
            g.st32(sizeP, static_cast<uint32_t>(static_cast<int32_t>(bufEnd - cp) >> 1));
    field:
        {
            // the field: [blanks] [sign or 0x] [zeroes] [precision zeroes] digits [blanks]
            int32_t realsz = size() < dprec ? dprec : size();
            if (g.ld16(signP))
                ++realsz;
            else
                realsz += flags & 2;
            const bool narrow = realsz < width;
            const uint32_t padMode = flags & 0x84, left = flags & 4;
            if (padMode == 0)
                pad(kBlanks, sub(width, realsz));
            if (g.ld16(signP))
                emit(signP, 1);
            else if (flags & 2)
            {
                g.st16(oxP, '0');
                g.st16(oxP + 2, static_cast<uint16_t>(c));
                emit(oxP, 2);
            }
            if (padMode == 0x80)
                pad(kZeroes, sub(width, realsz));
            pad(kZeroes, sub(dprec, size()));
            emit(cp, static_cast<uint32_t>(size()));
            if (left)
                pad(kBlanks, sub(width, realsz));
            count += static_cast<uint32_t>(narrow ? width : realsz);
        }
    }
    done:
    if (!(g.ld16(fp + 0xC) & 0x200))
        jal(rdram, ctx, runtime, 0x31AB48u, {file(), 0, 0, 1}); // flush
    ret(ctx, count);
}
} // namespace fn_0031ad58

// ===== 0x31BDA0 GroupDigitsWide (was 0031bda0_GroupDigitsWide.cpp) =====
// 0x31BDA0 GroupDigitsWide (dst, start, end, &len): GroupDigits for 16-bit characters (copied with 0x320EA8)
#include "decomp_d.h"
namespace fn_0031bda0 {
PS2X_DECOMP(0x31BDA0, GroupDigitsWide, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t fp = reg(ctx, 29), dst = arg(ctx, 0), start = arg(ctx, 1), end = arg(ctx, 2), lenOut = arg(ctx, 3);
    const uint64_t dst64 = reg64(ctx, 4), start64 = reg64(ctx, 5), end64 = reg64(ctx, 6);
    // a buffer on the stack below the frame (alloca) for the text with the commas, built from its end
    const uint32_t len = static_cast<uint32_t>(static_cast<int32_t>(end - start) >> 1);
    const uint32_t sp = fp - (((((static_cast<uint32_t>(static_cast<int32_t>(end - start) >> 1) + 0xA) << 1) + 0xF) >> 4) << 4);
    setReg(ctx, 29, sp);
    uint32_t count = len + 0xA;
    uint32_t out = sp + (count << 1) - 2;
    if (dst64 == 0 || start64 == 0 || end64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(fp, 0);     // state: 0 digits, 1 after the point, 2 an exponent (then the text is left alone)
    g.st32(fp + 4, end); // where the point is
    if (!(end64 < start64))
    {
        uint32_t p = start;
        for (;;)
        {
            const uint32_t c = g.ld16(p);
            if (c == 'E' || c == 'e')
                g.st32(fp, 2);
            else if (c == '.')
            {
                const uint32_t state = g.ld32(fp);
                g.st32(fp + 4, p);
                if (state == 0)
                    g.st32(fp, 1);
            }
            p += 2;
            if (end64 < sext(p) || g.ld32(fp) == 2)
                break;
        }
    }
    if (g.ld32(fp) == 2)
    {
        setReg64(ctx, 2, start64);
        retVoid(ctx);
        return;
    }
    uint32_t q = end;
    const uint32_t point = g.ld32(fp + 4);
    if (start64 < end64)
    {
        int32_t digits = 0;
        do
        {
            g.st16(out, g.ld16(q));
            out -= 2;
            if (!(point < q)) // left of the point: a comma before every third digit
            {
                divLo(ctx, static_cast<uint32_t>(digits), 3);
                if (static_cast<int32_t>(ctx->hi) != 0 || digits == 0)
                    digits++;
                else
                {
                    digits++;
                    g.st16(out, ',');
                    count++;
                    out -= 2;
                }
            }
            q -= 2;
        } while (start < q);
    }
    g.st16(out, g.ld16(q));
    count -= 0xA;
    jal(rdram, ctx, runtime, 0x320EA8u, {dst, out, count});
    g.st32(lenOut, count);
    setReg64(ctx, 2, dst64);
    retVoid(ctx);
}
} // namespace fn_0031bda0

// ===== 0x31BF58 vfiwprintf_r (was 0031bf58_vfiwprintf_r.cpp) =====
// 0x31BF58 vfiwprintf_r (reent, fp, fmt, ap): the wide-character integer-only printf core: vfwprintf_r (0x31AD58)
// without floats, the L flag and its first call (e E f g G L are printed as themselves). Tables at 0x6B1FF0 (blanks, zeroes
// 0x6B2010, digits 0x6B2030 / 0x6B2068, L"(null)" 0x6B2058). Returns the count
#include "decomp_d.h"
#include "ps2x_br64_10804.h" // port 10804
namespace fn_0031bf58 {
PS2X_DECOMP(0x31BF58, vfiwprintf_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 1);
    uint32_t s = arg(ctx, 2), ap = arg(ctx, 3);
    const Frame frame(ctx, 0x130);
    const uint32_t sp = frame.at(0);
    const uint32_t buf = sp, bufEnd = sp + 0x50, oxP = sp + 0x50, signP = sp + 0x60, sizeP = sp + 0x64; // callees get pointers
    constexpr uint32_t kWmemcpy = 0x320EA8u, kWcslen = 0x317700u, kGroup = 0x31BDA0u;
    constexpr uint32_t kBlanks = 0x6B1FF0u, kZeroes = 0x6B2010u, kLower = 0x6B2030u, kUpper = 0x6B2068u;
    auto file = [&] { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(fp + 0xE)))); };
    auto sub = [](int32_t a, int32_t b) { return static_cast<int32_t>(static_cast<uint32_t>(a) - static_cast<uint32_t>(b)); };
    auto size = [&] { return static_cast<int32_t>(g.ld32(sizeP)); };
    // n characters out: into a string FILE as far as it has room, else written
    auto emit = [&](uint32_t src, uint32_t n) {
        if (g.ld16(fp + 0xC) & 0x200)
        {
            const uint32_t w = g.ld32(fp + 8);
            if (n * 2 < w) // bytes against _w, unsigned
            {
                jal(rdram, ctx, runtime, kWmemcpy, {g.ld32(fp), src, n});
                g.st32(fp, g.ld32(fp) + n * 2);
                g.st32(fp + 8, g.ld32(fp + 8) - n);
            }
            else
            {
                jal(rdram, ctx, runtime, kWmemcpy, {g.ld32(fp), src, w});
                const uint32_t left = g.ld32(fp + 8), p = g.ld32(fp);
                g.st32(fp + 8, 0);
                g.st32(fp, p + left * 2);
            }
        }
        else
        {
            if (g.ld32(fp + 0xC) == 0)
                g.st16(fp + 0xE, 1);
            jal(rdram, ctx, runtime, 0x31AC50u, {file(), src, n});
        }
    };
    auto pad = [&](uint32_t with, int32_t n) {
        if (n <= 0)
            return;
        for (; n > 16; n -= 16)
            emit(with, 16);
        emit(with, static_cast<uint32_t>(n));
    };
    uint32_t count = 0; // characters out so far
    for (;;)
    {
        // copy up to the next '%'
        const uint32_t start = s;
        uint32_t n = 0;
        if (g.ld16(s) != 0 && g.ld16(s) != '%')
            for (uint32_t q = s + 2;; q += 2)
            {
                const uint16_t ch = g.ld16(q);
                ++n;
                if (ch == 0 || ch == '%')
                    break;
            }
        s += n * 2;
        bool more; // a '%' follows
        if (g.ld16(s) == 0)
            more = false;
        else
            more = g.ld16(s) == '%' || n != 0;
        if (const uint32_t m = static_cast<uint32_t>(static_cast<int32_t>(s - start) >> 1))
        {
            emit(start, m);
            count += m;
        }
        if (!more)
            break;
        if (static_cast<int32_t>(g.ld32(fp + 8)) <= 0 && (g.ld16(fp + 0xC) & 0x200))
        {
            ret(ctx, count); // a full string
            return;
        }
        g.st16(signP, 0);
        s += 2;
        uint32_t flags = 0, cp = 0, digits = 0;
        int32_t width = 0, prec = -1, dprec = 0, base = 0;
        uint64_t v = 0;
        uint32_t c;
    rflag:
        c = g.ld16(s);
        s += 2;
    reswitch:
        switch (c)
        {
        case ' ':
            if (!g.ld16(signP))
                g.st16(signP, ' ');
            goto rflag;
        case '#':
            flags |= 1;
            goto rflag;
        case '\'':
            flags |= 0x200; // group the digits
            goto rflag;
        case '*':
            ap += 8;
            width = static_cast<int32_t>(g.ld32(ap - 8));
            if (width < 0)
            {
                width = sub(0, width);
                flags |= 4;
            }
            goto rflag;
        case '-':
            flags |= 4;
            goto rflag;
        case '+':
            g.st16(signP, '+');
            goto rflag;
        case '.':
        {
            c = g.ld16(s);
            s += 2;
            if (c == '*')
            {
                ap += 8;
                const int32_t p = static_cast<int32_t>(g.ld32(ap - 8));
                prec = p > -2 ? p : -1;
                goto rflag;
            }
            uint32_t p = 0;
            while (c - '0' < 10)
            {
                p = p * 10 + (c - '0');
                c = g.ld16(s);
                s += 2;
            }
            prec = static_cast<int32_t>(p) > -2 ? static_cast<int32_t>(p) : -1;
            goto reswitch;
        }
        case '0':
            flags |= 0x80;
            goto rflag;
        case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
        {
            uint32_t w = 0;
            do
            {
                w = w * 10 + (c - '0');
                c = g.ld16(s);
                s += 2;
            } while (c - '0' < 10);
            width = static_cast<int32_t>(w);
            goto reswitch;
        }
        case 'h':
            flags |= 0x40;
            goto rflag;
        case 'l':
            if (g.ld16(s) == 'l')
            {
                s += 2;
                flags |= 0x20;
            }
            else
                flags |= 0x10;
            goto rflag;
        case 'q':
            flags |= 0x20;
            goto rflag;
        case 'c':
            ap += 8;
            g.st16(buf, g.ld16(ap - 8));
            cp = buf;
            g.st32(sizeP, 1);
            g.st16(signP, 0);
            goto field;
        case 'D':
            flags |= 0x10;
            [[fallthrough]];
        case 'd': case 'i':
            ap += 8;
            if (flags & 0x30)
                v = g.ld64(ap - 8);
            else if (flags & 0x40)
                v = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(g.ld16(ap - 8))));
            else
                v = sext(g.ld32(ap - 8));
            base = 1;
            // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) bgez on v (64-bit) tests only its low 32 bits here; the real EE tests all 64 (%lld)
            if (br64(v) < 0)
            {
                v = 0 - v;
                g.st16(signP, '-');
            }
            goto number;
        case 'n':
        {
            ap += 8;
            const uint32_t p = g.ld32(ap - 8);
            if (flags & 0x30)
                g.st64(p, sext(count));
            else if (flags & 0x40)
                g.st16(p, static_cast<uint16_t>(count));
            else
                g.st32(p, count);
            continue;
        }
        case 'O':
            flags |= 0x10;
            [[fallthrough]];
        case 'o':
            base = 0;
            goto unsigned_arg;
        case 'p':
            digits = kLower;
            ap += 8;
            base = 2;
            flags |= 2;
            c = 'x';
            v = sext(g.ld32(ap - 8));
            goto unsigned_number;
        case 's':
            ap += 8;
            cp = g.ld32(ap - 8);
            if (!cp)
                cp = 0x6B2058u; // L"(null)"
            if (prec >= 0)
            {
                const uint32_t p = jal(rdram, ctx, runtime, 0x320DF0u, {cp, 0, static_cast<uint32_t>(prec)}); // wmemchr
                const int32_t len = static_cast<int32_t>(p - cp) >> 1;
                g.st32(sizeP, static_cast<uint32_t>(p && !(prec < len) ? len : prec));
            }
            else
                g.st32(sizeP, jal(rdram, ctx, runtime, kWcslen, {cp}));
            g.st16(signP, 0);
            goto field;
        case 'U':
            flags |= 0x10;
            [[fallthrough]];
        case 'u':
            base = 1;
            goto unsigned_arg;
        case 'X':
            digits = kUpper;
            base = 2;
            goto unsigned_arg;
        case 'x':
            digits = kLower;
            base = 2;
            goto unsigned_arg;
        default:
            if (c == 0)
                goto done;
            g.st16(buf, static_cast<uint16_t>(c)); // any other character: printed as itself
            cp = buf;
            g.st32(sizeP, 1);
            g.st16(signP, 0);
            goto field;
        }
    unsigned_arg:
        ap += 8;
        if (flags & 0x30)
            v = g.ld64(ap - 8);
        else if (flags & 0x40)
            v = g.ld16(ap - 8);
        else
            v = g.ld32(ap - 8);
        if (base == 2 && (flags & 1) && v != 0)
            flags |= 2; // "0x"
    unsigned_number:
        g.st16(signP, 0);
    number:
        dprec = prec;
        if (prec >= 0)
            flags &= ~0x80u;
        cp = bufEnd;
        if (v != 0 || dprec != 0)
        {
            if (base == 0)
            {
                uint16_t ch;
                do
                {
                    ch = static_cast<uint16_t>((v & 7) + '0');
                    cp -= 2;
                    g.st16(cp, ch);
                    v >>= 3;
                } while (v != 0);
                if ((flags & 1) && ch != '0')
                {
                    cp -= 2;
                    g.st16(cp, '0');
                }
            }
            else if (base == 1)
            {
                while (v >= 10)
                {
                    setReg64(ctx, 4, v);
                    setReg(ctx, 5, 10);
                    const uint16_t ch = static_cast<uint16_t>(jal(rdram, ctx, runtime, 0x3299C8u) + '0'); // v % 10
                    cp -= 2;
                    g.st16(cp, ch);
                    setReg64(ctx, 4, v);
                    setReg(ctx, 5, 10);
                    jal(rdram, ctx, runtime, 0x1F6C28u); // v / 10
                    v = reg64(ctx, 2);
                }
                cp -= 2;
                g.st16(cp, static_cast<uint16_t>(v + '0'));
            }
            else if (base == 2)
            {
                do
                {
                    cp -= 2;
                    g.st16(cp, g.ld16(digits + static_cast<uint32_t>(v & 15) * 2));
                    v >>= 4;
                } while (v != 0);
            }
            else
            {
                cp = 0x6B2090u; // L"bug in vfprintf: bad base"
                g.st32(sizeP, jal(rdram, ctx, runtime, kWcslen, {cp}));
                goto field;
            }
        }
        if (base == 1 && (flags & 0x200))
            cp = jal(rdram, ctx, runtime, kGroup, {buf, cp, bufEnd, sizeP});
        else
            g.st32(sizeP, static_cast<uint32_t>(static_cast<int32_t>(bufEnd - cp) >> 1));
    field:
        {
            // the field: [blanks] [sign or 0x] [zeroes] [precision zeroes] digits [blanks]
            int32_t realsz = size() < dprec ? dprec : size();
            if (g.ld16(signP))
                ++realsz;
            else
                realsz += flags & 2;
            const bool narrow = realsz < width;
            const uint32_t padMode = flags & 0x84, left = flags & 4;
            if (padMode == 0)
                pad(kBlanks, sub(width, realsz));
            if (g.ld16(signP))
                emit(signP, 1);
            else if (flags & 2)
            {
                g.st16(oxP, '0');
                g.st16(oxP + 2, static_cast<uint16_t>(c));
                emit(oxP, 2);
            }
            if (padMode == 0x80)
                pad(kZeroes, sub(width, realsz));
            pad(kZeroes, sub(dprec, size()));
            emit(cp, static_cast<uint32_t>(size()));
            if (left)
                pad(kBlanks, sub(width, realsz));
            count += static_cast<uint32_t>(narrow ? width : realsz);
        }
    }
    done:
    if (!(g.ld16(fp + 0xC) & 0x200))
        jal(rdram, ctx, runtime, 0x31AB48u, {file(), 0, 0, 1}); // flush
    ret(ctx, count);
}
} // namespace fn_0031bf58

// ===== 0x31CE70 malloc_extend_top (was 0031ce70_malloc_extend_top.cpp) =====
// 0x31CE70 malloc_extend_top (reent, nb) (newlib mallocr.c): grows the top chunk (av +8, av = 0x6870C8) by sbrk (_sbrk_r 0x31F6D8): size
// nb + top_pad (0x6874D8, 64-bit) + 16, rounded to a page once sbrk_base (0x6874E0) is known; fails quietly on -1 or a
// foreign break below the old top; sbrked_mem (0x6874F8) grows; memory right after the old top just makes it bigger; else
// the first break becomes sbrk_base (or the gap is counted), the new top is aligned (a second sbrk for the correction:
// -1 returned when it fails) and the old top, fenced with two 5 words, is freed (_free_r 0x31D808) when big enough (an
// old top under 16 bytes leaves the new one with size 1); the max_sbrked_mem / max_total_mem marks (0x6874E8 / 0x6874F0,
// 64-bit) follow; the answer register is left as the game leaves it (0, 0x680000, 1, -1 or whether the last mark grew)
#include "decomp_d.h"
namespace fn_0031ce70 {
PS2X_DECOMP(0x31CE70, malloc_extend_top, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t reent = arg(ctx, 0), nb = arg(ctx, 1);
    const uint32_t av = 0x6870C8u, topPad = 0x6874D8u, sbrkBase = 0x6874E0u, maxSbrked = 0x6874E8u, maxTotal = 0x6874F0u;
    const uint32_t sbrked = 0x6874F8u;
    const uint32_t oldTop = g.ld32(av + 8);
    const uint32_t oldTopSize = g.ld32(oldTop + 4) & ~3u;
    const uint32_t oldEnd = oldTop + oldTopSize;
    uint32_t sbrkSize = static_cast<uint32_t>(static_cast<uint64_t>(nb) + g.ld64(topPad) + 0x10);
    if (g.ld32(sbrkBase) != 0xFFFFFFFFu)
        sbrkSize = (sbrkSize + 0xFFF) & ~0xFFFu;
    jal(rdram, ctx, runtime, 0x31F6D8u, {reent, sbrkSize});
    const uint64_t brk = reg64(ctx, 2);
    if (brk == ~0ull)
    {
        ret(ctx, 0);
        return;
    }
    if (brk < sext(oldEnd) && oldTop != av)
    {
        ret(ctx, 0x680000u); // someone else's break below our top (v0 is left from the game's delay slot: lui v0, 0x68)
        return;
    }
    const uint32_t mem = g.ld32(sbrked) + sbrkSize;
    g.st32(sbrked, mem);
    if (brk == sext(oldEnd))
        g.st32(g.ld32(av + 8) + 4, (sbrkSize + oldTopSize) | 1);
    else
    {
        if (g.ld32(sbrkBase) == 0xFFFFFFFFu)
            g.st32(sbrkBase, static_cast<uint32_t>(brk));
        else
            g.st32(sbrked, mem + (static_cast<uint32_t>(brk) - oldEnd));
        uint32_t top = static_cast<uint32_t>(brk), correction = 0;
        const uint32_t misalign = (top + 8) & 0xF;
        if (misalign != 0)
        {
            correction = 0x10 - misalign;
            top += correction;
        }
        correction += 0x1000 - ((top + sbrkSize) & 0xFFF);
        jal(rdram, ctx, runtime, 0x31F6D8u, {reent, correction});
        const uint64_t end = reg64(ctx, 2);
        if (end == ~0ull)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        const uint32_t topSize = static_cast<uint32_t>(end) - top + correction;
        g.st32(sbrked, g.ld32(sbrked) + correction);
        g.st32(av + 8, top);
        g.st32(top + 4, topSize | 1);
        if (oldTop != av)
        {
            if (oldTopSize < 0x10)
            {
                g.st32(g.ld32(av + 8) + 4, 1);
                ret(ctx, 1);
                return;
            }
            const uint32_t keep = (oldTopSize - 0xC) & ~0xFu;
            g.st32(oldTop + 4, (g.ld32(oldTop + 4) & 1) | keep);
            g.st32(oldTop + keep + 8, 5);
            g.st32(oldTop + keep + 4, 5);
            if (keep >= 0x10)
                jal(rdram, ctx, runtime, 0x31D808u, {reent, oldTop + 8});
        }
    }
    const uint64_t now = sext(g.ld32(sbrked));
    if (g.ld64(maxSbrked) < now)
        g.st64(maxSbrked, now);
    const uint64_t total = sext(g.ld32(sbrked));
    const bool grew = g.ld64(maxTotal) < total;
    if (grew)
        g.st64(maxTotal, total);
    ret(ctx, grew ? 1u : 0u);
}
} // namespace fn_0031ce70

// ===== 0x31D0D8 _malloc_r (was 0031d0d8__malloc_r.cpp) =====
// 0x31D0D8 _malloc_r (reent, bytes) (newlib mallocr.c mALLOc, dlmalloc 2.6): under the malloc lock (0x3155B0 / 0x315610),
// nb = bytes + 4 rounded to 16 (at least 16); small requests (below 0x1F8) take an exact smallbin (av 0x6870C8, one bin
// looked at); larger ones scan their bin for an exact fit; then the last remainder (bin 1) is split or filed into its bin;
// then the binblocks bitmap (av +4) leads to the smallest bin with a big enough chunk (split, the rest becoming the last
// remainder); else the top (av +8) is split, grown first by malloc_extend_top 0x31CE70 when too small; 0 when it cannot
#include "decomp_d.h"
#include "ps2x_malloc_9715_glue.h" // port 9715
namespace fn_0031d0d8 {
PS2X_DECOMP(0x31D0D8, _malloc_r, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t reent = arg(ctx, 0), bytes = arg(ctx, 1);
    const uint32_t av = 0x6870C8u, lastRemainder = av + 8; // bin 1
    // The registers the code leaves in a1-a3 / t0-t3 reach the callees, so they are kept here and handed over.
    uint64_t left[8] = {};
    uint32_t leftSet = 0;
    auto leave = [&](int r, uint64_t v) { left[r - 5] = v; leftSet |= 1u << (r - 5); };
    auto handOver = [&]() {
        for (int r = 5; r <= 11; ++r)
            if (leftSet >> (r - 5) & 1)
                setReg64(ctx, r, left[r - 5]);
        leftSet = 0;
    };
    if (ps2xMalloc9715On()) // port 9715: plain C (native/ps2x_malloc_9715.c)
    {
        ret(ctx, ps2x_malloc_9715::locked(rdram, ctx, runtime, reent, [&](Heap9715 *h) { return ps2xMalloc9715(h, bytes); }));
        return;
    }
    const uint32_t padded = bytes + 0x13;
    const uint32_t nb = padded < 0x1F ? 0x10u : padded & ~15u;
    setReg(ctx, 5, padded);
    jal(rdram, ctx, runtime, 0x3155B0u, {reent});
    auto size = [&](uint32_t p) { return g.ld32(p + 4) & ~3u; };
    auto bin = [&](uint32_t i) { return av + i * 8; };
    auto remainderOf = [&](uint32_t sz) { return static_cast<int64_t>(sz) - static_cast<int64_t>(nb); };
    auto sext32 = [&](uint64_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(v)))); };
    auto binIndex = [&](uint32_t sz) -> uint32_t {
        const uint32_t k = sz >> 9;
        if (k == 0) return sz >> 3;
        if (k < 5) return (sz >> 6) + 0x38;
        if (k < 0x15) return k + 0x5B;
        if (k < 0x55) return (sz >> 12) + 0x6E;
        if (k < 0x155) return (sz >> 15) + 0x77;
        if (k < 0x555) return (sz >> 18) + 0x7C;
        return 0x7E;
    };
    auto done = [&](uint32_t victim) {
        handOver();
        jal(rdram, ctx, runtime, 0x315610u, {reent});
        ret(ctx, victim + 8);
    };
    auto setInuse = [&](uint32_t p, uint32_t sz) { g.st32(p + sz + 4, g.ld32(p + sz + 4) | 1); };
    uint32_t idx;
    if (nb < 0x1F8)
    {
        // a smallbin of exactly this size
        idx = nb >> 3;
        const uint32_t q = av + nb;
        leave(9, q);
        leave(10, idx);
        const uint32_t victim = g.ld32(q + 0xC);
        if (victim != q)
        {
            const uint32_t bk = g.ld32(victim + 0xC), fd = g.ld32(victim + 8), sz = size(victim);
            g.st32(fd + 0xC, bk);
            g.st32(bk + 8, fd);
            leave(8, bk);
            leave(6, fd);
            leave(5, sz);
            setInuse(victim, sz);
            done(victim);
            return;
        }
        idx += 2;
        leave(10, idx);
    }
    else
    {
        idx = binIndex(nb);
        const uint32_t b = bin(idx);
        leave(8, b);
        leave(10, idx);
        uint32_t victim = g.ld32(b + 0xC);
        for (;; victim = g.ld32(victim + 0xC))
        {
            if (victim == b)
            {
                ++idx;
                leave(10, idx);
                break;
            }
            const uint32_t sz = size(victim);
            const int64_t rem = remainderOf(sz);
            leave(5, sz);
            leave(7, static_cast<uint64_t>(rem));
            if (rem >= 0x10)
                break; // too big here: leave it for the remainder code below
            if (rem >= 0)
            {
                const uint32_t bk = g.ld32(victim + 0xC), fd = g.ld32(victim + 8);
                g.st32(fd + 0xC, bk);
                g.st32(bk + 8, fd);
                leave(6, fd);
                leave(8, bk);
                setInuse(victim, sz);
                done(victim);
                return;
            }
        }
    }
    // the last remainder: split it, or file it in its bin
    const uint32_t lr = g.ld32(lastRemainder + 8);
    if (lr != lastRemainder)
    {
        const uint32_t sz = size(lr);
        const int64_t rem = remainderOf(sz);
        leave(5, sz);
        leave(7, static_cast<uint64_t>(rem));
        if (rem >= 0x10)
        {
            g.st32(lr + 4, nb | 1);
            const uint32_t rest = lr + nb;
            g.st32(lastRemainder + 0xC, rest);
            g.st32(lastRemainder + 8, rest);
            const uint32_t foot = rest + static_cast<uint32_t>(rem);
            g.st32(rest + 8, lastRemainder);
            g.st32(rest + 4, static_cast<uint32_t>(rem) | 1);
            g.st32(rest + 0xC, lastRemainder);
            g.st32(foot, static_cast<uint32_t>(rem));
            leave(5, lastRemainder);
            leave(6, foot);
            leave(8, rest);
            done(lr);
            return;
        }
        g.st32(lastRemainder + 0xC, lastRemainder);
        g.st32(lastRemainder + 8, lastRemainder);
        if (rem >= 0)
        {
            setInuse(lr, sz);
            done(lr);
            return;
        }
        uint32_t fwd, bck;
        if (sz < 0x200)
        {
            const uint32_t i = sz >> 3;
            const uint32_t blocks = g.ld32(av + 4) | static_cast<uint32_t>(1ull << ((i >> 2) & 63));
            bck = bin(i);
            g.st32(av + 4, blocks);
            fwd = g.ld32(bck + 8);
            leave(7, i);
            leave(5, av);
        }
        else
        {
            const uint32_t i = binIndex(sz);
            const uint32_t b = bin(i);
            leave(7, i);
            leave(9, av);
            fwd = g.ld32(b + 8);
            if (fwd == b)
            {
                const uint32_t blocks = g.ld32(av + 4) | static_cast<uint32_t>(1ull << ((i >> 2) & 63));
                g.st32(av + 4, blocks);
                leave(5, blocks);
                bck = b;
            }
            else
            {
                // keep the bin sorted, largest first
                if (sz < size(fwd))
                {
                    fwd = g.ld32(fwd + 8);
                    while (fwd != b && sz < size(fwd))
                        fwd = g.ld32(fwd + 8);
                }
                bck = g.ld32(fwd + 0xC);
            }
        }
        g.st32(lr + 0xC, bck);
        g.st32(lr + 8, fwd);
        g.st32(bck + 8, lr);
        g.st32(fwd + 0xC, lr);
        leave(6, fwd);
        leave(8, bck);
    }
    // the binblocks bitmap: blocks of four bins with something in them
    uint64_t blocks = g.ld32(av + 4);
    uint64_t block = 1ull << ((idx >> 2) & 63);
    leave(5, blocks);
    leave(6, block);
    bool useTop = blocks < block;
    if (!useTop)
    {
        if ((block & blocks) == 0)
        {
            block <<= 1;
            idx = (idx & ~3u) + 4;
            while ((block & blocks) == 0)
            {
                block <<= 1;
                idx += 4;
            }
            leave(6, block);
            leave(10, idx);
        }
        for (;;)
        {
            uint32_t start = idx, q = bin(idx), b = q;
            leave(11, start);
            leave(9, q);
            for (;;)
            {
                leave(8, b);
                for (uint32_t victim = g.ld32(b + 0xC); victim != b; victim = g.ld32(victim + 0xC))
                {
                    const uint32_t sz = size(victim);
                    const int64_t rem = remainderOf(sz);
                    leave(5, sz);
                    leave(7, static_cast<uint64_t>(rem));
                    if (rem >= 0x10)
                    {
                        // split: the rest becomes the last remainder
                        const uint32_t fd = g.ld32(victim + 8), bk = g.ld32(victim + 0xC);
                        g.st32(victim + 4, nb | 1);
                        g.st32(fd + 0xC, bk);
                        g.st32(bk + 8, fd);
                        const uint32_t rest = victim + nb, foot = rest + static_cast<uint32_t>(rem);
                        g.st32(lastRemainder + 0xC, rest);
                        g.st32(lastRemainder + 8, rest);
                        g.st32(rest + 4, static_cast<uint32_t>(rem) | 1);
                        g.st32(rest + 8, lastRemainder);
                        g.st32(rest + 0xC, lastRemainder);
                        g.st32(foot, static_cast<uint32_t>(rem));
                        leave(5, sext32(static_cast<uint64_t>(rem)));
                        leave(6, foot);
                        leave(8, rest);
                        done(victim);
                        return;
                    }
                    if (rem >= 0)
                    {
                        setInuse(victim, sz);
                        const uint32_t bk = g.ld32(victim + 0xC), fd = g.ld32(victim + 8);
                        g.st32(fd + 0xC, bk);
                        g.st32(bk + 8, fd);
                        leave(8, bk);
                        leave(6, fd);
                        done(victim);
                        return;
                    }
                }
                // the next bin (two at a time below bin 0x3F)
                if (idx < 0x3F)
                {
                    b += 16;
                    idx += 2;
                }
                else
                {
                    b += 8;
                    idx += 1;
                }
                leave(8, b);
                leave(10, idx);
                if ((idx & 3) == 0)
                    break;
            }
            // clear the block's bit when all its bins are empty
            for (;;)
            {
                if ((start & 3) == 0)
                {
                    q -= 8;
                    g.st32(av + 4, g.ld32(av + 4) & ~static_cast<uint32_t>(sext32(block)));
                    break;
                }
                q -= 8;
                --start;
                if (g.ld32(q + 8) != q)
                    break;
            }
            leave(9, q);
            leave(11, start);
            block <<= 1;
            leave(6, block);
            const uint64_t now = g.ld32(av + 4);
            if (now < block || block == 0)
            {
                useTop = true;
                break;
            }
            if ((block & now) == 0)
            {
                const uint64_t bits = g.ld32(av + 4);
                do
                {
                    block <<= 1;
                    idx += 4;
                } while ((block & bits) == 0);
                leave(6, block);
                leave(10, idx);
            }
        }
    }
    // the top chunk, grown when too small
    int64_t rem = remainderOf(size(g.ld32(av + 8)));
    leave(7, static_cast<uint64_t>(rem));
    bool fits = !(size(g.ld32(av + 8)) < nb);
    if (fits)
        leave(6, av);
    if (!fits || rem < 0x10)
    {
        handOver();
        jal(rdram, ctx, runtime, 0x31CE70u, {reent, nb});
        rem = remainderOf(size(g.ld32(av + 8)));
        leave(7, static_cast<uint64_t>(rem));
        fits = !(size(g.ld32(av + 8)) < nb);
        if (fits)
            leave(6, av);
        if (!fits || rem < 0x10)
        {
            handOver();
            jal(rdram, ctx, runtime, 0x315610u, {reent});
            ret(ctx, 0);
            return;
        }
    }
    const uint32_t top = g.ld32(av + 8);
    g.st32(top + 4, nb | 1);
    g.st32(av + 8, top + nb);
    g.st32(top + nb + 4, static_cast<uint32_t>(rem) | 1);
    leave(5, nb | 1);
    done(top);
}
} // namespace fn_0031d0d8

// ===== 0x31D808 _free_r (was 0031d808__free_r.cpp) =====
// 0x31D808 _free_r (reent, mem) (newlib mallocr.c): nothing for 0; under the malloc lock (0x3155B0 / 0x315610) the chunk joins a free
// previous chunk (unlinked); next to the top (av +8, av = 0x6870C8) it becomes part of the top, and a top past
// trim_threshold (0x6874D0, 64-bit) is trimmed (malloc_trim 0x31DB00 with top_pad 0x6874D8); else it joins a free next
// chunk too (a chunk in the last-remainder bin av +8 just joins it), gets its size and footer, and is put in its bin:
// small sizes (under 0x200) at the front of bin size / 8 (its bit set in av +4), larger ones by size class, kept in
// size order inside the bin
#include "decomp_d.h"
#include "ps2x_malloc_9715_glue.h" // port 9715

// port 9708 (native/ps2x_mem_9700.c): the whole pages inside the free chunk this free ends in, that overlap the chunk
// just freed, are given back to the system (their content is never read again by malloc: only its headers are)
extern "C" void ps2xMemHeapFreed9708(const uint8_t *rdram, uint32_t chunk, uint32_t chunkEnd, uint32_t freedLo,
                                     uint32_t freedHi);

PS2X_DECOMP(0x31D808, _free_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t reent = arg(ctx, 0), mem = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
    {
        retVoid(ctx);
        return;
    }
    if (ps2xMalloc9715On()) // port 9715: plain C (native/ps2x_malloc_9715.c; it calls port 9708 too)
    {
        ps2x_malloc_9715::locked(rdram, ctx, runtime, reent, [&](Heap9715 *h) { ps2xFree9715(h, mem); return 0u; });
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x3155B0u);
    const uint32_t av = 0x6870C8u, lastRemainder = av + 8;
    uint32_t p = mem - 8;
    const uint32_t head = g.ld32(p + 4);
    uint32_t size = head & ~1u;
    const uint32_t freedLo9708 = p, freedHi9708 = p + size; // port 9708
    const uint32_t next = p + size;
    const uint32_t nextSize = g.ld32(next + 4) & ~3u;
    auto unlink = [&](uint32_t chunk, uint32_t fd) {
        const uint32_t bk = g.ld32(chunk + 0xC);
        g.st32(fd + 0xC, bk);
        g.st32(bk + 8, fd);
    };
    if (next == g.ld32(av + 8))
    {
        // next to the top: becomes part of it
        size += nextSize;
        if (!(head & 1))
        {
            const uint32_t prevSize = g.ld32(mem - 8);
            p -= prevSize;
            size += prevSize;
            const uint32_t bk = g.ld32(p + 0xC), fd = g.ld32(p + 8);
            g.st32(fd + 0xC, bk);
            g.st32(bk + 8, fd);
        }
        g.st32(p + 4, size | 1);
        g.st32(av + 8, p);
        if (!(static_cast<uint64_t>(size) < g.ld64(0x6874D0u)))
            jal(rdram, ctx, runtime, 0x31DB00u, {reent, g.ld32(0x6874D8u)});
        {
            const uint32_t top = g.ld32(av + 8); // port 9708: the top after any trim
            const uint32_t topEnd = top + (g.ld32(top + 4) & ~3u); // (a trim leaves the rest past it unused too)
            ps2xMemHeapFreed9708(rdram, top, topEnd > freedHi9708 ? topEnd : freedHi9708, freedLo9708, freedHi9708);
        }
        jal(rdram, ctx, runtime, 0x315610u, {reent});
        retVoid(ctx);
        return;
    }
    g.st32(next + 4, nextSize);
    bool inLastRemainder = false;
    if (!(head & 1))
    {
        const uint32_t prevSize = g.ld32(mem - 8);
        p -= prevSize;
        size += prevSize;
        const uint32_t fd = g.ld32(p + 8);
        if (fd == lastRemainder)
            inLastRemainder = true;
        else
            unlink(p, fd);
    }
    uint32_t sizeWord = size | 1;
    if (!(g.ld32(next + nextSize + 4) & 1))
    {
        size += nextSize;
        const uint32_t fd = g.ld32(next + 8);
        if (!inLastRemainder && fd == lastRemainder)
        {
            g.st32(fd + 0xC, p);
            inLastRemainder = true;
            g.st32(fd + 8, p);
            g.st32(p + 8, fd);
            g.st32(p + 0xC, fd);
        }
        else
            unlink(next, fd);
        sizeWord = size | 1;
    }
    g.st32(p + 4, sizeWord);
    g.st32(p + size, size);
    if (!inLastRemainder)
    {
        uint32_t index, bk, fd;
        if (size < 0x200)
        {
            index = size >> 3;
            g.st32(av + 4, g.ld32(av + 4) | (1u << (index >> 2)));
            bk = av + index * 8;
            fd = g.ld32(bk + 8);
        }
        else
        {
            const uint32_t k = size >> 9;
            if (k == 0)
                index = size >> 3;
            else if (k < 5)
                index = (size >> 6) + 0x38;
            else if (k < 0x15)
                index = k + 0x5B;
            else if (k < 0x55)
                index = (size >> 12) + 0x6E;
            else if (k < 0x155)
                index = (size >> 15) + 0x77;
            else if (k < 0x555)
                index = (size >> 18) + 0x7C;
            else
                index = 0x7E;
            const uint32_t bin = av + index * 8;
            fd = g.ld32(bin + 8);
            if (fd == bin)
            {
                bk = bin;
                g.st32(av + 4, g.ld32(av + 4) | (1u << (index >> 2)));
            }
            else
            {
                if (size < (g.ld32(fd + 4) & ~3u))
                {
                    fd = g.ld32(fd + 8);
                    while (fd != bin && size < (g.ld32(fd + 4) & ~3u))
                        fd = g.ld32(fd + 8);
                }
                bk = g.ld32(fd + 0xC);
            }
        }
        g.st32(p + 0xC, bk);
        g.st32(p + 8, fd);
        g.st32(bk + 8, p);
        g.st32(fd + 0xC, p);
    }
    ps2xMemHeapFreed9708(rdram, p, p + size, freedLo9708, freedHi9708); // port 9708
    jal(rdram, ctx, runtime, 0x315610u, {reent});
    retVoid(ctx);
}

// ===== 0x31DB00 _malloc_trim_r (was 0031db00__malloc_trim_r.cpp) =====
// 0x31DB00 _malloc_trim_r (reent, pad) (newlib): under the malloc lock (0x3155B0 / 0x315610) gives whole 4 KB pages at the top of the heap (the top
// chunk at 0x6870D0) back to the system with sbrk (0x31F6D8) when that leaves pad bytes: extra = ((top size - pad +
// 0xFEF) / 0x1000 - 1) * 0x1000 (64-bit 0x1F6C28 / 0x1F9390); 0 when under a page, when the break is not at the top's end
// or sbrk fails (then the top is resized to the real break when at least 16 bytes, and sbrked_mem 0x6874F8 set from
// 0x6874E0); else the top shrinks by extra, sbrked_mem too, and 1
#include "decomp_d.h"
#include "ps2x_malloc_9715_glue.h" // port 9715
namespace fn_0031db00 {
PS2X_DECOMP(0x31DB00, _malloc_trim_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t reent = arg(ctx, 0);
    const uint64_t pad = reg64(ctx, 5) & 0xFFFFFFFFull;
    if (ps2xMalloc9715On()) // port 9715: plain C (native/ps2x_malloc_9715.c)
    {
        const uint32_t pad32 = static_cast<uint32_t>(pad);
        ret(ctx, ps2x_malloc_9715::locked(rdram, ctx, runtime, reent, [&](Heap9715 *h) { return ps2xMallocTrim9715(h, pad32); }));
        return;
    }
    const uint32_t topAt = 0x6870D0u, sbrkedAt = 0x6874F8u;
    jal(rdram, ctx, runtime, 0x3155B0u);
    const uint64_t topSize = g.ld32(g.ld32(topAt) + 4) & 0xFFFFFFFCu;
    setReg64(ctx, 4, topSize - pad + 0xFEF);
    setReg(ctx, 5, 0x1000);
    jal(rdram, ctx, runtime, 0x1F6C28u);
    setReg64(ctx, 4, reg64(ctx, 2) - 1);
    setReg(ctx, 5, 0x1000);
    jal(rdram, ctx, runtime, 0x1F9390u);
    const uint64_t extra = reg64(ctx, 2);
    bool trimmed = false;
    if (!(static_cast<int64_t>(extra) < 0x1000))
    {
        jal(rdram, ctx, runtime, 0x31F6D8u, {reent, 0u});
        if (reg64(ctx, 2) == sext(g.ld32(topAt) + static_cast<uint32_t>(topSize)))
        {
            const uint32_t pages = static_cast<uint32_t>(extra);
            jal(rdram, ctx, runtime, 0x31F6D8u, {reent, 0u - pages});
            if (reg64(ctx, 2) != ~0ull)
            {
                g.st32(g.ld32(topAt) + 4, static_cast<uint32_t>(topSize - extra) | 1);
                g.st32(sbrkedAt, g.ld32(sbrkedAt) - pages);
                trimmed = true;
            }
            else
            {
                const uint32_t brk = jal(rdram, ctx, runtime, 0x31F6D8u, {reent, 0u});
                const uint32_t top = g.ld32(topAt);
                const uint32_t size = brk - top;
                if (!(static_cast<int32_t>(size) < 0x10))
                {
                    g.st32(sbrkedAt, brk - g.ld32(0x6874E0u));
                    g.st32(top + 4, size | 1);
                }
            }
        }
    }
    jal(rdram, ctx, runtime, 0x315610u, {reent});
    ret(ctx, trimmed ? 1u : 0u);
}
} // namespace fn_0031db00

// ===== 0x31DC70 _realloc_r (was 0031dc70__realloc_r.cpp) =====
// 0x31DC70 _realloc_r (reent, oldmem, bytes) (newlib mallocr.c rEALLOc): no oldmem is _malloc_r 0x31D0D8; else under the
// malloc lock (0x3155B0 / 0x315610) the chunk grows in place into the top (av 0x6870C8 +8) or a free next chunk, or
// moves down into a free previous chunk (copying with MALLOC_COPY: three to nine words inline, memcpy 0x1D7F70 past
// 0x24 bytes), or a new chunk is taken (_malloc_r; the next chunk itself counts as growing in place), copied and the old
// one freed (_free_r 0x31D808); a remainder of at least 0x10 bytes is split off and freed
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
#include "ps2x_malloc_9715_glue.h" // port 9715
namespace fn_0031dc70 {
PS2X_DECOMP(0x31DC70, _realloc_r, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t reent = arg(ctx, 0), oldmem = arg(ctx, 1), bytes = arg(ctx, 2);
    if (oldmem == 0)
    {
        (static_cast<void>(jal(rdram, ctx, runtime, 0x31D0D8u, {reent, bytes})), retVoid(ctx));
        return;
    }
    if (ps2xMalloc9715On()) // port 9715: plain C (native/ps2x_malloc_9715.c)
    {
        ret(ctx, ps2x_malloc_9715::locked(rdram, ctx, runtime, reent,
                                             [&](Heap9715 *h) { return ps2xRealloc9715(h, oldmem, bytes); }));
        return;
    }
    const uint32_t av = 0x6870C8u; // av +8 is the top chunk
    auto size = [&](uint32_t p) { return g.ld32(p + 4) & ~3u; };
    auto unlink = [&](uint32_t p) {
        const uint32_t bk = g.ld32(p + 0xC), fd = g.ld32(p + 8);
        g.st32(fd + 0xC, bk);
        g.st32(bk + 8, fd);
    };
    jal(rdram, ctx, runtime, 0x3155B0u, {reent});
    const uint32_t oldp = oldmem - 8;
    const uint32_t oldsize = size(oldp);
    const uint32_t nb = bytes + 0x13 < 0x1F ? 0x10u : (bytes + 0x13) & ~15u;
    // MALLOC_COPY: up to 0x24 bytes word by word (the registers it leaves matter to the next call), else memcpy
    auto mallocCopy = [&](uint32_t dst, uint32_t src) {
        const uint32_t n = oldsize - 4;
        if (n >= 0x25)
        {
            jal(rdram, ctx, runtime, 0x1D7F70u, {dst, src, n});
            return;
        }
        uint32_t d = dst, s = src;
        if (n >= 0x14)
        {
            for (int k = 0; k < 2; ++k, d += 4, s += 4)
                g.st32(d, g.ld32(s));
            if (n >= 0x1C)
            {
                for (int k = 0; k < 2; ++k, d += 4, s += 4)
                    g.st32(d, g.ld32(s));
                if (n >= 0x24)
                    for (int k = 0; k < 2; ++k, d += 4, s += 4)
                        g.st32(d, g.ld32(s));
            }
        }
        for (int k = 0; k < 3; ++k)
            g.st32(d + k * 4, g.ld32(s + k * 4));
        setReg(ctx, 5, d + 4);
        setReg(ctx, 6, n);
        setReg(ctx, 7, s + 4);
    };
    uint32_t newp = oldp, newsize = oldsize;
    auto split = [&]() {
        const uint32_t remainderSize = newsize - nb;
        if (remainderSize >= 0x10)
        {
            const uint32_t remainder = newp + nb;
            g.st32(newp + 4, (g.ld32(newp + 4) & 1) | nb);
            g.st32(remainder + 4, remainderSize | 1);
            g.st32(remainder + remainderSize + 4, g.ld32(remainder + remainderSize + 4) | 1);
            setReg(ctx, 6, remainder + remainderSize);
            setReg(ctx, 7, remainderSize | 1);
            jal(rdram, ctx, runtime, 0x31D808u, {reent, remainder + 8});
        }
        else
        {
            g.st32(newp + 4, (g.ld32(newp + 4) & 1) | newsize);
            g.st32(newp + newsize + 4, g.ld32(newp + newsize + 4) | 1);
        }
        jal(rdram, ctx, runtime, 0x315610u, {reent});
        ret(ctx, newp + 8);
    };
    if (!(oldsize < nb))
    {
        split();
        return;
    }
    // grow forward: into the top or a free next chunk
    uint32_t next = oldp + oldsize, nextsize = 0;
    const uint32_t top = g.ld32(av + 8);
    if (next == top || (g.ld32(next + (g.ld32(next + 4) & ~1u) + 4) & 1) == 0)
    {
        nextsize = size(next);
        if (next == top)
        {
            if (!(nextsize + oldsize < nb + 0x10))
            {
                const uint32_t newTop = oldp + nb;
                g.st32(av + 8, newTop);
                g.st32(newTop + 4, (nextsize + oldsize - nb) | 1);
                g.st32(oldp + 4, (g.ld32(oldp + 4) & 1) | nb);
                setReg(ctx, 5, av);
                setReg(ctx, 6, next);
                setReg(ctx, 7, nextsize);
                jal(rdram, ctx, runtime, 0x315610u, {reent});
                ret(ctx, oldp + 8);
                return;
            }
        }
        else if (!(nextsize + oldsize < nb))
        {
            const uint32_t fd = g.ld32(next + 8);
            unlink(next);
            newsize = nextsize + oldsize;
            setReg(ctx, 5, fd);
            setReg(ctx, 6, next);
            setReg(ctx, 7, nextsize);
            split();
            return;
        }
    }
    else
        next = 0;
    uint32_t a3 = nextsize; // what a3 holds when the code below gives up and calls _malloc_r
    // grow backward: into a free previous chunk (with the next one too when it fits)
    if ((g.ld32(oldp + 4) & 1) == 0)
    {
        const uint32_t prev = oldp - g.ld32(oldp);
        const uint32_t prevsize = size(prev);
        if (next != 0)
        {
            if (next == top)
            {
                const uint32_t total = nextsize + prevsize + oldsize;
                if (!(total < nb + 0x10))
                {
                    unlink(prev);
                    setReg(ctx, 7, nextsize);
                    mallocCopy(prev + 8, oldmem);
                    const uint32_t newTop = prev + nb;
                    g.st32(av + 8, newTop);
                    g.st32(newTop + 4, (total - nb) | 1);
                    g.st32(prev + 4, (g.ld32(prev + 4) & 1) | nb);
                    setReg(ctx, 5, newTop);
                    jal(rdram, ctx, runtime, 0x315610u, {reent});
                    ret(ctx, prev + 8);
                    return;
                }
            }
            else
            {
                a3 = nextsize + prevsize + oldsize;
                if (!(a3 < nb))
                {
                    unlink(next);
                    unlink(prev);
                    newp = prev;
                    newsize = a3;
                    setReg(ctx, 7, a3);
                    mallocCopy(prev + 8, oldmem);
                    split();
                    return;
                }
            }
        }
        if (prev != 0 && !(prevsize + oldsize < nb))
        {
            unlink(prev);
            newp = prev;
            newsize = prevsize + oldsize;
            setReg(ctx, 7, a3);
            mallocCopy(prev + 8, oldmem);
            split();
            return;
        }
    }
    // a new chunk
    setReg(ctx, 6, next);
    setReg(ctx, 7, a3);
    const uint32_t newmem = jal(rdram, ctx, runtime, 0x31D0D8u, {reent, bytes});
    if (newmem == 0)
    {
        jal(rdram, ctx, runtime, 0x315610u, {reent});
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 6, oldsize - 4);
    if (newmem - 8 == oldp + (g.ld32(oldp + 4) & ~1u)) // it is the next chunk: grow in place after all
    {
        newsize = oldsize + size(newmem - 8);
        split();
        return;
    }
    setReg(ctx, 7, oldmem);
    mallocCopy(newmem, oldmem);
    jal(rdram, ctx, runtime, 0x31D808u, {reent, oldmem});
    jal(rdram, ctx, runtime, 0x315610u, {reent});
    ret(ctx, newmem);
}
} // namespace fn_0031dc70

// ===== 0x31E1F0 _calloc_r (was 0031e1f0__calloc_r.cpp) =====
// 0x31E1F0 _calloc_r (reent, n, size): newlib _calloc_r: p = _malloc_r(reent, n * size) (0x31D0D8); clears the chunk's usable size (from the
// header word before p): up to 36 bytes word by word (3, 5, 7 or 9 words), more with memset (0x3124F4); returns p
#include "decomp_d.h"
#include "ps2x_malloc_9715_glue.h" // port 9715
namespace fn_0031e1f0 {
PS2X_DECOMP(0x31E1F0, _calloc_r, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t reent = arg(ctx, 0);
    if (ps2xMalloc9715On()) // port 9715: plain C (native/ps2x_malloc_9715.c)
    {
        const uint32_t n = arg(ctx, 1), each = arg(ctx, 2);
        ret(ctx, ps2x_malloc_9715::locked(rdram, ctx, runtime, reent, [&](Heap9715 *h) { return ps2xCalloc9715(h, n, each); }));
        return;
    }
    jal(rdram, ctx, runtime, 0x31D0D8u, {reent, arg(ctx, 1) * arg(ctx, 2)});
    const uint64_t p64 = reg64(ctx, 2);
    const uint32_t p = static_cast<uint32_t>(p64);
    if (p64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t size = (g.ld32(p - 4) & ~3u) - 4;
    if (size < 0x25)
    {
        uint32_t at = p;
        if (size >= 0x14)
        {
            g.st32(p, 0);
            g.st32(p + 4, 0);
            at = p + 8;
            if (size >= 0x1C)
            {
                g.st32(p + 8, 0);
                g.st32(p + 0xC, 0);
                at = p + 0x10;
                if (size >= 0x24)
                {
                    g.st32(p + 0x10, 0);
                    g.st32(p + 0x14, 0);
                    at = p + 0x18;
                }
            }
        }
        g.st32(at, 0);
        g.st32(at + 8, 0);
        g.st32(at + 4, 0);
    }
    else
        jal(rdram, ctx, runtime, 0x3124F4u, {p, 0u, size});
    setReg64(ctx, 2, p64);
    retVoid(ctx);
}
} // namespace fn_0031e1f0

// ===== 0x31E2B0 _memalign_r (was 0031e2b0__memalign_r.cpp) =====
// 0x31E2B0 _memalign_r (reent, alignment, bytes) (newlib mallocr.c): alignments up to 16 are plain _malloc_r (0x31D0D8); else nb =
// request2size(bytes), m = _malloc_r(nb + alignment + 16) (0 when that fails) and under the malloc lock (0x3155B0 /
// 0x315610) a misaligned m (0x3299C8 = m % alignment) gives back its leading part (at least 16 bytes) with _free_r
// (0x31D808); a tail of 16 bytes or more is split off and freed too; returns the aligned chunk's memory
#include "decomp_d.h"
#include "ps2x_malloc_9715_glue.h" // port 9715
namespace fn_0031e2b0 {
PS2X_DECOMP(0x31E2B0, _memalign_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint64_t reent = reg64(ctx, 4), align = reg64(ctx, 5), bytes = reg64(ctx, 6);
    if (ps2xMalloc9715On()) // port 9715: plain C (native/ps2x_malloc_9715.c)
    {
        ret(ctx, ps2x_malloc_9715::locked(rdram, ctx, runtime, static_cast<uint32_t>(reent),
                                             [&](Heap9715 *h) { return ps2xMemalign9715(h, align, bytes); }));
        return;
    }
    auto call = [&](uint32_t fn, uint64_t a1) {
        setReg64(ctx, 4, reent);
        setReg64(ctx, 5, a1);
        jal(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    if (align < 0x11)
    {
        call(0x31D0D8u, bytes);
        retVoid(ctx);
        return;
    }
    const uint64_t alignment = align < 16 ? 16 : align;
    const uint64_t padded = sext(static_cast<uint32_t>(bytes) + 0x13);
    const uint64_t nb = padded < 0x1F ? 0x10 : (padded & ~0xFull);
    const uint64_t m64 = call(0x31D0D8u, sext(static_cast<uint32_t>(nb) + static_cast<uint32_t>(alignment) + 0x10));
    if (m64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t m = static_cast<uint32_t>(m64), a32 = static_cast<uint32_t>(alignment);
    uint32_t p = m - 8;
    setReg64(ctx, 4, reent);
    jal(rdram, ctx, runtime, 0x3155B0u);
    setReg64(ctx, 4, m64);
    setReg64(ctx, 5, alignment & 0xFFFFFFFFull);
    jal(rdram, ctx, runtime, 0x3299C8u);
    if (reg64(ctx, 2) != 0)
    {
        uint32_t brk = ((m + a32 - 1) & (0u - a32)) - 8;
        if (!(15 < static_cast<int32_t>(brk - p)))
            brk += a32;
        const uint32_t lead = brk - p;
        const uint32_t newSize = (g.ld32(p + 4) & ~3u) - lead;
        g.st32(brk + 4, newSize | 1);
        g.st32(brk + newSize + 4, g.ld32(brk + newSize + 4) | 1);
        g.st32(p + 4, (g.ld32(p + 4) & 1) | lead);
        call(0x31D808u, m64);
        p = brk;
    }
    const uint64_t size = sext(g.ld32(p + 4) & ~3u);
    const int64_t remainder = size < nb ? -static_cast<int64_t>(static_cast<uint32_t>(nb - size))
                                        : static_cast<int64_t>(static_cast<uint32_t>(size - nb));
    if (!(remainder < 16))
    {
        const uint32_t rest = p + static_cast<uint32_t>(nb);
        g.st32(rest + 4, static_cast<uint32_t>(remainder) | 1);
        g.st32(p + 4, (g.ld32(p + 4) & 1) | static_cast<uint32_t>(nb));
        call(0x31D808u, sext(rest + 8));
    }
    setReg64(ctx, 4, reent);
    jal(rdram, ctx, runtime, 0x315610u);
    ret(ctx, p + 8);
}
} // namespace fn_0031e2b0

// ===== 0x31E480 _strtol_r (was 0031e480__strtol_r.cpp) =====
// 0x31E480 _strtol_r (reent, nptr, endptr, base) (newlib, 64-bit long; __umoddi3 0x3299C8, __udivdi3 0x1F6C28, __muldi3 0x1F9390, ctype table
// 0x6B11D1): as _strtoul_r with the cutoff LONG_MAX (LONG_MIN's magnitude for a minus sign); an overflow gives LONG_MAX /
// LONG_MIN and errno (reent +0) = ERANGE; *endptr = the first unused character (nptr when there were no digits)
#include "decomp_d.h"
namespace fn_0031e480 {
PS2X_DECOMP(0x31E480, _strtol_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t reent = arg(ctx, 0), nptr = arg(ctx, 1);
    uint64_t base = reg64(ctx, 7);
    g.st32(frame.at(0), reent);
    g.st32(frame.at(4), nptr);
    g.st32(frame.at(8), arg(ctx, 2));
    auto call = [&](uint32_t fn, uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        jal(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    const uint32_t ctype = 0x6B11D1u; // _ctype_ + 1
    auto next = [&](uint32_t at) { return static_cast<int64_t>(static_cast<int8_t>(g.ld8(at))); };
    uint32_t s = nptr;
    int64_t c;
    do
    {
        c = next(s);
        ++s;
    } while (g.ld8(ctype + static_cast<uint32_t>(c)) & 8);
    bool neg = false;
    if (c == '-')
    {
        c = next(s);
        ++s;
        neg = true;
    }
    else if (c == '+')
    {
        c = next(s);
        ++s;
    }
    if ((base == 0 || base == 16) && c == '0' && (next(s) == 'x' || next(s) == 'X'))
    {
        c = next(s + 1);
        s += 2;
        base = 16;
    }
    if (base == 0)
        base = c == '0' ? 8 : 10;
    const uint64_t limit = neg ? 0x8000000000000000ull : 0x7FFFFFFFFFFFFFFFull;
    const int64_t cutlim = static_cast<int32_t>(call(0x3299C8u, limit, base));
    const uint64_t cutoff = call(0x1F6C28u, limit, base);
    uint64_t acc = 0;
    int64_t any = 0;
    for (;;)
    {
        const uint8_t kind = g.ld8(ctype + static_cast<uint32_t>(c));
        if (kind & 4)
            c = static_cast<int32_t>(c - '0');
        else if (kind & 3)
            c = static_cast<int32_t>((kind & 1) ? c - 0x37 : c - 0x57); // 'A' - 10 or 'a' - 10
        else
            break;
        if (!(c < static_cast<int64_t>(base)))
            break;
        if (any < 0 || cutoff < acc || (acc == cutoff && cutlim < c))
            any = -1;
        else
        {
            any = 1;
            acc = call(0x1F9390u, acc, base) + static_cast<uint64_t>(c);
        }
        c = next(s);
        ++s;
    }
    if (any < 0)
    {
        acc = limit;
        g.st32(g.ld32(frame.at(0)), 0x22); // ERANGE
    }
    else if (neg)
        acc = 0 - acc;
    const uint32_t endptr = g.ld32(frame.at(8));
    if (endptr != 0)
        g.st32(endptr, any != 0 ? s - 1 : g.ld32(frame.at(4)));
    setReg64(ctx, 2, acc);
    retVoid(ctx);
}
} // namespace fn_0031e480

// ===== 0x31E6B0 ReentWrapper31E480 (was 0031e6b0_ReentWrapper31E480.cpp) =====
// 0x31E6B0 ReentWrapper31E480 (a, b, c): newlib's plain wrapper of a reentrant call: returns 0x31E480(_impure_ptr (the word at 0x686CCC), a, b, c)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_0031e6b0 {
PS2X_DECOMP(0x31E6B0, ReentWrapper31E480, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2);
    const uint32_t reent = g.ld32(0x686CCCu);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x31E480u, {reent, a, b, c})), retVoid(ctx));
}
} // namespace fn_0031e6b0

// ===== 0x31E6E8 tolower (was 0031e6e8_tolower.cpp) =====
// 0x31E6E8 tolower(c): c + 0x20 when newlib's character table (0x6B11D0) marks c upper case, else c.
#include "ps2x_decomp.h"
namespace fn_0031e6e8 {
PS2X_DECOMP(0x31E6E8, tolower, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t c = arg(ctx, 0);
    ret(ctx, (g.ld8(0x6B11D1u + c) & 1u) ? c + 0x20 : c);
}
} // namespace fn_0031e6e8

// ===== 0x31E708 toupper (was 0031e708_toupper.cpp) =====
// 0x31E708 toupper(c): c - 0x20 when newlib's character table (0x6B11D0) marks c lower case, else c (the whole
// register).
#include "ps2x_decomp.h"
namespace fn_0031e708 {
PS2X_DECOMP(0x31E708, toupper, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t c = arg(ctx, 0);
    if ((g.ld8(0x6B11D1u + c) & 2) == 0)
    {
        setReg64(ctx, 2, reg64(ctx, 4)); // not lower case: c unchanged (the whole register)
        return retVoid(ctx);
    }
    ret(ctx, c - 0x20);
}
} // namespace fn_0031e708

// ===== 0x31E728 Addr6B2240 (was 0031e728_Addr6B2240.cpp) =====
// 0x31E728 Addr6B2240 (): returns 0x6B2240
#include "decomp_d.h"
namespace fn_0031e728 {
PS2X_DECOMP(0x31E728, Addr6B2240, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0x6B2240u);
}
} // namespace fn_0031e728

// ===== 0x31E740 CallWithReent31E728 (was 0031e740_CallWithReent31E728.cpp) =====
// 0x31E740 CallWithReent31E728 (...): newlib wrapper: 0x31E728(_impure_ptr (0x686CCC), the other arguments as they came)
#include "decomp_d.h"
namespace fn_0031e740 {
PS2X_DECOMP(0x31E740, CallWithReent31E728, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x31E728u, {g.ld32(0x686CCCu)});
    retVoid(ctx);
}
} // namespace fn_0031e740

// ===== 0x31E768 floor (was 0031e768_floor.cpp) =====
// 0x31E768 floor (x as a 64-bit double in a0) (newlib s_floor.c, soft-float: __adddf3 0x1F7608, __gtdf2 0x1F7BF0, huge = the double at
// 0x6B22A8): the fraction bits of x are cleared (rounding toward minus infinity, so a negative x with a fraction goes one
// down) when huge + x > 0 (the inexact flag test); |x| < 1 gives +-0 or -1; integers, inf and NaN come back as they are
// (NaN / inf as x + x)
#include "decomp_d.h"
namespace fn_0031e768 {
PS2X_DECOMP(0x31E768, floor, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 4);
    int32_t i0 = static_cast<int32_t>(x >> 32);
    uint32_t i1 = static_cast<uint32_t>(x);
    const int32_t j0 = ((i0 >> 20) & 0x7FF) - 0x3FF;
    auto hugePlusXPositive = [&]() {
        setReg64(ctx, 4, x);
        setReg64(ctx, 5, g.ld64(0x6B22A8u));
        jal(rdram, ctx, runtime, 0x1F7608u);
        setReg64(ctx, 4, reg64(ctx, 2));
        setReg64(ctx, 5, 0);
        jal(rdram, ctx, runtime, 0x1F7BF0u);
        // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
        return static_cast<int32_t>(reg(ctx, 2)) > 0;
    };
    if (j0 < 20)
    {
        if (j0 < 0)
        {
            if (hugePlusXPositive())
            {
                if (i0 >= 0)
                {
                    i0 = 0;
                    i1 = 0;
                }
                else if (((i0 & 0x7FFFFFFF) | static_cast<int32_t>(i1)) != 0)
                {
                    i0 = static_cast<int32_t>(0xBFF00000u); // -1.0
                    i1 = 0;
                }
            }
        }
        else
        {
            const uint32_t i = 0x000FFFFFu >> j0;
            if (((static_cast<uint32_t>(i0) & i) | i1) == 0)
            {
                setReg64(ctx, 2, x); // already an integer
                retVoid(ctx);
                return;
            }
            if (hugePlusXPositive())
            {
                if (i0 < 0)
                    i0 += 0x00100000 >> j0;
                i0 = static_cast<int32_t>(static_cast<uint32_t>(i0) & ~i);
                i1 = 0;
            }
        }
    }
    else if (j0 > 51)
    {
        if (j0 == 0x400) // inf or NaN
        {
            setReg64(ctx, 4, x);
            setReg64(ctx, 5, x);
            jal(rdram, ctx, runtime, 0x1F7608u);
            retVoid(ctx);
            return;
        }
        setReg64(ctx, 2, x);
        retVoid(ctx);
        return;
    }
    else
    {
        const uint32_t i = 0xFFFFFFFFu >> (j0 - 20);
        if ((i1 & i) == 0)
        {
            setReg64(ctx, 2, x);
            retVoid(ctx);
            return;
        }
        if (hugePlusXPositive())
        {
            if (i0 < 0)
            {
                if (j0 == 20)
                    i0 += 1;
                else
                {
                    const uint32_t j = i1 + (1u << (52 - j0));
                    if (j < i1)
                        i0 += 1; // got a carry
                    i1 = j;
                }
            }
            i1 &= ~i;
        }
    }
    setReg64(ctx, 2, (static_cast<uint64_t>(static_cast<uint32_t>(i0)) << 32) | i1);
    retVoid(ctx);
}
} // namespace fn_0031e768

// ===== 0x31E958 __ieee754_fmod (was 0031e958___ieee754_fmod.cpp) =====
// 0x31E958 __ieee754_fmod (x, y as 64-bit doubles in a0 / a1) (newlib e_fmod.c, soft-float for the bad cases: (x * y) / (x * y) with
// __muldf3 0x1F76C8 / __divdf3 0x1F7970 when y is 0, x is not finite or y is NaN); |x| < |y| gives x, |x| = |y| a signed
// zero (0x6B22B8); else the shift-and-subtract remainder on the two 32-bit halves, renormalised (subnormal results
// shifted down) with x's sign
#include "decomp_d.h"
namespace fn_0031e958 {
PS2X_DECOMP(0x31E958, __ieee754_fmod, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint64_t x = reg64(ctx, 4), y = reg64(ctx, 5);
    int32_t hx = static_cast<int32_t>(x >> 32), hy = static_cast<int32_t>(y >> 32);
    uint32_t lx = static_cast<uint32_t>(x), ly = static_cast<uint32_t>(y);
    const uint32_t sx = static_cast<uint32_t>(hx) & 0x80000000u;
    hy &= 0x7FFFFFFF;
    hx ^= static_cast<int32_t>(sx);
    auto zero = [&]() {
        setReg64(ctx, 2, g.ld64(0x6B22B8u + (sx >> 31) * 8)); // a zero with x's sign
        retVoid(ctx);
    };
    if ((static_cast<uint32_t>(hy) | ly) == 0 || hx > 0x7FEFFFFF || 0x7FF00000u < (static_cast<uint32_t>(hy) | ((ly | (0u - ly)) >> 31)))
    {
        setReg(ctx, 7, static_cast<uint32_t>(hx));
        setReg(ctx, 8, lx);
        setReg(ctx, 9, static_cast<uint32_t>(hy));
        setReg(ctx, 10, ly);
        setReg64(ctx, 4, x);
        setReg64(ctx, 5, y);
        jal(rdram, ctx, runtime, 0x1F76C8u);
        const uint64_t p = reg64(ctx, 2);
        setReg64(ctx, 4, x);
        setReg64(ctx, 5, y);
        jal(rdram, ctx, runtime, 0x1F76C8u);
        const uint64_t q = reg64(ctx, 2);
        setReg64(ctx, 4, p);
        setReg64(ctx, 5, q);
        jal(rdram, ctx, runtime, 0x1F7970u);
        retVoid(ctx);
        return;
    }
    if (hx <= hy)
    {
        if (hx < hy || lx < ly)
        {
            setReg64(ctx, 2, x); // |x| < |y|
            retVoid(ctx);
            return;
        }
        if (lx == ly)
        {
            zero();
            return;
        }
    }
    auto ilogb = [&](int32_t h, uint32_t l) {
        int32_t e;
        if (h < 0x00100000)
        {
            if (h == 0)
            {
                e = -1043;
                for (int32_t i = static_cast<int32_t>(l); i > 0; i = static_cast<int32_t>(static_cast<uint32_t>(i) << 1))
                    --e;
            }
            else
            {
                e = -1022;
                for (int32_t i = static_cast<int32_t>(static_cast<uint32_t>(h) << 11); i > 0;
                     i = static_cast<int32_t>(static_cast<uint32_t>(i) << 1))
                    --e;
            }
        }
        else
            e = (h >> 20) - 1023;
        return e;
    };
    int32_t ix = ilogb(hx, lx), iy = ilogb(hy, ly);
    auto normalise = [&](int32_t e, int32_t &h, uint32_t &l) {
        if (e >= -1022)
            h = static_cast<int32_t>(0x00100000u | (0x000FFFFFu & static_cast<uint32_t>(h)));
        else
        {
            const uint32_t n = static_cast<uint32_t>(-1022 - e);
            if (static_cast<int32_t>(n) < 32)
            {
                h = static_cast<int32_t>((static_cast<uint32_t>(h) << (n & 31)) | (l >> ((0u - n) & 31)));
                l <<= n & 31;
            }
            else
            {
                h = static_cast<int32_t>(l << (n & 31));
                l = 0;
            }
        }
    };
    normalise(ix, hx, lx);
    normalise(iy, hy, ly);
    for (int32_t n = ix - iy; n != 0; --n)
    {
        const int32_t hz = static_cast<int32_t>(static_cast<uint32_t>(hx) - static_cast<uint32_t>(hy) - (lx < ly ? 1u : 0u));
        const uint32_t lz = lx - ly;
        if (hz < 0)
        {
            hx = static_cast<int32_t>((static_cast<uint32_t>(hx) << 1) + (lx >> 31));
            lx <<= 1;
        }
        else
        {
            if ((static_cast<uint32_t>(hz) | lz) == 0)
            {
                zero();
                return;
            }
            hx = static_cast<int32_t>((static_cast<uint32_t>(hz) << 1) + (lz >> 31));
            lx = lz << 1;
        }
    }
    {
        const int32_t hz = static_cast<int32_t>(static_cast<uint32_t>(hx) - static_cast<uint32_t>(hy) - (lx < ly ? 1u : 0u));
        const uint32_t lz = lx - ly;
        if (hz >= 0)
        {
            hx = hz;
            lx = lz;
        }
    }
    if ((static_cast<uint32_t>(hx) | lx) == 0)
    {
        zero();
        return;
    }
    while (hx < 0x00100000)
    {
        hx = static_cast<int32_t>((static_cast<uint32_t>(hx) << 1) + (lx >> 31));
        lx <<= 1;
        --iy;
    }
    uint32_t high;
    if (iy >= -1022)
        high = (static_cast<uint32_t>(hx) - 0x00100000u) | (static_cast<uint32_t>(iy + 1023) << 20);
    else
    {
        const uint32_t n = static_cast<uint32_t>(-1022 - iy);
        if (static_cast<int32_t>(n) < 0x15)
        {
            lx = (lx >> (n & 31)) | (static_cast<uint32_t>(hx) << ((0u - n) & 31));
            high = static_cast<uint32_t>(hx >> (n & 31));
        }
        else if (static_cast<int32_t>(n) < 0x20)
        {
            lx = (static_cast<uint32_t>(hx) << ((0u - n) & 31)) | (lx >> (n & 31));
            high = sx;
        }
        else
        {
            lx = static_cast<uint32_t>(hx >> (n & 31));
            high = sx;
        }
    }
    setReg64(ctx, 2, (static_cast<uint64_t>(high | sx) << 32) | lx);
    retVoid(ctx);
}
} // namespace fn_0031e958

// ===== 0x31EDA0 __ieee754_log (was 0031eda0___ieee754_log.cpp) =====
// 0x31EDA0 __ieee754_log (x as a 64-bit double in a0): fdlibm's natural log on soft-float doubles (0x1F7608 add, 0x1F7660 sub,
// 0x1F76C8 mul, 0x1F7970 div, 0x1F7BF0 compare, 0x1F7C40 int to double): +-0 gives [0x6B2320] (-inf), a negative number 0 (the game's
// build folds (x-x)/0 away), inf / NaN x+x; else splits x into 2^k * (1+f) with 1+f near 1 and sums k*ln2 (hi and lo parts) with the
// Lg1-Lg7 series in s = f/(2+f), or the short series for |f| < 2^-20; the result is the 64-bit v0
#include "decomp_d.h"
namespace fn_0031eda0 {
PS2X_DECOMP(0x31EDA0, __ieee754_log, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const auto call = [&](uint32_t fn, uint64_t a, uint64_t b) {
        ps2x_decomp::setReg64(ctx, 4, a);
        ps2x_decomp::setReg64(ctx, 5, b);
        jal(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    const auto add = [&](uint64_t a, uint64_t b) { return call(0x1F7608u, a, b); };
    const auto sub = [&](uint64_t a, uint64_t b) { return call(0x1F7660u, a, b); };
    const auto mul = [&](uint64_t a, uint64_t b) { return call(0x1F76C8u, a, b); };
    const auto div = [&](uint64_t a, uint64_t b) { return call(0x1F7970u, a, b); };
    const auto toDouble = [&](int32_t k) {
        ps2x_decomp::setReg64(ctx, 4, static_cast<uint64_t>(static_cast<int64_t>(k)));
        jal(rdram, ctx, runtime, 0x1F7C40u);
        return reg64(ctx, 2);
    };
    const auto result = [&](uint64_t v) {
        ps2x_decomp::setReg64(ctx, 2, v);
        retVoid(ctx);
    };
    const uint64_t two54 = 0x4350000000000000ull, one = 0x3FF0000000000000ull, two = 0x4000000000000000ull,
                   half = 0x3FE0000000000000ull, third = 0x3FD5555555555555ull;
    const uint64_t ln2_hi = 0x3FE62E42FEE00000ull, ln2_lo = 0x3DEA39EF35793C76ull;
    const uint64_t Lg1 = 0x3FE5555555555593ull, Lg2 = 0x3FD999999997FA04ull, Lg3 = 0x3FD2492494229359ull,
                   Lg4 = 0x3FCC71C51D8E78AFull, Lg5 = 0x3FC7466496CB03DEull, Lg6 = 0x3FC39A09D078C69Full,
                   Lg7 = 0x3FC2F112DF3E5244ull;

    uint64_t x = reg64(ctx, 4);
    int32_t hx = static_cast<int32_t>(x >> 32);
    const uint32_t lx = static_cast<uint32_t>(x);
    int32_t k = 0;
    if (hx < 0x00100000)
    {
        if (((static_cast<uint32_t>(hx) & 0x7FFFFFFFu) | lx) == 0)
            return result(g.ldu64(0x6B2320u)); // log(+-0) = -inf
        if (hx < 0)
            return result(0); // log(negative)
        k = -54; // subnormal: scale up
        x = mul(x, two54);
        hx = static_cast<int32_t>(x >> 32);
    }
    if (hx > 0x7FEFFFFF)
        return result(add(x, x));
    k += (hx >> 20) - 1023;
    const uint32_t m = static_cast<uint32_t>(hx) & 0x000FFFFFu;
    const uint32_t i = (m + 0x95F64u) & 0x100000u;
    x = (x & 0xFFFFFFFFull) | static_cast<uint64_t>(m | (i ^ 0x3FF00000u)) << 32; // normalise x or x/2
    k += static_cast<int32_t>(i) >> 20;
    const uint64_t f = sub(x, one);

    if (((m + 2) & 0x000FFFFFu) < 3)
    {
        // |f| < 2^-20
        if (call(0x1F7BF0u, f, 0) == 0)
        {
            if (k == 0)
                return result(0);
            const uint64_t dk = toDouble(k);
            const uint64_t hi = mul(dk, ln2_hi);
            return result(add(hi, mul(dk, ln2_lo)));
        }
        const uint64_t ff = mul(f, f);
        const uint64_t R = mul(ff, sub(half, mul(f, third)));
        if (k == 0)
            return result(sub(f, R));
        const uint64_t dk = toDouble(k);
        const uint64_t hi = mul(dk, ln2_hi);
        return result(sub(hi, sub(sub(R, mul(dk, ln2_lo)), f)));
    }
    const uint64_t s = div(f, add(f, two));
    const uint64_t dk = toDouble(k);
    const uint64_t z = mul(s, s);
    int32_t ii = static_cast<int32_t>(m - 0x6147Au);
    const uint64_t w = mul(z, z);
    const int32_t j = static_cast<int32_t>(0x6B851u - m);
    const uint64_t t1 = mul(w, add(mul(w, add(mul(w, Lg6), Lg4)), Lg2));
    ii |= j;
    const uint64_t t2 = mul(z, add(mul(w, add(mul(w, add(mul(w, Lg7), Lg5)), Lg3)), Lg1));
    const uint64_t R = add(t2, t1);
    if (ii > 0)
    {
        const uint64_t hfsq = mul(f, mul(f, half));
        if (k == 0)
            return result(sub(f, sub(hfsq, mul(s, add(hfsq, R)))));
        const uint64_t hi = mul(dk, ln2_hi);
        const uint64_t sR = mul(s, add(hfsq, R));
        return result(sub(hi, sub(sub(hfsq, add(sR, mul(dk, ln2_lo))), f)));
    }
    if (k == 0)
        return result(sub(f, mul(s, sub(f, R))));
    const uint64_t hi = mul(dk, ln2_hi);
    const uint64_t sR = mul(s, sub(f, R));
    return result(sub(hi, sub(sub(sR, mul(dk, ln2_lo)), f)));
}
} // namespace fn_0031eda0

// ===== 0x31F3B8 __ieee754_log10 (was 0031f3b8___ieee754_log10.cpp) =====
// 0x31F3B8 __ieee754_log10 (x as a 64-bit double in a0) (newlib e_log10.c, soft-float calls: __muldf3 0x1F76C8, __adddf3 0x1F7608,
// __floatsidf 0x1F7C40, __ieee754_log 0x31EDA0): +-0 gives -inf (the double at 0x6B2340), a negative x gives 0 (the bits,
// not newlib's NaN), subnormals are scaled by 2^54, inf / NaN give x + x; else k = exponent, i = k < 0, x gets exponent
// 0x3FF - i and the result is k' * log10_2lo + ivln10 * log(x) + k' * log10_2hi, k' = k + i
#include "decomp_d.h"
namespace fn_0031f3b8 {
PS2X_DECOMP(0x31F3B8, __ieee754_log10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint64_t x = reg64(ctx, 4);
    int32_t hx = static_cast<int32_t>(x >> 32);
    const int32_t lx = static_cast<int32_t>(x);
    int32_t k = 0;
    auto mul = [&](uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        jal(rdram, ctx, runtime, 0x1F76C8u);
        return reg64(ctx, 2);
    };
    auto add = [&](uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        jal(rdram, ctx, runtime, 0x1F7608u);
        return reg64(ctx, 2);
    };
    if (hx < 0x00100000)
    {
        if (((hx & 0x7FFFFFFF) | lx) == 0)
        {
            setReg64(ctx, 2, g.ld64(0x6B2340u)); // -inf
            retVoid(ctx);
            return;
        }
        if (hx < 0)
        {
            ret(ctx, 0);
            return;
        }
        k = -54;
        x = mul(x, 0x4350000000000000ull); // two54
        hx = static_cast<int32_t>(x >> 32);
    }
    if (hx > 0x7FEFFFFF)
    {
        add(x, x);
        retVoid(ctx);
        return;
    }
    k += (hx >> 20) - 1023;
    const uint32_t i = static_cast<uint32_t>(k) >> 31;
    hx = (hx & 0x000FFFFF) | static_cast<int32_t>((0x3FFu - i) << 20);
    setReg(ctx, 4, static_cast<uint32_t>(k) + i);
    jal(rdram, ctx, runtime, 0x1F7C40u);
    const uint64_t y = reg64(ctx, 2);
    x = (x & 0xFFFFFFFFull) | (static_cast<uint64_t>(static_cast<uint32_t>(hx)) << 32);
    setReg64(ctx, 4, x);
    jal(rdram, ctx, runtime, 0x31EDA0u);
    const uint64_t logx = reg64(ctx, 2);
    const uint64_t low = mul(y, 0x3D59FEF311F12B36ull);           // log10_2lo
    const uint64_t z = add(low, mul(logx, 0x3FDBCB7B1526E50Eull)); // ivln10
    add(z, mul(y, 0x3FD34413509F6000ull));                         // log10_2hi
    retVoid(ctx);
}
} // namespace fn_0031f3b8

// ===== 0x31F560 close_r (was 0031f560_close_r.cpp) =====
// 0x31F560 close_r (reent, x0): newlib reentrant wrapper: errno (0x7292B8) = 0, r = 0x321A08(...);
// r == -1 (64-bit) with errno set: reent->_errno = errno. Returns r
#include "decomp_d.h"
namespace fn_0031f560 {
PS2X_DECOMP(0x31F560, close_r, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t reent = arg(ctx, 0);
    const uint32_t x0 = arg(ctx, 1);
    g.st32(0x7292B8u, 0);
    jal(rdram, ctx, runtime, 0x321A08u, {x0});
    if (reg64(ctx, 2) == 0xFFFFFFFFFFFFFFFFull)
        if (const uint32_t e = g.ld32(0x7292B8u))
            g.st32(reent, e);
    retVoid(ctx); // v0: r
}
} // namespace fn_0031f560

// ===== 0x31F5B8 fstat_r (was 0031f5b8_fstat_r.cpp) =====
// 0x31F5B8 fstat_r (reent, x0, x1): newlib reentrant wrapper: errno (0x7292B8) = 0, r = 0x321AD0(...);
// r == -1 (64-bit) with errno set: reent->_errno = errno. Returns r
#include "decomp_d.h"
namespace fn_0031f5b8 {
PS2X_DECOMP(0x31F5B8, fstat_r, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t reent = arg(ctx, 0);
    const uint32_t x0 = arg(ctx, 1), x1 = arg(ctx, 2);
    g.st32(0x7292B8u, 0);
    jal(rdram, ctx, runtime, 0x321AD0u, {x0, x1});
    if (reg64(ctx, 2) == 0xFFFFFFFFFFFFFFFFull)
        if (const uint32_t e = g.ld32(0x7292B8u))
            g.st32(reent, e);
    retVoid(ctx); // v0: r
}
} // namespace fn_0031f5b8

// ===== 0x31F618 Reent3_321A10 (was 0031f618_Reent3_321A10.cpp) =====
// 0x31F618 Reent3_321A10 (reent, x0, x1, x2): newlib reentrant wrapper: errno (0x7292B8) = 0, r = 0x321A10(...);
// r == -1 (64-bit) with errno set: reent->_errno = errno. Returns r
#include "decomp_d.h"
namespace fn_0031f618 {
PS2X_DECOMP(0x31F618, Reent3_321A10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t reent = arg(ctx, 0);
    const uint32_t x0 = arg(ctx, 1), x1 = arg(ctx, 2), x2 = arg(ctx, 3);
    g.st32(0x7292B8u, 0);
    jal(rdram, ctx, runtime, 0x321A10u, {x0, x1, x2});
    if (reg64(ctx, 2) == 0xFFFFFFFFFFFFFFFFull)
        if (const uint32_t e = g.ld32(0x7292B8u))
            g.st32(reent, e);
    retVoid(ctx); // v0: r
}
} // namespace fn_0031f618

// ===== 0x31F678 SyscallErrno321968 (was 0031f678_SyscallErrno321968.cpp) =====
// 0x31F678 SyscallErrno321968 (reent, a, b, c): clears the errno word at 0x7292B8, r = 0x321968(a, b, c); when r is -1 and errno was set,
// copies it to reent->_errno (+0); returns r
#include "decomp_d.h"
namespace fn_0031f678 {
PS2X_DECOMP(0x31F678, SyscallErrno321968, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t reent = arg(ctx, 0);
    g.st32(0x7292B8u, 0);
    jal(rdram, ctx, runtime, 0x321968u, {arg(ctx, 1), arg(ctx, 2), arg(ctx, 3)});
    if (reg64(ctx, 2) == ~0ull)
    {
        const uint32_t error = g.ld32(0x7292B8u);
        if (error != 0)
            g.st32(reent, error);
    }
    retVoid(ctx);
}
} // namespace fn_0031f678

// ===== 0x31F6D8 SyscallErrno321A18 (was 0031f6d8_SyscallErrno321A18.cpp) =====
// 0x31F6D8 SyscallErrno321A18 (reent, a): clears the errno word at 0x7292B8, r = 0x321A18(a); when r is -1 and errno was set,
// copies it to reent->_errno (+0); returns r
#include "decomp_d.h"
namespace fn_0031f6d8 {
PS2X_DECOMP(0x31F6D8, SyscallErrno321A18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t reent = arg(ctx, 0);
    g.st32(0x7292B8u, 0);
    jal(rdram, ctx, runtime, 0x321A18u, {arg(ctx, 1)});
    if (reg64(ctx, 2) == ~0ull)
    {
        const uint32_t error = g.ld32(0x7292B8u);
        if (error != 0)
            g.st32(reent, error);
    }
    retVoid(ctx);
}
} // namespace fn_0031f6d8

// ===== 0x31F738 SyscallErrno3218E8 (was 0031f738_SyscallErrno3218E8.cpp) =====
// 0x31F738 SyscallErrno3218E8 (reent, a, b, c): clears the errno word at 0x7292B8, r = 0x3218E8(a, b, c); when r is -1 and errno was set,
// copies it to reent->_errno (+0); returns r
#include "decomp_d.h"
namespace fn_0031f738 {
PS2X_DECOMP(0x31F738, SyscallErrno3218E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t reent = arg(ctx, 0);
    g.st32(0x7292B8u, 0);
    jal(rdram, ctx, runtime, 0x3218E8u, {arg(ctx, 1), arg(ctx, 2), arg(ctx, 3)});
    if (reg64(ctx, 2) == ~0ull)
    {
        const uint32_t error = g.ld32(0x7292B8u);
        if (error != 0)
            g.st32(reent, error);
    }
    retVoid(ctx);
}
} // namespace fn_0031f738

// ===== 0x31F798 __sfvwrite (was 0031f798___sfvwrite.cpp) =====
// 0x31F798 __sfvwrite (fp, uio): newlib's gathered write into a FILE: nothing for uio->resid 0; sets the file up for writing
// (__swsetup 0x31FCF8) when needed (-1 when that fails); then copies the iov pieces (8 bytes each from uio->+0): unbuffered files
// (flag 2) write at most 1024 bytes per call through fp->_write (+0x24, cookie +0x1C); string files (0x200) only fill the buffer;
// fully buffered ones fill / flush (0x313228) / write whole buffers (_size +0x14); line-buffered ones (flag 1) also flush at each
// newline (memchr 0x312278); copies are memmove 0x3123F8; returns 0, or -1 with flag 0x40 (error) set when a write or flush fails
#include "decomp_d.h"
namespace fn_0031f798 {
PS2X_DECOMP(0x31F798, __sfvwrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t fp = arg(ctx, 0), uio = arg(ctx, 1);
    // the FILE fields
    const uint32_t pAt = fp, wAt = fp + 8, flagsAt = fp + 0xC, baseAt = fp + 0x10, sizeAt = fp + 0x14, cookieAt = fp + 0x1C;
    const uint32_t writeAt = fp + 0x24, residAt = uio + 8;
    const auto fail = [&] {
        g.st16(flagsAt, g.ld16(flagsAt) | 0x40);
        ret(ctx, 0xFFFFFFFFu);
    };
    const auto memmove = [&](uint32_t to, uint32_t from, uint32_t n) { jal(rdram, ctx, runtime, 0x3123F8u, {to, from, n}); };
    const auto fflush = [&] { return jal(rdram, ctx, runtime, 0x313228u, {fp}) != 0; };

    uint32_t len = g.ld32(residAt);
    if (len == 0)
    {
        ret(ctx, 0);
        return;
    }
    if ((g.ld16(flagsAt) & 8) == 0 || g.ld32(baseAt) == 0)
    {
        if (jal(rdram, ctx, runtime, 0x31FCF8u, {fp}) != 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
    }
    const uint32_t flags = g.ld16(flagsAt);
    uint32_t iov = g.ld32(uio), p = 0;
    len = 0;
    // the next non-empty iov piece
    const auto nextPiece = [&] {
        do
        {
            p = g.ld32(iov);
            len = g.ld32(iov + 4);
            iov += 8;
        } while (len == 0);
    };
    // uio->resid -= w; true while some is left
    const auto consumed = [&](uint32_t w) {
        p += w;
        len -= w;
        g.st32(residAt, g.ld32(residAt) - w);
        return g.ld32(residAt) != 0;
    };

    if ((flags & 2) != 0)
    {
        // unbuffered: write straight through, 1024 bytes at most
        do
        {
            const uint32_t write = g.ld32(writeAt);
            if (len == 0)
                nextPiece();
            const int32_t w = static_cast<int32_t>(jal(rdram, ctx, runtime, write, {g.ld32(cookieAt), p, len < 0x401 ? len : 0x400u}));
            if (w <= 0)
                return fail();
        } while (consumed(static_cast<uint32_t>(reg(ctx, 2))));
        ret(ctx, 0);
        return;
    }

    if ((flags & 1) == 0)
    {
        // fully buffered (or a string)
        do
        {
            const uint32_t fl = g.ld16(flagsAt);
            uint32_t w = g.ld32(wAt);
            if (len == 0)
                nextPiece();
            if ((fl & 0x200) != 0)
            {
                // a string: copy what fits, but count all of it
                if (len < w)
                    w = len;
                memmove(g.ld32(pAt), p, w);
                g.st32(wAt, g.ld32(wAt) - w);
                g.st32(pAt, g.ld32(pAt) + w);
                w = len;
            }
            else if (g.ld32(baseAt) < g.ld32(pAt) && w < len)
            {
                // fill the buffer and flush it
                memmove(g.ld32(pAt), p, w);
                g.st32(pAt, g.ld32(pAt) + w);
                if (fflush())
                    return fail();
            }
            else if (len < g.ld32(sizeAt))
            {
                w = len;
                memmove(g.ld32(pAt), p, w);
                g.st32(wAt, g.ld32(wAt) - w);
                g.st32(pAt, g.ld32(pAt) + w);
            }
            else
            {
                // at least a whole buffer: write it directly
                const int32_t written = static_cast<int32_t>(jal(rdram, ctx, runtime, g.ld32(writeAt), {g.ld32(cookieAt), p, g.ld32(sizeAt)}));
                if (written <= 0)
                    return fail();
                w = static_cast<uint32_t>(written);
            }
            if (!consumed(w))
                break;
        } while (true);
        ret(ctx, 0);
        return;
    }

    // line buffered: also flush after each newline
    bool haveNewline = false;
    uint32_t nldist = 0, w = 0;
    do
    {
        if (len == 0)
        {
            haveNewline = false;
            nextPiece();
        }
        if (!haveNewline)
        {
            const uint32_t nl = jal(rdram, ctx, runtime, 0x312278u, {p, 0xA, len});
            nldist = nl != 0 ? nl - (p - 1) : len + 1;
            haveNewline = true;
        }
        const uint32_t size = g.ld32(sizeAt);
        const uint32_t s = len < nldist ? len : nldist;
        const uint32_t bufP = g.ld32(pAt);
        setReg(ctx, 7, s); // left in a3 / t0 / t1 for the calls below
        setReg(ctx, 8, bufP);
        setReg(ctx, 9, size);
        w = g.ld32(wAt) + size;
        if (g.ld32(baseAt) < bufP && static_cast<int32_t>(w) < static_cast<int32_t>(s))
        {
            memmove(bufP, p, w);
            g.st32(pAt, g.ld32(pAt) + w);
            nldist -= w;
            if (fflush())
                return fail();
        }
        else if (static_cast<int32_t>(s) < static_cast<int32_t>(size))
        {
            w = s;
            memmove(g.ld32(pAt), p, w);
            g.st32(wAt, g.ld32(wAt) - w);
            g.st32(pAt, g.ld32(pAt) + w);
            nldist -= w;
        }
        else
        {
            const int32_t written = static_cast<int32_t>(jal(rdram, ctx, runtime, g.ld32(writeAt), {g.ld32(cookieAt), p, size}));
            w = static_cast<uint32_t>(written);
            nldist -= w;
            if (written <= 0)
                return fail();
        }
        if (nldist == 0)
        {
            // the newline went in: flush
            if (fflush())
                return fail();
            haveNewline = false;
        }
    } while (consumed(w));
    ret(ctx, 0);
}
} // namespace fn_0031f798

// ===== 0x31FB60 ungetc (was 0031fb60_ungetc.cpp) =====
// 0x31FB60 ungetc (c, fp) (newlib): -1 for EOF; with fp's reent (+0x54, the default 0x686CCC when unset) initialised (__sinit 0x3133F8 when
// its +0x38 is 0), clears __SEOF; a stream not open for reading needs __SRW (else -1) and is flushed first when writing
// (fflush 0x313228; -1 when that fails; then _r = _lbfsize = 0, __SWR cleared), then __SRD set; the byte goes back into
// the ungetc buffer (+0x30, size +0x34: past it a message 0x6B2350 is written (0x3218E8(1, .., 0x44)) and -1), or back
// over the last byte read when it is the same, or into a new 3-byte ungetc buffer (+0x40..) saving _p and _r; returns
// c & 0xFF
#include "decomp_d.h"
namespace fn_0031fb60 {
PS2X_DECOMP(0x31FB60, ungetc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t fp = arg(ctx, 1), c = arg(ctx, 0) & 0xFF;
    if (reg64(ctx, 4) == ~0ull)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if (g.ld32(fp + 0x54) == 0)
        g.st32(fp + 0x54, g.ld32(0x686CCCu));
    const uint32_t reent = g.ld32(fp + 0x54);
    if (g.ld32(reent + 0x38) == 0)
        jal(rdram, ctx, runtime, 0x3133F8u, {reent});
    uint16_t flags = static_cast<uint16_t>(g.ld16(fp + 0xC) & 0xFFDF);
    g.st16(fp + 0xC, flags);
    if (!(flags & 4))
    {
        if (!(flags & 0x10))
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        if (flags & 8)
        {
            jal(rdram, ctx, runtime, 0x313228u, {fp});
            if (reg64(ctx, 2) != 0)
            {
                ret(ctx, 0xFFFFFFFFu);
                return;
            }
            const uint16_t now = g.ld16(fp + 0xC);
            g.st32(fp + 8, 0);
            g.st32(fp + 0x18, 0);
            g.st16(fp + 0xC, static_cast<uint16_t>(now & 0xFFF7));
        }
        g.st16(fp + 0xC, static_cast<uint16_t>(g.ld16(fp + 0xC) | 4));
    }
    if (g.ld32(fp + 0x30) != 0)
    {
        if (!(static_cast<int32_t>(g.ld32(fp + 4)) < static_cast<int32_t>(g.ld32(fp + 0x34))))
        {
            jal(rdram, ctx, runtime, 0x3218E8u, {1u, 0x6B2350u, 0x44u});
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        const uint32_t p = g.ld32(fp);
        g.st32(fp, p - 1);
        g.st8(p - 1, static_cast<uint8_t>(c));
        g.st32(fp + 4, g.ld32(fp + 4) + 1);
        ret(ctx, c);
        return;
    }
    const uint32_t base = g.ld32(fp + 0x10);
    if (base != 0 && base < g.ld32(fp) && g.ld8(g.ld32(fp) - 1) == c)
    {
        const uint32_t p = g.ld32(fp);
        const uint32_t r = g.ld32(fp + 4);
        g.st32(fp, p - 1);
        g.st32(fp + 4, r + 1);
        ret(ctx, c);
        return;
    }
    const uint32_t r = g.ld32(fp + 4), p = g.ld32(fp);
    g.st32(fp + 4, 1);
    g.st32(fp + 0x3C, r);
    g.st32(fp + 0x38, p);
    g.st32(fp + 0x30, fp + 0x40);
    g.st32(fp + 0x34, 3);
    g.st32(fp, fp + 0x42);
    g.st8(fp + 0x42, static_cast<uint8_t>(c));
    ret(ctx, c);
}
} // namespace fn_0031fb60

// ===== 0x31FCF8 swsetup (was 0031fcf8_swsetup.cpp) =====
// 0x31FCF8 swsetup (fp): newlib's __swsetup (ready a stream for writing): the reent / __sinit check (as 0x313338); not open for
// writing (flag 8): -1 unless it may be (flag 0x10), then a read buffer is dropped (flag 4: flags &= ~0x24, p =
// buffer, r = 0) and flag 8 set. No buffer yet: __smakebuf (0x313B58). Line buffered (flag 1): w = 0 and lbfsize =
// -bufsize; else w = 0 when unbuffered (flag 2), else bufsize. Returns 0
#include "decomp_d.h"
namespace fn_0031fcf8 {
PS2X_DECOMP(0x31FCF8, swsetup, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0);
    if (g.ld32(fp + 0x54) == 0)
        g.st32(fp + 0x54, g.ld32(0x686CCCu));
    const uint32_t reent = g.ld32(fp + 0x54);
    if (g.ld32(reent + 0x38) == 0)
        jal(rdram, ctx, runtime, 0x3133F8u, {reent});
    const uint32_t flags = g.ld16(fp + 0xC);
    if ((flags & 8u) == 0)
    {
        if ((flags & 0x10u) == 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        if ((flags & 4u) != 0)
        {
            const uint32_t buf = g.ld32(fp + 0x10);
            g.st16(fp + 0xC, static_cast<uint16_t>(flags & 0xFFDBu));
            g.st32(fp, buf);
            g.st32(fp + 4, 0);
        }
        g.st16(fp + 0xC, static_cast<uint16_t>(g.ld16(fp + 0xC) | 8u));
    }
    if (g.ld32(fp + 0x10) == 0)
        jal(rdram, ctx, runtime, 0x313B58u, {fp});
    const uint32_t fl = g.ld16(fp + 0xC);
    if ((fl & 1u) != 0)
    {
        const uint32_t size = g.ld32(fp + 0x14);
        g.st32(fp + 8, 0);
        g.st32(fp + 0x18, 0u - size);
    }
    else
        g.st32(fp + 8, (fl & 2u) != 0 ? 0u : g.ld32(fp + 0x14));
    ret(ctx, 0);
}
} // namespace fn_0031fcf8

// ===== 0x31FDE0 Nothing31FDE0 (was 0031fde0_Nothing31FDE0.cpp) =====
// 0x31FDE0 Nothing31FDE0 (): does nothing (an empty function)
#include "decomp_d.h"
namespace fn_0031fde0 {
PS2X_DECOMP(0x31FDE0, Nothing31FDE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    retVoid(ctx);
}
} // namespace fn_0031fde0

// ===== 0x31FDE8 Nothing31FDE8 (was 0031fde8_Nothing31FDE8.cpp) =====
// 0x31FDE8 Nothing31FDE8 (): does nothing (an empty function)
#include "decomp_d.h"
namespace fn_0031fde8 {
PS2X_DECOMP(0x31FDE8, Nothing31FDE8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    retVoid(ctx);
}
} // namespace fn_0031fde8

// ===== 0x31FDF0 Balloc (was 0031fdf0_Balloc.cpp) =====
// 0x31FDF0 Balloc (reent, k): newlib Balloc: a bigint with room for 1 << k words, from the free list k of reent->+0x4C (made with calloc
// 0x31E1F0(reent, 4, 16) the first time; 0 when that fails) or a new one (0x31E1F0(reent, 1, (1 << k) * 4 + 0x14), k at
// +4, max words at +8; 0 when that fails); sign (+0xC) and word count (+0x10) cleared
#include "decomp_d.h"
namespace fn_0031fdf0 {
PS2X_DECOMP(0x31FDF0, Balloc, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t reent = arg(ctx, 0), k = arg(ctx, 1);
    if (g.ld32(reent + 0x4C) == 0)
    {
        const uint32_t lists = jal(rdram, ctx, runtime, 0x31E1F0u, {reent, 4u, 16u});
        g.st32(reent + 0x4C, lists);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    const uint32_t slot = (k << 2) + g.ld32(reent + 0x4C);
    uint32_t b = g.ld32(slot);
    if (b != 0)
        g.st32(slot, g.ld32(b));
    else
    {
        const uint32_t words = 1u << (k & 31);
        jal(rdram, ctx, runtime, 0x31E1F0u, {reent, 1u, (words << 2) + 0x14});
        const uint64_t fresh = reg64(ctx, 2);
        if (fresh == 0)
        {
            ret(ctx, 0);
            return;
        }
        b = static_cast<uint32_t>(fresh);
        g.st32(b + 4, k);
        g.st32(b + 8, words);
        g.st32(b + 0x10, 0);
        g.st32(b + 0xC, 0);
        setReg64(ctx, 2, fresh);
        retVoid(ctx);
        return;
    }
    g.st32(b + 0x10, 0);
    g.st32(b + 0xC, 0);
    ret(ctx, b);
}
} // namespace fn_0031fdf0

// ===== 0x31FE98 Bfree31FE98 (was 0031fe98_Bfree31FE98.cpp) =====
// 0x31FE98 Bfree31FE98 (r, v): mprec's Bfree: pushes bigint v on the free list for its size, r->+0x4C[v->+4] (v->+0 = the old
// head); v0 = r->+0x4C (left as it was for a null v)
#include "decomp_d.h"
namespace fn_0031fe98 {
PS2X_DECOMP(0x31FE98, Bfree31FE98, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = arg(ctx, 0), v = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t k = g.ld32(v + 4) << 2;
    g.st32(v, g.ld32(k + g.ld32(r + 0x4C)));
    const uint32_t list = g.ld32(r + 0x4C);
    g.st32(k + list, v);
    ret(ctx, list);
}
} // namespace fn_0031fe98

// ===== 0x31FED0 multadd (was 0031fed0_multadd.cpp) =====
// 0x31FED0 multadd (ptr, b, m, a) (newlib dtoa): b = b * m + a on the 16-bit halves of each 32-bit word; a carry out of the top word is
// appended (growing b first, when it is full, by Balloc 0x31FDF0(ptr, k + 1), memcpy 0x1D7F70 and Bfree 0x31FE98);
// returns b
#include "decomp_d.h"
namespace fn_0031fed0 {
PS2X_DECOMP(0x31FED0, multadd, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t ptr = arg(ctx, 0), m = arg(ctx, 2);
    uint32_t b = arg(ctx, 1), carry = arg(ctx, 3);
    const int32_t wds = static_cast<int32_t>(g.ld32(b + 0x10));
    uint32_t x = b + 0x14;
    int32_t i = 0;
    do
    {
        const uint32_t xi = g.ld32(x);
        ++i;
        const uint32_t y = (xi & 0xFFFF) * m + carry;
        const uint32_t z = (xi >> 16) * m + (y >> 16);
        carry = z >> 16;
        g.st32(x, (z << 16) + (y & 0xFFFF));
        x += 4;
    } while (i < wds);
    if (carry != 0)
    {
        if (!(wds < static_cast<int32_t>(g.ld32(b + 8))))
        {
            const uint32_t b1 = jal(rdram, ctx, runtime, 0x31FDF0u, {ptr, g.ld32(b + 4) + 1});
            jal(rdram, ctx, runtime, 0x1D7F70u, {b1 + 0xC, b + 0xC, (g.ld32(b + 0x10) << 2) + 8});
            jal(rdram, ctx, runtime, 0x31FE98u, {ptr, b});
            b = b1;
        }
        g.st32(b + 0x14 + (static_cast<uint32_t>(wds) << 2), carry);
        g.st32(b + 0x10, static_cast<uint32_t>(wds + 1));
    }
    ret(ctx, b);
}
} // namespace fn_0031fed0

// ===== 0x31FFD8 __s2b (was 0031ffd8___s2b.cpp) =====
// 0x31FFD8 __s2b (ptr, s, nd0, nd, y9) (newlib mprec.c s2b): a Bigint big enough for nd digits (Balloc 0x31FDF0 with k such that
// 1 << k >= (nd + 8) / 9) holding y9, then multadd (0x31FED0) b * 10 + digit for digits 9 .. nd0 - 1 of s, skips the
// decimal point, and the rest up to nd; returns b
#include "decomp_d.h"
namespace fn_0031ffd8 {
PS2X_DECOMP(0x31FFD8, __s2b, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ptr = arg(ctx, 0), y9 = arg(ctx, 4);
    const int64_t nd0 = static_cast<int64_t>(reg64(ctx, 6)), nd = static_cast<int64_t>(reg64(ctx, 7));
    uint32_t s = arg(ctx, 1);
    const int32_t x = static_cast<int32_t>(divLo(ctx, arg(ctx, 3) + 8, 9));
    int32_t y = 1, k = 0;
    for (; y < x; k++)
        y <<= 1;
    setReg(ctx, 7, static_cast<uint32_t>(y)); // a3 as the game leaves it
    jal(rdram, ctx, runtime, 0x31FDF0u, {ptr, static_cast<uint32_t>(k)});
    uint64_t b = reg64(ctx, 2);
    g.st32(static_cast<uint32_t>(b) + 0x14, y9);
    g.st32(static_cast<uint32_t>(b) + 0x10, 1);
    int64_t i = 9;
    auto multadd = [&](void)
    {
        const uint32_t digit = static_cast<uint32_t>(static_cast<int8_t>(g.ld8(s))) - '0';
        s++;
        setReg(ctx, 4, ptr);
        setReg64(ctx, 5, b);
        setReg(ctx, 6, 10);
        setReg(ctx, 7, digit);
        jal(rdram, ctx, runtime, 0x31FED0u);
        b = reg64(ctx, 2);
    };
    if (nd0 >= 10)
    {
        s += 9;
        do
        {
            i++;
            multadd();
        } while (i < nd0);
        s++; // the decimal point
    }
    else
        s += 10;
    for (; i < nd; i++)
        multadd();
    setReg64(ctx, 2, b);
    retVoid(ctx);
}
} // namespace fn_0031ffd8

// ===== 0x320110 hi0bits (was 00320110_hi0bits.cpp) =====
// 0x320110 hi0bits (x): newlib mprec's __hi0bits: the number of leading zero bits of x (32 for 0). As in the game the tests are
// on the 64-bit register (the first one sees x's upper half too, the shifts make 32-bit values)
#include "decomp_d.h"
namespace fn_00320110 {
PS2X_DECOMP(0x320110, hi0bits, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    uint64_t x = reg64(ctx, 4);
    auto shiftLeft = [](uint64_t v, int n) { return sext(static_cast<uint32_t>(v) << n); }; // sll
    uint32_t zeros = 0;
    if ((x & 0xFFFFFFFFFFFF0000ull) == 0)
    {
        zeros = 16;
        x = shiftLeft(x, 16);
    }
    if ((x & 0xFFFFFFFFFF000000ull) == 0)
    {
        zeros += 8;
        x = shiftLeft(x, 8);
    }
    if ((x & 0xFFFFFFFFF0000000ull) == 0)
    {
        zeros += 4;
        x = shiftLeft(x, 4);
    }
    if ((x & 0xFFFFFFFFC0000000ull) == 0)
    {
        zeros += 2;
        x = shiftLeft(x, 2);
    }
    if (static_cast<int64_t>(x) >= 0)
    {
        ++zeros;
        if ((x & 0x40000000u) == 0)
        {
            ret(ctx, 32);
            return;
        }
    }
    ret(ctx, zeros);
}
} // namespace fn_00320110

// ===== 0x320198 Lo0Bits2 (was 00320198_Lo0Bits2.cpp) =====
// 0x320198 Lo0Bits2(y): the math library's own copy of lo0bits (see 0x29FCD8 Lo0Bits): the number of zero bits at
// the bottom of *y, which is shifted right by that much; 32 (and *y kept) if *y is 0.
#include "ps2x_decomp.h"
namespace fn_00320198 {
PS2X_DECOMP(0x320198, Lo0Bits2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t y = arg(ctx, 0);
    uint32_t x = g.ld32(y);
    if (x & 7u)
    {
        if (x & 1u)
            return ret(ctx, 0);
        if (x & 2u)
        {
            g.st32(y, x >> 1);
            return ret(ctx, 1);
        }
        g.st32(y, x >> 2);
        return ret(ctx, 2);
    }
    uint32_t k = 0;
    if (!(x & 0xFFFFu))
    {
        k = 16;
        x >>= 16;
    }
    if (!(x & 0xFFu))
    {
        k += 8;
        x >>= 8;
    }
    if (!(x & 0xFu))
    {
        k += 4;
        x >>= 4;
    }
    if (!(x & 3u))
    {
        k += 2;
        x >>= 2;
    }
    if (!(x & 1u))
    {
        ++k;
        x >>= 1;
        if (x == 0)
            return ret(ctx, 32);
    }
    g.st32(y, x);
    ret(ctx, k);
}
} // namespace fn_00320198

// ===== 0x320258 CreateWithValue (was 00320258_CreateWithValue.cpp) =====
// 0x320258 CreateWithValue (a, value): p = 0x31FDF0(a, 1); p->+0x14 = value, p->+0x10 = 1; returns p
#include "decomp_d.h"
namespace fn_00320258 {
PS2X_DECOMP(0x320258, CreateWithValue, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 1);
    const uint32_t p = jal(rdram, ctx, runtime, 0x31FDF0u, {arg(ctx, 0), 1u});
    g.st32(p + 0x14, value);
    g.st32(p + 0x10, 1);
    ret(ctx, p);
}
} // namespace fn_00320258

// ===== 0x320290 __multiply (was 00320290___multiply.cpp) =====
// 0x320290 __multiply (ptr, a, b) (newlib dtoa): a * b as a new Bigint (Balloc 0x31FDF0, one size up when a's maxwds is too small); the
// longer number is a; the product is built from 16-bit halves of b's words, each times all of a with the carry kept;
// the leading zero words are dropped from the count; returns it
#include "decomp_d.h"
namespace fn_00320290 {
PS2X_DECOMP(0x320290, __multiply, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    uint32_t a = arg(ctx, 1), b = arg(ctx, 2);
    if (static_cast<int32_t>(g.ld32(a + 0x10)) < static_cast<int32_t>(g.ld32(b + 0x10)))
    {
        const uint32_t t = a;
        a = b;
        b = t;
    }
    const uint32_t wa = g.ld32(a + 0x10), wb = g.ld32(b + 0x10);
    int32_t wc = static_cast<int32_t>(wa + wb);
    const uint32_t k = g.ld32(a + 4) + (static_cast<int32_t>(g.ld32(a + 8)) < wc ? 1u : 0u);
    setReg(ctx, 5, k);
    jal(rdram, ctx, runtime, 0x31FDF0u);
    const uint64_t c64 = reg64(ctx, 2);
    const uint32_t c = static_cast<uint32_t>(c64);
    const uint32_t xc0 = c + 0x14, xa0 = a + 0x14, xae = xa0 + wa * 4;
    for (uint32_t x = xc0; x < xc0 + static_cast<uint32_t>(wc) * 4; x += 4)
        g.st32(x, 0);
    const uint32_t xbe = b + 0x14 + wb * 4;
    for (uint32_t xb = b + 0x14, xcStart = xc0; xb < xbe; xb += 4, xcStart += 4)
    {
        uint32_t y = g.ld16(xb);
        if (y != 0)
        {
            uint32_t x = xa0, xc = xcStart, carry = 0;
            do
            {
                const uint32_t wx = g.ld32(x), wcw = g.ld32(xc);
                x += 4;
                const uint32_t z = (wx & 0xFFFF) * y + (wcw & 0xFFFF) + carry;
                carry = z >> 16;
                g.st16(xc, static_cast<uint16_t>(z));
                const uint32_t z2 = (wx >> 16) * y + (wcw >> 16) + carry;
                g.st16(xc + 2, static_cast<uint16_t>(z2));
                carry = z2 >> 16;
                xc += 4;
            } while (x < xae);
            g.st32(xc, carry);
        }
        y = g.ld16(xb + 2);
        if (y != 0)
        {
            uint32_t x = xa0, xc = xcStart, carry = 0;
            uint32_t z2 = g.ld32(xc);
            do
            {
                const uint32_t z = g.ld16(x) * y + g.ld16(xc + 2) + carry;
                g.st16(xc, static_cast<uint16_t>(z2));
                g.st16(xc + 2, static_cast<uint16_t>(z));
                carry = z >> 16;
                xc += 4;
                z2 = g.ld16(x + 2) * y + g.ld16(xc) + carry;
                x += 4;
                carry = z2 >> 16;
            } while (x < xae);
            g.st32(xc, z2);
        }
    }
    uint32_t xc = xc0 + static_cast<uint32_t>(wc) * 4;
    while (wc > 0)
    {
        xc -= 4;
        if (g.ld32(xc) != 0)
            break;
        --wc;
    }
    g.st32(c + 0x10, static_cast<uint32_t>(wc));
    setReg64(ctx, 2, c64);
    retVoid(ctx);
}
} // namespace fn_00320290

// ===== 0x320498 pow5mult (was 00320498_pow5mult.cpp) =====
// 0x320498 pow5mult (ptr, b, k) (newlib dtoa): b * 5^k: first by 5, 25 or 125 for k & 3 (multadd 0x31FED0 with the table at 0x6B2398), then by
// the cached powers 5^4, 5^8 .. (ptr->+0x48 list, made on demand: i2b 0x320258(ptr, 625), mult 0x320290), freeing the old
// b each time (Bfree 0x31FE98); returns the new b
#include "decomp_d.h"
namespace fn_00320498 {
PS2X_DECOMP(0x320498, pow5mult, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t ptr = arg(ctx, 0);
    int32_t k = static_cast<int32_t>(arg(ctx, 2));
    uint32_t b = arg(ctx, 1);
    if (k & 3)
        b = jal(rdram, ctx, runtime, 0x31FED0u, {ptr, b, g.ld32(0x6B2398u + ((k & 3) - 1) * 4), 0u});
    k >>= 2;
    if (k == 0)
    {
        ret(ctx, b);
        return;
    }
    uint32_t p5 = g.ld32(ptr + 0x48);
    if (p5 == 0)
    {
        p5 = jal(rdram, ctx, runtime, 0x320258u, {ptr, 625u});
        g.st32(ptr + 0x48, p5);
        g.st32(p5, 0);
    }
    for (;;)
    {
        if (k & 1)
        {
            const uint32_t b1 = jal(rdram, ctx, runtime, 0x320290u, {ptr, b, p5});
            jal(rdram, ctx, runtime, 0x31FE98u, {ptr, b});
            b = b1;
        }
        k >>= 1;
        if (k == 0)
            break;
        uint32_t next = g.ld32(p5);
        if (next == 0)
        {
            next = jal(rdram, ctx, runtime, 0x320290u, {ptr, p5, p5});
            g.st32(p5, next);
            g.st32(next, 0);
        }
        p5 = next;
    }
    ret(ctx, b);
}
} // namespace fn_00320498

// ===== 0x320598 __lshift (was 00320598___lshift.cpp) =====
// 0x320598 __lshift (ptr, b, k) (newlib dtoa): b << k bits: a new Bigint big enough (Balloc 0x31FDF0 with b's k grown until maxwds fits),
// k / 32 zero words, then b's words shifted by k % 32 (with the carry word appended when it is not 0) or copied; b is
// freed (Bfree 0x31FE98); returns the new one
#include "decomp_d.h"
namespace fn_00320598 {
PS2X_DECOMP(0x320598, __lshift, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t ptr = arg(ctx, 0), b = arg(ctx, 1);
    const int32_t k = static_cast<int32_t>(arg(ctx, 2));
    const int32_t n = k >> 5;
    int32_t words = n + static_cast<int32_t>(g.ld32(b + 0x10)) + 1;
    uint32_t size = g.ld32(b + 4);
    for (int32_t max = static_cast<int32_t>(g.ld32(b + 8)); max < words; max = static_cast<int32_t>(static_cast<uint32_t>(max) << 1))
        ++size;
    const uint32_t b1 = jal(rdram, ctx, runtime, 0x31FDF0u, {ptr, size});
    const uint32_t bits = static_cast<uint32_t>(k) & 0x1F;
    uint32_t to = b1 + 0x14;
    for (int32_t z = n; z > 0; --z)
    {
        g.st32(to, 0);
        to += 4;
    }
    uint32_t from = b + 0x14;
    const uint32_t end = from + (g.ld32(b + 0x10) << 2);
    if (bits != 0)
    {
        uint32_t carry = 0;
        do
        {
            g.st32(to, (g.ld32(from) << bits) | carry);
            to += 4;
            carry = g.ld32(from) >> (32 - bits);
            from += 4;
        } while (from < end);
        if (carry != 0)
            ++words;
        g.st32(to, carry);
    }
    else
        do
        {
            g.st32(to, g.ld32(from));
            from += 4;
            to += 4;
        } while (from < end);
    g.st32(b1 + 0x10, static_cast<uint32_t>(words - 1));
    jal(rdram, ctx, runtime, 0x31FE98u, {ptr, b});
    ret(ctx, b1);
}
} // namespace fn_00320598

// ===== 0x3206F0 BigintCompare2 (was 003206f0_BigintCompare2.cpp) =====
// 0x3206F0 BigintCompare2(a, b): the math library's own copy of __mcmp (see 0x2A0200 BigintCompare): compares two
// big integers (word count at +0x10, words from +0x14, lowest first). Returns the count difference if the counts
// differ, else -1 / 0 / 1.
#include "ps2x_decomp.h"
namespace fn_003206f0 {
PS2X_DECOMP(0x3206F0, BigintCompare2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const uint32_t nb = g.ld32(b + 0x10);
    const uint32_t d = g.ld32(a + 0x10) - nb;
    if (d != 0)
        return ret(ctx, d);
    const uint32_t first = a + 0x14;
    uint32_t pa = first + nb * 4, pb = b + 0x14 + nb * 4;
    do
    {
        pa -= 4;
        pb -= 4;
        const uint32_t wa = g.ld32(pa), wb = g.ld32(pb);
        if (wa != wb)
            return ret(ctx, wa < wb ? 0xFFFFFFFFu : 1u);
    } while (first < pa);
    ret(ctx, 0);
}
} // namespace fn_003206f0

// ===== 0x320758 __mdiff (was 00320758___mdiff.cpp) =====
// 0x320758 __mdiff (ptr, a, b) (newlib dtoa): |a - b| as a new Bigint (Balloc 0x31FDF0) with sign (+0xC) set when a < b (cmp 0x3206F0):
// 0 when they are equal (one zero word); else the word by word difference in 16-bit halves with the borrow carried, the
// leading zero words dropped; returns it
#include "decomp_d.h"
namespace fn_00320758 {
PS2X_DECOMP(0x320758, __mdiff, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t ptr = arg(ctx, 0);
    uint32_t a = arg(ctx, 1), b = arg(ctx, 2);
    jal(rdram, ctx, runtime, 0x3206F0u, {a, b});
    const uint64_t i = reg64(ctx, 2);
    if (i == 0)
    {
        const uint32_t c = jal(rdram, ctx, runtime, 0x31FDF0u, {ptr, 0u});
        g.st32(c + 0x14, 0);
        g.st32(c + 0x10, 1);
        ret(ctx, c);
        return;
    }
    uint32_t negative = 0;
    // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(i) < 0)
    {
        const uint32_t t = a;
        a = b;
        b = t;
        negative = 1;
    }
    const uint32_t c = jal(rdram, ctx, runtime, 0x31FDF0u, {ptr, g.ld32(a + 4)});
    g.st32(c + 0xC, negative);
    int32_t wa = static_cast<int32_t>(g.ld32(a + 0x10));
    uint32_t xa = a + 0x14, xb = b + 0x14, xc = c + 0x14;
    const uint32_t xae = xa + (static_cast<uint32_t>(wa) << 2), xbe = xb + (g.ld32(b + 0x10) << 2);
    int32_t borrow = 0;
    do
    {
        const uint32_t wordA = g.ld32(xa), wordB = g.ld32(xb);
        xa += 4;
        xb += 4;
        const int32_t y = static_cast<int32_t>((wordA & 0xFFFF) - (wordB & 0xFFFF)) + borrow;
        borrow = y >> 16;
        g.st16(xc, static_cast<uint16_t>(y));
        const int32_t z = static_cast<int32_t>((wordA >> 16) - (wordB >> 16)) + borrow;
        borrow = z >> 16;
        g.st16(xc + 2, static_cast<uint16_t>(z));
        xc += 4;
    } while (xb < xbe);
    while (xa < xae)
    {
        const uint32_t wordA = g.ld32(xa);
        xa += 4;
        const int32_t y = static_cast<int32_t>(wordA & 0xFFFF) + borrow;
        borrow = y >> 16;
        g.st16(xc, static_cast<uint16_t>(y));
        const int32_t z = static_cast<int32_t>(wordA >> 16) + borrow;
        g.st16(xc + 2, static_cast<uint16_t>(z));
        borrow = z >> 16;
        xc += 4;
    }
    xc -= 4;
    while (g.ld32(xc) == 0)
    {
        xc -= 4;
        --wa;
    }
    g.st32(c + 0x10, static_cast<uint32_t>(wa));
    ret(ctx, c);
}
} // namespace fn_00320758

// ===== 0x3208E8 Ulp2 (was 003208e8_Ulp2.cpp) =====
// 0x3208E8 Ulp2(x): the math library's own copy of ulp() (see 0x2A03F8 Ulp): one unit in the last place of the
// double x (64-bit a0), returned in v0.
#include "ps2x_decomp.h"
namespace fn_003208e8 {
PS2X_DECOMP(0x3208E8, Ulp2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t hi = static_cast<uint32_t>(reg64(ctx, 4) >> 32);
    const int32_t l = static_cast<int32_t>((hi & 0x7FF00000u) + 0xFCC00000u); // exponent - 52
    uint64_t d;
    if (l > 0)
        d = static_cast<uint64_t>(static_cast<uint32_t>(l)) << 32;
    else
    {
        int32_t k = -l >> 20;
        if (k < 20)
            d = static_cast<uint64_t>(0x80000u >> k) << 32;
        else
        {
            k -= 20;
            d = k < 31 ? 1u << (31 - k) : 1u;
        }
    }
    setReg64(ctx, 2, d);
    retVoid(ctx);
}
} // namespace fn_003208e8

// ===== 0x3209B0 __b2d (was 003209b0___b2d.cpp) =====
// 0x3209B0 __b2d (a, e) (newlib dtoa): the Bigint a as a double in [1, 2) (64-bit, returned in v0) from its top 53 bits: *e = 32 - the
// leading zero bits of the top word (hi0bits 0x320110); the next one or two words fill the low bits (0 past the start)
#include "decomp_d.h"
namespace fn_003209b0 {
PS2X_DECOMP(0x3209B0, __b2d, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t a = arg(ctx, 0), e = arg(ctx, 1);
    const uint32_t x0 = a + 0x14;
    uint32_t xa = x0 + (g.ld32(a + 0x10) << 2) - 4;
    const uint32_t y = g.ld32(xa);
    const int32_t k = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x320110u, {y}));
    g.st32(e, 32u - static_cast<uint32_t>(k));
    uint32_t hi, lo;
    if (k < 11)
    {
        hi = (y >> ((11u - k) & 31)) | 0x3FF00000u;
        const uint32_t w = x0 < xa ? g.ld32(xa - 4) : 0u;
        lo = (y << ((k + 21u) & 31)) | (w >> ((11u - k) & 31));
    }
    else
    {
        uint32_t z = 0;
        if (x0 < xa)
        {
            xa -= 4;
            z = g.ld32(xa);
        }
        const uint32_t s = static_cast<uint32_t>(k - 11);
        if (s != 0)
        {
            hi = ((y << (s & 31)) | (z >> ((0u - s) & 31))) | 0x3FF00000u;
            const uint32_t w = x0 < xa ? g.ld32(xa - 4) : 0u;
            lo = (z << (s & 31)) | (w >> ((0u - s) & 31));
        }
        else
        {
            hi = y | 0x3FF00000u;
            lo = z;
        }
    }
    setReg64(ctx, 2, (static_cast<uint64_t>(hi) << 32) | lo);
    retVoid(ctx);
}
} // namespace fn_003209b0

// ===== 0x320B48 __d2b (was 00320b48___d2b.cpp) =====
// 0x320B48 __d2b (ptr, d, e, bits) (newlib dtoa): the double d (64-bit, sign dropped) as a Bigint (Balloc 0x31FDF0(ptr, 1)) of its
// mantissa with the trailing zero bits shifted out (lo0bits 0x320198); *e = the binary exponent of its lowest bit and
// *bits = the number of significant bits (hi0bits 0x320110 for denormals); returns the Bigint
#include "decomp_d.h"
namespace fn_00320b48 {
PS2X_DECOMP(0x320B48, __d2b, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t e = arg(ctx, 2), bits = arg(ctx, 3);
    uint64_t d = reg64(ctx, 5);
    const uint32_t b = jal(rdram, ctx, runtime, 0x31FDF0u, {arg(ctx, 0), 1u});
    const uint32_t hi = static_cast<uint32_t>(static_cast<int64_t>(d) >> 32);
    d = (d & 0xFFFFFFFFull) | (static_cast<uint64_t>(hi & 0x7FFFFFFFu) << 32);
    const uint32_t x = b + 0x14, yAt = frame.at(0), zAt = frame.at(4);
    const uint32_t de = static_cast<uint32_t>(d >> 52);
    g.st32(zAt, hi & 0xFFFFF);
    if (de != 0)
        g.st32(zAt, (hi & 0xFFFFF) | 0x100000);
    const uint32_t y = static_cast<uint32_t>(d);
    g.st32(yAt, y);
    uint32_t k, i;
    if (y != 0)
    {
        k = jal(rdram, ctx, runtime, 0x320198u, {yAt});
        if (k != 0)
        {
            g.st32(b + 0x14, g.ld32(yAt) | (g.ld32(zAt) << ((0u - k) & 31)));
            g.st32(zAt, g.ld32(zAt) >> (k & 31));
        }
        else
            g.st32(b + 0x14, g.ld32(yAt));
        const uint32_t z = g.ld32(zAt);
        i = z != 0 ? 2 : 1;
        g.st32(x + 4, z);
        g.st32(b + 0x10, i);
    }
    else
    {
        k = jal(rdram, ctx, runtime, 0x320198u, {zAt});
        i = 1;
        g.st32(b + 0x10, 1);
        k += 32;
        g.st32(b + 0x14, g.ld32(zAt));
    }
    if (de != 0)
    {
        g.st32(e, de + (k - 0x433));
        g.st32(bits, 0x35 - k);
    }
    else
    {
        g.st32(e, k - 0x432);
        const uint32_t h = jal(rdram, ctx, runtime, 0x320110u, {g.ld32(x + (i << 2) - 4)});
        g.st32(bits, (i << 5) - h);
    }
    ret(ctx, b);
}
} // namespace fn_00320b48

// ===== 0x320CC8 ratio320CC8 (was 00320cc8_ratio320CC8.cpp) =====
// 0x320CC8 ratio320CC8 (a, b): newlib mprec's ratio() for two bigints: da = 0x3209B0(a, &ka), db = 0x3209B0(b, &kb) (doubles in 64-bit
// registers), k = ka - kb + ((a->+0x10 - b->+0x10) << 5); k > 0 adds k << 20 to da's high word, else takes it from
// db's; returns __divdf3 (0x1F7970)(da, db)
#include "decomp_d.h"
namespace fn_00320cc8 {
PS2X_DECOMP(0x320CC8, ratio320CC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t sp = frame.at(0);
    jal(rdram, ctx, runtime, 0x3209B0u, {a, sp});
    uint64_t da = reg64(ctx, 2);
    jal(rdram, ctx, runtime, 0x3209B0u, {b, sp | 4u});
    uint64_t db = reg64(ctx, 2);
    const uint32_t k = (g.ld32(sp) - g.ld32(sp + 4)) + ((g.ld32(a + 0x10) - g.ld32(b + 0x10)) << 5);
    auto addHi = [](uint64_t d, uint32_t v) { return (d & 0xFFFFFFFFull) | (static_cast<uint64_t>(static_cast<uint32_t>(d >> 32) + v) << 32); };
    if (static_cast<int32_t>(k) > 0)
        da = addHi(da, k << 20);
    else
        db = addHi(db, 0u - (k << 20));
    setReg64(ctx, 4, da);
    setReg64(ctx, 5, db);
    jal(rdram, ctx, runtime, 0x1F7970u);
    retVoid(ctx);
}
} // namespace fn_00320cc8

// ===== 0x320D90 StrCpy16 (was 00320d90_StrCpy16.cpp) =====
// 0x320D90 StrCpy16 (dst, src): copies the 16-bit string src (length from 0x317700) with 0x1D7F70 (a memcpy) and ends it
// with a 0 char; returns dst
#include "decomp_d.h"
namespace fn_00320d90 {
PS2X_DECOMP(0x320D90, StrCpy16, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t bytes = jal(rdram, ctx, runtime, 0x317700u, {src}) << 1;
    jal(rdram, ctx, runtime, 0x1D7F70u, {dst, src, bytes});
    g.st16(bytes + dst, 0);
    ret(ctx, dst);
}
} // namespace fn_00320d90

// ===== 0x320DF0 FindChar16N (was 00320df0_FindChar16N.cpp) =====
// 0x320DF0 FindChar16N(s, c, n): looks for the 16-bit character c in s (n characters): returns its address, or 0.
// Kept exactly as the game's code: it checks 4 at a time (always at least the first 4), then the ones after the
// group end one apart from the next (character i of the tail skipped). n < 4 searches until c turns up.
#include "ps2x_decomp.h"
namespace fn_00320df0 {
PS2X_DECOMP(0x320DF0, FindChar16N, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0), c = arg(ctx, 1) & 0xFFFFu, n = arg(ctx, 2);
    uint32_t i = 0, p = s;
    do
    {
        for (uint32_t k = 0; k < 4; ++k)
            if (g.ld16(p + k * 2) == c)
            {
                if (p + k * 2 == s)
                    setReg64(ctx, 2, reg64(ctx, 4)); // a0 untouched
                else
                    setReg(ctx, 2, p + k * 2);
                return retVoid(ctx);
            }
        i += 4;
        p += 8;
    } while (!(n - 4 < i));
    ++i;
    for (uint32_t q = s + i * 2; !(n < i); q += 2)
    {
        ++i;
        if (g.ld16(q) == c)
            return ret(ctx, q);
    }
    ret(ctx, 0);
}
} // namespace fn_00320df0

// ===== 0x320EA8 CopyHalfwords (was 00320ea8_CopyHalfwords.cpp) =====
// 0x320EA8 CopyHalfwords (dst, src, count): copies count 16-bit words (0x1D7F70 with count * 2 bytes); returns dst
#include "decomp_d.h"
namespace fn_00320ea8 {
PS2X_DECOMP(0x320EA8, CopyHalfwords, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t dst = reg64(ctx, 4);
    const Frame frame(ctx, 0x20);
    setReg(ctx, 6, arg(ctx, 2) << 1);
    jal(rdram, ctx, runtime, 0x1D7F70u);
    setReg64(ctx, 2, dst);
    retVoid(ctx);
}
} // namespace fn_00320ea8

// ===== 0x320F00 RFU000_320F00 (was 00320f00_RFU000_320F00.cpp) =====
// 0x320F00 RFU000: libkernel kernel call stub. Kernel call 0x0: reserved kernel call 0 (full reset on some BIOSes).
// addiu v1, zero, 0x0; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00320f00 {
PS2X_DECOMP(0x320F00, RFU000_320F00, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x320F00u, 0x0);
}
} // namespace fn_00320f00

// ===== 0x320F10 ResetEE (was 00320f10_ResetEE.cpp) =====
// 0x320F10 ResetEE: libkernel kernel call stub. Kernel call 0x1: ResetEE(init_bitfield): resets the chosen EE units (DMAC, VIF0/1, GIF, VU0/1, IPU).
// addiu v1, zero, 0x1; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00320f10 {
PS2X_DECOMP(0x320F10, ResetEE, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x320F10u, 0x1);
}
} // namespace fn_00320f10
