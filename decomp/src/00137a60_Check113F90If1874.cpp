// 0x137A60 Check113F90If1874(obj): 0 when obj->+0x1874 is 0; else 1 when 0x113F90(the word at 0x33830C) returns
// non-zero (all 64 bits), else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x137A60, Check113F90If1874, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x1874) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x113F90u, {g.ld32(0x33830Cu)});
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
