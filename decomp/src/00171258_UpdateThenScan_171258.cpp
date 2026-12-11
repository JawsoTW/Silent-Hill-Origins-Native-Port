// 0x171258 UpdateThenScan_171258(obj): func_171460 (0x171460)(obj); then when obj->+0xF0 is set,
// ScanSlots12C_170EF0 (0x170EF0)(obj) and returns what that returns; else returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x171258, UpdateThenScan_171258, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x171460u);
    const uint32_t on = g.ld32(obj + 0xF0);
    setReg(ctx, 2, on);
    if (on != 0)
        call(rdram, ctx, runtime, 0x170EF0u, {obj});
    retVoid(ctx);
}
