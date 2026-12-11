// 0x2DBE68 Check684110With2DBAA0 (): 1 if 0x2DBAA0(0x684110, 0xF) returns non-zero, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2DBE68, Check684110With2DBAA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, jal(rdram, ctx, runtime, 0x2DBAA0u, {0x684110u, 0xFu}) != 0 ? 1u : 0u);
}
