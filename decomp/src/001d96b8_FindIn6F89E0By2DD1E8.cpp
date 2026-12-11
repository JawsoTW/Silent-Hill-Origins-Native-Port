// 0x1D96B8 FindIn6F89E0By2DD1E8(key): the index of the first of the 32 entries of the table at 0x6F89E0 that is set
// and for which 0x2DD1E8(entry, key) is not 0 (whole register); -1 when there is none.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D96B8, FindIn6F89E0By2DD1E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t key = reg64(ctx, 4);
    for (uint32_t i = 0; i < 32; ++i)
    {
        const uint32_t e = g.ld32(0x6F89E0u + i * 4u);
        setReg(ctx, 4, e);
        if (e == 0)
            continue;
        setReg64(ctx, 5, key);
        call(rdram, ctx, runtime, 0x2DD1E8u);
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, i);
            return;
        }
    }
    ret(ctx, 0xFFFFFFFFu);
}
