// 0x18F520 SelectItem_18F520(menu, item): makes item the menu's current one (+0x6C; the one before goes to +0x70) and
// keeps the last item of kind 2 / 3 (+0x50) in +0x74 / +0x78; choosing the current item again, a null item or one of
// type 0x11 (+0x54) drops the current one. Then plays the sound ref 0x6CBD80 (when not the empty ref 0x701A70 and
// live: NotifyAndRelease 0x1FF460 on the stack pair {ref, current}) and returns 1; returns 0 at once while 0x3384D8
// is 1 (not for a null item). Items of other kinds only play the sound.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18F520, SelectItem_18F520, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), item = arg(ctx, 1);
    const int64_t item64 = static_cast<int64_t>(reg64(ctx, 5));
    const Frame frame(ctx, 0x20);
    const auto sext = [](uint32_t v) { return static_cast<int64_t>(static_cast<int32_t>(v)); };
    // the current item becomes the previous one, item the current one
    const auto makeCurrent = [&] {
        const uint32_t before = g.ld32(menu + 0x6C);
        g.st32(menu + 0x6C, item);
        g.st32(menu + 0x70, before);
    };
    const auto dropCurrent = [&] {
        const uint32_t current = g.ld32(menu + 0x6C);
        if (current != 0 && static_cast<int32_t>(g.ld32(current + 0x50)) == 3)
            g.st32(menu + 0x78, current);
        g.st32(menu + 0x74, 0);
        g.st32(menu + 0x70, g.ld32(menu + 0x6C));
        g.st32(menu + 0x6C, 0);
    };
    if (item64 == 0 || (setReg(ctx, 4, 1), false))
        dropCurrent();
    else if (g.ld32(0x3384D8u) == 1)
        return ret(ctx, 0u);
    else if (g.ld32(item + 0x54) == 0x11)
        dropCurrent();
    else
    {
        const int32_t kind = static_cast<int32_t>(g.ld32(item + 0x50));
        if (kind == 2 || kind == 3)
        {
            const uint32_t keep = kind == 2 ? 0x74u : 0x78u, other = kind == 2 ? 0x78u : 0x74u;
            const uint32_t current = g.ld32(menu + 0x6C);
            if (sext(current) == item64)
            {
                g.st32(menu + 0x70, current);
                g.st32(menu + keep, current);
                g.st32(menu + 0x6C, 0);
            }
            else if (current == 0)
                makeCurrent();
            else
            {
                // the current item is kept in its own kind's slot
                g.st32(menu + (static_cast<int32_t>(g.ld32(current + 0x50)) == 2 ? 0x74u : 0x78u), current);
                (void)other;
                makeCurrent();
            }
        }
    }
    const uint32_t empty = g.ld32(0x701A70u), ref = g.ld32(0x6CBD80u);
    const uint32_t current = g.ld32(menu + 0x6C);
    setReg(ctx, 4, empty);
    setReg(ctx, 5, ref);
    if (ref != empty && g.ld32(ref) != 0)
    {
        g.st32(frame.at(0), ref);
        g.st32(frame.at(4), current);
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0), ref});
    }
    ret(ctx, 1u);
}
