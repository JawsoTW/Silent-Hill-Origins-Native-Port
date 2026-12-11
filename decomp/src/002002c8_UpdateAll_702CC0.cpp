// 0x2002C8 UpdateAll_702CC0(): runs 0x19C810() and 0x1D9CE0(), sets up the function-local static list at 0x702CC0
// (guard 0x702CD0; {+0 count, +4 head, +8 tail, +0xC vtable 0x6A3800}, destructor 0x200948 via atexit 0x314EB8) on
// first use, then calls every item's virtual function (vtable at item+0x14, entry +0x10 {int16 delta, function at
// +0x14}) along the links {+0 item, +4 next}. Returns the last call's result, or the list's address.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2002C8, UpdateAll_702CC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    constexpr uint32_t kList = 0x702CC0u, kGuard = 0x702CD0u;
    call(rdram, ctx, runtime, 0x19C810u, {});
    call(rdram, ctx, runtime, 0x1D9CE0u, {});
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
    uint32_t result = kList;
    for (uint32_t link = g.ld32(kList + 0x4u); link != 0; link = g.ld32(link + 0x4u))
    {
        const uint32_t item = g.ld32(link);
        const uint32_t vtable = g.ld32(item + 0x14u);
        const int16_t delta = static_cast<int16_t>(g.ld16(vtable + 0x10u));
        result = call(rdram, ctx, runtime, g.ld32(vtable + 0x14u),
                      {item + static_cast<uint32_t>(static_cast<int32_t>(delta)), item});
    }
    ret(ctx, result);
}
