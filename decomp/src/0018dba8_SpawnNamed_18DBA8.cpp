// 0x18DBA8 SpawnNamed_18DBA8(mgr, name, path, known, extra): finds or adds the named entry (FindOrAddNamed_18D538
// (0x18D538), all five arguments) and spawns by its kind +0x44 (jump table 0x699460): 0 Spawn_1904E8, 1
// AddEntry_190560, 2 Spawn_18DDE8, 3 SpawnFrom_190648, 4 Spawn_1906E0, 5 Spawn_190468 (mgr, name, path, entry,
// extra); other kinds spawn nothing. Without known it records the path: a {copy, IdHash (0x197100)(copy, -1)} pair
// (func_2023C0 (0x2023C0)(8, 2), the copy from func_202490 (0x202490)(length + 1, 2) and TerminateThenHook731098
// (0x206E68), the length from the hook in 0x7310BC) appended to the list at mgr+0x9C (count, head, tail; nodes
// {pair, next, prev} from func_202160 (0x202160)(0xC)). Then it looks for the name in the list at mgr+0xB4 (nodes
// {obj, next}; obj+0x24 = IdHash(name, -1), StrEqualNoCase (0x1971A0)) and hands the match (or 0) to Release_18D700
// (0x18D700)(mgr, match). Returns the spawned object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18DBA8, SpawnNamed_18DBA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mgr = arg(ctx, 0);
    const uint32_t name = arg(ctx, 1);
    const uint32_t path = arg(ctx, 2);
    const uint32_t known = arg(ctx, 3);
    const uint32_t extra = arg(ctx, 4);
    const Frame frame(ctx, 0x80);
    const uint32_t entry = call(rdram, ctx, runtime, 0x18D538u);
    static const uint32_t kSpawn[6] = {0x1904E8u, 0x190560u, 0x18DDE8u, 0x190648u, 0x1906E0u, 0x190468u};
    const uint32_t kind = g.ld32(entry + 0x44);
    uint32_t spawned = 0;
    if (kind < 6)
        spawned = call(rdram, ctx, runtime, kSpawn[kind], {mgr, name, path, entry, extra});
    else
        setReg(ctx, 7, entry);

    if (known == 0)
    {
        const uint32_t pair = call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
        const uint32_t list = mgr + 0x9C; // +0 count, +4 head, +8 tail
        const uint32_t size = call(rdram, ctx, runtime, g.ld32(0x7310BCu), {path}) + 1;
        const uint32_t copy = call(rdram, ctx, runtime, 0x202490u, {size, 2});
        g.st32(pair, copy);
        call(rdram, ctx, runtime, 0x206E68u, {copy, path, size});
        g.st32(pair + 4, call(rdram, ctx, runtime, 0x197100u, {g.ld32(pair), 0xFFFFFFFFu}));
        const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xC});
        g.st32(node, pair);
        const uint32_t tail = g.ld32(list + 8);
        g.st32(node + 4, 0);
        g.st32(node + 8, tail);
        if (g.ld32(list + 8) != 0)
            g.st32(g.ld32(list + 8) + 4, node);
        if (g.ld32(list + 4) == 0)
            g.st32(list + 4, node);
        g.st32(list + 8, node);
        g.st32(mgr + 0x9C, g.ld32(mgr + 0x9C) + 1);
    }

    const uint32_t hash = name != 0 ? call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu}) : 0;
    uint32_t match = 0;
    for (uint32_t node = g.ld32(mgr + 0xB4); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t obj = g.ld32(node);
        if (hash == g.ld32(obj + 0x24) && call(rdram, ctx, runtime, 0x1971A0u, {obj, name}) != 0)
        {
            match = obj;
            break;
        }
    }
    call(rdram, ctx, runtime, 0x18D700u, {mgr, match});
    ret(ctx, spawned);
}
