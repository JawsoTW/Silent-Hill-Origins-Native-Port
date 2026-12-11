// 0x1D2118 StartMode_339B30(): by the mode at 0x339B30: 1 -> the word at 0x339B14 = 0x6A0D38 and
// 0x1D2FF8(0x1D2018, 0); 2 -> the word at 0x339B14 = 0x6A0D48 and 0x1D3048(0x1D2018, 0); otherwise returns 2.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D2118, StartMode_339B30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int32_t mode = static_cast<int32_t>(g.ld32(0x339B30u));
    if (mode == 1)
    {
        g.st32(0x339B14u, 0x6A0D38u);
        call(rdram, ctx, runtime, 0x1D2FF8u, {0x1D2018u, 0u});
    }
    else if (mode == 2)
    {
        g.st32(0x339B14u, 0x6A0D48u);
        call(rdram, ctx, runtime, 0x1D3048u, {0x1D2018u, 0u});
    }
    else
    {
        setReg(ctx, 4, static_cast<uint32_t>(mode));
        ret(ctx, 2);
        return;
    }
    retVoid(ctx);
}
