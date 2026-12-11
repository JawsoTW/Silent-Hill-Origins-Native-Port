// 0x2ED328 Init70E818With2DB230 (...): returns 0x2DB230(0x70E818) (a static object), the other arguments unchanged
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2ED328, Init70E818With2DB230, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2DB230u, {0x70E818u})), retVoid(ctx));
}
