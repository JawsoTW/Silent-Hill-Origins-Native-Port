// 0x299C40 InitStaticObject735E60(): the first time (word at 0x735E60 still 0) runs the constructor 0x29ABF8() and registers 0x735E60
// with 0x1FABF0(0x735E60, 0x6AD888, 0x6AD8A8, 1); returns 0x735E60.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x299C40, InitStaticObject735E60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kObject = 0x735E60u;
    const uint32_t word = g.ld32(kObject);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, word);
    if (word == 0)
    {
        call(rdram, ctx, runtime, 0x29ABF8u);
        call(rdram, ctx, runtime, 0x1FABF0u, {kObject, 0x6AD888u, 0x6AD8A8u, 1});
    }
    return ret(ctx, kObject);
}
