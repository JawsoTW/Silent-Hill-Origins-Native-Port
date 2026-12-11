// 0x190C50 RemoveEntry_190C50(obj, entry): finds the node whose +0 is *entry in the list at obj + 0x4C
// ({+0 count, +4 head, +8 tail}, node +4 next, +8 previous); if found it is unlinked, freed (func_2022E0 (0x2022E0))
// and
// counted off; then *entry is freed when set and cleared; returns DoNothing_1913D0 (0x1913D0)(obj)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x190C50, RemoveEntry_190C50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t entry = arg(ctx, 1);
    const uint32_t list = static_cast<uint32_t>(obj) + 0x4C;
    uint32_t node = g.ld32(list + 4);
    if (node != 0)
    {
        const uint32_t want = g.ld32(entry);
        while (node != 0 && g.ld32(node) != want)
            node = g.ld32(node + 4);
    }
    if (node != 0)
    {
        // unlink it
    const uint32_t next = g.ld32(node + 0x4), prev = g.ld32(node + 0x8);
        if (prev == 0)
        g.st32(list + 4, next);
        else
            g.st32(prev + 0x4, next);
        if (next == 0)
        g.st32(list + 8, prev);
        else
            g.st32(next + 0x8, prev);
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1);
    }
    if (g.ld32(entry) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(entry)});
    g.st32(entry, 0);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x1913D0u);
    retVoid(ctx);
}
