// 0x151548 ReleaseAll_151548(obj): for each of the 48 entries of 0xD8 bytes from obj + 0x54: its +0 = 0, and its
// handle at +0x88 is released (func_1EF2D8 (0x1EF2D8)(handle, 3)) when set and cleared
#include "ps2x_decomp.h"

PS2X_DECOMP(0x151548, ReleaseAll_151548, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t i = 0; i < 48; ++i)
    {
        const uint32_t handle = obj + 0xDC + 0xD8 * i;
        g.st32(handle - 0x88, 0);
        if (g.ld32(handle) != 0)
        {
            call(rdram, ctx, runtime, 0x1EF2D8u, {g.ld32(handle), 3});
            g.st32(handle, 0);
        }
    }
    setReg(ctx, 2, 0);
    retVoid(ctx);
}
