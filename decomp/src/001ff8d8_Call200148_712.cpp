// 0x1FF8D8 Call200148_712(): 0x200148(0x712, 0x1FF820).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF8D8, Call200148_712, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x200148u, {0x712u, 0x1FF820u});
    retVoid(ctx);
}
