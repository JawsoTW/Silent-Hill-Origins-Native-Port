// 0x190A68 UseUp_190A68(obj, ref, n): takes n from the count +0x58 of the item *ref. When it is used up (<= 0) the
// node for the item is taken out of the list at obj+0x2C (count +0, head +4, tail +8; node {item, next +4, prev +8})
// and deleted (OperatorDelete 0x2022E0), the item itself is deleted, *ref = 0 and DoNothing_1913D0 (0x1913D0)(obj) is
// called. DoNothing_1913D0 is called in both cases.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x190A68, UseUp_190A68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), ref = arg(ctx, 1), n = arg(ctx, 2);
    const Frame frame(ctx, 0x40);
    const uint32_t first = g.ld32(ref);
    g.st32(first + 0x58, g.ld32(first + 0x58) - n);
    const uint32_t item = g.ld32(ref);
    uint32_t left = g.ld32(item + 0x58); // v0 as the game leaves it
    if (static_cast<int32_t>(left) > 0)
    {
        setReg(ctx, 2, left);
        call(rdram, ctx, runtime, 0x1913D0u, {obj});
        return retVoid(ctx);
    }
    const uint32_t list = obj + 0x2C;
    uint32_t found = 0;
    for (uint32_t node = g.ld32(list + 4); node != 0; node = g.ld32(node + 4))
    {
        left = g.ld32(node);
        if (left == item)
        {
            found = node;
            break;
        }
    }
    if (found != 0)
    {
        const uint32_t prev = g.ld32(found + 8), next = g.ld32(found + 4);
        if (prev == 0)
            g.st32(list + 4, next);
        else
            g.st32(prev + 4, next);
        const uint32_t prevAgain = g.ld32(found + 8);
        if (const uint32_t after = g.ld32(found + 4); after == 0)
            g.st32(list + 8, prevAgain);
        else
            g.st32(after + 8, prevAgain);
        setReg(ctx, 2, prevAgain);
        call(rdram, ctx, runtime, 0x2022E0u, {found, ref, n});
        left = g.ld32(list) - 1;
        g.st32(list, left);
    }
    setReg(ctx, 2, left);
    if (const uint32_t block = g.ld32(ref); block != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {block, ref, n});
    g.st32(ref, 0);
    call(rdram, ctx, runtime, 0x1913D0u, {obj});
    retVoid(ctx);
}
