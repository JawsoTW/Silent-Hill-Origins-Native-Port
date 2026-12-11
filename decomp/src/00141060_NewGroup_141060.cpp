// 0x141060 NewGroup_141060(obj): collects up to 10 of obj's children with bit 0x20 (func_255168 (0x255168)(obj,
// AddIfFlag20_141010, &list)); when there are any, returns a new group (func_140848 (0x140848)(func_2023C0
// (0x2023C0)(0x54,
// 2), &list)) whose +0x40 is obj; else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x141060, NewGroup_141060, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t list = frame.at(0); // +0 count, +4.. up to 10 children
    g.st32(list, 0);
    call(rdram, ctx, runtime, 0x255168u, {obj, 0x141010u, list});
    if (static_cast<int32_t>(g.ld32(list)) <= 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t mem = call(rdram, ctx, runtime, 0x2023C0u, {0x54, 2});
    const uint32_t group = call(rdram, ctx, runtime, 0x140848u, {mem, list});
    g.st32(group + 0x40, obj);
    retVoid(ctx);
}
