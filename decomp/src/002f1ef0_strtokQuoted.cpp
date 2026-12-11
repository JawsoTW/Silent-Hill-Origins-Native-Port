// 0x2F1EF0 strtokQuoted (s, delims): the game's strtok: a new s is first copied to its own buffer 0x71B648 (strcpy), else it goes on
// from the saved position (0x71B640; 0: returns 0). Skips leading delimiters (strchr, 0x3126DC; a 0 char ends it:
// returns 0); a token starting with '"' runs to the next char from the set at 0x6B0150 and starts after the quote,
// else to the next delimiter. That char becomes 0, the position after it is saved (0 at the end of the string).
// Returns the token
#include "decomp_d.h"

PS2X_DECOMP(0x2F1EF0, strtokQuoted, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0), delims = arg(ctx, 1);
    auto sb = [&](uint32_t p) { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(p)))); };
    uint32_t p;
    if (s != 0)
    {
        jal(rdram, ctx, runtime, 0x3129C8u, {0x71B648u, s});
        p = 0x71B648u;
    }
    else
    {
        p = g.ld32(0x71B640u);
        if (p == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    if (g.ld8(p) == 0)
    {
        ret(ctx, 0);
        return;
    }
    for (;;)
    {
        const uint32_t c = sb(p);
        ++p;
        if (jal(rdram, ctx, runtime, 0x3126DCu, {delims, c}) == 0)
            break;
        if (g.ld8(p - 1) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    uint32_t tok;
    const bool quoted = sb(p - 1) == 0x22u;
    const uint32_t stops = quoted ? 0x6B0150u : delims;
    tok = quoted ? p : p - 1;
    for (;;)
    {
        const uint32_t c = sb(p);
        ++p;
        if (jal(rdram, ctx, runtime, 0x3126DCu, {stops, c}) != 0)
            break;
    }
    g.st32(0x71B640u, g.ld8(p - 1) == 0 ? 0u : p);
    g.st8(p - 1, 0);
    ret(ctx, tok);
}
