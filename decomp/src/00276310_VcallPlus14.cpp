// 0x276310 VcallPlus14(obj, ...): calls the virtual function at +0x28 of obj's vtable (first word) with the same
// arguments and returns its result + 0x14.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x276310, VcallPlus14, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t vtable = g.ld32(arg(ctx, 0));
    const uint32_t fn = g.ld32(vtable + 0x28u);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, fn);
    ret(ctx, call(rdram, ctx, runtime, fn) + 0x14u);
}
