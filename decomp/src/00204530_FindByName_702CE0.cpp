// 0x204530 FindByName_702CE0(name): sets up the function-local static list at 0x702CE0 (guard 0x702CF0;
// {+0 count, +4 head, +8 tail, +0xC vtable 0x696A30}, destructor 0x2047D0 via atexit 0x314EB8) on first use, then
// returns the first item (links {+0 item, +4 next}) whose name (item+4, when set) compares equal with
// 0x317258(name, itemName) (strcmp); 0 when none does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x204530, FindByName_702CE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0);
    constexpr uint32_t kList = 0x702CE0u, kGuard = 0x702CF0u;
    setReg(ctx, 6, 0x700000u); // the game keeps the guard's base in a2
    if (g.ld32(kGuard) == 0)
    {
        g.st32(kGuard, 1);
        g.st32(kList + 0x8u, 0);
        g.st32(kList + 0xCu, 0x696A30u);
        g.st32(kList + 0x0u, 0);
        g.st32(kList + 0x4u, 0);
        setReg(ctx, 3, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x2047D0u, kList});
    }
    uint32_t found = 0;
    for (uint32_t link = g.ld32(kList + 0x4u); link != 0 && found == 0;)
    {
        const uint32_t itemName = g.ld32(g.ld32(link) + 0x4u);
        if (itemName != 0 && call(rdram, ctx, runtime, 0x317258u, {name, itemName}) == 0)
            found = g.ld32(link);
        link = g.ld32(link + 0x4u);
    }
    ret(ctx, found);
}
