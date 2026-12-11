// 0x13A1C0 ClearAll_13A1C0(): func_1FEB08 (0x1FEB08) on each of the eight 8-byte members 0x6B4758 ..
// 0x6B4790
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13A1C0, ClearAll_13A1C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    for (uint32_t at = 0x6B4758u; at <= 0x6B4790u; at += 8)
        call(rdram, ctx, runtime, 0x1FEB08u, {at});
    retVoid(ctx);
}
