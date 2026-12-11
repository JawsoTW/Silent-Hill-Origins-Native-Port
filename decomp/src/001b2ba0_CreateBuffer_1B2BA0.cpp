// 0x1B2BA0 CreateBuffer_1B2BA0(obj): obj+0x210 = 0x2286C0(0x80, 0x40, 0x20, 0x504).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B2BA0, CreateBuffer_1B2BA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x210u, call(rdram, ctx, runtime, 0x2286C0u, {0x80u, 0x40u, 0x20u, 0x504u}));
    retVoid(ctx);
}
