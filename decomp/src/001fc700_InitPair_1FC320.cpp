// 0x1FC700 InitPair_1FC320(obj, a, b): obj[0] = a, obj[1] = b, 0x1FC320(obj, 0); returns obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FC700, InitPair_1FC320, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    g.st32(arg(ctx, 0), arg(ctx, 1));
    g.st32(arg(ctx, 0) + 4u, arg(ctx, 2));
    setReg(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x1FC320u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
