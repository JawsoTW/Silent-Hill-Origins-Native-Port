// 0x125910 LoadParts_125910(obj): for each of the m->+0x804->+0 parts (m = obj + 0x320, count re-read each
// turn): the slot m->+0x848[i] that is still -1 gets func_101BA0 (0x101BA0)(obj, m->+0x804->+8 + i * 0x98 + 0x30);
// then func_1259D8 (0x1259D8)(obj)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125910, LoadParts_125910, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t m = obj + 0x320;
    if (g.ld32(g.ld32(m + 0x804)) != 0)
    {
        for (uint32_t i = 0; i < g.ld32(g.ld32(m + 0x804)); ++i)
        {
            if (g.ld32(g.ld32(m + 0x848) + i * 4) != 0xFFFFFFFFu)
                continue;
            const uint32_t part = g.ld32(g.ld32(m + 0x804) + 8) + i * 0x98 + 0x30;
            const uint32_t r = call(rdram, ctx, runtime, 0x101BA0u, {obj, part});
            g.st32(g.ld32(m + 0x848) + i * 4, r);
        }
        setReg(ctx, 2, 0);
    }
    call(rdram, ctx, runtime, 0x1259D8u, {obj});
    retVoid(ctx);
}
