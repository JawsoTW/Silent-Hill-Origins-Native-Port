// 0x29ABF8 InitStaticObject735E70(): the first time (word at 0x735E70 still 0) runs the constructor 0x29C4F0() and registers 0x735E70
// with 0x1FABF0(0x735E70, 0x6AD910, 0x6AD908, 1); returns 0x735E70.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29ABF8, InitStaticObject735E70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kObject = 0x735E70u;
    const uint32_t word = g.ld32(kObject);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, word);
    if (word == 0)
    {
        call(rdram, ctx, runtime, 0x29C4F0u);
        call(rdram, ctx, runtime, 0x1FABF0u, {kObject, 0x6AD910u, 0x6AD908u, 1});
    }
    return ret(ctx, kObject);
}
