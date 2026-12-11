// 0x2DDE28 FindKey16In6843A8 (key): the first of the 9 entries at 0x6843A8 whose 16-byte key equals key (0x2DF450), else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2DDE28, FindKey16In6843A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 0);
    for (uint32_t i = 0; i < 9; ++i)
    {
        const uint32_t at = 0x6843A8u + i * 4;
        if (jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(at), key}) == 0)
        {
            ret(ctx, g.ld32(at));
            return;
        }
    }
    ret(ctx, 0);
}
