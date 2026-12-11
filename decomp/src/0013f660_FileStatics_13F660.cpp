// 0x13F660 FileStatics_13F660(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file with two types, at priority 0xFFFF: on initialize, for each type the word = func_1FC9A8
// (0x1FC9A8)(type)
// and its pool is set up (func_1FE1A8 (0x1FE1A8)(pool, type, constructor, size)): 0x690780 -> 0x6B4810, pool
// 0x6B4818,
// New13F768_13F720 (0x13F720), 0xD8; 0x690790 -> 0x6B481C, pool 0x6B4820, New13F878_13F810 (0x13F810), 0x310; else
// both
// pools are destroyed, the second first (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13F660, FileStatics_13F660, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B4810u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x690780u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4818u, 0x690780u, 0x13F720u, 0xD8});
            g.st32(0x6B481Cu, call(rdram, ctx, runtime, 0x1FC9A8u, {0x690790u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4820u, 0x690790u, 0x13F810u, 0x310});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4820u, 2});
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4818u, 2});
        }
    }
    retVoid(ctx);
}
