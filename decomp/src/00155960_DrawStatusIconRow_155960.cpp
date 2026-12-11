// 0x155960 DrawStatusIconRow(ui, slots, icons, sizes, visible, node, count*, withText, alpha (stack), 3 more stack
// words, f12): draws the row of up to five item icons around the current one with DrawStatusIcon (0x155ED8).
// slots[i] picks the icon (icons is 8 bytes an entry, the first word pointing at the icon), sizes[i] the size (f13).
// visible == 0 draws nothing. With *count == 1 only the middle icon (slot 2) is drawn, else up to two items before
// it (node->prev chain at +8, slots 1, 0) and two after it (node->next at +4, slots 3, 4), then the middle one,
// twice, as the game does. With withText == 1 each drawn slot also gets its item's count (item+0x64, "%d" from
// 0x692958) or, for 999999, the string of hash 0x692968 ("%s" 0x692960), in the current font
// ([[0x339168]+0x144], GetCurrent702D34) at the slot's spot from the table at 0x692A08 plus (3, -5) + its +0xC,
// size 7 (8 for the middle one), colour white at alpha.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x155960, DrawStatusIconRow, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t ui = reg64(ctx, 4), withText = reg64(ctx, 11);
    const uint32_t slots = arg(ctx, 1), icons = arg(ctx, 2), sizes = arg(ctx, 3), node = arg(ctx, 5);
    const uint32_t countAt = arg(ctx, 6);
    const uint32_t entrySp = static_cast<uint32_t>(reg64(ctx, 29));
    const float scale = ctx->f[12];
    const Frame frame(ctx, 0x170);
    const auto F = [&](uint32_t off) { return frame.at(off); };
    const int saves[11][2] = {{22, 0xF0}, {23, 0xE0}, {30, 0xD0}, {16, 0x150}, {17, 0x140}, {18, 0x130},
                              {19, 0x120}, {20, 0x110}, {21, 0x100}, {31, 0xC0}, {0, 0}};
    for (int k = 0; k < 10; ++k)
        std::memcpy(mem(rdram, F(static_cast<uint32_t>(saves[k][1]))), &ctx->r[saves[k][0]],
                    saves[k][0] == 31 ? 8 : 16);
    g.stf(F(0x160), ctx->f[20]);
    const auto finish = [&]() {
        for (int k = 0; k < 10; ++k)
            std::memcpy(&ctx->r[saves[k][0]], mem(rdram, F(static_cast<uint32_t>(saves[k][1]))),
                        saves[k][0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(F(0x160));
        retVoid(ctx);
    };
    const uint32_t alpha = g.ld8(entrySp);
    g.st32(F(0xB0), slots);
    g.st32(F(0xB4), sizes);
    g.st32(F(0xBC), node);
    g.st32(F(0xB8), alpha);
    setReg(ctx, 2, alpha);
    if (reg64(ctx, 8) == 0) // not visible
        return finish();

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4], &t1 = r[5], &t2 = r[6], &t3 = r[7];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
    };
    reload();
    constexpr uint32_t kDrawIcon = 0x155ED8u, kMemset = 0x3124F4u, kSprintf = 0x314E00u, kHashName = 0x1F3648u;
    constexpr uint32_t kDrawText = 0x2172B0u, kSpots = 0x692A08u, kNone = 999999u;
    const auto memset0 = [&](uint32_t at, uint32_t n) {
        a0 = sext(at);
        a1 = 0;
        a2 = n;
        callAt(kMemset);
    };
    // one icon: slot picks the icon and size; the stack words go in t1-t3 for the middle icon, else 0
    const auto drawIcon = [&](uint32_t slot, uint32_t at, uint32_t flag, bool middle) {
        g.st32(F(0), flag); // the ninth argument
        a0 = ui;
        a2 = slot;
        a3 = alpha;
        t0 = withText;
        ctx->f[12] = scale;
        ctx->f[13] = g.ldf(sizes + at * 4u);
        t1 = middle ? sext(g.ld32(entrySp + 8u)) : 0;
        t2 = middle ? sext(g.ld32(entrySp + 0x10u)) : 0;
        t3 = middle ? sext(g.ld32(entrySp + 0x18u)) : 0;
        a1 = sext(g.ld32(g.ld32(icons + g.ld32(slots + at * 4u) * 8u)));
        callAt(kDrawIcon);
    };
    const auto currentFont = [&]() {
        a1 = sext(g.ld32(0x339168u));
        a0 = sext(g.ld32(static_cast<uint32_t>(a1) + 0x144u));
        callAt(0x216EA0u); // GetCurrent702D34
        return reg64(ctx, 2);
    };
    // the count text of one item into text: "%d", or the string of a hash for 999999
    const auto formatCount = [&](uint32_t text, uint32_t value, bool none) {
        if (!none)
        {
            a2 = sext(value);
            a1 = 0x692958u;
            a0 = sext(text);
            callAt(kSprintf);
        }
        else
        {
            a0 = 0x692968u;
            a1 = 0;
            callAt(kHashName);
            a1 = 0x692960u;
            a2 = reg64(ctx, 2);
            a0 = sext(text);
            callAt(kSprintf);
        }
    };
    // the text at a slot's spot {x, y, -, h}: (x + 3, y + h - 5)
    const auto drawText = [&](uint64_t font, uint32_t text, uint32_t pos, uint32_t colour, uint32_t spot,
                              float size) {
        memset0(pos, 8u);
        // PS2RECOMP-QUIRK: add.s / sub.s with host float rules
        const float y = sub_s(add_s(g.ldf(spot + 4u), g.ldf(spot + 0xCu)), 5.0f);
        g.stf(pos, add_s(g.ldf(spot), 3.0f));
        g.stf(pos + 4u, y);
        ctx->f[0] = y;
        ctx->f[12] = size;
        a0 = font;
        a1 = sext(text);
        a2 = sext(pos);
        a3 = sext(colour);
        callAt(kDrawText);
    };

    if (g.ld32(countAt) == 1) // only the middle icon
    {
        drawIcon(2u, 2u, 1u, true);
        if (withText != 1)
            return finish();
        const uint32_t value = g.ld32(g.ld32(node) + 0x64u);
        const uint64_t font = currentFont();
        const uint32_t colour = F(0x10), text = F(0x20), pos = F(0x40);
        memset0(colour, 4u);
        g.st8(colour + 2u, 0xFFu);
        g.st8(colour, 0xFFu);
        g.st8(colour + 1u, 0xFFu);
        g.st8(colour + 3u, static_cast<uint8_t>(alpha));
        memset0(text, 0x14u);
        formatCount(text, value, g.ld32(g.ld32(node) + 0x60u) == kNone);
        drawText(font, text, pos, colour, kSpots + 0x20u, 8.0f);
        return finish();
    }

    const uint32_t shown = F(0x10), values = F(0x50); // per slot: drawn, and the item's count
    memset0(shown, 0x14u);
    memset0(values, 0x14u);
    int32_t slot = 1;
    for (uint32_t n = g.ld32(node + 8u); n != 0 && slot >= 0; n = g.ld32(n + 8u), --slot) // items before
    {
        g.st32(shown + static_cast<uint32_t>(slot) * 4u, 1u);
        g.st32(values + static_cast<uint32_t>(slot) * 4u, g.ld32(g.ld32(n) + 0x64u));
        drawIcon(static_cast<uint32_t>(slot), static_cast<uint32_t>(slot), 0u, false);
    }
    slot = 3;
    for (uint32_t n = g.ld32(node + 4u); n != 0 && slot < 5; n = g.ld32(n + 4u), ++slot) // items after
    {
        g.st32(shown + static_cast<uint32_t>(slot) * 4u, 1u);
        g.st32(values + static_cast<uint32_t>(slot) * 4u, g.ld32(g.ld32(n) + 0x64u));
        drawIcon(static_cast<uint32_t>(slot), static_cast<uint32_t>(slot), 0u, false);
    }
    drawIcon(2u, 2u, 1u, true);
    g.st32(shown + 8u, 1u);
    g.st32(values + 8u, g.ld32(g.ld32(node) + 0x64u));
    drawIcon(2u, 2u, 1u, true); // the middle one again
    if (withText != 1)
        return finish();

    const uint32_t colour = F(0x70), text = F(0x80), pos = F(0xA0);
    memset0(colour, 4u);
    g.st8(colour + 2u, 0xFFu);
    g.st8(colour + 3u, static_cast<uint8_t>(alpha));
    g.st8(colour, 0xFFu);
    g.st8(colour + 1u, 0xFFu);
    const uint64_t font = currentFont();
    for (uint32_t i = 0; i < 5; ++i)
    {
        if (g.ld32(shown + i * 4u) == 0)
            continue;
        memset0(text, 0x14u);
        formatCount(text, g.ld32(values + i * 4u), g.ld32(values + i * 4u) == kNone);
        drawText(font, text, pos, colour, kSpots + i * 16u, i == 2 ? 8.0f : 7.0f);
    }
    setReg(ctx, 2, 0u); // the loop's last slti
    finish();
}
