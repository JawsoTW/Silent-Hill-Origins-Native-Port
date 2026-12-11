// 0x1F98C8 ThrowNew6A2EB0_1F98C8(): throws a new exception object (vtable 0x6A2EB0): allocates the 4-byte exception (0x1F94D0), sets its vtable word to
// 0x6A2EB0, gets its type with the virtual call at vtable+4, pushes it (0x1F9588(exc, type, 0x1FB138)) and throws
// (0x1F8FC8), which never comes back. The code after the throw (another 0x1F8FC8, then the push again) is mirrored as
// the game lays it out, as an endless loop that only a returning throw would ever run.
// 0x50-byte frame: the type's vtable word +0, s0 +0x10, s1 +0x20, s2 +0x30, ra +0x40.
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F98C8, ThrowNew6A2EB0_1F98C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp = reg(ctx, 29) - 0x50u; // no Frame: never popped
    setReg(ctx, 29, sp);
    g.st64(sp + 0x20u, reg64(ctx, 17));
    g.st64(sp + 0x30u, reg64(ctx, 18));
    g.st64(sp + 0x40u, reg64(ctx, 31));
    g.st64(sp + 0x10u, reg64(ctx, 16));
    setReg(ctx, 17, 0x6A2EB0u);
    setReg(ctx, 18, 0x6A0000u);
    g.st32(sp, 0x6A2EB0u);
    const uint32_t exc = call(rdram, ctx, runtime, 0x1F94D0u, {4u}); // allocate the exception
    setReg(ctx, 16, exc);
    g.st32(exc, 0x6A2EB0u);
    for (;;)
    {
        g.st32(sp, 0x6A2CF8u);
        setReg(ctx, 2, 0x6A2CF8u);
        const uint32_t vtable = g.ld32(exc);
        setReg(ctx, 3, vtable);
        const uint32_t type = call(rdram, ctx, runtime, g.ld32(vtable + 4u));
        call(rdram, ctx, runtime, 0x1F9588u, {exc, type, 0x1FB138u}); // push the exception
        call(rdram, ctx, runtime, 0x1F8FC8u); // throw: never comes back
        g.st32(sp, 0x6A2CF8u);
        setReg(ctx, 2, 0x6A2CF8u);
        call(rdram, ctx, runtime, 0x1F8FC8u);
    }
}
