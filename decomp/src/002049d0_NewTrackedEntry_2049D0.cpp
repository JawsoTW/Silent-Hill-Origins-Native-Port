// 0x2049D0 NewTrackedEntry(owner): a new 0x28-byte entry {+8 owner, +0x18 vtable 0x696A48, the rest 0}
// (0x2023C0(0x28, 2)) put at the front of the global entry list at 0x702CE0 {+0 count, +4 first, +8 last, +0xC
// vtable} through a 0x202160(0xC) link {+0 entry, +4 next, +8 prev}. The list is set up on first use (guard
// 0x702CF0; vtable 0x696A30; its destructor 0x2047D0 registered with atexit). Returns the entry.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2049D0, NewTrackedEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    constexpr uint32_t kList = 0x702CE0u, kGuard = 0x702CF0u;
    const Frame frame(ctx, 0x40);

    const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x28u, 2u});
    g.st32(entry + 0x8u, owner);
    g.st32(entry + 0x0u, 0);
    g.st32(entry + 0x4u, 0);
    g.st32(entry + 0x18u, 0x696A48u);
    g.st32(entry + 0xCu, 0);
    g.st32(entry + 0x14u, 0);
    g.st32(entry + 0x10u, 0);
    g.st32(entry + 0x1Cu, 0);
    g.st32(entry + 0x20u, 0);
    g.st32(entry + 0x24u, 0);
    if (g.ld32(kGuard) == 0)
    {
        g.st32(kGuard, 1);
        g.st32(kList + 8u, 0);
        g.st32(kList + 0xCu, 0x696A30u);
        g.st32(kList + 0u, 0);
        setReg(ctx, 2, 0x696A30u);
        setReg(ctx, 3, 1);
        setReg(ctx, 6, 0x700000u);
        call(rdram, ctx, runtime, 0x314EB8u, {0x2047D0u, kList}); // atexit
        g.st32(kList + 4u, 0);
    }
    const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    const uint32_t first = g.ld32(kList + 4u);
    g.st32(link + 0u, entry);
    g.st32(link + 8u, 0);
    g.st32(link + 4u, first);
    if (first != 0)
        g.st32(first + 8u, link);
    if (g.ld32(kList + 8u) == 0)
        g.st32(kList + 8u, link);
    g.st32(kList + 4u, link);
    g.st32(kList, g.ld32(kList) + 1u);
    ret(ctx, entry);
}
