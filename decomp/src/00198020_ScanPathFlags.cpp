// 0x198020 ScanPathFlags(s): s = {+8 length, +0xC the text}: s->+0x9D8 = 1 unless the text starts with
// '/', s->+0x9DC = 1 if it starts or ends with '/', and s->+0x9D4 goes up by one for each '=' in it; returns the end
// of the text (s + 0xC + length), or the length when it is 0 or less
#include "ps2x_decomp.h"

PS2X_DECOMP(0x198020, ScanPathFlags, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    const bool startsSlash = static_cast<int8_t>(g.ld8(s + 0xC)) == '/';
    const bool endsSlash = static_cast<int8_t>(g.ld8(g.ld32(s + 8) + s + 0xB)) == '/';
    g.st32(s + 0x9D8, startsSlash ? 0u : 1u);
    const int32_t len = static_cast<int32_t>(g.ld32(s + 8));
    g.st32(s + 0x9DC, startsSlash || endsSlash ? 1u : 0u);
    if (len <= 0)
    {
        ret(ctx, static_cast<uint32_t>(len));
        return;
    }
    int32_t i = 0;
    while (i < len)
    {
        const bool eq = static_cast<int8_t>(g.ld8(s + 0xC + i)) == '=';
        ++i;
        if (eq)
            g.st32(s + 0x9D4, g.ld32(s + 0x9D4) + 1);
    }
    ret(ctx, s + 0xC + static_cast<uint32_t>(i));
}
