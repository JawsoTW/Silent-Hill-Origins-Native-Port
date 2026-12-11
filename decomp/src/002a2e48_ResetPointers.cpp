// 0x2A2E48 ResetPointers (obj): 0 when 0x29CF40(obj) fails, else sets the words at +4, +8, +0xC, +0x10, +0x14 and +0x18 to
// obj->+0x1C and returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2A2E48, ResetPointers, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x29CF40u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t start = g.ld32(obj + 0x1C);
    for (uint32_t off : {0x8u, 0x18u, 0x14u, 0x10u, 0xCu, 0x4u})
        g.st32(obj + off, start);
    ret(ctx, obj);
}
