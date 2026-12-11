// 0x305D38 CollectRefs305D38 (obj): copies the entries of kind 1 or 2 from src = obj->+8 (src->+0x1C->+8: {count +0, array +0xC of 0x24
// bytes}) as {+0, kind +4, +0x1C} triples into obj->+0x1C (the source pointers re-read each time), obj->+0x18 = how many;
// returns 0x306400(obj->+0x1C, that count, 12, 0, 0, -1) (a sort)
#include "decomp_d.h"

PS2X_DECOMP(0x305D38, CollectRefs305D38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = g.ld32(obj + 8);
    uint32_t n = 0;
    if (g.ld32(g.ld32(g.ld32(src + 0x1C) + 8)) != 0)
    {
        uint32_t i = 0, off = 0, out = 0;
        do
        {
            const uint32_t e = g.ld32(g.ld32(g.ld32(src + 0x1C) + 8) + 0xC) + off;
            if (g.ld32(e + 4) - 1u < 2u)
            {
                const uint32_t d = g.ld32(obj + 0x1C) + out;
                ++n;
                g.st32(d, g.ld32(e));
                out += 0xC;
                g.st32(d + 4, g.ld32(e + 4));
                g.st32(d + 8, g.ld32(e + 0x1C));
            }
            ++i;
            off += 0x24;
        } while (i < g.ld32(g.ld32(g.ld32(src + 0x1C) + 8)));
    }
    const uint32_t list = g.ld32(obj + 0x1C);
    g.st32(obj + 0x18, n);
    jal(rdram, ctx, runtime, 0x306400u, {list, n, 0xCu, 0u, 0u, 0xFFFFFFFFu});
    retVoid(ctx);
}
