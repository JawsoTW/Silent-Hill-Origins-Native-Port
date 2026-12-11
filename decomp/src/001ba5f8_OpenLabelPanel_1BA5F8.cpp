// 0x1BA5F8 OpenLabelPanel(menu): sets up a label menu's panel. After UpdateFlag14From17E428 the seven texts
// +0x260..+0x278 are sent to the block +0x44 (SendTo_1B25F0) into +0x27C..+0x294; the last two answers get the menu's
// +0x10 (their vtable +0x258 slot +0xF8). The resources named [0x339324] / [0x339328] go into +0x330 / +0x334
// (FindResource_1B44D0); the part +0x288 gets the block's field (GetField210_1B2B98, its slot +0xD8) and +0x28 = 1
// when [[0x33870C]+0xC]+0x88 is set, else 0. Slots_1AF560(1); the six entries 0..5 (GetEntry_1B2300) go into the
// 8-byte slots at +0x368 (cleared first); the label box +0x35C loads (LoadTwo_1BE938), the dust +0x364 gets the icon
// +0x338 at the part's four floats (SetIcon_1BEAF8) and the menu is updated (Update_1BE038). +0x2D0..+0x2D8 = the
// hashes of [0x33930C], [0x339310], [0x3392B8] (HashNameNoCase_1F36B8), +0x328 = 0, and the word +0x2A8 is cleared
// and handed to the part +0x28C (slot +0xD0), whose answer it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BA5F8, OpenLabelPanel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const int saves[5][2] = {{18, 0x20}, {16, 0x40}, {17, 0x30}, {19, 0x10}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    // obj's method at vtable (+0x258) slot: a0 = obj + the slot's offset half, the function after it
    const auto method = [&](uint32_t obj, uint32_t slot) {
        const uint32_t vt = g.ld32(obj + 0x258u);
        setReg(ctx, 3, vt);
        setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + slot))));
        return vt;
    };
    setReg(ctx, 18, menu);

    setReg(ctx, 4, menu);
    callAt(0x1AEF80u); // UpdateFlag14From17E428
    uint32_t text = 0;
    for (uint32_t i = 0; i < 6u; ++i)
    {
        setReg(ctx, 4, g.ld32(menu + 0x44u));
        setReg(ctx, 5, g.ld32(menu + 0x260u + 4u * i));
        text = callAt(0x1B25F0u); // SendTo_1B25F0
        g.st32(menu + 0x27Cu + 4u * i, text);
    }
    const auto tellOwner = [&](uint32_t obj) {
        setReg(ctx, 5, g.ld32(menu + 0x10u));
        const uint32_t vt = method(obj, 0xF8u);
        setReg(ctx, 6, g.ld32(vt + 0xFCu));
        callAt(g.ld32(vt + 0xFCu));
    };
    tellOwner(text);
    setReg(ctx, 4, g.ld32(menu + 0x44u));
    setReg(ctx, 5, g.ld32(menu + 0x278u));
    text = callAt(0x1B25F0u); // SendTo_1B25F0
    g.st32(menu + 0x294u, text);
    tellOwner(text);
    setReg(ctx, 4, g.ld32(0x339324u));
    g.st32(menu + 0x330u, callAt(0x1B44D0u)); // FindResource_1B44D0
    setReg(ctx, 4, g.ld32(0x339328u));
    g.st32(menu + 0x334u, callAt(0x1B44D0u));

    const uint32_t part = g.ld32(menu + 0x288u);
    const uint32_t vt = g.ld32(part + 0x258u);
    const uint32_t self = part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xD8u)));
    setReg(ctx, 17, self);
    setReg(ctx, 16, vt + 0xD8u);
    setReg(ctx, 4, g.ld32(menu + 0x44u));
    const uint32_t field = callAt(0x1B2B98u); // GetField210_1B2B98
    setReg(ctx, 3, g.ld32(vt + 0xDCu));
    setReg(ctx, 4, self);
    setReg(ctx, 5, field);
    callAt(g.ld32(vt + 0xDCu)); // part's slot +0xD8 (field)
    const uint32_t screen = g.ld32(0x33870Cu);
    const uint32_t view = g.ld32(screen + 0xCu);
    setReg(ctx, 4, view);
    setReg(ctx, 2, 1u);
    if (g.ld32(view + 0x88u) != 0)
    {
        setReg(ctx, 3, g.ld32(menu + 0x288u));
        g.st32(g.ld32(menu + 0x288u) + 0x28u, 1u);
    }
    else
    {
        setReg(ctx, 2, g.ld32(menu + 0x288u));
        g.st32(g.ld32(menu + 0x288u) + 0x28u, 0u);
    }
    setReg(ctx, 4, 1u);
    callAt(0x1AF560u); // Slots_1AF560
    const uint32_t slots = menu + 0x368u;
    setReg(ctx, 4, slots);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x30u);
    callAt(0x3124F4u); // memset(slots, 0, 0x30)
    setReg(ctx, 19, menu + 0x2A8u);
    for (uint32_t i = 0; i < 6u; ++i)
    {
        setReg(ctx, 16, i);
        setReg(ctx, 17, slots + 8u * i);
        setReg(ctx, 4, i);
        g.st32(slots + 8u * i, callAt(0x1B2300u)); // GetEntry_1B2300
    }
    setReg(ctx, 16, 6u);
    setReg(ctx, 17, slots + 0x30u);
    setReg(ctx, 4, g.ld32(menu + 0x35Cu));
    callAt(0x1BE938u); // LoadTwo_1BE938
    const uint32_t pos = g.ld32(menu + 0x288u);
    setReg(ctx, 2, pos);
    setReg(ctx, 5, g.ld32(menu + 0x338u));
    ctx->f[15] = g.ldf(pos + 0xCu);
    ctx->f[12] = g.ldf(pos);
    ctx->f[13] = g.ldf(pos + 4u);
    ctx->f[14] = g.ldf(pos + 8u);
    setReg(ctx, 4, g.ld32(menu + 0x364u));
    callAt(0x1BEAF8u); // SetIcon_1BEAF8
    setReg(ctx, 4, menu);
    callAt(0x1BE038u); // Update_1BE038
    const uint32_t names[3][2] = {{0x33930Cu, 0x2D0u}, {0x339310u, 0x2D4u}, {0x3392B8u, 0x2D8u}};
    for (const auto &n : names)
    {
        setReg(ctx, 5, 0u);
        setReg(ctx, 4, g.ld32(n[0]));
        const uint32_t hash = callAt(0x1F3648u); // HashNameNoCase_1F36B8
        if (n[1] == 0x2D8u)
            g.st32(menu + 0x328u, 0u);
        g.st32(menu + n[1], hash);
    }
    const uint32_t word = menu + 0x2A8u;
    setReg(ctx, 4, word);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 4u);
    callAt(0x3124F4u); // memset(word, 0, 4)
    const uint32_t list = g.ld32(menu + 0x28Cu);
    setReg(ctx, 6, list);
    setReg(ctx, 5, word);
    const uint32_t lvt = g.ld32(list + 0x258u);
    setReg(ctx, 2, lvt);
    setReg(ctx, 3, g.ld32(lvt + 0xD4u));
    setReg(ctx, 4, list + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(lvt + 0xD0u))));
    const uint32_t v0 = callAt(g.ld32(lvt + 0xD4u)); // part +0x28C's slot +0xD0 (word)
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ret(ctx, v0);
}
