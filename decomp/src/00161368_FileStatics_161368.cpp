// 0x161368 FileStatics_161368(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file with two types, at priority 0xFFFF: on initialize, for each type the word = func_1FC9A8
// (0x1FC9A8)(type)
// and its pool is set up (func_1FE1A8 (0x1FE1A8)(pool, type, constructor, size)): 0x693730 -> 0x6BF590, pool
// 0x6BF598,
// New160978_161420 (0x161420), 0xB8; 0x693740 -> 0x6BF59C, pool 0x6BF5A0, New161700_161468 (0x161468), 0x70; else
// both
// pools are destroyed, the second first (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x161368, FileStatics_161368, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF590u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x693730u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF598u, 0x693730u, 0x161420u, 0xB8});
            g.st32(0x6BF59Cu, call(rdram, ctx, runtime, 0x1FC9A8u, {0x693740u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF5A0u, 0x693740u, 0x161468u, 0x70});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF5A0u, 2});
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF598u, 2});
        }
    }
    retVoid(ctx);
}
