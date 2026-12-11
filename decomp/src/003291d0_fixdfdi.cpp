// 0x3291D0 fixdfdi (double a): libgcc's __fixdfdi: a < 0 (0x1F7BF0(a, 0) < 0): -__fixunsdfdi(0 - a) (0x1F7660 = __subdf3,
// 0x329270 = __fixunsdfdi), else __fixunsdfdi(a). 64-bit registers all through
#include "decomp_d.h"

PS2X_DECOMP(0x3291D0, fixdfdi, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t a = reg64(ctx, 4);
    setReg64(ctx, 5, 0);
    jal(rdram, ctx, runtime, 0x1F7BF0u);
    if (static_cast<int64_t>(reg64(ctx, 2)) >= 0)
    {
        setReg64(ctx, 4, a);
        jal(rdram, ctx, runtime, 0x329270u);
        retVoid(ctx);
        return;
    }
    setReg64(ctx, 4, 0);
    setReg64(ctx, 5, a);
    jal(rdram, ctx, runtime, 0x1F7660u);
    setReg64(ctx, 4, reg64(ctx, 2));
    jal(rdram, ctx, runtime, 0x329270u);
    setReg64(ctx, 2, 0 - reg64(ctx, 2));
    retVoid(ctx);
}
