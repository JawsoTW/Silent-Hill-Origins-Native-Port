// 0x316FF0 _strtoul_r (reent, nptr, endptr, base) (newlib, 64-bit unsigned long; __udivdi3 0x1F6C28, __umoddi3 0x3299C8, __muldi3 0x1F9390,
// ctype table 0x6B11D1): skips spaces, takes a sign and a 0x prefix (base 0 or 16; base 0 is then 8 for a leading 0,
// else 10), adds up the digits; an overflow gives ULONG_MAX and errno (reent +0) = ERANGE; a minus sign negates; *endptr
// = the first unused character (nptr when there were no digits); returns the value
#include "decomp_d.h"

PS2X_DECOMP(0x316FF0, _strtoul_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t reent = arg(ctx, 0), nptr = arg(ctx, 1);
    const uint64_t endptr = reg64(ctx, 6);
    uint64_t base = reg64(ctx, 7);
    g.st32(frame.at(0), reent);
    g.st32(frame.at(4), nptr);
    g.st32(frame.at(8), 0);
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
    if (c == '-')
    {
        c = next(s);
        ++s;
        g.st32(frame.at(8), 1);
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
    const uint64_t cutoff = call(0x1F6C28u, ~0ull, base);
    const int64_t cutlim = static_cast<int32_t>(call(0x3299C8u, ~0ull, base));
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
        acc = ~0ull;
        g.st32(g.ld32(frame.at(0)), 0x22); // ERANGE
    }
    else if (g.ld32(frame.at(8)) != 0)
        acc = 0 - acc;
    if (endptr != 0)
        g.st32(static_cast<uint32_t>(endptr), any != 0 ? s - 1 : g.ld32(frame.at(4)));
    setReg64(ctx, 2, acc);
    retVoid(ctx);
}
