// 0x2054D8 ProcessPendingEntry_702D18(): takes the first pending entry {name, owner, loader} off the static list at
// 0x702D18 {count, head, tail} (its link {item, next, prev} unlinked and freed with 0x2022E0, the count going down),
// runs its loader(name); a result is attached to the owner (0x2048C0(owner, result)) and its use count (+0x20) goes
// up. The name and the entry are freed. Nothing happens when the list is empty (v0 is then the head).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2054D8, ProcessPendingEntry_702D18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kList = 0x702D18u;
    if (g.ld32(kList) == 0)
    {
        ret(ctx, g.ld32(kList + 0x4u));
        return;
    }
    const uint32_t head = g.ld32(kList + 0x4u);
    const uint32_t entry = g.ld32(head);
    uint32_t link = head;
    while (link != 0 && g.ld32(link) != entry)
        link = g.ld32(link + 0x4u);
    if (link != 0)
    {
        const uint32_t prev = g.ld32(link + 0x8u), next = g.ld32(link + 0x4u);
        g.st32(prev != 0 ? prev + 0x4u : kList + 0x4u, next);
        const uint32_t next2 = g.ld32(link + 0x4u), prev2 = g.ld32(link + 0x8u);
        g.st32(next2 != 0 ? next2 + 0x8u : kList + 0x8u, prev2);
        setReg(ctx, 4, link);
        call(rdram, ctx, runtime, 0x2022E0u, {});
        g.st32(kList, g.ld32(kList) - 1u);
    }
    const uint32_t result = call(rdram, ctx, runtime, g.ld32(entry + 0x8u), {g.ld32(entry)});
    if (result != 0)
    {
        call(rdram, ctx, runtime, 0x2048C0u, {g.ld32(entry + 0x4u), result});
        g.st32(result + 0x20u, g.ld32(result + 0x20u) + 1u);
    }
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(entry)});
    call(rdram, ctx, runtime, 0x2022E0u, {entry});
    retVoid(ctx);
}
