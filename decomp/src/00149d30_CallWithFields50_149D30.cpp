// 0x149D30 CallWithFields50_149D30(obj): func_1497A0 (0x1497A0)(obj->+0x54, obj->+0x50, obj->+0x58,
// obj->+0x5C, 0); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x149D30, CallWithFields50_149D30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 2, reg64(ctx, 4));
    setReg64(ctx, 8, 0);
    setReg(ctx, 7, g.ld32(obj + 0x5C));
    setReg(ctx, 4, g.ld32(obj + 0x54));
    setReg(ctx, 5, g.ld32(obj + 0x50));
    setReg(ctx, 6, g.ld32(obj + 0x58));
    call(rdram, ctx, runtime, 0x1497A0u);
    retVoid(ctx);
}
