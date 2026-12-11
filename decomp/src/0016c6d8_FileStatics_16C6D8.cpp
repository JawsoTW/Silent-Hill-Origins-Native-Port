// 0x16C6D8 FileStatics_16C6D8(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the pool at 0x6BF698 is set up for the type 0x694A78
// (func_1FE1A8 (0x1FE1A8)(pool, 0x694A78, func_16C750 (0x16C750), 0x110)) and the word at 0x6BF69C =
// func_1FC9A8 (0x1FC9A8)(0x694A78); else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16C6D8, FileStatics_16C6D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF698u, 0x694A78u, 0x16C750u, 0x110});
            g.st32(0x6BF69Cu, call(rdram, ctx, runtime, 0x1FC9A8u, {0x694A78u}));
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF698u, 2});
        }
    }
    retVoid(ctx);
}
