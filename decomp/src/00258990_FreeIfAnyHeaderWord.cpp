// 0x258990 FreeIfAnyHeaderWord(p): if any of the four words at p is nonzero, frees p (0x2586C0 RwFreeCall).
// Always returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x258990, FreeIfAnyHeaderWord, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t p = arg(ctx, 0);
    bool any = false;
    for (uint32_t i = 0; i < 4 && !any; ++i)
    {
        const uint32_t word = g.ld32(p + i * 4);
        setReg(ctx, 2, word);
        any = word != 0;
    }
    if (any)
        call(rdram, ctx, runtime, 0x2586C0u);
    ret(ctx, 1);
}
