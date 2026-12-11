// 0x148E48 FileStatics_148E48(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BEE78 = func_1FC9A8 (0x1FC9A8)(0x691830) and the
// pool
// at 0x6BEE80 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x691830, New148F10_148EC8 (0x148EC8), 0x190));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x148E48, FileStatics_148E48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BEE78u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x691830u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BEE80u, 0x691830u, 0x148EC8u, 0x190});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BEE80u, 2});
        }
    }
    retVoid(ctx);
}
