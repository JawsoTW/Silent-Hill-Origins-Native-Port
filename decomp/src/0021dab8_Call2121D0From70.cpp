// 0x21DAB8 Call2121D0From70(obj, holder, b, c): 0x2121D0(word holder+0, b, c, 0, (t0 as given), word obj+0x70);
// returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21DAB8, Call2121D0From70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), holder = arg(ctx, 1);
    setReg(ctx, 2, obj);
    call(rdram, ctx, runtime, 0x2121D0u,
         {ld32(rdram, holder), arg(ctx, 2), arg(ctx, 3), 0u, arg(ctx, 4), ld32(rdram, obj + 0x70u)});
    retVoid(ctx);
}
