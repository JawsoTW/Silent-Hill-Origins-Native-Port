// 0x103750 RemoveAllIds_103750(obj): takes each of obj's +0x25C ids (+0x21C on) out of the list *0x338668
// (Remove_164248), then removes the first one (RemoveId21C_103880) until none are left. Returns 0 (the count left).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x103750, RemoveAllIds_103750, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    if (g.ld32(obj + 0x25C) != 0)
    {
        uint32_t i = 0;
        do
        {
            const uint32_t id = g.ld32(obj + 0x21C + 4 * i);
            ++i;
            call(rdram, ctx, runtime, 0x164248u, {g.ld32(0x338668u), id});
        } while (i < g.ld32(obj + 0x25C));
    }
    while (g.ld32(obj + 0x25C) != 0)
        call(rdram, ctx, runtime, 0x103880u, {obj, g.ld32(obj + 0x21C)});
    ret(ctx, 0);
}
