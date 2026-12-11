// 0x126F90 CallVirtual38_126F90(obj): the virtual call at slot +0x38 of obj's vtable (obj->+0x34): the
// method (vtable->+0x3C) gets obj + the slot's this-adjustment (vtable->+0x38, 16 bits); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126F90, CallVirtual38_126F90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t vtable = g.ld32(obj + 0x34);
    const uint32_t method = g.ld32(vtable + 0x3C);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, static_cast<uint32_t>(delta));
    setReg(ctx, 6, method);
    setReg(ctx, 4, obj + static_cast<uint32_t>(delta));
    call(rdram, ctx, runtime, method);
    retVoid(ctx);
}
