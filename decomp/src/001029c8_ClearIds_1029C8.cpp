// 0x1029C8 ClearIds_1029C8(obj): takes obj's +0x28C ids at +0x274 out of the list *0x338668 (Remove_164248) and
// zeroes that count and +0x290. Of its +0x25C ids at +0x21C, the ones active there (IsActiveFlag34_1657E8 or
// GetCurrentSlotByte6_165828) are removed from the list and, after the walk, from obj (RemoveId21C_103880, from a
// list
// on the stack); the rest are reset (ResetNode_165AF8) and then removed from obj too, until none are left.
// Returns 0 (the count left).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1029C8, ClearIds_1029C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const uint32_t taken = frame.at(0); // the ids removed in the walk
    auto list = [&] { return g.ld32(0x338668u); };
    if (g.ld32(obj + 0x28C) != 0)
    {
        uint32_t i = 0;
        do
        {
            const uint32_t id = g.ld32(obj + 0x274 + 4 * i);
            ++i;
            call(rdram, ctx, runtime, 0x164248u, {list(), id});
        } while (i < g.ld32(obj + 0x28C));
    }
    g.st32(obj + 0x28C, 0);
    g.st32(obj + 0x290, 0);
    uint32_t count = 0;
    for (uint32_t i = 0; i < g.ld32(obj + 0x25C); ++i)
    {
        const uint32_t at = obj + 0x21C + 4 * i;
        if (call(rdram, ctx, runtime, 0x1657E8u, {list(), g.ld32(at)}) != 0 ||
            call(rdram, ctx, runtime, 0x165828u, {list(), g.ld32(at)}) != 0)
        {
            ++count;
            call(rdram, ctx, runtime, 0x164248u, {list(), g.ld32(at)});
            g.st32(taken + 4 * (count - 1), g.ld32(at));
        }
    }
    for (uint32_t j = 0; j < count; ++j)
        call(rdram, ctx, runtime, 0x103880u, {obj, g.ld32(taken + 4 * j)});
    if (g.ld32(obj + 0x25C) != 0)
    {
        uint32_t i = 0;
        do
        {
            const uint32_t id = g.ld32(obj + 0x21C + 4 * i);
            ++i;
            call(rdram, ctx, runtime, 0x165AF8u, {list(), id});
        } while (i < g.ld32(obj + 0x25C));
    }
    while (g.ld32(obj + 0x25C) != 0)
        call(rdram, ctx, runtime, 0x103880u, {obj, g.ld32(obj + 0x21C)});
    ret(ctx, 0);
}
