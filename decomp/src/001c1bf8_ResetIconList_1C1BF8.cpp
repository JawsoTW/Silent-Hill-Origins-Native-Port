// 0x1C1BF8 ResetIconList(menu): rebuilds an icon list menu from the item list whose head pointer is at 0x338B2C.
// After UpdateFlag14From17E428 it clears +0x2BC/+0x2C4 (8 bytes each) and +0x27C (0x1C bytes), points +0x260 at the
// head (+0x5C), +0x264 at the first node (head+0x60), takes the count (head+0x5C) into +0x270 and clears the scroll
// +0x26C. With items, it finds the remembered item +0x268 in the list (nodes: item, next); when it is not there the
// memory is cleared. The first (up to four) visible items are looked up into +0x288.. (Lookup_1C27C8), and then the
// list is scrolled forward one step at a time (ScrollIcons_1C2490, telling the scroll bar +0x2B8 through its
// method +0xF8) until the remembered item is the first one shown. Last it hashes the name at 0x3397E8
// (HashNameNoCase) into +0x298 and fetches four parts of the owner +0x44 (SendTo_1B25F0 with +0x29C, +0x2A0,
// +0x2AC, +0x2B0) into +0x2A4, +0x2A8, +0x2B4 and +0x2B8, copying the y (+4) of the last two into +0x2D8/+0x2DC.
// Like the game, the scrolling never ends when the remembered item lies past the count.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C1BF8, ResetIconList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0x70}, {22, 0x10}, {17, 0x60}, {18, 0x50}, {19, 0x40}, {20, 0x30}, {21, 0x20}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 16, menu);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto memset0 = [&](uint32_t at, uint32_t n) {
        setReg(ctx, 4, at);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, n);
        callAt(0x3124F4u); // memset(at, 0, n)
    };

    setReg(ctx, 22, 0x340000u);
    callAt(0x1AEF80u); // UpdateFlag14From17E428(menu)
    memset0(menu + 0x2BCu, 8u);
    memset0(menu + 0x2C4u, 8u);
    const uint32_t head = g.ld32(0x338B2Cu);
    setReg(ctx, 7, head);
    g.st32(menu + 0x260u, head + 0x5Cu);
    setReg(ctx, 2, g.ld32(head + 0x60u));
    g.st32(menu + 0x264u, g.ld32(head + 0x60u));
    setReg(ctx, 3, g.ld32(head + 0x5Cu));
    g.st32(menu + 0x26Cu, 0u);
    g.st32(menu + 0x270u, g.ld32(head + 0x5Cu));
    memset0(menu + 0x27Cu, 0x1Cu);

    const uint32_t count = g.ld32(menu + 0x270u);
    setReg(ctx, 3, count);
    uint32_t shown = 3; // s4: 3 + the remembered item's place in the list
    setReg(ctx, 20, shown);
    if (count != 0)
    {
        const uint32_t remembered = g.ld32(menu + 0x268u);
        setReg(ctx, 4, remembered);
        setReg(ctx, 5, 0u);
        bool found = false;
        if (remembered != 0)
        {
            setReg(ctx, 2, g.ld32(menu + 0x260u));
            uint32_t node = g.ld32(g.ld32(menu + 0x260u) + 4u);
            setReg(ctx, 3, node);
            if (node != 0)
            {
                uint32_t item = g.ld32(node);
                setReg(ctx, 2, item);
                for (;;)
                {
                    if (item == remembered)
                    {
                        found = true;
                        break;
                    }
                    const uint32_t next = g.ld32(node + 4u);
                    setReg(ctx, 2, next);
                    ++shown;
                    setReg(ctx, 3, next);
                    if (next == 0)
                        break;
                    node = next;
                    item = g.ld32(node);
                    setReg(ctx, 2, item);
                }
            }
        }
        if (found)
            setReg(ctx, 5, 1u);
        else
        {
            g.st32(menu + 0x268u, 0u);
            shown = 3;
        }
        setReg(ctx, 20, shown);

        // the first visible items, while they last and at most four
        uint32_t n = 1;
        setReg(ctx, 19, n);
        uint32_t node = g.ld32(menu + 0x264u);
        setReg(ctx, 18, node);
        const uint32_t steps = shown - 3u;
        setReg(ctx, 21, steps);
        uint32_t left = g.ld32(menu + 0x270u) - 1u;
        setReg(ctx, 2, left);
        if (static_cast<int32_t>(left) >= 0)
        {
            uint32_t slot = menu + 0x288u;
            setReg(ctx, 17, slot);
            for (;;)
            {
                const uint32_t item = g.ld32(node);
                setReg(ctx, 5, item);
                if (item != 0)
                {
                    setReg(ctx, 4, menu);
                    g.st32(slot, callAt(0x1C27C8u)); // Lookup_1C27C8(menu, item)
                }
                ++n;
                slot += 4u;
                setReg(ctx, 19, n);
                setReg(ctx, 17, slot);
                left = g.ld32(menu + 0x270u) - n;
                setReg(ctx, 2, left);
                node = g.ld32(node + 4u);
                setReg(ctx, 18, node);
                if (static_cast<int32_t>(left) < 0)
                    break;
                setReg(ctx, 2, n < 5 ? 1u : 0u);
                if (n >= 5)
                    break;
            }
        }

        // scroll forward until the remembered item is first
        if (static_cast<int32_t>(steps) > 0)
        {
            uint32_t total = g.ld32(menu + 0x270u);
            for (;;)
            {
                const uint32_t scroll = g.ld32(menu + 0x26Cu);
                setReg(ctx, 3, scroll);
                setReg(ctx, 2, static_cast<int32_t>(scroll) < static_cast<int32_t>(total - 1u) ? 1u : 0u);
                if (static_cast<int32_t>(scroll) < static_cast<int32_t>(total - 1u))
                {
                    setReg(ctx, 4, menu);
                    const uint32_t first = g.ld32(menu + 0x264u);
                    setReg(ctx, 3, first);
                    setReg(ctx, 5, 1u);
                    g.st32(menu + 0x26Cu, scroll + 1u);
                    --shown;
                    setReg(ctx, 20, shown);
                    setReg(ctx, 2, g.ld32(first + 4u));
                    g.st32(menu + 0x264u, g.ld32(first + 4u));
                    callAt(0x1C2490u); // ScrollIcons_1C2490(menu, 1)
                    const uint32_t bar = g.ld32(menu + 0x2B8u);
                    setReg(ctx, 6, bar);
                    setReg(ctx, 5, 1u);
                    const uint32_t vt = g.ld32(bar + 0x258u);
                    setReg(ctx, 2, vt);
                    setReg(ctx, 3, g.ld32(vt + 0xFCu));
                    setReg(ctx, 4, bar + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u))));
                    callAt(g.ld32(vt + 0xFCu)); // scroll bar's method +0xF8
                }
                else
                    setReg(ctx, 2, scroll + 1u);
                setReg(ctx, 2, shown - 3u);
                if (static_cast<int32_t>(shown - 3u) <= 0)
                    break;
                total = g.ld32(menu + 0x270u);
                setReg(ctx, 2, total);
            }
        }
    }

    setReg(ctx, 4, g.ld32(0x3397E8u));
    setReg(ctx, 5, 0u);
    const uint32_t hash = callAt(0x1F3648u); // HashNameNoCase_1F36B8(name, 0)
    static const uint32_t parts[][2] = {{0x29Cu, 0x298u}, {0x2A0u, 0x2A4u}, {0x2ACu, 0x2A8u}, {0x2B0u, 0x2B4u}};
    uint32_t got = hash;
    for (const auto &p : parts)
    {
        setReg(ctx, 4, g.ld32(menu + 0x44u));
        setReg(ctx, 5, g.ld32(menu + p[0]));
        g.st32(menu + p[1], got);
        got = callAt(0x1B25F0u); // SendTo_1B25F0(owner, name)
    }
    g.st32(menu + 0x2B8u, got);
    const uint32_t third = g.ld32(menu + 0x2B4u);
    setReg(ctx, 3, third);
    ctx->f[0] = g.ldf(third + 4u);
    g.stf(menu + 0x2D8u, ctx->f[0]);
    ctx->f[1] = g.ldf(got + 4u);
    g.stf(menu + 0x2DCu, ctx->f[1]);

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
}
