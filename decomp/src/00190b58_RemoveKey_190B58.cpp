// 0x190B58 RemoveKey_190B58(obj, ref): forgets the key *ref: clears obj+0x74 / obj+0x70 when they hold it, takes the
// first node with that key out of the list at obj+0x3C (count +0, head +4, tail +8; node {key, next +4, prev +8}) and
// deletes it (OperatorDelete (0x2022E0)), then deletes the key's own block (if any), sets *ref = 0 and calls
// DoNothing_1913D0 (0x1913D0)(obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x190B58, RemoveKey_190B58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), ref = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    if (g.ld32(obj + 0x74) == g.ld32(ref))
        g.st32(obj + 0x74, 0);
    uint32_t left = g.ld32(ref); // v0 as the game leaves it
    if (g.ld32(obj + 0x70) == left)
        g.st32(obj + 0x70, 0);
    const uint32_t list = obj + 0x3C;
    uint32_t found = 0;
    if (uint32_t node = g.ld32(list + 4); node != 0)
    {
        const uint32_t key = g.ld32(ref);
        for (; node != 0; node = g.ld32(node + 4))
        {
            left = g.ld32(node);
            if (left == key)
            {
                found = node;
                break;
            }
        }
    }
    if (found != 0)
    {
        const uint32_t prev = g.ld32(found + 8), next = g.ld32(found + 4);
        if (prev == 0)
            g.st32(list + 4, next);
        else
            g.st32(prev + 4, next);
        if (const uint32_t after = g.ld32(found + 4); after == 0)
            g.st32(list + 8, g.ld32(found + 8));
        else
            g.st32(after + 8, g.ld32(found + 8));
        setReg(ctx, 2, g.ld32(found + 8));
        call(rdram, ctx, runtime, 0x2022E0u, {found, ref});
        left = g.ld32(list) - 1;
        g.st32(list, left);
    }
    setReg(ctx, 2, left);
    if (const uint32_t block = g.ld32(ref); block != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {block, ref});
    g.st32(ref, 0);
    call(rdram, ctx, runtime, 0x1913D0u, {obj});
    retVoid(ctx);
}
