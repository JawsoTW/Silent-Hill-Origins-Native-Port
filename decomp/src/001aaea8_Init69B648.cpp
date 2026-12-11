// 0x1AAEA8 Init69B648(obj): 0x1AB718(obj) (base init), obj+0 = 0x69B648 (vtable), obj+0x120 = 0x69B328, u16 obj+0x150,
// obj+0xD4, obj+0xF8 = 0, 0x1ABFE8(obj + 0x170), then obj+0x24, +0x1200, +0x160, +0x1204 = 0; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AAEA8, Init69B648, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    call(rdram, ctx, runtime, 0x1AB718u);
    setReg(ctx, 3, 0x69B648u);
    setReg(ctx, 2, o + 0xD0u);
    g.st32(o, 0x69B648u);
    g.st32(o + 0x120u, 0x69B328u);
    g.st16(o + 0x150u, 0);
    g.st32(o + 0xD4u, 0);
    g.st32(o + 0xF8u, 0);
    call(rdram, ctx, runtime, 0x1ABFE8u, {o + 0x170u});
    g.st32(o + 0x24u, 0);
    g.st32(o + 0x1200u, 0);
    g.st32(o + 0x160u, 0);
    g.st32(o + 0x1204u, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
