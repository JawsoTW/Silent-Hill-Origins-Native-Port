// 0x1E3A70 SumSizes_1E3B20(obj): n = 0x1E3B18(obj); total = 0, and for i = 0..n-1 whose 0x1E3B38(obj, i) is 0 or 1:
// total += 8 + 0x1E3B20(obj, i) * 4. Returns total + 4. (n compared as the whole register.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E3A70, SumSizes_1E3B20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t a0 = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x1E3B18u);
    const int64_t n = static_cast<int64_t>(reg64(ctx, 2));
    uint32_t total = 0;
    for (uint32_t i = 0; static_cast<int64_t>(static_cast<int32_t>(i)) < n; ++i)
    {
        setReg64(ctx, 4, a0);
        setReg(ctx, 5, i);
        call(rdram, ctx, runtime, 0x1E3B38u);
        const uint64_t k = reg64(ctx, 2);
        setReg64(ctx, 4, a0);
        if (k == 0 || k == 1)
        {
            setReg(ctx, 5, i);
            call(rdram, ctx, runtime, 0x1E3B20u);
            total = total + 8u + (reg(ctx, 2) << 2);
        }
    }
    ret(ctx, total + 4u);
}
