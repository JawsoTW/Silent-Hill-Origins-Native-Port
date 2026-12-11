// 0x1F2280 AddUnique_1F2558(obj, a, b): 0 if a == b (whole registers); else id = 0x1F2558(obj+0x4C, a, b); the
// largest obj+4 seen is kept at 0x33E960; id is written at list[count] (list = obj+0xC, count = obj+4), then
// searched from list[0]: when it was not already there (found at index count), count += 1. Returns id.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F2280, AddUnique_1F2558, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    if (reg64(ctx, 5) == reg64(ctx, 6))
        return ret(ctx, 0);
    setReg(ctx, 4, g.ld32(o + 0x4Cu));
    call(rdram, ctx, runtime, 0x1F2558u);
    const uint64_t id = reg64(ctx, 2);
    const uint32_t c = g.ld32(o + 4u);
    if (static_cast<int32_t>(g.ld32(0x33E960u)) < static_cast<int32_t>(c))
        g.st32(0x33E960u, c);
    const uint32_t list = o + 0xCu;
    g.st32(list + (g.ld32(o + 4u) << 2), static_cast<uint32_t>(id));
    uint32_t k = 0;
    if (sext(g.ld32(list)) != id)
    {
        uint32_t p = list;
        do
        {
            p += 4u;
            ++k;
        } while (sext(g.ld32(p)) != id);
    }
    if (k == g.ld32(o + 4u))
        g.st32(o + 4u, k + 1u);
    setReg64(ctx, 2, id);
    retVoid(ctx);
}
