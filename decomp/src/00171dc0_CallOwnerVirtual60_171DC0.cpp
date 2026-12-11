// 0x171DC0 CallOwnerVirtual60_171DC0(handle): owner = handle->+0; when owner->+0xE4 is set, the virtual
// call at slot +0x60 of owner's vtable (owner->+0x34) on owner; returns what that returns (v0 = 0 when +0xE4 is 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x171DC0, CallOwnerVirtual60_171DC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = g.ld32(arg(ctx, 0));
    setReg(ctx, 6, owner);
    const uint32_t on = g.ld32(owner + 0xE4);
    setReg(ctx, 2, on);
    if (on != 0)
    {
        const uint32_t vtable = g.ld32(owner + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x60));
        const uint32_t method = g.ld32(vtable + 0x64);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        setReg(ctx, 4, owner + static_cast<uint32_t>(delta));
        call(rdram, ctx, runtime, method);
    }
    retVoid(ctx);
}
