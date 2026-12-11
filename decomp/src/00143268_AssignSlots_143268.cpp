// 0x143268 AssignSlots_143268(obj): *0x338480 = 0; with a scene *0x33870C whose +0xC and +0x28 are set: the
// level *0x33849C is clamped to the five-entry table at 0x690DA0, the nearest entry found, and the level moved to the
// entry below it when it is lower than that entry or the one above when higher (as the game has it); every node of
// the
// list *0x33847C (linked by +0xEC) gets +0x1A0 = 0 and +0x1C4 = 1, and each one with +0x100 set the next bit 1, 2, 4,
// .. in +0x19C; when the scene's +0xC->+0xC0 is 2 those nodes also get func_142E80 (0x142E80)(node, obj); last
// *0x338488 = *0x338484
#include "ps2x_decomp.h"

PS2X_DECOMP(0x143268, AssignSlots_143268, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t levels = frame.at(0);
    const uint32_t scene = g.ld32(0x33870Cu);
    g.st32(0x338480u, 0);
    if (scene == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t view = g.ld32(scene + 0xC);
    if (view == 0)
    {
        ret(ctx, scene);
        return;
    }
    if (g.ld32(scene + 0x28) == 0)
    {
        ret(ctx, 0x690000u); // set in the branch delay slot
        return;
    }
    for (uint32_t i = 0; i < 0x10; i += 8)
        g.stu64(levels + i, g.ldu64(0x690DA0u + i));
    g.st32(levels + 0x10, g.ld32(0x690DB0u));
    const auto level = [&](int32_t i) { return static_cast<int32_t>(g.ld32(levels + 4 * static_cast<uint32_t>(i))); };
    if (static_cast<int32_t>(g.ld32(0x33849Cu)) < level(0))
        g.st32(0x33849Cu, static_cast<uint32_t>(level(0)));
    if (level(4) < static_cast<int32_t>(g.ld32(0x33849Cu)))
        g.st32(0x33849Cu, static_cast<uint32_t>(level(4)));
    const int32_t now = static_cast<int32_t>(g.ld32(0x33849Cu));
    int32_t best = 9999999, nearest = -1;
    for (int32_t i = 0; i < 5; ++i)
    {
        int32_t d = level(i) - now;
        if (d < 0)
            d = -d;
        if (d < best)
        {
            best = d;
            nearest = i;
        }
    }
    const int32_t at = static_cast<int32_t>(g.ld32(0x33849Cu));
    if (at < level(nearest))
        g.st32(0x33849Cu, static_cast<uint32_t>(level(nearest - 1)));
    else if (level(nearest) < at)
        g.st32(0x33849Cu, static_cast<uint32_t>(level(nearest + 1)));
    uint32_t bit = 1;
    for (uint32_t node = g.ld32(0x33847Cu); node != 0; node = g.ld32(node + 0xEC))
    {
        const uint32_t active = g.ld32(node + 0x100);
        g.st32(node + 0x1A0, 0);
        g.st32(node + 0x1C4, 1);
        if (active != 0)
        {
            g.st32(node + 0x19C, bit);
            bit <<= 1;
        }
    }
    // a3, t0-t3 are left as the level search had them: the callee below sees them
    setReg(ctx, 7, 5);
    setReg(ctx, 8, static_cast<uint32_t>(best));
    setReg(ctx, 9, 0x340000u);
    setReg(ctx, 10, static_cast<uint32_t>(nearest));
    setReg(ctx, 11, static_cast<uint32_t>(now));
    if (g.ld32(view + 0xC0) == 2)
    {
        for (uint32_t node = g.ld32(0x33847Cu); node != 0; node = g.ld32(node + 0xEC))
        {
            if (g.ld32(node + 0x100) != 0)
                call(rdram, ctx, runtime, 0x142E80u, {node, obj});
        }
    }
    g.st32(0x338488u, g.ld32(0x338484u));
    ret(ctx, 0x340000u);
}
