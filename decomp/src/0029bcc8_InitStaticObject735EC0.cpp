// 0x29BCC8 InitStaticObject735EC0(): the first time (word at 0x735EC0 still 0) runs the constructor 0x29C2B0() and registers 0x735EC0 with
// 0x1FAC18(0x735EC0, 0x6ADA50, 0x735ED0) (its destructor); returns 0x735EC0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BCC8, InitStaticObject735EC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kObject = 0x735EC0u;
    const uint32_t word = g.ld32(kObject);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, word);
    if (word == 0)
    {
        call(rdram, ctx, runtime, 0x29C2B0u);
        call(rdram, ctx, runtime, 0x1FAC18u, {kObject, 0x6ADA50u, 0x735ED0u});
    }
    return ret(ctx, kObject);
}
