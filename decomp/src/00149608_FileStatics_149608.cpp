// 0x149608 FileStatics_149608(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file: on initialize at priority 0xFFFF, the word at 0x6BEE88 = func_1FC9A8 (0x1FC9A8)(0x691910); nothing to
// destroy
#include "ps2x_decomp.h"

PS2X_DECOMP(0x149608, FileStatics_149608, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu && reg64(ctx, 4) != 0)
    {
        const uint32_t made = call(rdram, ctx, runtime, 0x1FC9A8u, {0x691910u});
        g.st32(0x6BEE88u, made);
    }
    retVoid(ctx);
}
