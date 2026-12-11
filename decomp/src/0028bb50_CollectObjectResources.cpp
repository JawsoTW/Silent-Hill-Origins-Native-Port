// 0x28BB50 CollectObjectResources(object, unused, list): list is {array, count}. When 0x289410 says the object holds
// others, runs itself on each of them (0x28B6D8(object, 0x28BB50, list)). Else, when 0x289420 says it has one, its
// resource (+0xB0) is added to the list unless already there (searched over count entries, count taken unsigned);
// an added one gets a reference (0x28D288). Returns the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28BB50, CollectObjectResources, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0), list = arg(ctx, 2);
    if (call(rdram, ctx, runtime, 0x289410u, {object}) != 0)
    {
        call(rdram, ctx, runtime, 0x28B6D8u, {object, 0x28BB50u, list});
        return ret(ctx, object);
    }
    if (call(rdram, ctx, runtime, 0x289420u, {object}) == 0)
        return ret(ctx, object);
    const uint32_t resource = g.ld32(object + 0xB0u);
    const uint32_t count = g.ld32(list + 4u), array = g.ld32(list);
    if (count != 0)
    {
        uint32_t i = 0;
        do // the game checks the first entry before the count, so a "negative" count still looks at it
            if (g.ld32(array + i * 4u) == resource)
                return ret(ctx, object);
        while (++i < count);
    }
    call(rdram, ctx, runtime, 0x28D288u, {resource});
    const uint32_t n = g.ld32(list + 4u);
    g.st32(g.ld32(list) + n * 4u, resource);
    g.st32(list + 4u, n + 1u);
    return ret(ctx, object);
}
