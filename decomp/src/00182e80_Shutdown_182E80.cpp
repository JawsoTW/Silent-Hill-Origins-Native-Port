// 0x182E80 Shutdown_182E80(): with the object at 0x6C3BC0: when its +0 is set, func_296F28 (0x296F28)() and
// func_326798 (0x326798)(its +0x2C); else func_325A68 (0x325A68)(its +0x30); returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x182E80, Shutdown_182E80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sys = 0x6C3BC0u;
    if (g.ld32(sys) != 0)
    {
        call(rdram, ctx, runtime, 0x296F28u);
        call(rdram, ctx, runtime, 0x326798u, {g.ld32(sys + 0x2C)});
    }
    else
    {
        call(rdram, ctx, runtime, 0x325A68u, {g.ld32(sys + 0x30)});
    }
    ret(ctx, 1);
}
