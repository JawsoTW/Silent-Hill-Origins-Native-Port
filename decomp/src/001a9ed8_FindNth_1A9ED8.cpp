// 0x1A9ED8 FindNth_1A9ED8(list, n): walks the nodes from list +0xC (next at +4) looking for the n-th. The game's
// loop is odd and copied as it is: the counter starts at (head == 0) and only goes up once the walk has reached
// the end (a null node, whose "next" is then read from address 4). Returns the node it stops on, or 0 once the
// counter passes n.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9ED8, FindNth_1A9ED8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = arg(ctx, 1);
    uint32_t node = g.ld32(arg(ctx, 0) + 0xCu);
    uint32_t count = node == 0u ? 1u : 0u;
    for (;;)
    {
        if (count == n)
        {
            setReg(ctx, 4, node);
            setReg(ctx, 3, count);
            return ret(ctx, node);
        }
        node = g.ld32(node + 4u);
        if (node != 0u)
            continue;
        const bool past = n < count;
        ++count;
        if (past)
        {
            setReg(ctx, 4, node);
            setReg(ctx, 3, count);
            return ret(ctx, 0u);
        }
    }
}
