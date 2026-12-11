// 0x2F1D70 MatchWildcard (name, pattern): whether name matches pattern with '?' (any one character, or the end) and '*' (any run): the literal
// part up to the first wildcard must match (strncmp 0x312DE0; with no wildcard the whole strings, strcmp 0x31287C); a '*'
// (with the wildcards after it) tries every place the next pattern character occurs in name (0x2F1C40 finds a character's
// index, -1 when absent) and matches the rest recursively
#include "decomp_d.h"

PS2X_DECOMP(0x2F1D70, MatchWildcard, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    uint32_t name = arg(ctx, 0), pat = arg(ctx, 1);
    for (;;)
    {
        jal(rdram, ctx, runtime, 0x2F1C40u, {pat, '?'});
        const uint64_t q = reg64(ctx, 2);
        jal(rdram, ctx, runtime, 0x2F1C40u, {pat, '*'});
        const uint64_t star = reg64(ctx, 2);
        // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(q) < 0 && static_cast<int32_t>(star) < 0)
        {
            jal(rdram, ctx, runtime, 0x31287Cu, {pat, name});
            ret(ctx, reg64(ctx, 2) == 0 ? 1u : 0u);
            return;
        }
        uint64_t n;
        if (static_cast<int32_t>(q) < 0)
            n = star;
        else if (static_cast<int32_t>(star) < 0)
            n = q;
        else
            n = static_cast<int64_t>(q) < static_cast<int64_t>(star) ? q : star;
        setReg64(ctx, 6, n);
        jal(rdram, ctx, runtime, 0x312DE0u, {pat, name});
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, 0);
            return;
        }
        pat += static_cast<uint32_t>(n);
        name += static_cast<uint32_t>(n);
        while (static_cast<int8_t>(g.ld8(pat)) == '?')
        {
            if (g.ld8(name) == 0)
            {
                ret(ctx, 1);
                return;
            }
            ++pat;
            ++name;
        }
        if (static_cast<int8_t>(g.ld8(pat)) != '*')
            continue;
        do
            ++pat;
        while (static_cast<int8_t>(g.ld8(pat)) == '*' || static_cast<int8_t>(g.ld8(pat)) == '?');
        int32_t c = static_cast<int8_t>(g.ld8(pat));
        if (c == 0)
        {
            ret(ctx, 1);
            return;
        }
        for (;;)
        {
            jal(rdram, ctx, runtime, 0x2F1C40u, {name, static_cast<uint32_t>(c)});
            const uint64_t at = reg64(ctx, 2);
            name += static_cast<uint32_t>(at);
            // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
            if (static_cast<int32_t>(at) < 0)
            {
                ret(ctx, 0);
                return;
            }
            jal(rdram, ctx, runtime, 0x2F1D70u, {name, pat});
            if (reg64(ctx, 2) == 1)
            {
                ret(ctx, 1);
                return;
            }
            c = static_cast<int8_t>(g.ld8(pat));
            ++name;
        }
    }
}
