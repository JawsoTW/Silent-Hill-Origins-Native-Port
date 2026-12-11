// 0x2EE028 FindFreeRun2EE028 (pool, size, out): looks in the pool's in-use bitmap (+0 the bytes, +4 how many) for a run of free units big enough
// for size (rounded up to the unit +0x14, then counted in units). A whole free byte adds 8, a full byte restarts the run,
// mixed bytes go bit by bit; the first byte is always looked at, even for a size of 0. Found: 0x2EE1F0(pool, start, units,
// 1) marks it and *out = start | (units << pool +8), returning 1; else *out = 0 and 0
#include "decomp_d.h"

PS2X_DECOMP(0x2EE028, FindFreeRun2EE028, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), out = arg(ctx, 2);
    const uint32_t unit = g.ld32(pool + 0x14); // 0 traps (break 7) in the game
    const uint32_t need = ((arg(ctx, 1) - 1 + unit) & (0u - unit)) / unit;
    const uint32_t bytes = g.ld32(pool + 4);
    uint32_t start = 0, run = 0;
    if (bytes != 0)
    {
        const uint32_t bitmap = g.ld32(pool);
        uint32_t i = 0;
        do
        {
            const uint32_t bits = g.ld8(bitmap + i), base = i * 8;
            if (bits == 0)
            {
                if (run == 0)
                    start = base;
                run += 8;
            }
            else if (bits == 0xFF)
            {
                start = base;
                run = 0;
            }
            else
                for (uint32_t b = 0; b < 8; ++b)
                {
                    if ((bits >> b) & 1)
                    {
                        start = base + b;
                        run = 0;
                    }
                    else
                    {
                        if (run == 0)
                            start = base + b;
                        ++run;
                    }
                    if (run == need)
                        break;
                }
            ++i;
        } while (run < need && i < bytes);
    }
    if (run < need)
    {
        g.st32(out, 0);
        ret(ctx, 0);
        return;
    }
    run = need;
    jal(rdram, ctx, runtime, 0x2EE1F0u, {pool, start, run, 1});
    g.st32(out, start | (run << (g.ld8(pool + 8) & 31)));
    ret(ctx, 1);
}
