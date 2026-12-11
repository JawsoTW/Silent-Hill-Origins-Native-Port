// 0x167198 CallOnField24_167198(obj): when obj->+0x24 is set, func_255168 (0x255168)(it,
// ClearByte62_1674B0 (0x1674B0), 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x167198, CallOnField24_167198, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t child = g.ld32(arg(ctx, 0) + 0x24);
    setReg(ctx, 4, child);
    setReg(ctx, 6, 0);
    if (child != 0)
        call(rdram, ctx, runtime, 0x255168u, {child, 0x1674B0u, 0});
    retVoid(ctx);
}
