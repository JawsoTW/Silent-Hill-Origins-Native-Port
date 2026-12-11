// 0x200948 DestroyList_702CC0(): destructor of the static list at 0x702CC0 {+0 count, +4 head, +8 tail, +0xC vtable}: sets
// the vtable to 0x6A3800, then unlinks and frees (0x2022E0) every 12-byte link {+0 item, +4 next, +8 prev} from the
// head, counting down. The link's fields are re-read for the second half of the unlink, as the game does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x200948, DestroyList_702CC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    constexpr uint32_t kList = 0x702CC0u;
    g.st32(kList + 0xCu, 0x6A3800u);
    for (uint32_t link = g.ld32(kList + 0x4u); link != 0; link = g.ld32(kList + 0x4u))
    {
        const uint32_t prev = g.ld32(link + 0x8u), next = g.ld32(link + 0x4u);
        g.st32(prev != 0 ? prev + 0x4u : kList + 0x4u, next);
        const uint32_t next2 = g.ld32(link + 0x4u), prev2 = g.ld32(link + 0x8u);
        g.st32(next2 != 0 ? next2 + 0x8u : kList + 0x8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {link});
        g.st32(kList + 0x0u, g.ld32(kList + 0x0u) - 1u);
    }
    ret(ctx, 0);
}
