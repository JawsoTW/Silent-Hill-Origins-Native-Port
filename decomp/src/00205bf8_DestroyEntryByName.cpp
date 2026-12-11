// 0x205BF8 DestroyEntryByName(name): looks name up in the registry (0x2056C8, then 0x205870(registry, name)); a found
// entry's link {item, next, prev} is taken out of the registry's list {count, head, tail} and freed (0x2022E0, the
// count going down; the entry stays when no link holds it), then the entry is deleted through its virtual method at
// vtable (+0x28) +0xC (this adjusted by the short at +8, argument 3).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x205BF8, DestroyEntryByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0);
    const uint32_t registry = call(rdram, ctx, runtime, 0x2056C8u, {});
    const uint32_t entry = call(rdram, ctx, runtime, 0x205870u, {registry, name});
    if (entry == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 6, entry); // a delay slot loads it into a2 already (0x2022E0 sees it there)
    uint32_t link = g.ld32(registry + 0x4u);
    while (link != 0 && g.ld32(link) != entry)
        link = g.ld32(link + 0x4u);
    if (link != 0)
    {
        const uint32_t prev = g.ld32(link + 0x8u), next = g.ld32(link + 0x4u);
        g.st32(prev != 0 ? prev + 0x4u : registry + 0x4u, next);
        const uint32_t next2 = g.ld32(link + 0x4u), prev2 = g.ld32(link + 0x8u);
        g.st32(next2 != 0 ? next2 + 0x8u : registry + 0x8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {link});
        g.st32(registry, g.ld32(registry) - 1u);
    }
    const uint32_t vtable = g.ld32(entry + 0x28u);
    setReg(ctx, 6, entry);
    call(rdram, ctx, runtime, g.ld32(vtable + 0xCu),
         {entry + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + 0x8u))), 3u});
    retVoid(ctx);
}
