// 0x299D98 InitStaticObject735E80(): the first time (word at 0x735E80 still 0) runs the constructor 0x29A758() and registers 0x735E80
// with 0x1FABF0(0x735E80, 0x6AD8B0, 0x6AD8D0, 1); returns 0x735E80.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x299D98, InitStaticObject735E80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kObject = 0x735E80u;
    const uint32_t word = g.ld32(kObject);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, word);
    if (word == 0)
    {
        call(rdram, ctx, runtime, 0x29A758u);
        call(rdram, ctx, runtime, 0x1FABF0u, {kObject, 0x6AD8B0u, 0x6AD8D0u, 1});
    }
    return ret(ctx, kObject);
}
