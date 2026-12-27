// 0x31AD58 vfwprintf_r (reent, fp, fmt, ap): the wide-character printf core, the twin of vfprintf_r (0x318060) with 16-bit
// characters: the format is scanned for '%' directly, conversions as there (cvt 0x31A3F8, wcslen 0x317700, wmemchr 0x320DF0,
// the ' grouping 0x31BDA0; tables of 16-bit characters: blanks 0x6B1DA0, zeroes 0x6B1DC0, digits 0x6B1DE0 / 0x6B1E18,
// "(null)" 0x6B1E08). A string FILE (flags 0x200) takes characters while their bytes are below _w (an unsigned compare;
// _w then counts down by characters) through wmemcpy 0x320EA8; any other FILE goes to 0x31AC50(file, buf, n), and
// 0x31AB48(file, 0, 0, 1) at the end. Returns the count
#include "decomp_d.h"
#include "ps2x_br64_10804.h" // port 10804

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
