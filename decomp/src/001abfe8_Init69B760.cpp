// 0x1ABFE8 Init69B760(obj): 0x1AB868(obj), obj+0 = 0x69B760 (vtable), 0x1A7320(obj + 0x60), then obj+0x1070, +0x1078,
// +0x107C, +0x1080 = 0; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ABFE8, Init69B760, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    call(rdram, ctx, runtime, 0x1AB868u);
    g.st32(o, 0x69B760u);
    call(rdram, ctx, runtime, 0x1A7320u, {o + 0x60u});
    g.st32(o + 0x1070u, 0);
    g.st32(o + 0x1078u, 0);
    g.st32(o + 0x107Cu, 0);
    g.st32(o + 0x1080u, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
