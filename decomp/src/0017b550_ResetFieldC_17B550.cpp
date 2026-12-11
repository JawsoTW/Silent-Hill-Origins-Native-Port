// 0x17B550 ResetFieldC_17B550(unused, obj): when obj->+0xC is set, func_2052A8 (0x2052A8)(it, 0, 0); returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B550, ResetFieldC_17B550, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t it = g.ld32(arg(ctx, 1) + 0xC);
    setReg(ctx, 4, it);
    setReg(ctx, 5, 0);
    if (it != 0)
        call(rdram, ctx, runtime, 0x2052A8u, {it, 0, 0});
    ret(ctx, 1);
}
