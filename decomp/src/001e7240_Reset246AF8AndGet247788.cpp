// 0x1E7240 Reset246AF8AndGet247788(obj): 0x246AF8(word at obj+0x10, 0), then 0x247788(word at obj+0x10, obj + 0x18,
// obj + 0x1C).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E7240, Reset246AF8AndGet247788, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x246AF8u, {g.ld32(obj + 0x10u), 0u});
    const uint32_t h = g.ld32(obj + 0x10u);
    setReg(ctx, 4, h);
    setReg(ctx, 6, obj + 0x1Cu);
    setReg(ctx, 5, obj + 0x18u);
    call(rdram, ctx, runtime, 0x247788u);
    retVoid(ctx);
}
