// 0x20CC58 StartPassMain(cinfo, mode): libjpeg's start_pass_main for the buffered main controller (+0x1B0: {+4
// process_data, +8 whole image, +0xC buffer, +0x10 rows, +0x14 / +0x18 counters}). Mode 0 (pass through): with
// +0x54 set it uses its own row buffer (process_data 0x20CD90, the buffer fetched once through the memory manager
// +4's +0x1C callback(cinfo, whole, 0, rows, 1)), else the next stage's (+0x1C4's +4). Mode 2: needs the whole
// image (else error 4), process_data 0x20CF48 (FeedRows). Mode 3: the same check, 0x20CE38 (PullRows). Mode 1 and
// any other: error 4 (bad buffer mode). Then both counters are cleared. Returns what the game leaves in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20CC58, StartPassMain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), mode = arg(ctx, 1);
    const Frame frame(ctx, 0x20);
    const uint32_t main = g.ld32(cinfo + 0x1B0u);
    const auto badMode = [&] {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 4u);
        const uint32_t e = g.ld32(cinfo);
        const uint32_t fn = g.ld32(e);
        setReg(ctx, 3, fn);
        setReg(ctx, 5, err);
        return call(rdram, ctx, runtime, fn, {cinfo, err, cinfo}); // a2 keeps cinfo (the game's copy of it)
    };

    setReg(ctx, 6, cinfo);
    uint32_t result;
    if (mode == 2u)
    {
        if (g.ld32(main + 8u) == 0)
            badMode();
        result = 0x20CF48u;
        g.st32(main + 4u, result);
    }
    else if (mode == 0u)
    {
        if (g.ld32(cinfo + 0x54u) == 0)
        {
            result = g.ld32(cinfo + 0x1C4u);
            g.st32(main + 4u, g.ld32(result + 4u));
        }
        else
        {
            result = 0x20CD90u;
            g.st32(main + 4u, result);
            if (g.ld32(main + 0xCu) == 0)
            {
                const uint32_t mem = g.ld32(cinfo + 4u);
                const uint32_t fn = g.ld32(mem + 0x1Cu);
                setReg(ctx, 3, mem);
                setReg(ctx, 8, 1);
                result = call(rdram, ctx, runtime, fn, {cinfo, g.ld32(main + 8u), 0u, g.ld32(main + 0x10u)});
                g.st32(main + 0xCu, result);
            }
        }
    }
    else if (mode == 3u)
    {
        if (g.ld32(main + 8u) == 0)
            badMode();
        result = 0x20CE38u;
        g.st32(main + 4u, result);
    }
    else
        result = badMode();
    g.st32(main + 0x14u, 0);
    g.st32(main + 0x18u, 0);
    ret(ctx, result);
}
