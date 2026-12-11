// 0x2055D0 StaticInitDestroy_702D18(initialize, priority): gcc's __static_initialization_and_destruction_0 for the
// reference at 0x702D10 and the static list at 0x702D18 {+0 count, +4 head, +8 tail, +0xC vtable 0x6A3ED0}: only for
// priority 0xFFFF; it either clears the reference (0x1FEF98) and sets the list up empty, or destroys the list
// (unlinks and frees, with 0x2022E0, every 12-byte link {+0 item, +4 next, +8 prev}, the link's fields re-read for
// the second half) and then the reference (0x1FEFB0(ref, 2)). v0 is what the game leaves.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2055D0, StaticInitDestroy_702D18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kRef = 0x702D10u, kList = 0x702D18u, kVtable = 0x6A3ED0u;
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    if (reg64(ctx, 4) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEF98u, {kRef});
        g.st32(kList + 0xCu, kVtable);
        g.st32(kList + 0x0u, 0);
        g.st32(kList + 0x8u, 0);
        g.st32(kList + 0x4u, 0);
        ret(ctx, kVtable);
        return;
    }
    g.st32(kList + 0xCu, kVtable);
    for (uint32_t link = g.ld32(kList + 0x4u); link != 0; link = g.ld32(kList + 0x4u))
    {
        const uint32_t prev = g.ld32(link + 0x8u), next = g.ld32(link + 0x4u);
        g.st32(prev != 0 ? prev + 0x4u : kList + 0x4u, next);
        const uint32_t next2 = g.ld32(link + 0x4u), prev2 = g.ld32(link + 0x8u);
        g.st32(next2 != 0 ? next2 + 0x8u : kList + 0x8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {link});
        g.st32(kList + 0x0u, g.ld32(kList + 0x0u) - 1u);
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {kRef, 2u});
    retVoid(ctx);
}
