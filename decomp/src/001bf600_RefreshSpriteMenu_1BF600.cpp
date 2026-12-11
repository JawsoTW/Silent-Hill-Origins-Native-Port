// 0x1BF600 RefreshSpriteMenu(obj): brings a sprite menu up to date. Clears the four "set" flags +0x2B4.. (memset
// 0x3124F4); if the menu is live (+0x274) it takes the wanted entry +0x264 as the current one (+0x260) and loads its
// font (LoadFont_196698 with the name of the 0x1C-byte entry of 0x3394D8). For each of the entry's four links
// (+0xC..+0x18, skipped when negative) it formats the linked entry's name with 0x69DBE8 (sprintf 0x313F10) and asks
// the option store (FindOrCreate_6B4144, FindOrAddByName in key [0x339428], Call1F5340Kind1 0x1F4D20) for its value;
// a non-zero value sets the flag. Then it refits the sprite when +0x268 is the current entry (FitScreenSprite_1C0CC8),
// takes the quad's centre (+0x454's +0x40) as both +0x2E4 and +0x2EC the first time (+0x2F4), places the menu
// (Place_1C1480) and rebuilds its sprites (RebuildSpriteList_1C09B8). Always ends with +0x30C = 1 and returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BF600, RefreshSpriteMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xE0);
    const uint32_t sp = frame.at(0);
    const int saves[5][2] = {{17, 0xC0}, {16, 0xD0}, {18, 0xB0}, {19, 0xA0}, {31, 0x90}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    const auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    constexpr uint32_t kEntries = 0x3394D8u; // 0x1C bytes each: name, ..., links +0xC..+0x18

    args({obj + 0x2B4u, 0u, 0x10u});
    callAt(0x3124F4u); // memset
    if (g.ld32(obj + 0x274u) != 0)
    {
        const uint32_t want = g.ld32(obj + 0x264u);
        const uint32_t at = mult(want, 0x1Cu);
        g.st32(obj + 0x260u, want);
        args({g.ld32(kEntries + at)});
        callAt(0x196698u); // LoadFont_196698
        for (uint32_t k = 0; k < 4u; ++k)
        {
            const uint32_t link = g.ld32(kEntries + mult(g.ld32(obj + 0x260u), 0x1Cu) + 0xCu + 4u * k);
            if (k == 0)
                mult(link, 0x1Cu); // the branch's delay slot
            else
            {
                setReg(ctx, 4, 0x1Cu);
                setReg(ctx, 6, 0x80u);
            }
            if (static_cast<int32_t>(link) < 0)
                continue;
            const uint32_t value = sp + 0x80u + 4u * k;
            const uint32_t name = g.ld32(kEntries + mult(link, 0x1Cu));
            g.st32(value, 0u);
            args({sp, 0u, 0x80u});
            callAt(0x3124F4u);
            args({sp, 0x69DBE8u, name});
            callAt(0x313F10u); // sprintf
            const uint32_t key = g.ld32(0x339428u);
            const uint32_t root = callAt(0x1F48D0u); // FindOrCreate_6B4144
            if (root != 0)
            {
                args({root, key, 0u});
                const uint32_t entry = callAt(0x1F4F58u); // FindOrAddByName
                if (entry != 0)
                {
                    args({entry, sp, value});
                    callAt(0x1F4D20u); // Call1F5340Kind1
                }
            }
            if (g.ld32(value) != 0)
                g.st32(obj + 0x2B4u + 4u * k, 1u);
        }
        if (g.ld32(obj + 0x268u) == g.ld32(obj + 0x260u))
        {
            args({obj});
            callAt(0x1C0CC8u); // FitScreenSprite_1C0CC8
        }
        setReg(ctx, 4, 1u);
        if (g.ld32(obj + 0x2F4u) == 0) // the first time: the quad's centre
        {
            const uint32_t quad = g.ld32(obj + 0x454u);
            uint64_t centre = static_cast<uint64_t>(g.ld32(quad + 0x40u)) | static_cast<uint64_t>(g.ld32(quad + 0x44u)) << 32;
            g.st32(obj + 0x2E4u, static_cast<uint32_t>(centre));
            g.st32(obj + 0x2E8u, static_cast<uint32_t>(centre >> 32));
            const uint32_t again = g.ld32(obj + 0x454u);
            centre = static_cast<uint64_t>(g.ld32(again + 0x40u)) | static_cast<uint64_t>(g.ld32(again + 0x44u)) << 32;
            g.st32(obj + 0x2ECu, static_cast<uint32_t>(centre));
            g.st32(obj + 0x2F0u, static_cast<uint32_t>(centre >> 32));
            setReg64(ctx, 6, centre);
            g.st32(obj + 0x2F4u, 1u);
        }
        args({obj});
        callAt(0x1C1480u); // Place_1C1480
        args({obj});
        callAt(0x1C09B8u); // RebuildSpriteList_1C09B8
    }
    g.st32(obj + 0x30Cu, 1u);
    return finish(1u);
}
