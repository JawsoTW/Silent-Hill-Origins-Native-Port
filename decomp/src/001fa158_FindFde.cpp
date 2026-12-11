// 0x1FA158 FindFde(pc): gcc 2.9x frame.c find_fde: walks the registered objects from 0x701A50 {+0 pc_begin, +4
// pc_end, +0xC fde_array, +0x10 count, +0x14 next} (an object not set up yet, pc_begin 0, goes through 0x1FA018
// frame_init first) to the one whose range holds pc, then binary-searches its sorted FDEs (+8 pc_begin, +0xC
// pc_range) for the one covering pc. Returns that FDE or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FA158, FindFde, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pc = arg(ctx, 0);
    uint32_t object = g.ld32(0x701A50u);
    for (; object != 0; object = g.ld32(object + 0x14u))
    {
        if (g.ld32(object) == 0)
            call(rdram, ctx, runtime, 0x1FA018u, {object});
        if (pc < g.ld32(object))
            continue;
        if (pc < g.ld32(object + 0x4u))
            break;
    }
    if (object == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t lo = 0, hi = g.ld32(object + 0x10u);
    while (lo < hi)
    {
        const uint32_t mid = (lo + hi) >> 1;
        const uint32_t fde = g.ld32(g.ld32(object + 0xCu) + 4u * mid);
        const uint32_t begin = g.ld32(fde + 0x8u);
        if (pc < begin)
            hi = mid;
        else if (pc < begin + g.ld32(fde + 0xCu))
        {
            ret(ctx, fde);
            return;
        }
        else
            lo = mid + 1u;
    }
    ret(ctx, 0);
}
