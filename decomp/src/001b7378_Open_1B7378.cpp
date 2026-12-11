// 0x1B7378 Open_1B7378(obj): +0x264 = (+0x44)->+0x1C; UpdateFlag14From17E428(obj); every node of the list at +0x270
// is unlinked and deleted. Unless +0x260 is set: when the current sound *0x6B4430 is not *0x701A70 and has data, it
// is stopped (0x1FF460 on a stack pair {sound, 0}); the 8-byte names +0x2B8 and +0x2C0 are cleared. Then +0x2F0,
// +0x2E0, +0x2E4, +0x2E8 = 0 and the flag +0x14 of *0x33830C = 1. Returns 1.
#include "ps2x_decomp.h"

namespace
{
    // unlinks the head node of list {count, head, tail} (node: +4 next, +8 prev) and deletes it (0x2022E0)
    void popFront(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t list)
    {
        const uint32_t node = g.ld32(list + 4u);
        const uint32_t prev = g.ld32(node + 8u);
        g.st32(prev != 0 ? prev + 4u : list + 4u, g.ld32(node + 4u));
        const uint32_t next = g.ld32(node + 4u); // read again after the store, as the game does
        g.st32(next != 0 ? next + 8u : list + 8u, g.ld32(node + 8u));
        ps2x_decomp::call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1u);
    }
}

PS2X_DECOMP(0x1B7378, Open_1B7378, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40); // the sound pair at +0
    const uint32_t obj = arg(ctx, 0), list = obj + 0x270u;
    g.st32(obj + 0x264u, g.ld32(g.ld32(obj + 0x44u) + 0x1Cu));
    call(rdram, ctx, runtime, 0x1AEF80u);
    while (g.ld32(list + 4u) != 0)
        popFront(g, rdram, ctx, runtime, list);
    if (g.ld32(obj + 0x260u) == 0)
    {
        const uint32_t sound = g.ld32(0x6B4430u);
        if (sound != g.ld32(0x701A70u) && g.ld32(sound) != 0)
        {
            g.st32(frame.at(0), sound);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0), sound});
        }
        call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2B8u, 0u, 8u});
        call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2C0u, 0u, 8u});
    }
    g.st32(obj + 0x2F0u, 0);
    g.st32(obj + 0x2E0u, 0);
    g.st32(obj + 0x2E4u, 0);
    g.st32(obj + 0x2E8u, 0);
    g.st32(g.ld32(0x33830Cu) + 0x14u, 1);
    ret(ctx, 1);
}
