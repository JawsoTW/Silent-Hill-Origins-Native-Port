// 0x12B680 IsBusy_12B680(obj): 1 when the virtual method at obj->+0x88 +0xB4 (on obj + 0x84) says so or
// obj->+0xD18 is set; else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12B680, IsBusy_12B680, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t vtable = g.ld32(obj + 0x88);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
    const uint32_t method = g.ld32(vtable + 0xB4);
    setReg(ctx, 3, vtable);
    setReg(ctx, 5, obj + 0x84);
    const uint32_t r = call(rdram, ctx, runtime, method, {obj + 0x84 + delta, obj + 0x84});
    ret(ctx, (r != 0 || g.ld32(obj + 0xD18) != 0) ? 1u : 0u);
}
