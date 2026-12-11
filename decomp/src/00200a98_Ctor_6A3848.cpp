// 0x200A98 Ctor_6A3848(obj, value): constructor of the class with vtables 0x6A3818 (+0x14) and 0x6A3848 (+0xC):
// +0x10 = value, +0/+4/+8 = 0, and obj goes first in the static list at 0x702CC0 {count, head, tail, vtable
// 0x6A3800} (a new 12-byte link {item, next, prev} from 0x202160); the list is set up on first use (guard 0x702CD0,
// destructor 0x200948 DestroyList_702CC0 registered with 0x314EB8 = atexit). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x200A98, Ctor_6A3848, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    constexpr uint32_t kList = 0x702CC0u, kGuard = 0x702CD0u;
    g.st32(obj + 0x14u, 0x6A3818u);
    g.st32(obj + 0xCu, 0x6A3848u);
    g.st32(obj + 0x10u, value);
    g.st32(obj + 0x0u, 0);
    g.st32(obj + 0x4u, 0);
    g.st32(obj + 0x8u, 0);
    setReg(ctx, 6, 0x700000u); // the game's lui base for the guard stays in a2
    if (g.ld32(kGuard) == 0)
    {
        g.st32(kGuard, 1);
        g.st32(kList + 0x8u, 0);
        g.st32(kList + 0xCu, 0x6A3800u);
        g.st32(kList + 0x0u, 0);
        g.st32(kList + 0x4u, 0);
        call(rdram, ctx, runtime, 0x314EB8u, {0x200948u, kList});
    }
    const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    const uint32_t head = g.ld32(kList + 0x4u);
    g.st32(link + 0x0u, obj);
    g.st32(link + 0x8u, 0);
    g.st32(link + 0x4u, head);
    if (head != 0)
        g.st32(head + 0x8u, link);
    if (g.ld32(kList + 0x8u) == 0)
        g.st32(kList + 0x8u, link);
    g.st32(kList + 0x4u, link);
    g.st32(kList + 0x0u, g.ld32(kList + 0x0u) + 1u);
    ret(ctx, obj);
}
