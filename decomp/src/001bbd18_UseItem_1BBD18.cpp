// 0x1BBD18 UseItem_1BBD18(menu): takes the selected item (+0x320 along the list +0x2DC; read from address 0 when
// there is none, as the game does), its entry 0x206DE0(item, 0), and asks 0x18F138(*0x338B2C, &item) whether it
// can be used. No: the handle *0x6B43C0 goes through 0x1FF460 (unless the global *0x701A70 or empty), the menu's
// box +0x280 shows message *0x339318 (method +0xB8/+0xBC) and +0x328 = 1. Yes: item kind (+0x50) 0 =
// 0x1AFB78(*0x339168, 1, 1); kind 1 with +0x54 = 2 releases the handle *0x6B4470 the same way. When the item word
// came back 0, 0x1BBC00(menu, entry); then the entry is freed (0x2022E0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BBD18, UseItem_1BBD18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    Frame f(ctx, 0x70);
    g.st64(f.at(0x20u), reg64(ctx, 31)); // the prologue's saves, which 0x18F138 and 0x1FF460 see next to the item
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x60u, 0x50u, 0x40u, 0x30u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
    }
    uint32_t node = g.ld32(g.ld32(menu + 0x2DCu) + 4u);
    if (node != 0)
    {
        const uint32_t sel = g.ld32(menu + 0x320u);
        uint32_t i = 0;
        while (i != sel)
        {
            node = g.ld32(node + 4u);
            ++i;
            if (node == 0)
                break;
        }
        setReg(ctx, 3, i);
    }
    else
        setReg(ctx, 3, 0);
    const uint32_t item = g.ld32(node);
    const uint32_t itemAt = f.at(0x10u);
    g.st32(itemAt, item);
    const uint32_t entry = call(rdram, ctx, runtime, 0x206DE0u, {item, 0});
    const uint32_t used = g.ld32(itemAt);
    const uint32_t useKind = g.ld32(used + 0x54u);
    const uint32_t kind = g.ld32(used + 0x50u);
    auto release = [&](uint32_t handleAt)
    {
        const uint32_t h = g.ld32(handleAt);
        setReg(ctx, 5, h);
        if (h == g.ld32(0x701A70u) || g.ld32(h) == 0)
            return;
        g.st32(f.at(0), h);
        g.st32(f.at(4u), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
    };
    if (call(rdram, ctx, runtime, 0x18F138u, {g.ld32(0x338B2Cu), itemAt}) == 0)
    {
        release(0x6B43C0u);
        const uint32_t box = g.ld32(menu + 0x280u);
        const uint32_t vt = g.ld32(box + 0x258u);
        const uint32_t fn = g.ld32(vt + 0xBCu);
        call(rdram, ctx, runtime, fn, {box + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xB8u))), g.ld32(0x339318u), fn, box});
        g.st32(menu + 0x328u, 1);
    }
    else if (kind == 0)
    {
        call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 1, 1});
    }
    else if (kind == 1 && useKind == 2)
    {
        release(0x6B4470u);
    }
    if (g.ld32(itemAt) == 0)
        call(rdram, ctx, runtime, 0x1BBC00u, {menu, entry});
    if (entry == 0)
    {
        if (g.ld32(itemAt) != 0)
            ret(ctx, g.ld32(itemAt));
        else
            retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x2022E0u, {entry});
    retVoid(ctx);
}
