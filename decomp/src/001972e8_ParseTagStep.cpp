// 0x1972E8 ParseTagStep(s): one tag of a markup text: ResetCounters9D4 (0x198008)(s); s->+0x9D0 =
// 0x197430(s) (its name; none: error 1); with s->+0x9E0 set IsWellFormedAttr (0x1975D0)(s) must pass (error 2);
// ScanPathFlags (0x198020)(s); an opening tag (no '/' at the start) without a '/' at the end goes on the stack of
// names at s + 0x9EC (depth s->+0x9E8; error 3 past 256); a closing one must have one open (error 4) and, with
// s->+0x9E0 set, match its name (NamesMatch (0x1980B0), error 5), and takes it off; s->+0xDEC = the error (0 for
// none), which is returned
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1972E8, ParseTagStep, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    const uint64_t sWhole = reg64(ctx, 4);
    auto fail = [&](uint32_t code) {
        g.st32(s + 0xDEC, code);
        ret(ctx, code);
    };
    call(rdram, ctx, runtime, 0x198008u);
    setReg64(ctx, 4, sWhole);
    const uint32_t name = call(rdram, ctx, runtime, 0x197430u);
    const uint64_t nameWhole = reg64(ctx, 2);
    g.st32(s + 0x9D0, name);
    if (nameWhole == 0)
    {
        fail(1);
        return;
    }
    if (g.ld32(s + 0x9E0) != 0)
    {
        setReg64(ctx, 4, sWhole);
        call(rdram, ctx, runtime, 0x1975D0u);
        if (reg64(ctx, 2) == 0)
        {
            fail(2);
            return;
        }
    }
    setReg64(ctx, 4, sWhole);
    call(rdram, ctx, runtime, 0x198020u);
    const uint32_t endsSlash = g.ld32(s + 0x9DC);
    if (g.ld32(s + 0x9D8) != 0)
    {
        if (endsSlash != 0)
        {
            fail(0);
            return;
        }
        const uint32_t depth = g.ld32(s + 0x9E8);
        g.st32(s + 0x9EC + depth * 4, g.ld32(s + 0x9D0));
        g.st32(s + 0x9E8, depth + 1);
        fail(depth < 0x100 ? 0u : 3u);
        return;
    }
    if (endsSlash == 0)
    {
        fail(0);
        return;
    }
    const uint32_t depth = g.ld32(s + 0x9E8);
    if (depth == 0)
    {
        fail(4);
        return;
    }
    if (g.ld32(s + 0x9E0) != 0)
    {
        setReg64(ctx, 4, sWhole);
        setReg(ctx, 5, g.ld32(s + 0x9D0));
        setReg(ctx, 6, g.ld32(s + 0x9EC + (depth - 1) * 4));
        call(rdram, ctx, runtime, 0x1980B0u);
        if (reg64(ctx, 2) == 0)
        {
            fail(5);
            return;
        }
    }
    const uint32_t top = g.ld32(s + 0x9E8) - 1;
    g.st32(s + 0x9E8, top);
    g.st32(s + 0x9EC + top * 4, 0);
    fail(0);
}
