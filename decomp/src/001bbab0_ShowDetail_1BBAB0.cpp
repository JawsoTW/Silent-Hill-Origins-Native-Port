// 0x1BBAB0 ShowDetail_1BBAB0(menu): clears the detail words +0x2F0..+0x304; with items (+0x324) it releases the old
// entry +0x398 (0x190338(*0x338B2C, it) and 0x2022E0), takes the selected item's entry 0x206D58(item, 0) into
// +0x398 and its details 0x18D538(*0x338B2C, entry): two text ids (0x1F3648 of its +0x4C and +0x58) to +0x2C8/
// +0x2CC and its words +0x70/+0x74/+0x78/+0x7C/+0x80/+0x9C to +0x2F0..+0x304 (+0x7C only for kind 5 in mode 1
// at *0x3384D8); without items +0x2C8/+0x2CC are cleared. Then 0x1BE4B0(menu).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BBAB0, ShowDetail_1BBAB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint32_t kMenus = 0x338B2Cu;
    for (uint32_t off = 0x300u; off >= 0x2F0u; off -= 4u)
        g.st32(menu + off, 0);
    g.st32(menu + 0x304u, 0);
    const int32_t items = static_cast<int32_t>(g.ld32(menu + 0x324u));
    setReg(ctx, 2, static_cast<uint32_t>(items));
    setReg(ctx, 3, 0xFFFFFFFFu);
    if (items <= 0)
    {
        g.st32(menu + 0x2C8u, 0);
        g.st32(menu + 0x2CCu, 0);
        call(rdram, ctx, runtime, 0x1BE4B0u, {menu});
        retVoid(ctx);
        return;
    }
    const uint32_t old = g.ld32(menu + 0x398u);
    if (old != 0)
    {
        call(rdram, ctx, runtime, 0x190338u, {g.ld32(kMenus), old});
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(menu + 0x398u)});
        g.st32(menu + 0x398u, 0);
    }
    uint32_t node = g.ld32(g.ld32(menu + 0x2DCu) + 4u);
    if (node != 0)
    {
        const uint32_t sel = g.ld32(menu + 0x320u);
        for (uint32_t i = 0; i != sel; ++i)
        {
            node = g.ld32(node + 4u);
            if (node == 0)
                break;
        }
    }
    const uint32_t entry = call(rdram, ctx, runtime, 0x206D58u, {g.ld32(node), 0});
    g.st32(menu + 0x398u, entry);
    const uint32_t info = call(rdram, ctx, runtime, 0x18D538u, {g.ld32(kMenus), entry});
    g.st32(menu + 0x2C8u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(info + 0x4Cu), 0}));
    g.st32(menu + 0x2CCu, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(info + 0x58u), 0}));
    g.st32(menu + 0x2F0u, g.ld32(info + 0x70u));
    g.st32(menu + 0x2F4u, g.ld32(info + 0x74u));
    g.st32(menu + 0x2F8u, g.ld32(info + 0x78u));
    const bool showCount = g.ld32(0x3384D8u) != 1u || g.ld32(info + 0x44u) == 5u;
    g.st32(menu + 0x2FCu, showCount ? g.ld32(info + 0x7Cu) : 0u);
    g.st32(menu + 0x300u, g.ld32(info + 0x80u));
    g.st32(menu + 0x304u, g.ld32(info + 0x9Cu));
    setReg(ctx, 2, g.ld32(info + 0x80u));
    setReg(ctx, 3, g.ld32(info + 0x9Cu));
    call(rdram, ctx, runtime, 0x1BE4B0u, {menu});
    retVoid(ctx);
}
