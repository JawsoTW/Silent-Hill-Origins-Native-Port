// 0x1980B0 NamesMatch(unused, a, b): each may start with a '/', which is skipped; returns 1 if
// strncmp (0x312DE0)(a, b, n) == 0 (all 64 bits) for n the length of the name at the start of a (word characters
// from the table at 0x6B11D1 (bits 7) and '_'), else 0; the name at b is walked the same way but not used
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1980B0, NamesMatch, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ct = 0x6B11D1u;
    auto kind = [&](int8_t c) { return g.ld8(ct + static_cast<uint32_t>(static_cast<int32_t>(c))); };
    auto isName = [&](int8_t c) { return (kind(c) & 7) != 0 || c == '_'; };
    uint32_t a = arg(ctx, 1), b = arg(ctx, 2);
    a += static_cast<int8_t>(g.ld8(a)) == '/' ? 1u : 0u;
    b += static_cast<int8_t>(g.ld8(b)) == '/' ? 1u : 0u;
    uint32_t end = a;
    if (isName(static_cast<int8_t>(g.ld8(a))))
    {
        do
            ++end;
        while (isName(static_cast<int8_t>(g.ld8(end))));
    }
    const uint32_t n = end - a;
    for (uint32_t q = b; isName(static_cast<int8_t>(g.ld8(q))); ++q)
    {
    }
    call(rdram, ctx, runtime, 0x312DE0u, {a, b, n});
    ret(ctx, reg64(ctx, 2) == 0 ? 1u : 0u);
}
