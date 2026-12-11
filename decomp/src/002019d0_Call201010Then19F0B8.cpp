// 0x2019D0 Call201010Then19F0B8(a, b, c): r = 0x201010(a, b, c, 0x6A39F8), then 0x19F0B8() (registers as the first
// call left them); returns r.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2019D0, Call201010Then19F0B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 7, 0x6A39F8u);
    const uint32_t result = call(rdram, ctx, runtime, 0x201010u);
    call(rdram, ctx, runtime, 0x19F0B8u);
    ret(ctx, result);
}
