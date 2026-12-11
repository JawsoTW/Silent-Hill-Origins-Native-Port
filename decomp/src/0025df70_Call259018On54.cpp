// 0x25DF70 Call259018On54(obj): 0x259018(obj+0x54 word, obj) and returns what it returns. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25DF70, Call259018On54, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 4, g.ld32(reg(ctx, 5) + 0x54u));
    call(rdram, ctx, runtime, 0x259018u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
