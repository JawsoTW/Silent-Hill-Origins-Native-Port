// 0x146678 FileStatics_146678(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file with two types, at priority 0xFFFF: on initialize, for each type the word = func_1FC9A8
// (0x1FC9A8)(type)
// and its pool is set up (func_1FE1A8 (0x1FE1A8)(pool, type, constructor, size)): 0x690FC8 -> 0x6B4880, pool
// 0x6B4888,
// New142130_146730 (0x146730), 0x1F0; 0x690FD8 -> 0x6B488C, pool 0x6B4890, func_146780 (0x146780), 0x58; else both
// pools are destroyed, the second first (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x146678, FileStatics_146678, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B4880u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x690FC8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4888u, 0x690FC8u, 0x146730u, 0x1F0});
            g.st32(0x6B488Cu, call(rdram, ctx, runtime, 0x1FC9A8u, {0x690FD8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4890u, 0x690FD8u, 0x146780u, 0x58});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4890u, 2});
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4888u, 2});
        }
    }
    retVoid(ctx);
}
