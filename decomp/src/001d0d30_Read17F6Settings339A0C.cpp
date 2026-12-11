// 0x1D0D30 Read17F6Settings339A0C(): stores the results of five getters: 0x17F628() -> 0x339A0C, 0x17F638() ->
// 0x339A10, 0x17F648() -> 0x339A14, 0x17F598() (float) -> 0x339A18, 0x17F5C0() (float) -> 0x339A1C. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D0D30, Read17F6Settings339A0C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x339A0Cu, call(rdram, ctx, runtime, 0x17F628u));
    g.st32(0x339A10u, call(rdram, ctx, runtime, 0x17F638u));
    g.st32(0x339A14u, call(rdram, ctx, runtime, 0x17F648u));
    call(rdram, ctx, runtime, 0x17F598u);
    g.st32(0x339A18u, asBits(ctx->f[0]));
    call(rdram, ctx, runtime, 0x17F5C0u);
    g.st32(0x339A1Cu, asBits(ctx->f[0]));
    setReg(ctx, 3, 0x340000u);
    ret(ctx, 1);
}
