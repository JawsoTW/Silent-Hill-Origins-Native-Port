// 0x1F0BD0 Create33E850(x): if there is already an object at 0x33E850 returns 0; else it becomes
// 0x1F0668(0x202160(0x282C), x) (allocates 0x282C bytes and builds it) and returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F0BD0, Create33E850, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 4);
    if (g.ld32(0x33E850u) != 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x202160u, {0x282Cu});
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, x);
    const uint32_t obj = call(rdram, ctx, runtime, 0x1F0668u);
    g.st32(0x33E850u, obj);
    ret(ctx, 1);
}
