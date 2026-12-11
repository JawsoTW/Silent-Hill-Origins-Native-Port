// 0x317510 strtok_r (s, delim, &last): newlib's __strtok_r: s = *last when null (null there too: 0); skips leading delimiter
// characters (signed char compares), none left: *last = 0 and 0; else the token runs to the next delimiter, which
// becomes a 0 (*last = the character after it), or to the end of the string (*last = 0). Returns the token
#include "decomp_d.h"

PS2X_DECOMP(0x317510, strtok_r, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t delim = arg(ctx, 1), last = arg(ctx, 2);
    auto ch = [&](uint32_t p) { return static_cast<int8_t>(g.ld8(p)); };
    uint32_t s = arg(ctx, 0);
    if (reg64(ctx, 4) == 0)
    {
        s = g.ld32(last);
        if (s == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    int8_t c;
    bool isDelim;
    do // skip the delimiters in front
    {
        c = ch(s++);
        isDelim = false;
        for (uint32_t d = delim; ch(d) != 0; ++d)
            if (ch(d) == c)
            {
                isDelim = true;
                break;
            }
    } while (isDelim);
    if (c == 0)
    {
        g.st32(last, 0);
        ret(ctx, 0);
        return;
    }
    const uint32_t token = s - 1;
    for (;;)
    {
        c = ch(s++);
        for (uint32_t d = delim;; ++d)
        {
            const int8_t sc = ch(d);
            if (sc == c)
            {
                if (c == 0)
                    s = 0;
                else
                    g.st8(s - 1, 0);
                g.st32(last, s);
                ret(ctx, token);
                return;
            }
            if (sc == 0)
                break;
        }
    }
}
