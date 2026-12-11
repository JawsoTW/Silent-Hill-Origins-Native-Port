// 0x1B6D10 InitRange2_446(obj): obj+8 = 0, floats obj+0xC = 2.0 and obj+0x10 = 446.0, memset(obj, 0, 8), then
// obj+0x18 = obj+0x14 = 0; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B6D10, InitRange2_446, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    ctx->f[0] = 2.0f;
    ctx->f[1] = 446.0f;
    g.st32(o + 8u, 0);
    g.stf(o + 0xCu, 2.0f);
    g.stf(o + 0x10u, 446.0f);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 8);
    call(rdram, ctx, runtime, 0x3124F4u);
    g.st32(o + 0x18u, 0);
    g.st32(o + 0x14u, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
