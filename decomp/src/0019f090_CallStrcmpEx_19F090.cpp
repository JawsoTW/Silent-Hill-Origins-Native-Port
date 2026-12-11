// 0x19F090 CallStrcmpEx_19F090(): res = strcmp (0x31287C)(a0 as it came, 0x69A448), then returns res == 0 ? 1 : 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19F090, CallStrcmpEx_19F090, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 5, 0x69A448u);
    const uint32_t res = call(rdram, ctx, runtime, 0x31287Cu);
    ret(ctx, res == 0 ? 1u : 0u);
}
