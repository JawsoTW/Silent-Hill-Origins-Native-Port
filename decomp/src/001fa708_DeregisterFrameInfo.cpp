// 0x1FA708 DeregisterFrameInfo(begin): __deregister_frame_info: finds the object registered for begin in the list
// at 0x701A50 (object {+0 pc_begin, +8 fde_begin, +0xC sorted table, +0x14 next}), unlinks it and frees its table
// (free, 0x315218) when pc_begin is set; returns the object. Not found: abort (0x314EA8, tail).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FA708, DeregisterFrameInfo, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint64_t begin = reg64(ctx, 4);
    uint32_t link = 0x701A50u;
    setReg(ctx, 2, 0x700000u);
    if (g.ld32(link) != 0)
    {
        for (;;)
        {
            const uint32_t object = g.ld32(link);
            const uint32_t next = g.ld32(object + 0x14u);
            setReg(ctx, 2, next);
            if (sext(g.ld32(object + 8u)) == begin)
            {
                const uint32_t pcBegin = g.ld32(object);
                g.st32(link, next);
                if (pcBegin != 0)
                    call(rdram, ctx, runtime, 0x315218u, {g.ld32(object + 0xCu)});
                ret(ctx, object);
                return;
            }
            link = object + 0x14u;
            if (next == 0)
                break;
        }
    }
    setReg(ctx, 5, link);
    call(rdram, ctx, runtime, 0x314EA8u);
    retVoid(ctx);
}
