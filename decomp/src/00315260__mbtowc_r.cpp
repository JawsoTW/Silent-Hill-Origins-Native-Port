// 0x315260 _mbtowc_r (r, pwc, s, n, state): newlib's multibyte to wide char for the charset named at r->+0x34 ("SJIS" 0x6B1760,
// "EUCJP" 0x6B1768, "JIS" 0x6B1770, compared with 0x31287C; 0x312AE0 = its length, under 2 = single bytes): stores the character in *pwc
// (16 bits; a stack word when pwc is 0) and returns its length (2 for SJIS / EUC pairs), 0 for the end or no text, -1 for a bad or cut
// sequence; JIS runs the escape state machine (states in *state, tables 0x686CD0 / 0x686E80, actions by the game's table 0x6B1780)
#include "decomp_d.h"

PS2X_DECOMP(0x315260, _mbtowc_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = reg(ctx, 29), r = arg(ctx, 0), pwc = arg(ctx, 1), s = arg(ctx, 2), state = reg(ctx, 8);
    const uint64_t n = reg64(ctx, 7);
    const uint32_t out = pwc != 0 ? pwc : sp; // a dummy when the caller wants no character
    const uint32_t kStateTable = 0x686CD0u, kActionTable = 0x686E80u;
    const auto done = [&](uint32_t v) { ret(ctx, v); };
    const auto pair = [&](uint32_t p) { g.st16(out, (g.ld8(p) << 8) + g.ld8(p + 1)); };
    // one plain byte
    const auto single = [&] {
        if (s == 0)
            return done(0);
        g.st16(out, g.ld8(s));
        done(g.ld8(s) != 0 ? 1 : 0);
    };

    if (s != 0 && n == 0)
        return done(0xFFFFFFFFu);
    if (g.ld32(r + 0x34) == 0)
        return single();
    jal(rdram, ctx, runtime, 0x312AE0u, {g.ld32(r + 0x34)});
    if (reg64(ctx, 2) < 2)
        return single();

    // Shift-JIS: lead bytes 0x81 .. 0x9F and 0xE0 .. 0xEF, trail bytes 0x40 .. 0x7E and 0x80 .. 0xFC
    jal(rdram, ctx, runtime, 0x31287Cu, {g.ld32(r + 0x34), 0x6B1760u});
    if (reg64(ctx, 2) == 0)
    {
        if (s == 0)
            return done(0);
        const uint32_t c = g.ld8(s);
        if (!(c - 0x81 < 0x1F || c - 0xE0 < 0x10))
            return single();
        if (n < 2)
            return done(0xFFFFFFFFu);
        const uint32_t c2 = g.ld8(s + 1);
        if (!(c2 - 0x40 < 0x3F || c2 - 0x80 < 0x7D))
            return done(0xFFFFFFFFu);
        pair(s);
        return done(2);
    }

    // EUC-JP: both bytes 0xA1 .. 0xFE
    jal(rdram, ctx, runtime, 0x31287Cu, {g.ld32(r + 0x34), 0x6B1768u});
    if (reg64(ctx, 2) == 0)
    {
        if (s == 0)
            return done(0);
        const uint32_t c = g.ld8(s);
        if (c - 0xA1 >= 0x5E)
            return single();
        if (n < 2 || static_cast<uint32_t>(g.ld8(s + 1)) - 0xA1 >= 0x5E)
            return done(0xFFFFFFFFu);
        pair(s);
        return done(2);
    }

    // JIS: the escape sequence state machine
    jal(rdram, ctx, runtime, 0x31287Cu, {g.ld32(r + 0x34), 0x6B1770u});
    if (reg64(ctx, 2) != 0)
        return single();
    if (s == 0)
    {
        g.st32(state, 0);
        return done(1);
    }
    uint32_t current = g.ld32(state) == 0 ? 0 : 3; // ASCII or JIS
    if (n == 0)
        return done(0xFFFFFFFFu);
    uint32_t ptr = s;
    for (uint64_t i = 0; i < n; i++)
    {
        const uint32_t c = g.ld8(s + static_cast<uint32_t>(i));
        uint32_t kind;
        switch (c)
        {
        case 0x1B: kind = 0; break; // ESC
        case '$': kind = 1; break;
        case '(': kind = 2; break;
        case '@': kind = 3; break;
        case 'B': kind = 4; break;
        case 'J': kind = 5; break;
        case 0: kind = 6; break;
        default: kind = c - 0x21 <= 0x5D ? 7 : 8; break; // a JIS character byte or anything else
        }
        const uint32_t at = current * 0x24 + kind * 4;
        const uint32_t action = g.ld32(kActionTable + at);
        current = g.ld32(kStateTable + at);
        switch (action)
        {
        case 0: // COPY_A
            g.st32(state, 0);
            g.st16(out, g.ld8(ptr));
            return done(static_cast<uint32_t>(i) + 1);
        case 1: // COPY_J1
            g.st32(state, 0);
            pair(ptr);
            return done(static_cast<uint32_t>(i) + 1);
        case 2: // COPY_J2
            g.st32(state, 1);
            pair(ptr);
            return done(ptr - s + 2);
        case 3: // MAKE_A
        case 4: // (the game's table sends this one here too)
            ptr = s + static_cast<uint32_t>(i) + 1;
            break;
        case 5: // NOOP
            break;
        case 6: // EMPTY
            g.st32(state, 0);
            g.st16(out, 0);
            return done(static_cast<uint32_t>(i));
        default: // ERROR
            return done(0xFFFFFFFFu);
        }
    }
    done(0xFFFFFFFFu);
}
