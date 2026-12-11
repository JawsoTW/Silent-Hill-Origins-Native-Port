// 0x17A940 Unload_17A940(obj): v0 = 1 at once when obj+0xC holds no objects; v0 = 0 when obj+0x24 is clear and
// HasNonZero10_6B4120 (0x1EF8E0) says something is still busy. Otherwise releases the ref 0x6CBCD8 when live
// (NotifyAndRelease (0x1FF460)({ref, 0})), then for each object of the chain obj+0xC (linked by +0xB4) calls
// Shutdown_178970 (0x178970) and, when it has a block (+8), func_203758 (0x203758)(block), deletes block+4, stamps
// the block's list (block+0xC) with the vtable 0x696A48, unlinks and deletes every node of that list (head +4,
// tail +8, count +0; node next +4, prev +8) and deletes the block. v0 = 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17A940, Unload_17A940, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    if (g.ld32(obj + 0xC) == 0)
        return ret(ctx, 1u);
    if (g.ld32(obj + 0x24) == 0 && call(rdram, ctx, runtime, 0x1EF8E0u) != 0)
        return ret(ctx, 0u);
    const uint32_t ref = g.ld32(0x6CBCD8u);
    if (ref != g.ld32(0x701A70u) && g.ld32(ref) != 0)
    {
        const uint32_t box = frame.at(0);
        g.st32(box, ref);
        g.st32(box + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {box});
    }
    constexpr uint32_t kListVtable = 0x696A48u;
    for (uint32_t item = g.ld32(obj + 0xC); item != 0;)
    {
        const uint32_t next = g.ld32(item + 0xB4);
        call(rdram, ctx, runtime, 0x178970u, {item});
        const uint32_t block = g.ld32(item + 8);
        if (block != 0)
        {
            const uint32_t list = block + 0xC;
            call(rdram, ctx, runtime, 0x203758u, {block});
            call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(block + 4)});
            const uint32_t head = g.ld32(list + 4);
            g.st32(list + 0xC, kListVtable);
            if (head != 0)
            {
                uint32_t node;
                while ((node = g.ld32(list + 4)) != 0)
                {
                    const uint32_t nodeNext = g.ld32(node + 4), nodePrev = g.ld32(node + 8);
                    if (nodePrev == 0)
                        g.st32(list + 4, nodeNext);
                    else
                        g.st32(nodePrev + 4, nodeNext);
                    const uint32_t after = g.ld32(node + 4), before = g.ld32(node + 8);
                    if (after == 0)
                        g.st32(list + 8, before);
                    else
                        g.st32(after + 8, before);
                    call(rdram, ctx, runtime, 0x2022E0u, {node});
                    g.st32(list, g.ld32(list) - 1);
                }
            }
            call(rdram, ctx, runtime, 0x2022E0u, {block});
        }
        item = next;
    }
    ret(ctx, 1u);
}
