// 0x19A1F0 StopSoundFor_19A1F0(obj, msg): a message whose first word is obj's +0x48, +0x50, +0x60 or +0x58 sends a
// message to the matching sound handle at 0x6F8110, 0x6F8118, 0x6F8128 or 0x6F8120: {handle, obj + 0x40} on the
// stack goes to NotifyAndRelease (0x1FF460), unless the handle is the null one at 0x701A70 or empty. v0 on the
// other returns is what the game leaves there.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19A1F0, StopSoundFor_19A1F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), what = g.ld32(arg(ctx, 1));
    const Frame frame(ctx, 0x20);
    uint32_t slot;
    if (what == g.ld32(obj + 0x48))
        slot = 0x6F8110u;
    else if (what == g.ld32(obj + 0x50))
        slot = 0x6F8118u;
    else if (what == g.ld32(obj + 0x60))
        slot = 0x6F8128u;
    else if (const uint32_t last = g.ld32(obj + 0x58); what == last)
        slot = 0x6F8120u;
    else
        return ret(ctx, last);
    const uint32_t handle = g.ld32(slot), none = g.ld32(0x701A70u), pair = frame.at(0);
    g.st32(pair + 4, obj + 0x40);
    g.st32(pair, handle);
    if (handle == none)
        return ret(ctx, none);
    if (g.ld32(handle) == 0)
        return ret(ctx, 0u);
    call(rdram, ctx, runtime, 0x1FF460u, {pair});
    retVoid(ctx);
}
