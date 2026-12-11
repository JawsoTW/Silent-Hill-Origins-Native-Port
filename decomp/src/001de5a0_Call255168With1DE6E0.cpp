// 0x1DE5A0 Call255168With1DE6E0(obj): for a non-null obj (whole register), 0x255168(obj, 0x1DE6E0 (a callback), 0);
// else returns at once (v0 untouched).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DE5A0, Call255168With1DE6E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) != 0)
    {
        setReg(ctx, 5, 0x1DE6E0u);
        setReg(ctx, 6, 0);
        call(rdram, ctx, runtime, 0x255168u);
    }
    retVoid(ctx);
}
