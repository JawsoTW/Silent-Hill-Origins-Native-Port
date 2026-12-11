// 0x2009E8 Dtor_6A3848(list, flags): destructor of a list {+0 count, +4 head, +8 tail, +0xC vtable}: sets the vtable
// to 0x6A3848, unlinks and frees (0x2022E0) every 12-byte link {+0 item, +4 next, +8 prev} from the head (the
// link's fields re-read for the second half of the unlink, as the game does), then frees the list itself when
// flags bit 0 is set. Returns 0 when it does not free. The game's code starts 8 bytes after the bounds in funcs2.json.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2009E8, Dtor_6A3848, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(list + 0xCu, 0x6A3848u);
    for (uint32_t link = g.ld32(list + 0x4u); link != 0; link = g.ld32(list + 0x4u))
    {
        const uint32_t prev = g.ld32(link + 0x8u), next = g.ld32(link + 0x4u);
        g.st32(prev != 0 ? prev + 0x4u : list + 0x4u, next);
        const uint32_t next2 = g.ld32(link + 0x4u), prev2 = g.ld32(link + 0x8u);
        g.st32(next2 != 0 ? next2 + 0x8u : list + 0x8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {link});
        g.st32(list + 0x0u, g.ld32(list + 0x0u) - 1u);
    }
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {list});
    else
        ret(ctx, 0);
    retVoid(ctx);
}
