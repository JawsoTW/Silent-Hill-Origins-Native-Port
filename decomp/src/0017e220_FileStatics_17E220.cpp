// 0x17E220 FileStatics_17E220(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file with two types, at priority 0xFFFF: on initialize, for each type the word = func_1FC9A8
// (0x1FC9A8)(type)
// and its pool is set up (func_1FE1A8 (0x1FE1A8)(pool, type, constructor, size)): 0x697A98 -> 0x6BF988, pool
// 0x6BF990,
// NewObject_17E2D8 (0x17E2D8), 0x54; 0x697AA8 -> 0x6BF994, pool 0x6BF998, NewObject_17E380 (0x17E380), 0x4C; else
// both
// pools are destroyed, the second first (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17E220, FileStatics_17E220, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF988u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x697A98u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF990u, 0x697A98u, 0x17E2D8u, 0x54});
            g.st32(0x6BF994u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x697AA8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF998u, 0x697AA8u, 0x17E380u, 0x4C});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF998u, 2});
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF990u, 2});
        }
    }
    retVoid(ctx);
}
