// 0x205F98 RegisterAndRefresh(obj): when obj is given and no item in the list of GetStatic_735570() (0x2056C8; nodes
// {+0 item, +4 next} at +4) has the key word obj+0xC (item+0x20 points at {.., +0xC key}), 0x24D9A8(obj, 0). Then
// 0x19F0D0() and 0x2054D8(), which take no arguments.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x205F98, RegisterAndRefresh, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0);
    if (obj != 0)
    {
        const uint32_t registry = call(rdram, ctx, runtime, 0x2056C8u);
        const uint32_t key = g.ld32(obj + 0xCu);
        uint32_t found = 0;
        for (uint32_t node = g.ld32(registry + 4u); node != 0; node = g.ld32(node + 4u))
        {
            const uint32_t item = g.ld32(node);
            const uint32_t info = g.ld32(item + 0x20u);
            setReg(ctx, 2, info);
            setReg(ctx, 3, g.ld32(info + 0xCu));
            if (g.ld32(info + 0xCu) == key)
            {
                found = item;
                break;
            }
        }
        setReg(ctx, 2, found);
        setReg(ctx, 6, key);
        if (found == 0)
            call(rdram, ctx, runtime, 0x24D9A8u, {obj, 0u});
        else
        {
            setReg(ctx, 4, obj); // a0 = obj and a1 = the item are still there for the next call
            setReg(ctx, 5, found);
        }
    }
    // 0x19F0D0 takes no arguments: a0 is whatever is left there (obj, or what 0x24D9A8 left)
    call(rdram, ctx, runtime, 0x19F0D0u, {});
    call(rdram, ctx, runtime, 0x2054D8u);
    retVoid(ctx);
}
