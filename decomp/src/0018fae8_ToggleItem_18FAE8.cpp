// 0x18FAE8 ToggleItem_18FAE8(menu, item): for an item of kind 0xF (+0x54, +0x50 clear) flips its flag +0x68 and passes
// it to SetHeld_137AC8 (0x137AC8)(Addr6F8948 (0x1D8030)->+0x14, flag) (returns 0 when that is null). For the items
// menu->+0xD4 / +0xD8 it plays the sound ref 0x6B46F8 / 0x6B4700 (flag clear / set), or 0x6B4720 / 0x6B4728, when it
// is not the empty ref 0x701A70 and is live (NotifyAndRelease 0x1FF460 on a stack pair). Returns 1 when handled.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18FAE8, ToggleItem_18FAE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), item = arg(ctx, 1);
    const int64_t item64 = static_cast<int64_t>(reg64(ctx, 5));
    const Frame frame(ctx, 0x40);
    const auto play = [&](uint32_t holder) {
        const uint32_t ref = g.ld32(holder);
        setReg(ctx, 4, 0x700000u);
        setReg(ctx, 5, ref);
        if (ref == g.ld32(0x701A70u) || g.ld32(ref) == 0)
            return;
        g.st32(frame.at(0), ref);
        g.st32(frame.at(4), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0), ref});
    };
    const auto sext = [](uint32_t v) { return static_cast<int64_t>(static_cast<int32_t>(v)); };
    if (g.ld32(item + 0x50) == 0 && g.ld32(item + 0x54) == 0xF)
    {
        const uint32_t holder = call(rdram, ctx, runtime, 0x1D8030u);
        const uint32_t target = g.ld32(holder + 0x14);
        if (target == 0)
            return ret(ctx, 0u);
        const uint32_t flag = g.ld32(item + 0x68) ^ 1u;
        g.st32(item + 0x68, flag);
        call(rdram, ctx, runtime, 0x137AC8u, {target, flag});
        return ret(ctx, 1u);
    }
    if (item64 == sext(g.ld32(menu + 0xD4)))
    {
        play(g.ld32(item + 0x68) != 0 ? 0x6B4700u : 0x6B46F8u);
        return ret(ctx, 1u);
    }
    if (item64 == sext(g.ld32(menu + 0xD8)))
    {
        play(g.ld32(item + 0x68) != 0 ? 0x6B4728u : 0x6B4720u);
        return ret(ctx, 1u);
    }
    ret(ctx, 0u);
}
