// 0x197430 ReadTagName(s): finds the next tag in the text at s->+4: from its '<' to the '>' (or the
// end), and moves s->+4 past it; returns 0 when there is no '<' or nothing after it, or when only spaces (bit 8 of
// the ctype table at 0x6B11D1) are inside; else the name with the spaces trimmed goes to s + 0xC (strncpy
// (0x312FA8), at most 0x9C3 bytes, length in s->+8, made lower case by strlwr (0x3172D8) unless s->+0x9E4 is set,
// ended with a 0) and the trimmed start is returned
#include "ps2x_decomp.h"

PS2X_DECOMP(0x197430, ReadTagName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    const uint32_t ctype = 0x6B11D1u;
    auto ch = [&](uint32_t at) { return static_cast<int8_t>(g.ld8(at)); };
    auto isSpace = [&](uint32_t at) { return (g.ld8(ctype + static_cast<uint32_t>(static_cast<int32_t>(ch(at)))) & 8) != 0; };
    auto below = [](uint32_t a, uint32_t b) { return static_cast<uint64_t>(sext(a)) < static_cast<uint64_t>(sext(b)); };
    uint32_t start = g.ld32(s + 4);
    while (ch(start) != 0 && ch(start) != '<')
        ++start;
    uint32_t stop = start;
    if (ch(stop) != 0 && ch(stop) != '>')
    {
        ++stop;
        while (ch(stop) != 0 && ch(stop) != '>')
            ++stop;
    }
    g.st32(s + 4, stop + (ch(stop) != 0 ? 1u : 0u));
    if (ch(start) == 0 || ch(stop) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st8(s + 0xC, 0);
    uint32_t p = start + 1;
    while (below(p, stop) && ch(p) != 0 && isSpace(p))
        ++p;
    uint32_t q = stop - 1;
    while (below(p, q) && ch(q) != 0 && isSpace(q))
        --q;
    if (below(q, p))
    {
        ret(ctx, 0);
        return;
    }
    const int32_t n = static_cast<int32_t>(q - p + 1);
    const uint32_t len = n < 0x9C4 ? static_cast<uint32_t>(n) : 0x9C3u;
    g.st32(s + 8, len);
    call(rdram, ctx, runtime, 0x312FA8u, {s + 0xC, p, len});
    if (g.ld32(s + 0x9E4) == 0)
        call(rdram, ctx, runtime, 0x3172D8u, {s + 0xC});
    g.st8(s + 0xC + g.ld32(s + 8), 0);
    ret(ctx, p);
}
