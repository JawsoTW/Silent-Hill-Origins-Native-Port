// 0x10ADF8 Call2ED828Ex_10ADF8(): *0x6B4280 = 0x108A40, then *0x6B4284 = 0x108EB8, then *0x6B4288 = 0x10ADC8, then
// 0x2ED828(0x6B4280, 0x108EB8, 0x10ADC8); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10ADF8, Call2ED828Ex_10ADF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x6B4280u, 0x108A40u);
    g.st32(0x6B4284u, 0x108EB8u);
    g.st32(0x6B4288u, 0x10ADC8u);
    call(rdram, ctx, runtime, 0x2ED828u, {0x6B4280u, 0x108EB8u, 0x10ADC8u});
    retVoid(ctx);
}
