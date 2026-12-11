// 0x1F96E0 ClearHandlerFlag_1F96E0(): the C++ exception globals' current exception (the word at 0x1F8510()):
// when there is none, calls 0x1F93F0 (std::terminate, never comes back); then clears its +0x14 word.
// Terminate never comes back in the game (if it did, the game would spin at 0x1F9704, since ra is reloaded before
// that jal), so the store after it is never reached that way; the kit never gives an empty slot. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F96E0, ClearHandlerFlag_1F96E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    const uint32_t globals = call(rdram, ctx, runtime, 0x1F8510u);
    uint32_t exc = g.ld32(globals);
    setReg(ctx, 2, exc);
    setReg64(ctx, 31, g.ld64(sp));
    if (exc == 0)
    {
        exc = call(rdram, ctx, runtime, 0x1F93F0u); // std::terminate
    }
    g.st32(exc + 0x14u, 0u);
    retVoid(ctx);
}
