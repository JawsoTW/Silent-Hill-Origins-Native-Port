// 0x1ACCA8 Init69B848(obj): 0x1ACA88(obj), then u16 obj+4 = 1 and obj+0 = 0x69B848 (vtable); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ACCA8, Init69B848, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x1ACA88u);
    g.st16(static_cast<uint32_t>(obj) + 4u, 1);
    g.st32(static_cast<uint32_t>(obj), 0x69B848u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
