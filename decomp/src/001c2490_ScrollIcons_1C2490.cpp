// 0x1C2490 ScrollIcons_1C2490(obj, forward): scrolls the seven icons at +0x27C by one. Forward moves them down and
// fills the last one with the icon of list entry +0x26C + 3 (when below the count +0x270, else 0); backward moves
// them up and fills the first with entry +0x26C - 3 (when not negative, else 0). An entry's icon: walk the list
// at *(+0x260)+4 to that index, take its id (a missing entry reads word 0) and, when non-zero, look it up in the
// table at 0x338B2C (0x1902E0), read its icon 0x1F3648(+0x4C, 0) and release it (0x190318).
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C2490, ScrollIcons_1C2490, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), forward = arg(ctx, 1);
    Frame f(ctx, 0x90);
    {
        uint64_t q[16];
        std::memcpy(q, &ctx->r[16], 128);
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(0x80u - k * 0x10u), q[2 * k]);
            g.st64(f.at(0x88u - k * 0x10u), q[2 * k + 1]);
        }
        g.st64(f.at(0x0u), reg64(ctx, 31));
    }
    const uint32_t icons = obj + 0x27Cu;
    auto iconOf = [&](int32_t index) -> uint32_t
    {
        uint32_t node = g.ld32(g.ld32(obj + 0x260u) + 4u);
        for (int32_t n = 0; node != 0 && n != index; ++n)
            node = g.ld32(node + 4u);
        const uint32_t id = g.ld32(node); // with no such entry this reads word 0, as the game does
        if (id == 0)
            return 0;
        const uint32_t entry = call(rdram, ctx, runtime, 0x1902E0u, {g.ld32(0x338B2Cu), id});
        const uint32_t icon = call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(entry + 0x4Cu), 0});
        call(rdram, ctx, runtime, 0x190318u, {g.ld32(0x338B2Cu), id});
        return icon;
    };
    if (forward != 0)
    {
        for (uint32_t i = 0; i < 6; ++i)
            g.st32(icons + i * 4u, g.ld32(icons + i * 4u + 4u));
        const int32_t index = static_cast<int32_t>(g.ld32(obj + 0x26Cu)) + 3;
        if (index < static_cast<int32_t>(g.ld32(obj + 0x270u)))
            g.st32(icons + 0x18u, iconOf(index));
        else
            g.st32(icons + 0x18u, 0);
        setReg(ctx, 2, 6); // v0 keeps the loop's last constant
    }
    else
    {
        for (uint32_t i = 6; i > 0; --i)
            g.st32(icons + i * 4u, g.ld32(icons + i * 4u - 4u));
        const uint32_t first = g.ld32(obj + 0x26Cu);
        const int32_t index = static_cast<int32_t>(first) - 3;
        if (index < 0)
        {
            g.st32(icons, 0);
            setReg(ctx, 2, first);
        }
        else
        {
            g.st32(icons, iconOf(index));
            setReg(ctx, 2, icons);
        }
    }
    retVoid(ctx);
}
