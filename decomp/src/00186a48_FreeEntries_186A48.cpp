// 0x186A48 FreeEntries_186A48(scene): frees a cutscene player's entries. Each of the +8 entries (+0xC, 0x4C bytes)
// first has its ref (+4) released from the scene's ref list (ReleaseRef) and cleared (func_1FEB08). Then the array
// (count at its -0x10) is destroyed from the last entry down: its name (+0) is freed, the nodes of its four lists
// (+0xC, +0x1C, +0x2C, +0x3C: count, head, tail, type; nodes next +0 / prev +4) are freed (the +0x1C nodes hold a
// ref at +0xC that is cleared and destroyed first) and then unlinked one by one as the inlined list destructors do,
// each list gets its type (0x698768 / 0x698750 / 0x698738 / 0x698720) and is emptied again, and the entry's ref is
// destroyed (DeletingDtor_1FEFB0(.., 2)). The array is freed and +0xC..+0x14 and +0x24..+0x30 cleared. Returns what
// the last free leaves in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x186A48, FreeEntries_186A48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t scene = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const auto unlinkAll = [&](uint32_t list) {
        for (uint32_t node = g.ld32(list + 4); node != 0; node = g.ld32(list + 4))
        {
            const uint32_t prev = g.ld32(node + 4), next = g.ld32(node);
            g.st32(prev == 0 ? list + 4 : prev, next);
            const uint32_t after = g.ld32(node), before = g.ld32(node + 4);
            g.st32(after == 0 ? list + 8 : after + 4, before);
            g.st32(list, g.ld32(list) - 1);
        }
    };
    const auto freeNodes = [&](uint32_t list, bool holdsRef) {
        for (uint32_t node = g.ld32(list + 4); node != 0; node = g.ld32(node))
        {
            if (holdsRef)
            {
                call(rdram, ctx, runtime, 0x1FEB08u, {node + 0xC});
                call(rdram, ctx, runtime, 0x1FEFB0u, {node + 0xC, 2}); // DeletingDtor_1FEFB0
            }
            call(rdram, ctx, runtime, 0x2022E0u, {node}); // OperatorDelete
        }
        unlinkAll(list);
    };

    uint32_t v0 = g.ld32(scene + 8);
    for (int32_t k = 0; k < int32_t(g.ld32(scene + 8)); ++k)
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {scene, g.ld32(scene + 0xC) + 0x4C * uint32_t(k) + 4}); // ReleaseRef
        call(rdram, ctx, runtime, 0x1FEB08u, {g.ld32(scene + 0xC) + 0x4C * uint32_t(k) + 4});
        v0 = 0;
    }
    const uint32_t entries = g.ld32(scene + 0xC);
    g.st32(scene + 8, 0);
    if (entries != 0)
    {
        const int64_t size = int64_t(int32_t(g.ld32(entries - 0x10))) * 0x4C;
        ctx->lo = sext(uint32_t(size));
        ctx->hi = sext(uint32_t(uint64_t(size) >> 32));
        uint32_t entry = uint32_t(size) + entries;
        while (entry != g.ld32(scene + 0xC))
        {
            entry -= 0x4C;
            if (const uint32_t name = g.ld32(entry); name != 0)
                call(rdram, ctx, runtime, 0x202350u, {name}); // OperatorDeleteArray
            freeNodes(entry + 0xC, false);
            freeNodes(entry + 0x1C, true);
            freeNodes(entry + 0x2C, false);
            freeNodes(entry + 0x3C, false);
            static constexpr uint32_t kTypes[4][2] = {{0x3C, 0x698720u}, {0x2C, 0x698738u}, {0x1C, 0x698750u}, {0xC, 0x698768u}};
            for (const auto &t : kTypes)
            {
                g.st32(entry + t[0] + 0xC, t[1]);
                unlinkAll(entry + t[0]);
            }
            call(rdram, ctx, runtime, 0x1FEFB0u, {entry + 4, 2}); // DeletingDtor_1FEFB0
        }
        v0 = call(rdram, ctx, runtime, 0x202350u, {g.ld32(scene + 0xC) - 0x10}); // OperatorDeleteArray
    }
    for (uint32_t f : {0x14u, 0xCu, 0x10u, 0x24u, 0x28u, 0x2Cu, 0x30u})
        g.st32(scene + f, 0);
    ret(ctx, v0);
}
