// 0x14B7A0 CallWithFields50Hook_14B7A0(obj): func_1497A0 (0x1497A0)(obj->+0x54, obj->+0x50, 0x14B6C0,
// obj + 0x58, 0); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14B7A0, CallWithFields50Hook_14B7A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 8, 0);
    setReg(ctx, 4, g.ld32(obj + 0x54));
    setReg(ctx, 5, g.ld32(obj + 0x50));
    setReg(ctx, 6, 0x14B6C0u);
    setReg(ctx, 7, obj + 0x58);
    call(rdram, ctx, runtime, 0x1497A0u);
    retVoid(ctx);
}
