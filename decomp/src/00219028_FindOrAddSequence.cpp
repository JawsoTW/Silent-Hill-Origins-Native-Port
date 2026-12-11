// 0x219028 FindOrAddSequence(obj, list, outKind, outIndex): list = {kind +8, chain +0xC (next +0, id u16 +4)}.
// *outKind = kind's low byte. Kind 0: *outIndex = 0. Kind 1: *outIndex = the first id. Else the ids (up to 255) are
// looked up as a run in the id array of obj->+0x30 (array +0x14, count +0x2C; positions 0 .. count - n - 1 are
// tried): *outIndex = where it starts, or, if not there, the count before the ids are appended to the array.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x219028, FindOrAddSequence, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), list = arg(ctx, 1), outKind = arg(ctx, 2), outIndex = arg(ctx, 3);
    const uint32_t kind = g.ld32(list + 8);
    if (kind == 0)
    {
        g.st8(outKind, 0);
        g.st16(outIndex, 0);
        return retVoid(ctx); // v0 untouched
    }
    if (kind == 1)
    {
        g.st8(outKind, 1);
        const uint32_t first = g.ld32(list + 0xC);
        g.st16(outIndex, g.ld16(first + 4));
        return ret(ctx, first);
    }
    g.st8(outKind, g.ld8(list + 8));
    uint16_t ids[255];
    int32_t n = 0;
    for (uint32_t e = g.ld32(list + 0xC); e != 0 && n < 0xFF; e = g.ld32(e))
        ids[n++] = g.ld16(e + 4);
    const uint32_t table = g.ld32(obj + 0x30);
    const int32_t tries = static_cast<int32_t>(g.ld32(table + 0x2C)) - n;
    int32_t found = -1;
    for (int32_t i = 0; i < tries; ++i)
    {
        int32_t k = 0;
        if (n > 0)
        {
            const uint32_t arr = g.ld32(table + 0x14);
            if (g.ld16(arr + static_cast<uint32_t>(i) * 2) == ids[0])
                for (k = 1; k < n && g.ld16(g.ld32(table + 0x14) + static_cast<uint32_t>(i + k) * 2) == ids[k]; ++k)
                {
                }
        }
        if (k == n)
        {
            found = i;
            break;
        }
    }
    if (found != -1)
    {
        g.st16(outIndex, static_cast<uint16_t>(found));
        return ret(ctx, 0xFFFFFFFFu);
    }
    uint32_t v0 = g.ld16(table + 0x2C);
    g.st16(outIndex, static_cast<uint16_t>(v0));
    for (int32_t i = 0; i < n; ++i)
    {
        const uint32_t t = g.ld32(obj + 0x30);
        g.st16(g.ld32(t + 0x14) + g.ld32(t + 0x2C) * 2, ids[i]);
        const uint32_t t2 = g.ld32(obj + 0x30);
        v0 = g.ld32(t2 + 0x2C) + 1;
        g.st32(t2 + 0x2C, v0);
    }
    ret(ctx, v0);
}
