// 0x1975D0 IsWellFormedAttr(s): s = {+8 length, +0xC the text}: checks it reads like name, name=value,
// name="value" or a '/' at the start or end (character kinds from the table at 0x6B11D1: 8 space, 4 digit, 7 word
// characters; '_' counts as a word character), with a small state machine; returns 1 if it ends in a finished state,
// 0 for anything out of place (and for an empty text)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1975D0, IsWellFormedAttr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    const int32_t len = static_cast<int32_t>(g.ld32(s + 8));
    if (len == 0)
    {
        ret(ctx, 0);
        return;
    }
    // states: 0 start, 1 after a name and space, 2 in a name, 3 in a name (after the start), 4 space after a name,
    // 5 after '=', 6 in quotes, 7 after the closing quote
    uint32_t state = 0;
    bool slash = false;
    for (int32_t i = 0; i < len; ++i)
    {
        const int8_t c = static_cast<int8_t>(g.ld8(s + 0xC + i));
        const uint8_t kind = g.ld8(0x6B11D1u + static_cast<uint32_t>(static_cast<int32_t>(c)));
        if (kind & 8)
        {
            if (state == 0)
            {
                ret(ctx, 0);
                return;
            }
            if (state == 7 || state == 2)
                state = 1;
            else if (state == 3)
                state = 4;
            continue;
        }
        if (c == '"')
        {
            if ((state != 5 && state != 6) || slash)
            {
                ret(ctx, 0);
                return;
            }
            state = state == 5 ? 6 : 7;
            continue;
        }
        if (c == '/')
        {
            if (state == 6)
                continue;
            if ((i != 0 && i != static_cast<int32_t>(g.ld32(s + 8)) - 1) || slash)
            {
                ret(ctx, 0);
                return;
            }
            slash = true;
            continue;
        }
        if (c == '=')
        {
            if ((state != 6 && state != 4 && state != 3) || slash)
            {
                ret(ctx, 0);
                return;
            }
            state = 5;
            continue;
        }
        if (state == 6)
            continue;
        if (((kind & 7) == 0 && c != '_') || state == 7 || (slash && state == 1))
        {
            ret(ctx, 0);
            return;
        }
        if (state >= 2)
            continue;
        if (kind & 4)
        {
            ret(ctx, 0);
            return;
        }
        state = state == 0 ? 2 : 3;
    }
    ret(ctx, state == 2 || state == 7 || state == 1 ? 1u : 0u);
}
