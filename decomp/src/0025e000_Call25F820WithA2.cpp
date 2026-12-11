// 0x25E000 Call25F820WithA2(a0, a1, a2): 0x25F820(a0, a2) (a1 = a2, the rest as they are); returns what it returns. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25E000, Call25F820WithA2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 5, reg64(ctx, 6));
    call(rdram, ctx, runtime, 0x25F820u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
