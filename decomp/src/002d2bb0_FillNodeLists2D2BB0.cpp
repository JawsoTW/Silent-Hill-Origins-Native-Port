// 0x2D2BB0 FillNodeLists2D2BB0 (obj): for each of obj's +0xC8 0x28-byte entries (+0xD4) without bit 0 of +0x18, takes the pool +4 of obj's
// +0x70 (its +0x84 cleared) and, while the pool's used count +0x90 is under its size +0x94, prepares the entry
// (0x2D2910(obj +0x70, entry +0, entry +0xC, the word at (pool +0x70 -> +0 -> +0) + 0xC018)) and asks 0x2C4B30(pool, +0x80,
// +0x84, the next free 0xE0-byte node at +0x8C, the nodes left) how many to take. Those nodes are pushed onto the list
// +4 of the pool's own entry i (pool +0xD4, links at node +0xDC) and +0x90 grows by the count. Returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2D2BB0, FillNodeLists2D2BB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t i = 0; i < g.ld32(obj + 0xC8); ++i)
    {
        if (g.ld32(g.ld32(obj + 0xD4) + i * 0x28 + 0x18) & 1)
            continue;
        const uint32_t owner = g.ld32(obj + 0x70);
        const uint32_t pool = g.ld32(owner + 4);
        g.st32(pool + 0x84, 0);
        if (!(g.ld32(pool + 0x90) < g.ld32(pool + 0x94)))
            continue;
        const uint32_t entry = g.ld32(pool + 0xD4) + i * 0x28;
        const uint32_t word = g.ld32(g.ld32(g.ld32(g.ld32(pool + 0x70) + 0)) + 0x8000 + 0x4018);
        jal(rdram, ctx, runtime, 0x2D2910u, {owner, g.ld32(entry + 0), g.ld32(entry + 0xC), word});
        const uint32_t used = g.ld32(pool + 0x90);
        jal(rdram, ctx, runtime, 0x2C4B30u, {pool, g.ld32(pool + 0x80), g.ld32(pool + 0x84), g.ld32(pool + 0x8C) + used * 0xE0, g.ld32(pool + 0x94) - used});
        const uint64_t count64 = reg64(ctx, 2);
        const uint32_t count = static_cast<uint32_t>(count64);
        setReg64(ctx, 11, count64); // t3: the count, still there at the next 0x2D2910 call (which compares a0-t3)
        if (count64 == 0)
            continue;
        // the game unrolls this 4 times; a "negative" count (2^31 or more) enters the unrolled body with the node base taken
        // from +0x90 instead of +0x8C for the first node
        const uint32_t base90 = g.ld32(pool + 0x90);
        uint32_t offset = base90 * 0xE0, taken = 0;
        if (static_cast<int64_t>(count64) <= 0)
        {
            g.st32(offset + base90 + 0xDC, g.ld32(entry + 4));
            g.st32(entry + 4, g.ld32(pool + 0x8C) + offset);
            offset += 0xE0;
            taken = 1;
        }
        auto push = [&]() {
            g.st32(g.ld32(pool + 0x8C) + offset + 0xDC, g.ld32(entry + 4));
            g.st32(entry + 4, g.ld32(pool + 0x8C) + offset);
            offset += 0xE0; };
        if (taken == 0)
            for (; taken < count; ++taken)
                push();
        else
            while (taken < count) // then whole groups of 4, as the unrolled loop does
            {
                for (int k = 0; k < 4; ++k)
                    push();
                taken += 4;
            }
        setReg(ctx, 8, offset);
        setReg(ctx, 9, taken);
        setReg(ctx, 10, 0);
        g.st32(pool + 0x90, g.ld32(pool + 0x90) + count);
    }
    ret(ctx, obj);
}
