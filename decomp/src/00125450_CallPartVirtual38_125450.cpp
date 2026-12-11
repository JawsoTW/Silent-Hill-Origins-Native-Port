// 0x125450 CallPartVirtual38_125450(obj): the same virtual call (slot +0x38) on the part at obj + 0x44, whose
// vtable is at obj->+0x48; returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125450, CallPartVirtual38_125450, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t part = arg(ctx, 0) + 0x44;
    const uint32_t vtable = g.ld32(arg(ctx, 0) + 0x48);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
    const uint32_t method = g.ld32(vtable + 0x3C);
    setReg(ctx, 3, vtable);
    setReg(ctx, 5, static_cast<uint32_t>(delta));
    setReg(ctx, 2, method);
    setReg(ctx, 4, part + static_cast<uint32_t>(delta));
    call(rdram, ctx, runtime, method);
    retVoid(ctx);
}
