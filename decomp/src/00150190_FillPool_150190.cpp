// 0x150190 FillPool_150190(obj): the pool at obj + 8 {head, count, ?, ?, capacity +0x10, +0x14}: both sizes = 15,
// then capacity times a 0x190-byte object is allocated (func_2023C0 (0x2023C0)(0x190, 2)), set up
// (InitObject14D4A8 (0x14D4A8)) and pushed in front of the doubly linked list (next +0x180, prev +0x184); count goes
// up each time. Returns the last count.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x150190, FillPool_150190, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0) + 8;
    g.st32(pool + 0x14, 15);
    g.st32(pool + 0x10, 15);
    uint32_t count = 0;
    uint64_t made = 0;
    do
    {
        call(rdram, ctx, runtime, 0x2023C0u, {0x190, 2});
        ++made;
        const uint64_t itemWhole = reg64(ctx, 2);
        const uint32_t item = static_cast<uint32_t>(itemWhole);
        setReg64(ctx, 4, itemWhole);
        call(rdram, ctx, runtime, 0x14D4A8u);
        g.st32(item + 0x180, 0);
        g.st32(item + 0x184, 0);
        if (const uint32_t head = g.ld32(pool); head != 0)
            g.st32(head + 0x184, item);
        const uint32_t head = g.ld32(pool);
        g.st32(item + 0x184, 0);
        g.st32(item + 0x180, head);
        g.st32(pool, item);
        count = g.ld32(pool + 4) + 1;
        g.st32(pool + 4, count);
    } while (made < sext(g.ld32(pool + 0x10)));
    ret(ctx, count);
}
