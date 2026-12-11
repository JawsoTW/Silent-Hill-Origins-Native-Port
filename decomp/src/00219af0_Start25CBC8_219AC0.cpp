// 0x219AF0 Start25CBC8_219AC0(obj, a, b): obj+0x18 = b, then 0x25CBC8(a, 0x219AC0, obj); returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x219AF0, Start25CBC8_219AC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    g.st32(static_cast<uint32_t>(obj) + 0x18u, arg(ctx, 2));
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg(ctx, 5, 0x219AC0u);
    setReg64(ctx, 6, obj);
    call(rdram, ctx, runtime, 0x25CBC8u);
    ret(ctx, 0);
}
