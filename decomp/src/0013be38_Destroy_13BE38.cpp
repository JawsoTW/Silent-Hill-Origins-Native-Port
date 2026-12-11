// 0x13BE38 Destroy_13BE38(obj, flags): a deleting destructor: obj->+0x4 (its vtable) = 0x68F600, then
// func_2022E0 (0x2022E0)(obj, 1) (frees it) when bit 0 of flags is set; returns 0x68F600 when not
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13BE38, Destroy_13BE38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0x68F600u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1);
    g.st32(arg(ctx, 0) + 0x4, 0x68F600u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
