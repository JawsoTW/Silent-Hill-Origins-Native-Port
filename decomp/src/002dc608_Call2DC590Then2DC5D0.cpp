// 0x2DC608 Call2DC590Then2DC5D0 (...): calls 0x2DC590, then 0x2DC5D0 (registers as the first left them); returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2DC608, Call2DC590Then2DC5D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x2DC590u);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2DC5D0u)), retVoid(ctx));
}
