// 0x1AB768 Destroy_1AB768(obj, flags): vtable 0x69B6D8 at +0, and obj is freed (0x2022E0) for flags bit 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AB768, Destroy_1AB768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1) & 1u;
    setReg(ctx, 5, flags);
    g.st32(obj, 0x69B6D8u);
    setReg(ctx, 2, 0x69B6D8u);
    if (flags)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
