// 0x2A3B58 ReleaseField58 (obj): returns 0x313170(obj->+0x58) and clears obj->+0x58 after the call
#include "decomp_d.h"

PS2X_DECOMP(0x2A3B58, ReleaseField58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t r = jal(rdram, ctx, runtime, 0x313170u, {g.ld32(obj + 0x58)});
    g.st32(obj + 0x58, 0);
    ret(ctx, r);
}
