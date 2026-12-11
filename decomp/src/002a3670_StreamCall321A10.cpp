// 0x2A3670 StreamCall321A10 (obj, ...): calls 0x321A10 with obj->+0x38 in place of obj (the other arguments as they came) and
// returns what it returns
#include "decomp_d.h"

PS2X_DECOMP(0x2A3670, StreamCall321A10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x321A10u, {g.ld32(arg(ctx, 0) + 0x38)});
    retVoid(ctx); // v0: the callee's
}
