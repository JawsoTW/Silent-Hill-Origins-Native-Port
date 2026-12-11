// 0x14B760 ReleaseField68_14B760(obj): when obj->+0x68 is set, func_1FC840 (0x1FC840)(it + 0x44) and
// obj->+0x68 = 0; returns what the call returned (v0 is left as it was when there was nothing)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14B760, ReleaseField68_14B760, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t held = g.ld32(obj + 0x68);
    setReg(ctx, 4, held);
    if (held != 0)
    {
        call(rdram, ctx, runtime, 0x1FC840u, {held + 0x44});
        g.st32(obj + 0x68, 0);
    }
    retVoid(ctx);
}
