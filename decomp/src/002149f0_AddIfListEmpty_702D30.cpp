// 0x2149F0 AddIfListEmpty_702D30(item): the list at 0x702D30 {+0 count, +4 head, +8 tail} with 12-byte links
// {+0 item, +4 next, +8 prev}: when its first link holds an item, returns that item; otherwise appends a new link
// (0x202160) for item and returns the new count.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2149F0, AddIfListEmpty_702D30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t item = arg(ctx, 0);
    constexpr uint32_t kList = 0x702D30u;
    const uint32_t head = g.ld32(kList + 0x4u);
    const uint32_t first = head != 0 ? g.ld32(head) : 0u;
    if (first != 0)
    {
        ret(ctx, first);
        return;
    }
    const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    const uint32_t tail = g.ld32(kList + 0x8u);
    g.st32(link + 0x0u, item);
    g.st32(link + 0x8u, tail);
    g.st32(link + 0x4u, 0);
    if (tail != 0)
        g.st32(tail + 0x4u, link);
    if (g.ld32(kList + 0x4u) == 0)
        g.st32(kList + 0x4u, link);
    g.st32(kList + 0x8u, link);
    const uint32_t count = g.ld32(kList + 0x0u) + 1u;
    g.st32(kList + 0x0u, count);
    ret(ctx, count);
}
