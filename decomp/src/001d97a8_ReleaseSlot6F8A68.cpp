// 0x1D97A8 ReleaseSlot6F8A68(value): finds value (whole register) among the 64 pairs {value, used} of the table at
// 0x6F8A68; for the first match, 0x2E1E70(value, 0) and its used word = 0. Returns 0 when there is none.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D97A8, ReleaseSlot6F8A68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t value = reg64(ctx, 4);
    setReg64(ctx, 6, value);
    for (uint32_t i = 0; i < 64; ++i)
    {
        const uint32_t v = g.ld32(0x6F8A68u + i * 8u);
        if (sext(v) == value)
        {
            setReg(ctx, 3, 0x6F8A68u + i * 8u);
            setReg(ctx, 4, v);
            setReg(ctx, 5, 0);
            call(rdram, ctx, runtime, 0x2E1E70u);
            g.st32(0x6F8A6Cu + i * 8u, 0);
            retVoid(ctx);
            return;
        }
    }
    setReg(ctx, 5, 64);
    ret(ctx, 0);
}
