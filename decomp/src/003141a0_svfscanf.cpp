// 0x3141A0 svfscanf (fp, fmt, ap): newlib's __svfscanf on FILE fp (+0 _p, +4 _r) with the EE's 8-byte va slots: the format is
// read through _mbtowc_r (0x315260; reent 0x686CCC, MB_CUR_MAX 0x687520); white space skips input white space, other
// characters must match; %[*][width][hlL] conversions c s [ (0x314CB0 __sccl) d D i o O u x X p (strtol 0x31E6B0 /
// strtoul 0x317200 on a 349-byte buffer) e E f g G (0x314F58 strtod, 0x1F7E60 to float) n %; refills through
// __srefill (0x313CB8), puts back with ungetc (0x31FB60), reads %c through fread (0x313510). Returns the number of
// assignments, -1 for an input failure before any (or a NUL after '%'), ctype at 0x6B11D1, basefix at 0x6B12F0
#include "decomp_d.h"

PS2X_DECOMP(0x3141A0, svfscanf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0); // FILE: +0 _p (the next byte), +4 _r (bytes left)
    uint32_t fmt = arg(ctx, 1);
    uint32_t ap = arg(ctx, 2);       // 8-byte slots, each argument pointer in the low word
    const Frame frame(ctx, 0x320);
    const uint32_t sp = frame.at(0);
    const uint32_t ccltab = sp, buf = sp + 0x100, wcp = sp + 0x260, statep = sp + 0x264;
    const uint32_t ctype = 0x6B11D1u;    // _ctype_ + 1: 1 upper, 2 lower, 4 digit, 8 space
    const uint32_t basefix = 0x6B12F0u;  // int16 [17]: 10, 1..16
    const uint32_t kStrtol = 0x31E6B0u, kStrtoul = 0x317200u;
    enum : uint32_t { LONG = 1, LONGDBL = 2, SHORT = 4, SUPPRESS = 8, POINTER = 0x10, NOSKIP = 0x20, SIGNOK = 0x40,
                      NDIGITS = 0x80, PFXOK = 0x100, DPTOK = 0x100, NZDIGITS = 0x200, EXPOK = 0x200 };
    enum { CT_CHAR, CT_CCL, CT_STRING, CT_INT, CT_FLOAT, NEXT };
    g.st32(statep, 0);
    uint32_t nassigned = 0, nread = 0, base = 0, ccfn = 0;
    auto refill = [&]() { return jal(rdram, ctx, runtime, 0x313CB8u, {fp}) != 0; }; // __srefill: true at EOF / error
    auto ungetc = [&](uint32_t c) { jal(rdram, ctx, runtime, 0x31FB60u, {c, fp}); };
    auto isSpace = [&](uint32_t c) { return (g.ld8(ctype + c) & 8) != 0; };
    auto sext8 = [](uint32_t b) { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(b))); };
    auto inputFailure = [&]() { ret(ctx, nassigned != 0 ? nassigned : 0xFFFFFFFFu); };
    auto atEnd = [&]() { return static_cast<int32_t>(g.ld32(fp + 4)) <= 0; };
    for (;;)
    {
        const int32_t nbytes = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x315260u,
            {g.ld32(0x686CCCu), wcp, fmt, g.ld32(0x687520u), statep}));
        fmt += nbytes;
        if (g.ld16(wcp) == 0)
        {
            ret(ctx, nassigned);
            return;
        }
        if (nbytes == 1 && isSpace(g.ld16(wcp))) // white space in the format: skip it in the input
        {
            for (;;)
            {
                if (atEnd() && refill())
                {
                    ret(ctx, nassigned);
                    return;
                }
                const uint32_t p = g.ld32(fp);
                if (!isSpace(g.ld8(p)))
                    break;
                const uint32_t r = g.ld32(fp + 4);
                g.st32(fp, p + 1);
                ++nread;
                g.st32(fp + 4, r - 1);
            }
            continue;
        }
        // a literal (its nbytes bytes end at fmt) must match the input; false when the scan ends
        auto literal = [&]() {
            uint32_t lit = fmt - nbytes;
            for (int32_t i = 0; i < nbytes; ++i, ++lit)
            {
                if (atEnd() && refill())
                {
                    inputFailure();
                    return false;
                }
                const uint32_t p = g.ld32(fp);
                if (g.ld8(p) != sext8(g.ld8(lit))) // lbu against lb: bytes from 0x80 never match
                {
                    ret(ctx, nassigned);
                    return false;
                }
                const uint32_t r = g.ld32(fp + 4);
                g.st32(fp, p + 1);
                ++nread;
                g.st32(fp + 4, r - 1);
            }
            return true;
        };
        if (g.ld16(wcp) != '%')
        {
            if (!literal())
                return;
            continue;
        }
        // a conversion: flags, width and type
        uint32_t width = 0, flags = 0;
        int conv = -1;
        while (conv < 0)
        {
            const uint32_t c = sext8(g.ld8(fmt));
            ++fmt;
            switch (static_cast<int32_t>(c))
            {
            case 0:
                ret(ctx, 0xFFFFFFFFu);
                return;
            case '%':
                if (!literal())
                    return;
                conv = NEXT;
                break;
            case '*': flags |= SUPPRESS; break;
            case 'l': flags |= LONG; break;
            case 'L': flags |= LONGDBL; break;
            case 'h': flags |= SHORT; break;
            case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
                width = width * 10 + c - '0';
                break;
            case 'D':
                flags |= LONG;
                [[fallthrough]];
            case 'd':
                conv = CT_INT; ccfn = kStrtol; base = 10;
                break;
            case 'i':
                conv = CT_INT; ccfn = kStrtol; base = 0;
                break;
            case 'O':
                flags |= LONG;
                [[fallthrough]];
            case 'o':
                conv = CT_INT; ccfn = kStrtoul; base = 8;
                break;
            case 'u':
                conv = CT_INT; ccfn = kStrtoul; base = 10;
                break;
            case 'X': case 'x':
                flags |= PFXOK;
                conv = CT_INT; ccfn = kStrtoul; base = 16;
                break;
            case 'p':
                flags |= POINTER | PFXOK;
                conv = CT_INT; ccfn = kStrtoul; base = 16;
                break;
            case 'E': case 'G': case 'e': case 'f': case 'g':
                conv = CT_FLOAT;
                break;
            case 's':
                conv = CT_STRING;
                break;
            case '[':
                flags |= NOSKIP;
                fmt = jal(rdram, ctx, runtime, 0x314CB0u, {ccltab, fmt}); // __sccl: the set, fmt after its ']'
                conv = CT_CCL;
                break;
            case 'c':
                flags |= NOSKIP;
                conv = CT_CHAR;
                break;
            case 'n':
                if (!(flags & SUPPRESS))
                {
                    ap += 8;
                    const uint32_t to = g.ld32(ap - 8);
                    if (flags & SHORT)
                        g.st16(to, static_cast<uint16_t>(nread));
                    else if (flags & LONG)
                        g.st64(to, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(nread))));
                    else
                        g.st32(to, nread);
                }
                conv = NEXT;
                break;
            default: // compat: an upper-case letter means long
                ccfn = kStrtol; base = 10; conv = CT_INT;
                flags |= g.ld8(ctype + c) & 1;
                break;
            }
        }
        if (conv == NEXT)
            continue;
        if (atEnd() && refill())
        {
            inputFailure();
            return;
        }
        if (!(flags & NOSKIP)) // skip leading white space
        {
            uint32_t p = g.ld32(fp);
            if (isSpace(g.ld8(p)))
            {
                uint32_t r = g.ld32(fp + 4);
                for (;;)
                {
                    ++nread;
                    --r;
                    g.st32(fp + 4, r);
                    if (static_cast<int32_t>(r) > 0)
                        g.st32(fp, p + 1);
                    else if (refill())
                    {
                        inputFailure();
                        return;
                    }
                    p = g.ld32(fp);
                    if (!isSpace(g.ld8(p)))
                        break;
                    r = g.ld32(fp + 4);
                }
            }
        }
        switch (conv)
        {
        case CT_CHAR:
            if (width == 0)
                width = 1;
            if (flags & SUPPRESS)
            {
                uint32_t skipped = 0, r = g.ld32(fp + 4);
                for (;;)
                {
                    const uint32_t p = g.ld32(fp);
                    if (r < width)
                    {
                        skipped += r;
                        width -= r;
                        g.st32(fp, p + r);
                        if (refill())
                        {
                            nread += skipped;
                            if (skipped == 0)
                            {
                                inputFailure();
                                return;
                            }
                            break;
                        }
                        r = g.ld32(fp + 4);
                    }
                    else
                    {
                        g.st32(fp + 4, r - width);
                        skipped += width;
                        g.st32(fp, p + width);
                        nread += skipped;
                        break;
                    }
                }
            }
            else
            {
                ap += 8;
                const uint32_t got = jal(rdram, ctx, runtime, 0x313510u, {g.ld32(ap - 8), 1, width, fp}); // fread
                if (got == 0)
                {
                    inputFailure();
                    return;
                }
                nread += got;
                ++nassigned;
            }
            break;
        case CT_CCL:
            if (width == 0)
                width = 0xFFFFFFFFu;
            if (flags & SUPPRESS)
            {
                uint32_t n = 0, p = g.ld32(fp);
                for (;;)
                {
                    if (g.ld8(ccltab + g.ld8(p)) == 0)
                        break;
                    uint32_t r = g.ld32(fp + 4);
                    g.st32(fp, p + 1);
                    ++n;
                    --r;
                    --width;
                    g.st32(fp + 4, r);
                    if (width == 0)
                        break;
                    if (static_cast<int32_t>(r) > 0 || !refill())
                    {
                        p = g.ld32(fp);
                        continue;
                    }
                    if (n == 0)
                    {
                        inputFailure();
                        return;
                    }
                    break;
                }
                if (n == 0)
                {
                    ret(ctx, nassigned);
                    return;
                }
                nread += n;
            }
            else
            {
                ap += 8;
                const uint32_t start = g.ld32(ap - 8);
                uint32_t q = start, p = g.ld32(fp);
                for (;;)
                {
                    if (g.ld8(ccltab + g.ld8(p)) == 0)
                        break;
                    const uint32_t r = g.ld32(fp + 4) - 1;
                    --width;
                    g.st32(fp + 4, r);
                    g.st8(q, g.ld8(p));
                    g.st32(fp, p + 1);
                    ++q;
                    if (width == 0)
                        break;
                    if (!atEnd() || !refill())
                    {
                        p = g.ld32(fp);
                        continue;
                    }
                    if (q == start)
                    {
                        inputFailure();
                        return;
                    }
                    break;
                }
                const uint32_t n = q - start;
                if (n == 0)
                {
                    ret(ctx, nassigned);
                    return;
                }
                g.st8(q, 0);
                ++nassigned;
                nread += n;
            }
            break;
        case CT_STRING:
            if (width == 0)
                width = 0xFFFFFFFFu;
            if (flags & SUPPRESS)
            {
                uint32_t n = 0, p = g.ld32(fp);
                for (;;)
                {
                    if (isSpace(g.ld8(p)))
                        break;
                    uint32_t r = g.ld32(fp + 4);
                    g.st32(fp, p + 1);
                    ++n;
                    --r;
                    --width;
                    g.st32(fp + 4, r);
                    if (width == 0)
                        break;
                    if (static_cast<int32_t>(r) > 0 || !refill())
                    {
                        p = g.ld32(fp);
                        continue;
                    }
                    break;
                }
                nread += n;
            }
            else
            {
                ap += 8;
                const uint32_t start = g.ld32(ap - 8), assigned = nassigned + 1;
                uint32_t q = start, p = g.ld32(fp);
                for (;;)
                {
                    if (isSpace(g.ld8(p)))
                        break;
                    const uint32_t r = g.ld32(fp + 4) - 1;
                    --width;
                    g.st32(fp + 4, r);
                    g.st8(q, g.ld8(p));
                    g.st32(fp, p + 1);
                    ++q;
                    if (width == 0)
                        break;
                    if (!atEnd() || !refill())
                    {
                        p = g.ld32(fp);
                        continue;
                    }
                    break;
                }
                nassigned = assigned;
                nread += q - start;
                g.st8(q, 0);
            }
            break;
        case CT_INT:
        case CT_FLOAT:
        {
            // the longest acceptable number goes into buf (at most 349 bytes), then strtol / strtoul / strtod on it
            const bool isInt = conv == CT_INT;
            --width;
            if (width >= 0x15D)
                width = 0x15C;
            ++width;
            flags |= isInt ? SIGNOK | NDIGITS | NZDIGITS : SIGNOK | NDIGITS | DPTOK | EXPOK;
            uint32_t q = buf;
            if (width != 0)
            {
                uint32_t p = g.ld32(fp);
                for (;;)
                {
                    const uint32_t ch = g.ld8(p);
                    bool ok = false;
                    if (isInt)
                        switch (ch)
                        {
                        case '0':
                            if (base == 0)
                            {
                                base = 8;
                                flags |= PFXOK;
                            }
                            flags &= (flags & NZDIGITS) ? ~(SIGNOK | NZDIGITS | NDIGITS) : ~(SIGNOK | PFXOK | NDIGITS);
                            ok = true;
                            break;
                        case '1': case '2': case '3': case '4': case '5': case '6': case '7':
                            base = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(basefix + base * 2))));
                            flags &= ~(SIGNOK | PFXOK | NDIGITS);
                            ok = true;
                            break;
                        case '8': case '9':
                            base = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(basefix + base * 2))));
                            if (static_cast<int32_t>(base) <= 8)
                                break; // not octal
                            flags &= ~(SIGNOK | PFXOK | NDIGITS);
                            ok = true;
                            break;
                        case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
                        case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
                            if (static_cast<int32_t>(base) <= 10)
                                break; // not hex
                            flags &= ~(SIGNOK | PFXOK | NDIGITS);
                            ok = true;
                            break;
                        case '+': case '-':
                            if (flags & SIGNOK)
                            {
                                flags &= ~SIGNOK;
                                ok = true;
                            }
                            break;
                        case 'x': case 'X':
                            if ((flags & PFXOK) && q == buf + 1)
                            {
                                base = 16;
                                flags &= ~PFXOK;
                                ok = true;
                            }
                            break;
                        }
                    else
                        switch (ch)
                        {
                        case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
                            flags &= ~(SIGNOK | NDIGITS);
                            ok = true;
                            break;
                        case '+': case '-':
                            if (flags & SIGNOK)
                            {
                                flags &= ~SIGNOK;
                                ok = true;
                            }
                            break;
                        case '.':
                            if (flags & DPTOK)
                            {
                                flags &= ~(SIGNOK | DPTOK);
                                ok = true;
                            }
                            break;
                        case 'e': case 'E': // an exponent only after a digit
                            if ((flags & (EXPOK | NDIGITS)) == EXPOK)
                            {
                                flags = (flags & ~(EXPOK | DPTOK)) | SIGNOK | NDIGITS;
                                ok = true;
                            }
                            break;
                        }
                    if (!ok)
                        break;
                    g.st8(q, ch);
                    ++q;
                    const uint32_t r = g.ld32(fp + 4) - 1;
                    g.st32(fp + 4, r);
                    if (static_cast<int32_t>(r) <= 0)
                    {
                        if (refill())
                            break;
                    }
                    else
                        g.st32(fp, g.ld32(fp) + 1);
                    if (--width == 0)
                        break;
                    p = g.ld32(fp);
                }
            }
            if (isInt)
            {
                if (flags & NDIGITS) // no digits: put back what was taken (one byte at most here) and stop
                {
                    if (buf < q)
                        ungetc(sext8(g.ld8(q - 1)));
                    ret(ctx, nassigned);
                    return;
                }
                const uint32_t last = sext8(g.ld8(q - 1));
                if (last == 'x' || last == 'X') // a bare "0x": put the x back
                {
                    --q;
                    ungetc(last);
                }
                if (!(flags & SUPPRESS))
                {
                    g.st8(q, 0);
                    jal(rdram, ctx, runtime, ccfn, {buf, 0, base});
                    const uint64_t value = reg64(ctx, 2);
                    ap += 8;
                    const uint32_t to = g.ld32(ap - 8);
                    if (flags & POINTER)
                        g.st32(to, static_cast<uint32_t>(value));
                    else if (flags & SHORT)
                        g.st16(to, static_cast<uint16_t>(value));
                    else if (flags & LONG)
                        g.st64(to, value);
                    else
                        g.st32(to, static_cast<uint32_t>(value));
                    ++nassigned;
                }
            }
            else
            {
                if (flags & NDIGITS)
                {
                    if (flags & EXPOK) // no digits at all: put everything back and stop
                    {
                        if (!(buf < q))
                        {
                            ret(ctx, nassigned);
                            return;
                        }
                        --q;
                        for (;;)
                        {
                            ungetc(sext8(g.ld8(q)));
                            const bool more = buf < q;
                            --q;
                            if (!more)
                                break;
                        }
                        ret(ctx, nassigned);
                        return;
                    }
                    // "1e" or "1e+" without exponent digits: put back the sign and the e
                    --q;
                    uint32_t ch = sext8(g.ld8(q));
                    if (ch != 'e' && ch != 'E')
                    {
                        ungetc(ch);
                        --q;
                        ch = sext8(g.ld8(q));
                    }
                    ungetc(ch);
                }
                if (!(flags & SUPPRESS))
                {
                    g.st8(q, 0);
                    jal(rdram, ctx, runtime, 0x314F58u, {buf}); // strtod: a double in v0
                    const uint64_t value = reg64(ctx, 2);
                    if (flags & (LONG | LONGDBL))
                    {
                        ap += 8;
                        g.st64(g.ld32(ap - 8), value);
                    }
                    else
                    {
                        setReg64(ctx, 4, value);
                        jal(rdram, ctx, runtime, 0x1F7E60u); // to float
                        ap += 8;
                        g.stf(g.ld32(ap - 8), ctx->f[0]);
                    }
                    ++nassigned;
                }
            }
            nread += q - buf;
            break;
        }
        }
    }
}
