// 0x1D9638 FindInList6F89E0(name): for each of the 32 words at 0x6F89E0 that is set, r = 0x2DD1E8(it, name); returns
// the first r that is not 0 (whole register), or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D9638, FindInList6F89E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t name = reg64(ctx, 4);
    for (uint32_t i = 0; i < 32; ++i)
    {
        const uint32_t entry = g.ld32(0x6F89E0u + i * 4u);
        setReg(ctx, 4, entry);
        if (entry == 0)
            continue;
        setReg64(ctx, 5, name);
        call(rdram, ctx, runtime, 0x2DD1E8u);
        if (reg64(ctx, 2) != 0)
        {
            retVoid(ctx);
            return;
        }
    }
    ret(ctx, 0);
}
