// 0x255098 RpClumpGetNumAtomics(clump) (RenderWare): counts the clump's atomics (0x255168 RpClumpForAllAtomics with
// the counting callback 0x254448 and a counter on the stack starting at 0) and returns the count.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x255098, RpClumpGetNumAtomics, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t counter = stackFrame.at(0);
    g.st32(counter, 0);
    setReg(ctx, 5, 0x254448u);
    setReg(ctx, 6, counter);
    call(rdram, ctx, runtime, 0x255168u);
    return ret(ctx, g.ld32(counter));
}
