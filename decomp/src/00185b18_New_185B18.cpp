// 0x185B18 New_185B18(a, b, c, x f12): when a is set, allocates 0x6C bytes (func_202160 (0x202160)) and returns
// the constructor func_184870 (0x184870)(it, a, b, c, x); else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x185B18, New_185B18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5), c = reg64(ctx, 6);
    const float x = farg(ctx, 0);
    if (a == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x202160u, {0x6C});
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, a);
    setReg64(ctx, 6, b);
    setReg64(ctx, 7, c);
    ctx->f[12] = x;
    call(rdram, ctx, runtime, 0x184870u);
    retVoid(ctx);
}
