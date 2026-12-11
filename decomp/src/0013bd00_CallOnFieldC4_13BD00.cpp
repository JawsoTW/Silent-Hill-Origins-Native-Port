// 0x13BD00 CallOnFieldC4_13BD00(obj): func_255168 (0x255168)(obj->+0xC4, 0x13BCC0, 0); returns what that
// returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13BD00, CallOnFieldC4_13BD00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x255168u, {g.ld32(arg(ctx, 0) + 0xC4), 0x13BCC0u, 0});
    retVoid(ctx);
}
