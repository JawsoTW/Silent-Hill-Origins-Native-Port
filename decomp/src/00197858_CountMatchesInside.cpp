// 0x197858 CountMatchesInside(s, pat): with the parser state saved (s->+4, +8, +0xDEC, the name s->+0x9D0
// and the open name on top of the stack at s + 0x9EC; nothing when the depth s->+0x9E8 is 0 or above 255): parses
// tags (ParseTagStep (0x1972E8)) until one fails or the depth drops below where it started, counting the ones at the
// right depth (the start, or one deeper when PathMatchesC (0x197A10) fails) that NameMatchesC (0x1979A8)(s, pat)
// accepts; then puts the state back (the text through strncpy (0x312FA8)(s + 0xC, name, s->+8), ScanPathFlags
// (0x198020)(s)); returns the count
#include "ps2x_decomp.h"

PS2X_DECOMP(0x197858, CountMatchesInside, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xB0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    const uint64_t sWhole = reg64(ctx, 4), patWhole = reg64(ctx, 5);
    const uint32_t depth = g.ld32(s + 0x9E8);
    const uint32_t top = depth - 1;
    if (top >= 0xFF)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t saved4 = g.ld32(s + 4);
    const uint32_t open = g.ld32(s + 0x9EC + top * 4);
    const uint32_t saved8 = g.ld32(s + 8);
    const uint32_t name = g.ld32(s + 0x9D0);
    const uint32_t savedErr = g.ld32(s + 0xDEC);
    g.st32(s + 4, open);
    uint32_t count = 0;
    while (true)
    {
        setReg64(ctx, 4, sWhole);
        call(rdram, ctx, runtime, 0x1972E8u);
        if (reg64(ctx, 2) != 0 || static_cast<int32_t>(g.ld32(s + 0x9E8)) < static_cast<int32_t>(depth))
            break;
        setReg64(ctx, 4, sWhole);
        setReg64(ctx, 5, patWhole);
        call(rdram, ctx, runtime, 0x1979A8u);
        if (reg64(ctx, 2) == 0)
            continue;
        setReg64(ctx, 4, sWhole);
        setReg64(ctx, 5, patWhole);
        call(rdram, ctx, runtime, 0x197A10u);
        const uint32_t want = reg64(ctx, 2) != 0 ? depth : depth + 1;
        if (g.ld32(s + 0x9E8) == want)
            ++count;
    }
    g.st32(s + 8, saved8);
    g.st32(s + 0x9E8, depth);
    g.st32(s + 0xDEC, savedErr);
    g.st32(s + 0x9EC + top * 4, open);
    const uint32_t len = g.ld32(s + 8);
    g.st32(s + 4, saved4);
    g.st32(s + 0x9D0, name);
    call(rdram, ctx, runtime, 0x312FA8u, {s + 0xC, name, len});
    setReg64(ctx, 4, sWhole);
    call(rdram, ctx, runtime, 0x198020u);
    ret(ctx, count);
}
