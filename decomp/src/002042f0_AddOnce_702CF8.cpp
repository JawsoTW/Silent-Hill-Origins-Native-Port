// 0x2042F0 AddOnce_702CF8(owner): item = owner+4's object; when that object's +0x24 is set, returns it. Otherwise
// adds item to the list at 0x702CF8 {+0 count, +4 head, +8 tail} (12-byte links {+0 item, +4 next, +8 prev} from
// 0x202160) unless it is already there; returns item when it was, else the new count.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2042F0, AddOnce_702CF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kList = 0x702CF8u;
    const uint32_t item = g.ld32(arg(ctx, 0) + 0x4u);
    if (const uint32_t busy = g.ld32(item + 0x24u))
    {
        ret(ctx, busy);
        return;
    }
    for (uint32_t link = g.ld32(kList + 0x4u); link != 0; link = g.ld32(link + 0x4u))
        if (g.ld32(link) == item)
        {
            ret(ctx, item);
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
