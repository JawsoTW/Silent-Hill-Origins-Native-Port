// 0x1AB718 Init69B690(obj): obj+0x24 = obj+0x28 = 0, float obj+0x20 = 0.2, obj+0 = 0x69B690 (vtable),
// 0x1AB820(obj + 0x30); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AB718, Init69B690, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    ctx->f[0] = 0.2f;
    g.st32(o + 0x24u, 0);
    g.st32(o + 0x28u, 0);
    g.stf(o + 0x20u, 0.2f);
    g.st32(o, 0x69B690u);
    call(rdram, ctx, runtime, 0x1AB820u, {o + 0x30u});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
