// 0x203EA8 FindChildByName10(node, name): searches node's first child (+0x20) recursively, then node's own list of
// links {item, next} at +0x10: an item whose virtual method at vtable +0x14 (this adjusted by the short at +0x10)
// returns 1 is asked for its entry through vtable +0x1C (adjust +0x18), and an entry whose name (+0x10) is set and equals name
// (0x317258 = strcmp) is the result. Returns the entry or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x203EA8, FindChildByName10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0), name = arg(ctx, 1);
    uint32_t found = 0;
    const uint32_t child = g.ld32(node + 0x20u);
    if (child != 0)
        found = call(rdram, ctx, runtime, 0x203EA8u, {child});
    if (found == 0)
    {
        for (uint32_t link = g.ld32(node + 0x10u); link != 0; link = g.ld32(link + 0x4u))
        {
            const uint32_t item = g.ld32(link);
            const uint32_t vtable = g.ld32(item);
            const uint32_t isEntry = call(rdram, ctx, runtime, g.ld32(vtable + 0x14u),
                                          {item + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + 0x10u))), item});
            if (isEntry == 1)
            {
                const uint32_t again = g.ld32(link); // the game reads the link's item again
                const uint32_t vt = g.ld32(again);
                const uint32_t entry = call(rdram, ctx, runtime, g.ld32(vt + 0x1Cu),
                                            {again + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x18u))), again});
                if (entry != 0 && g.ld32(entry + 0x10u) != 0 &&
                    call(rdram, ctx, runtime, 0x317258u, {g.ld32(entry + 0x10u), name}) == 0)
                    found = entry;
            }
            if (found != 0)
                break;
        }
    }
    ret(ctx, found);
}
