// 0x17B8F0 CallAppendNodeB4_17B8F0(): AppendNodeB4 (0x17B918)(a0 as it came, a1 as it came); returns what that
// returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B8F0, CallAppendNodeB4_17B8F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x17B918u);
    retVoid(ctx);
}
