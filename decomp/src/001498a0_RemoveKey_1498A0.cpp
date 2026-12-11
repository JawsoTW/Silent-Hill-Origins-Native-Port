// 0x1498A0 RemoveKey_1498A0(key): the list at *0x3384D0 (next at +0) is reversed in place, then walked: each
// node whose +8 is key is freed (func_2022E0 (0x2022E0)), with its buffer +0x10 first when both +0x10 and +0x14 are
// set; every other node is pushed back on the front of the list (so the list keeps its order)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1498A0, RemoveKey_1498A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 0);
    uint32_t reversed = 0;
    setReg(ctx, 2, g.ld32(0x3384D0u));
    while (g.ld32(0x3384D0u) != 0)
    {
        const uint32_t node = g.ld32(0x3384D0u);
        g.st32(0x3384D0u, g.ld32(node));
        g.st32(node, reversed);
        reversed = node;
        setReg(ctx, 2, node);
    }
    for (uint32_t node = reversed; node != 0;)
    {
        const uint32_t next = g.ld32(node);
        setReg(ctx, 2, g.ld32(node + 8));
        if (g.ld32(node + 8) == key)
        {
            const uint32_t buf = g.ld32(node + 0x10);
            if (buf != 0)
            {
                setReg(ctx, 2, g.ld32(node + 0x14));
                if (g.ld32(node + 0x14) != 0)
                    call(rdram, ctx, runtime, 0x2022E0u, {buf});
            }
            call(rdram, ctx, runtime, 0x2022E0u, {node});
        }
        else
        {
            setReg(ctx, 2, g.ld32(0x3384D0u));
            g.st32(node, g.ld32(0x3384D0u));
            g.st32(0x3384D0u, node);
        }
        node = next;
    }
    retVoid(ctx);
}
