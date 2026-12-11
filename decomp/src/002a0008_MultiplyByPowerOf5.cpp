// 0x2A0008 MultiplyByPowerOf5 (x, n): big-number helper: x = 0x29FA48(x, 15625, 0) (times 5^6) while n >= 7, n -= 6 each time; then
// times the n-th entry of the table at 0x682C78 (5^n) unless n is 0; returns the result
#include "decomp_d.h"

PS2X_DECOMP(0x2A0008, MultiplyByPowerOf5, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    int64_t n = static_cast<int64_t>(reg64(ctx, 5));
    while (n >= 7)
    {
        setReg(ctx, 5, 0x3D09u);
        setReg(ctx, 6, 0);
        jal(rdram, ctx, runtime, 0x29FA48u);
        setReg64(ctx, 4, reg64(ctx, 2));
        n -= 6;
    }
    if (n == 0)
    {
        setReg64(ctx, 2, reg64(ctx, 4));
        retVoid(ctx);
        return;
    }
    setReg(ctx, 5, g.ld32(0x682C78u + (static_cast<uint32_t>(n - 1) << 2)));
    setReg(ctx, 6, 0);
    jal(rdram, ctx, runtime, 0x29FA48u);
    retVoid(ctx);
}
