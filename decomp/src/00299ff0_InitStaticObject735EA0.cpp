// 0x299FF0 InitStaticObject735EA0(): the first time (word at 0x735EA0 still 0) runs the constructors 0x29ABF8() and
// 0x29A758() and registers 0x735EA0 with 0x1FABF0(0x735EA0, 0x6AD8D8, 0x6AD8E8, 2); returns 0x735EA0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x299FF0, InitStaticObject735EA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kObject = 0x735EA0u;
    const uint32_t word = g.ld32(kObject);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, word);
    if (word == 0)
    {
        call(rdram, ctx, runtime, 0x29ABF8u);
        call(rdram, ctx, runtime, 0x29A758u);
        call(rdram, ctx, runtime, 0x1FABF0u, {kObject, 0x6AD8D8u, 0x6AD8E8u, 2});
    }
    return ret(ctx, kObject);
}
