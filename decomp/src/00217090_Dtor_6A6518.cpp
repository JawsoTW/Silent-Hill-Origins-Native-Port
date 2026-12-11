// 0x217090 Dtor_6A6518(obj, flags): destructor of a class with vtable 0x6A6518 at +0x298: the link {item, next, prev}
// holding obj is taken out of the static list at 0x702D30 {count, head, tail} and freed (0x2022E0), the count going
// down; with flags & 1 the object is freed too.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x217090, Dtor_6A6518, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    constexpr uint32_t kList = 0x702D30u;
    g.st32(obj + 0x298u, 0x6A6518u);
    uint32_t link = g.ld32(kList + 0x4u);
    while (link != 0 && g.ld32(link) != obj)
        link = g.ld32(link + 0x4u);
    if (link != 0)
    {
        const uint32_t next = g.ld32(link + 0x4u), prev = g.ld32(link + 0x8u);
        if (prev == 0)
            g.st32(kList + 0x4u, next);
        else
            g.st32(prev + 0x4u, next);
        const uint32_t next2 = g.ld32(link + 0x4u), prev2 = g.ld32(link + 0x8u); // read again after the store
        if (next2 == 0)
            g.st32(kList + 0x8u, prev2);
        else
            g.st32(next2 + 0x8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {link});
        g.st32(kList, g.ld32(kList) - 1u);
    }
    setReg(ctx, 2, flags & 1u);
    if ((flags & 1u) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
