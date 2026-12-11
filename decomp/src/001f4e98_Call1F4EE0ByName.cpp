// 0x1F4E98 Call1F4EE0ByName(a, name, c): 0x1F4EE0(a, IdHash(name, -1), c).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4E98, Call1F4EE0ByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t a = reg64(ctx, 4), c = reg64(ctx, 6);
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg(ctx, 5, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x197100u);
    setReg64(ctx, 4, a);
    setReg64(ctx, 6, c);
    setReg64(ctx, 5, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1F4EE0u);
    retVoid(ctx);
}
