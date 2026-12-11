// 0x1672F0 SetPoint4C50(obj, f12, f13): obj->+0x50 = f12, obj->+0x4C = f13; with obj->+0x28 set:
// 0x225158(it, {f12, f13} on the stack) and returns what that returns, else returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1672F0, SetPoint4C50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float x = farg(ctx, 0), y = farg(ctx, 1);
    g.stf(obj + 0x50, x);
    const uint32_t target = g.ld32(obj + 0x28);
    g.stf(obj + 0x4C, y);
    if (target == 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0x20);
    g.stf(frame.at(0), x);
    g.stf(frame.at(4), y);
    call(rdram, ctx, runtime, 0x225158u, {target, frame.at(0)});
    retVoid(ctx);
}
