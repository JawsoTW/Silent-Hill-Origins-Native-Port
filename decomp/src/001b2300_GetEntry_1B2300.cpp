// 0x1B2300 GetEntry_1B2300(i): the table at *0x33916C (made by 0x1AF560(1) when missing), entry i.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B2300, GetEntry_1B2300, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0);
    if (g.ld32(0x33916Cu) == 0)
        call(rdram, ctx, runtime, 0x1AF560u, {1});
    const uint32_t at = (i << 2) + g.ld32(0x33916Cu);
    setReg(ctx, 3, at);
    ret(ctx, g.ld32(at));
}
