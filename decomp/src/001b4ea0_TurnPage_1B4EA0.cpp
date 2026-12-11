// 0x1B4EA0 TurnPage_1B4EA0(obj, button): button 6 turns back a page (when page +0x264 >= 2), button 7 forward
// (while page < count +0x260); anything else goes to the default handler 0x1B8D00(obj). A turn stores the new page,
// asks 0x17E5F0(index of the page now shown, from 0) whether it is there, runs the virtual +0x120 (vtable +0x258,
// this adjusted by the halfword before each function pointer); when it is there, +0x118 and +0x110, ShowPage_1B5310(obj)
// and +0x268 = 0, else +0x268 = 1, Refresh_1B53D0(obj) and ResetBody_1B87E0(obj); then the virtual +0x128 with 2
// (back) or 3 (forward), and the page sound *0x6B43A0 / *0x6B43A8 plays (0x1FF460 on a stack pair {sound, 0})
// unless it is the null sound *0x701A70 or has no data.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B4EA0, TurnPage_1B4EA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40); // the sound pair at +0
    const uint32_t obj = arg(ctx, 0), button = arg(ctx, 1);
    const int32_t page = static_cast<int32_t>(g.ld32(obj + 0x264u));
    const bool back = button == 6, forward = button == 7;
    if (!(back && page >= 2) && !(forward && page < static_cast<int32_t>(g.ld32(obj + 0x260u))))
    {
        call(rdram, ctx, runtime, 0x1B8D00u, {obj});
        return retVoid(ctx);
    }
    auto virtualCall = [&](uint32_t slot) { // the method at vtable + slot (+ 4)
        const uint32_t vt = g.ld32(obj + 0x258u);
        setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + slot))));
        call(rdram, ctx, runtime, g.ld32(vt + slot + 4u));
    };
    g.st32(obj + 0x264u, static_cast<uint32_t>(back ? page - 1 : page + 1));
    const uint32_t shown = call(rdram, ctx, runtime, 0x17E5F0u, {static_cast<uint32_t>(back ? page - 2 : page)});
    virtualCall(0x120u);
    if (shown != 0)
    {
        virtualCall(0x118u);
        virtualCall(0x110u);
        call(rdram, ctx, runtime, 0x1B5310u, {obj});
        g.st32(obj + 0x268u, 0);
    }
    else
    {
        g.st32(obj + 0x268u, 1);
        call(rdram, ctx, runtime, 0x1B53D0u, {obj});
        call(rdram, ctx, runtime, 0x1B87E0u, {obj});
    }
    setReg(ctx, 5, back ? 2u : 3u);
    virtualCall(0x128u);
    const uint32_t sound = g.ld32(back ? 0x6B43A0u : 0x6B43A8u), none = g.ld32(0x701A70u);
    if (sound == none)
        return ret(ctx, none);
    if (g.ld32(sound) == 0)
        return ret(ctx, 0);
    g.st32(frame.at(0), sound);
    g.st32(frame.at(4), 0);
    call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    retVoid(ctx);
}
