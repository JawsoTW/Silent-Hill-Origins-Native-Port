// 0x1EE0A0 Call2EE858With33E7D0(obj): 0x2EE858(0x33E7D0); returns obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EE0A0, Call2EE858With33E7D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x2EE858u, {0x33E7D0u});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
