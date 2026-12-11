// 0x24E0E8 CloseResourceArena24E0E8(): when the module is open (0x6B3F78): runs 0x24C840 over its list (callback
// 0x24E098) and, unless the engine still uses its built-in free-list allocator (+0x118 == 0x24C458), gives back
// every block of every pool in the table at gp-0x7A98 (gp-0x7A94 entries; entry +0x10 first block, blocks linked
// by +0x30, the first one's owner +0x38 gets reset) and RwFrees the table. Then destroys the free list at
// gp-0x70F8 (0x24C418) and marks the module closed. Always 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24E0E8, CloseResourceArena24E0E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    const uint32_t gp = reg(ctx, 28), engine = rw_engine::kGlobals;
    const uint32_t list = g.ld32(0x6B3F78u);
    if (list == 0)
        return ret(ctx, 1);
    call(rdram, ctx, runtime, 0x24C840u, {list, 0x24E098u, list});
    if (g.ld32(engine + 0x118u) != 0x24C458u)
    {
        uint32_t index = 0;
        setReg(ctx, 5, 0);
        if (g.ld32(gp - 0x7A94u) != 0)
        {
            do
            {
                const uint32_t pool = g.ld32(g.ld32(gp - 0x7A98u) + 4u * index);
                uint32_t block = g.ld32(pool + 0x10u), owner = 0;
                if (block != 0)
                {
                    owner = g.ld32(block + 0x38u);
                    do
                    {
                        const uint32_t next = g.ld32(block + 0x30u);
                        call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {0u, block});
                        block = next;
                    } while (block != 0);
                }
                if (owner != 0 && g.ld32(owner + 0x10u) != 0)
                {
                    g.st32(owner + 0x14u, 0);
                    g.st32(owner, g.ld32(owner + 4u));
                    g.st32(owner + 0x10u, 0);
                }
                ++index;
                setReg(ctx, 5, index);
            } while (index < g.ld32(gp - 0x7A94u));
        }
        const uint32_t table = g.ld32(gp - 0x7A98u);
        if (table != 0)
        {
            call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {table});
            g.st32(gp - 0x7A98u, 0);
        }
    }
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(gp - 0x70F8u)});
    g.st32(0x6B3F78u, 0);
    return ret(ctx, 1);
}
