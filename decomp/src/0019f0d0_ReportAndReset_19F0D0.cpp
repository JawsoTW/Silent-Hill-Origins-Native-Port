// 0x19F0D0 ReportAndReset_19F0D0(): when the word at 0x339080 is set, VarArgsStub107A18_107A18 (0x107A18)(the
// text at 0x69A4E8), then func_19D138 (0x19D138)(0); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19F0D0, ReportAndReset_19F0D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t on = g.ld32(0x339080u);
    setReg(ctx, 2, 0x340000u);
    setReg(ctx, 3, on);
    if (on != 0)
    {
        call(rdram, ctx, runtime, 0x107A18u, {0x69A4E8u});
        call(rdram, ctx, runtime, 0x19D138u, {0});
    }
    retVoid(ctx);
}
