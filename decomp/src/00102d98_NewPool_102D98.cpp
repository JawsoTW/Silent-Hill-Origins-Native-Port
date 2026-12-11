// 0x102D98 NewPool_102D98(): a new 0x18-byte pool (func_2023C0 (0x2023C0)(0x18, 2)) {head 0, count 0, 0, 0,
// capacity 0x20, 0x20} with 0x20 new 12-byte nodes (func_2023C0(12, 2)) pushed on the front of its doubly linked list
// (prev at +8, next at +4); *0x338280 = the pool
#include "ps2x_decomp.h"

PS2X_DECOMP(0x102D98, NewPool_102D98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = call(rdram, ctx, runtime, 0x2023C0u, {0x18, 2});
    g.st32(pool, 0);
    g.st32(pool + 0x14, 0x20);
    g.st32(pool + 4, 0);
    g.st32(pool + 8, 0);
    g.st32(pool + 0xC, 0);
    g.st32(pool + 0x10, 0x20);
    uint32_t count = 0;
    for (uint32_t i = 0;;)
    {
        const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {12, 2});
        const uint32_t head = g.ld32(pool);
        g.st32(node + 4, 0);
        g.st32(node + 8, 0);
        if (head != 0)
            g.st32(head + 8, node);
        count = g.ld32(pool + 4) + 1;
        ++i;
        const uint32_t first = g.ld32(pool), cap = g.ld32(pool + 0x10);
        g.st32(node + 4, first);
        g.st32(pool, node);
        g.st32(pool + 4, count);
        g.st32(node + 8, 0);
        if (i >= cap)
            break;
    }
    g.st32(0x338280u, pool);
    ret(ctx, count);
}
