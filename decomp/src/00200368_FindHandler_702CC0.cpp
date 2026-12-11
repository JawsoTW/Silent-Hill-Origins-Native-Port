// 0x200368 FindHandler_702CC0(key, id): sets up the function-local static list at 0x702CC0 (guard 0x702CD0;
// {+0 count, +4 head, +8 tail, +0xC vtable 0x6A3800}, destructor 0x200948 via atexit 0x314EB8) on first use, then
// returns the first item (links {+0 item, +4 next}) whose id (+0x10) is 0 or id and for which
// 0x200680(item, key, 0) finds a match; 0 when none does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x200368, FindHandler_702CC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 0), id = arg(ctx, 1);
    constexpr uint32_t kList = 0x702CC0u, kGuard = 0x702CD0u;
    setReg(ctx, 6, 0x700000u); // the game keeps the guard's base in a2
    if (g.ld32(kGuard) == 0)
    {
        g.st32(kGuard, 1);
        g.st32(kList + 0x8u, 0);
        g.st32(kList + 0xCu, 0x6A3800u);
        g.st32(kList + 0x0u, 0);
        g.st32(kList + 0x4u, 0);
        setReg(ctx, 3, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x200948u, kList});
    }
    for (uint32_t link = g.ld32(kList + 0x4u); link != 0; link = g.ld32(link + 0x4u))
    {
        const uint32_t item = g.ld32(link);
        const uint32_t itemId = g.ld32(item + 0x10u);
        if (itemId != 0 && itemId != id)
            continue;
        if (call(rdram, ctx, runtime, 0x200680u, {item, key, 0u}) != 0)
        {
            ret(ctx, g.ld32(link));
            return;
        }
    }
    ret(ctx, 0);
}
