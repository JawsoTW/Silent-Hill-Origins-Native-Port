// 0x1FF7E0 StaticInit_1FF7E0(): 0x1FEE80(1, 0xFFFF) (__static_initialization_and_destruction_0(initialize, priority)); the two instructions before it are dead. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF7E0, StaticInit_1FF7E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    setReg(ctx, 4, 1u);
    setReg(ctx, 5, 0xFFFFu);
    call(rdram, ctx, runtime, 0x1FEE80u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
