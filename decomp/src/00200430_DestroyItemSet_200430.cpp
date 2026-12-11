// 0x200430 DestroyItemSet(set, flags): a set's destructor. Sets its vtable (+0x14 = 0x6A3818), takes the set's
// link out of the static set list (0x702CC0: count, head, tail, vtable; set up on first use with atexit 0x200948,
// flag 0x702CD0), then for each link of its own list (+0: count, head, tail; links {item, next, prev}) destroys a
// live item (refs +4 non-zero; vtable +0x10, slot +8 / +0xC, flag 3) and unlinks and frees the first link holding
// it. With the list's vtable set (+0xC = 0x6A3848) whatever links are left are freed, and with flags & 1 the set
// itself (OperatorDelete 0x2022E0). Returns what the game leaves in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x200430, DestroyItemSet, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const int saves[4][2] = {{17, 0x40}, {16, 0x50}, {18, 0x30}, {19, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    // takes a link {value, next, prev} out of a list {count, head, tail}, frees it and drops the count
    const auto unlinkAndFree = [&](uint32_t list, uint32_t a) {
        const uint32_t prev = g.ld32(a + 8u);
        if (prev == 0)
            g.st32(list + 4u, g.ld32(a + 4u));
        else
            g.st32(prev + 4u, g.ld32(a + 4u));
        const uint32_t next = g.ld32(a + 4u);
        if (next == 0)
            g.st32(list + 8u, g.ld32(a + 8u));
        else
            g.st32(next + 8u, g.ld32(a + 8u));
        call(rdram, ctx, runtime, 0x2022E0u, {a}); // OperatorDelete
        g.st32(list, g.ld32(list) - 1u);
    };
    // the first link from the head whose value is v, or 0
    const auto find = [&](uint32_t list, uint32_t v) {
        uint32_t a = g.ld32(list + 4u);
        while (a != 0 && g.ld32(a) != v)
            a = g.ld32(a + 4u);
        return a;
    };

    g.st32(set + 0x14u, 0x6A3818u);
    g.st32(frame.at(0), set);
    const uint32_t statics = 0x702CC0u;
    if (g.ld32(0x702CD0u) == 0)
    {
        g.st32(0x702CD0u, 1u);
        g.st32(statics + 8u, 0u);
        g.st32(statics + 0xCu, 0x6A3800u); // the list's vtable
        g.st32(statics, 0u);
        g.st32(statics + 4u, 0u);
        setReg(ctx, 5, statics);
        call(rdram, ctx, runtime, 0x314EB8u, {0x200948u}); // atexit
    }
    if (const uint32_t a = find(statics, g.ld32(frame.at(0))))
        unlinkAndFree(statics, a);

    for (uint32_t link = g.ld32(set + 4u); link != 0;)
    {
        const uint32_t item = g.ld32(link);
        if (g.ld32(item + 4u) != 0 && item != 0)
        {
            const uint32_t vt = g.ld32(item + 0x10u);
            const uint32_t adj = item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 8u))));
            call(rdram, ctx, runtime, g.ld32(vt + 0xCu), {adj, 3u, item}); // virtual deleting destructor
        }
        const uint32_t next = g.ld32(link + 4u);
        if (const uint32_t a = find(set, g.ld32(link)))
            unlinkAndFree(set, a);
        link = next;
    }

    uint32_t v0 = 0x6A3848u;
    g.st32(set + 0xCu, 0x6A3848u);
    while (g.ld32(set + 4u) != 0)
    {
        unlinkAndFree(set, g.ld32(set + 4u));
        v0 = g.ld32(set + 4u);
    }
    if ((flags & 1u) != 0)
        v0 = call(rdram, ctx, runtime, 0x2022E0u, {set});
    ret(ctx, v0);
}
