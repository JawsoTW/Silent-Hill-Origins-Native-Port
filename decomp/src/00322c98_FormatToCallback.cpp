// 0x322C98 FormatToCallback (out, arg, left, fmt, t0 = ap): formats fmt with the EE's 8-byte va slots, handing each character to
// out(arg, &left, c) (left is kept at sp+0x40 for it) and summing what out returns; a final out(arg, &left, 0). Flags
// - + 0 space # . (precision, or * from the arguments) and h / l; conversions d i u o x X p c s e f (e / f through
// 0x1F7E60 to float, 0 prints '0', else 0x1F8150 and 0x322AC0(out, arg, &left, the double)); "(null)" for a null %s
// is not counted; a precision longer than a string pads it with '0's, as the game does. Digits are built backwards from
// sp+0x1F (d / u through 0x329360 / 0x328AE0 and 0x3299C8 / 0x1F6C28), the sign / 0x prefix at sp+0x20. Returns the
// sum. The precision (t0) and pad character (a3) live in registers that out sees, so they are kept there
#include "decomp_d.h"
#include "ps2x_br64_10804.h" // port 10804
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x322C98, FormatToCallback, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    uint32_t ap = reg(ctx, 8); // t0 at entry: the arguments
    const uint32_t outFn = arg(ctx, 0), outArg = arg(ctx, 1);
    uint32_t s6 = arg(ctx, 3);   // the format
    const Frame frame(ctx, 0x120);
    const uint32_t sp = frame.at(0), bufEnd = sp + 0x1F, prefix = sp + 0x20, slot = sp + 0x40;
    const uint32_t lowerDigits = 0x6B25C0u, upperDigits = 0x6B25D8u;
    g.st32(slot, arg(ctx, 2));
    uint32_t total = 0, flags = 0, prefixLen = 0;
    int32_t width = 0;
    enum : uint32_t { LEFT = 1, PLUS = 2, ZERO = 4, SPACE = 8, ALT = 0x10, DOT = 0x20, LONG = 0x40, SHORT = 0x80, ONECHAR = 0x100 };
    auto sext8 = [](uint32_t b) { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(b))); };
    // the precision is t0 and the pad character a3: out sees them, and some loops keep them across its calls
    auto prec = [&]() { return static_cast<int32_t>(reg(ctx, 8)); };
    auto put = [&](uint32_t c) { return jal(rdram, ctx, runtime, outFn, {outArg, slot, c}); };
    auto putKeep = [&](uint32_t c, bool keepPad) {
        const uint64_t t0 = reg64(ctx, 8), a3 = reg64(ctx, 7);
        const uint32_t r = put(c);
        if (keepPad)
            setReg64(ctx, 7, a3);
        setReg64(ctx, 8, t0);
        return r;
    };
    auto fetchU = [&]() -> uint64_t {
        ap += 8;
        if (flags & LONG)
            return g.ld64(ap - 8);
        if (flags & SHORT)
            return g.ld16(ap - 8);
        return g.ld32(ap - 8);
    };
    auto fetchS = [&]() -> uint64_t {
        ap += 8;
        if (flags & LONG)
            return g.ld64(ap - 8);
        if (flags & SHORT)
            return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(g.ld16(ap - 8))));
        return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(ap - 8))));
    };
    // the field: the prefix, the precision's zeros, len bytes at start, padded to width
    auto emit = [&](uint32_t start, int32_t len) {
        int32_t zeros = prec();
        zeros = len < zeros ? zeros - len : 0;
        setReg(ctx, 8, static_cast<uint32_t>(zeros));
        width = width - len - static_cast<int32_t>(prefixLen) - zeros;
        const uint32_t end = start + static_cast<uint32_t>(len);
        setReg(ctx, 7, ' ');
        if (((flags & ONECHAR) ? (flags & ZERO) != 0 : (flags & (DOT | ZERO)) == ZERO) && width >= 1)
            setReg(ctx, 7, '0');
        auto putPrefix = [&](bool keepPad) {
            for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(prefixLen); ++i)
                total += putKeep(sext8(g.ld8(prefix + i)), keepPad);
        };
        auto putPad = [&]() {
            for (int32_t i = 0; i < width; ++i)
                total += putKeep(reg(ctx, 7), true);
        };
        auto putZerosAndDigits = [&]() {
            for (int32_t n = prec(); n > 0; --n)
                total += put('0');
            for (uint32_t p = start; p < end; ++p)
                total += put(sext8(g.ld8(p)));
        };
        if (flags & LEFT)
        {
            putPrefix(false);
            putZerosAndDigits();
            for (int32_t n = width; n > 0; --n)
                total += put(' ');
        }
        else if ((flags & ZERO) && reg64(ctx, 7) == '0')
        {
            putPrefix(true);
            putPad();
            putZerosAndDigits();
        }
        else
        {
            putPad();
            putPrefix(false);
            putZerosAndDigits();
        }
    };
    uint32_t c = g.ld8(s6);
    while (c != 0)
    {
        flags = 0;
        width = 0;
        setReg(ctx, 8, 0);
        prefixLen = 0;
        if (sext8(c) != '%')
        {
            total += put(sext8(c));
            ++s6;
            c = g.ld8(s6);
            continue;
        }
        bool done = false; // the format ended inside the conversion
        for (bool parsing = true; parsing;)
        {
            ++s6;
            c = g.ld8(s6);
            setReg(ctx, 6, c); // a2 keeps the character (the next callee sees it)
            uint32_t s1 = bufEnd;
            switch (c < 0x20 || c > 0x78 ? 0x100u : c) // the jump table at 0x6B25F0 covers ' '..'x'
            {
            case ' ': flags |= SPACE; continue;
            case '#': flags |= ALT; continue;
            case '+': flags |= PLUS; continue;
            case '-': flags |= LEFT; continue;
            case '0': flags |= ZERO; continue;
            case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
            {
                int32_t n = 0;
                setReg(ctx, 6, 10);
                do
                {
                    const int32_t digit = static_cast<int32_t>(sext8(c));
                    ++s6;
                    c = g.ld8(s6);
                    n = n * 10 - '0' + digit;
                } while (c - '0' < 10u);
                width = n;
                if (c == 0)
                    done = true;
                else
                    --s6;
                parsing = !done;
                continue;
            }
            case '.':
            {
                ++s6;
                flags |= DOT;
                c = g.ld8(s6);
                int32_t n = 0;
                if (sext8(c) == '*')
                {
                    ap += 8;
                    n = static_cast<int32_t>(g.ld32(ap - 8));
                    setReg(ctx, 8, static_cast<uint32_t>(n > -2 ? n : -1));
                    continue;
                }
                if (c - '0' < 10u)
                    setReg(ctx, 6, 10);
                while (c - '0' < 10u)
                {
                    const int32_t digit = static_cast<int32_t>(sext8(c));
                    ++s6;
                    c = g.ld8(s6);
                    n = n * 10 - '0' + digit;
                }
                setReg(ctx, 8, static_cast<uint32_t>(n > -2 ? n : -1));
                if (c == 0)
                    done = true;
                else
                    --s6;
                parsing = !done;
                continue;
            }
            case 'h': flags |= SHORT; continue;
            case 'l': flags |= LONG; continue;
            case 'o':
            {
                uint64_t v = fetchU();
                if (v == 0)
                {
                    if (!(flags & DOT) || reg64(ctx, 8) != 0)
                        g.st8(s1--, '0');
                }
                else
                {
                    do
                    {
                        g.st8(s1--, static_cast<uint8_t>((v & 7) + '0'));
                        v >>= 3;
                    } while (v != 0);
                    if (flags & ALT)
                        g.st8(s1--, '0');
                }
                emit(s1 + 1, static_cast<int32_t>(bufEnd - s1));
                break;
            }
            case 'x': case 'X': case 'p':
            {
                const uint32_t digits = c == 'X' ? upperDigits : lowerDigits;
                uint64_t v;
                if (c == 'p')
                {
                    ap += 8;
                    v = g.ld32(ap - 8);
                }
                else
                {
                    if (flags & ALT)
                    {
                        g.st8(prefix, '0');
                        g.st8(prefix + 1, static_cast<uint8_t>(c));
                        prefixLen = 2;
                    }
                    v = fetchU();
                }
                if (v == 0)
                {
                    if (c != 'p')
                        prefixLen = 0;
                    if (!(flags & DOT) || reg64(ctx, 8) != 0)
                        g.st8(s1--, '0');
                }
                else
                    do
                    {
                        g.st8(s1--, g.ld8(digits + static_cast<uint32_t>(v & 0xF)));
                        v >>= 4;
                    } while (v != 0);
                if (c == 'p')
                {
                    g.st8(prefix, '0');
                    g.st8(prefix + 1, 'x');
                    prefixLen = 2;
                }
                emit(s1 + 1, static_cast<int32_t>(bufEnd - s1));
                break;
            }
            case 'd': case 'i': case 'u':
            {
                const bool isSigned = c != 'u';
                uint64_t v = isSigned ? fetchS() : fetchU();
                if (isSigned)
                {
                    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) bltz on the 64-bit value tests only its low 32 bits here; the real EE tests all 64
                    if (br64(v) < 0)
                    {
                        g.st8(prefix, '-');
                        prefixLen = 1;
                    }
                    else if (flags & PLUS)
                    {
                        g.st8(prefix, '+');
                        prefixLen = 1;
                    }
                    else if (flags & SPACE)
                    {
                        g.st8(prefix, ' ');
                        prefixLen = 1;
                    }
                }
                if (v == 0)
                {
                    if (!(flags & DOT) || reg64(ctx, 8) != 0)
                        g.st8(s1--, '0');
                }
                else
                {
                    if (isSigned && !(static_cast<int64_t>(v) > -1))
                        v = 0 - v;
                    while (v != 0) // __moddi3 / __divdi3 (or __umoddi3 / __udivdi3) by 10
                    {
                        const uint64_t t0 = reg64(ctx, 8);
                        setReg64(ctx, 4, v);
                        setReg(ctx, 5, 10);
                        jal(rdram, ctx, runtime, isSigned ? 0x329360u : 0x3299C8u);
                        const uint8_t digit = static_cast<uint8_t>(reg64(ctx, 2) + '0');
                        setReg64(ctx, 4, v);
                        setReg(ctx, 5, 10);
                        g.st8(s1, digit);
                        jal(rdram, ctx, runtime, isSigned ? 0x328AE0u : 0x1F6C28u);
                        --s1;
                        v = reg64(ctx, 2);
                        setReg64(ctx, 8, t0);
                    }
                }
                emit(s1 + 1, static_cast<int32_t>(bufEnd - s1));
                break;
            }
            case 'e': case 'f':
            {
                ap += 8;
                setReg64(ctx, 4, g.ld64(ap - 8));
                jal(rdram, ctx, runtime, 0x1F7E60u); // to float
                ctx->f[12] = ctx->f[0];
                ctx->f[0] = 0.0f;
                if (ps2x_decomp_fpu::eq_s(ctx->f[12], ctx->f[0]))
                    total += put('0');
                else
                {
                    setReg(ctx, 4, outArg);
                    jal(rdram, ctx, runtime, 0x1F8150u); // back to double
                    setReg64(ctx, 7, reg64(ctx, 2));
                    setReg(ctx, 4, outFn);
                    setReg(ctx, 5, outArg);
                    setReg(ctx, 6, slot);
                    total += jal(rdram, ctx, runtime, 0x322AC0u);
                }
                break;
            }
            case 's':
            {
                ap += 8;
                const uint32_t str = g.ld32(ap - 8);
                if (str == 0) // not counted
                {
                    for (const char *n = "(null)"; *n; ++n)
                        put(static_cast<uint32_t>(*n));
                    break;
                }
                int32_t len = 0;
                if (flags & DOT)
                {
                    if (static_cast<int64_t>(reg64(ctx, 8)) > 0 && g.ld8(str) != 0)
                        for (uint32_t q = str + 1;;)
                        {
                            ++len;
                            if (!(len < prec()))
                                break;
                            const bool more = g.ld8(q) != 0;
                            ++q;
                            if (!more)
                                break;
                        }
                }
                else
                    for (uint32_t q = str; g.ld8(q) != 0; ++q)
                        ++len;
                emit(str, len);
                break;
            }
            case 'c':
                ap += 8;
                flags |= ONECHAR;
                setReg(ctx, 8, 1);
                g.st8(s1--, g.ld8(ap - 8));
                emit(s1 + 1, 1);
                break;
            default: // any other character prints as itself (a NUL ends the format)
                if (c == 0)
                {
                    done = true;
                    parsing = false;
                    continue;
                }
                flags |= ONECHAR;
                setReg(ctx, 8, 1);
                g.st8(s1--, static_cast<uint8_t>(c));
                emit(s1 + 1, 1);
                break;
            }
            parsing = false;
        }
        if (done)
            break;
        ++s6;
        c = g.ld8(s6);
    }
    put(0);
    ret(ctx, total);
}
