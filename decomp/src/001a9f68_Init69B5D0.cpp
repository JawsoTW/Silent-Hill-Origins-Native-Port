// 0x1A9F68 Init69B5D0(obj): obj+0xEC = 0x69B5D0, 0x1AA380(obj), 0x1A95C8(obj + 0xD0); returns obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9F68, Init69B5D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    g.st32(arg(ctx, 0) + 0xECu, 0x69B5D0u);
    call(rdram, ctx, runtime, 0x1AA380u);
    call(rdram, ctx, runtime, 0x1A95C8u, {static_cast<uint32_t>(obj) + 0xD0u});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
