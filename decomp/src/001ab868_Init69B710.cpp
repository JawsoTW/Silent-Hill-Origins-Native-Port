// 0x1AB868 Init69B710(obj): obj+4 = 0, obj+8 = 1, obj+0 = 0x69B710 (vtable), 0x1AB908(obj + 0xC), obj+0x54 = 0;
// returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AB868, Init69B710, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 4u, 0);
    g.st32(o + 8u, 1);
    g.st32(o, 0x69B710u);
    call(rdram, ctx, runtime, 0x1AB908u, {o + 0xCu});
    g.st32(o + 0x54u, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
