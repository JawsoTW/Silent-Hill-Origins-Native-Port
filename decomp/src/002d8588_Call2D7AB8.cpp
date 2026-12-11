// 0x2D8588 Call2D7AB8(...): calls 0x2D7AB8 with the arguments as they are and returns what it returns. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2D8588, Call2D7AB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x2D7AB8u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
