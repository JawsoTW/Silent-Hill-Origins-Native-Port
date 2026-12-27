// 0x318060 vfprintf_r (reent, fp, fmt, ap): the printf core. The format goes through mbtowc (0x315260; _impure_ptr 0x686CCC,
// MB_CUR_MAX 0x687520) up to each '%'; flags # ' * - + space . 0 width h l ll L q, conversions c d i D o O u U x X p s n e E f
// g G (doubles through 0x3178C8 cvt, %g picks e or f with log10 0x31F3B8), "(null)" for a null %s. ap slots are 8 bytes.
// Output: a string FILE (flags 0x200) is filled in place (_p +0, _w +8; memcpy 0x1D7F70, or inline copies for 1, 2 and 16
// bytes); any other FILE goes to the write helper 0x317E88(file, buf, n, 0) (file +0xE, set to 1 when +0xC is all 0), and
// 0x317E88(file, 0, 0, 1) at the end. Padding comes in 16-byte pieces of blanks 0x6B1910 / zeroes 0x6B1920. The ' flag groups
// digits with 0x3190A8. Returns the count
#include "decomp_d.h"
#include "ps2x_br64_10804.h" // port 10804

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
