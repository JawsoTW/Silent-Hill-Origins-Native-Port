// 0x2012A0 PurgeUnusedKeyObjects(): frees the unused objects (use count +0x20 == 0) of the key-object list at
// *0x5C0168 (next at +0, name at +0x14, vtable at +0x3C whose +0x8 short adjusts this and +0xC is the deleting
// destructor, called with 3). The hook *0x7310B0(name, 0x6A38E0) compares each name with a special one (0 = same).
// First the objects with other names go, over and over until a whole pass frees nothing (freeing one can free
// another's use); then the special-name objects go in one pass. The walk takes the next link before freeing.
// Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2012A0, PurgeUnusedKeyObjects, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    constexpr uint32_t kList = 0x5C0168u, kCompareHook = 0x7310B0u, kSpecialName = 0x6A38E0u;
    auto destroy = [&](uint32_t object) {
        const uint32_t vt = g.ld32(object + 0x3Cu);
        call(rdram, ctx, runtime, g.ld32(vt + 0xCu),
             {object + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 8u))), 3u});
    };
    bool freed;
    do
    {
        freed = false;
        for (uint32_t object = g.ld32(kList); object != 0;)
        {
            const uint32_t next = g.ld32(object);
            const bool special =
                call(rdram, ctx, runtime, g.ld32(kCompareHook), {g.ld32(object + 0x14u), kSpecialName}) == 0;
            if (!special && g.ld32(object + 0x20u) == 0)
            {
                destroy(object);
                freed = true;
            }
            object = next;
        }
    } while (freed);
    for (uint32_t object = g.ld32(kList); object != 0;)
    {
        const uint32_t next = g.ld32(object);
        const bool special =
            call(rdram, ctx, runtime, g.ld32(kCompareHook), {g.ld32(object + 0x14u), kSpecialName}) == 0;
        if (special && g.ld32(object + 0x20u) == 0)
            destroy(object);
        object = next;
    }
    ret(ctx, 0);
}
