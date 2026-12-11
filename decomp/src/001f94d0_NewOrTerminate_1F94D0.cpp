// 0x1F94D0 NewOrTerminate_1F94D0(size...): C++ operator new: p = 0x3151C8 (Malloc) with the arguments as they are;
// when it gives 0, calls 0x1F93F0 (std::terminate, which runs the terminate handler and never comes back).
// Returns v0 as it is after the last call. (If terminate ever came back, the game would spin at 0x1F94F0, since ra is
// reloaded before that jal; the kit therefore never gives a 0 here.) 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F94D0, NewOrTerminate_1F94D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x3151C8u);
    setReg64(ctx, 31, g.ld64(sp));
    if (reg64(ctx, 2) == 0) // bnez tests the whole register
    {
        call(rdram, ctx, runtime, 0x1F93F0u); // std::terminate
    }
    retVoid(ctx);
}
