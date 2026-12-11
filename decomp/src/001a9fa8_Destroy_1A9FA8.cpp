// 0x1A9FA8 Destroy_1A9FA8(obj, flags): sets the vtable at obj+0xEC to 0x69B5D0, 0x1A95D8(obj + 0xD0, 2), and frees
// obj (0x2022E0) when flags bit 0 is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9FA8, Destroy_1A9FA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0xECu, 0x69B5D0u);
    call(rdram, ctx, runtime, 0x1A95D8u, {obj + 0xD0u, 2});
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
