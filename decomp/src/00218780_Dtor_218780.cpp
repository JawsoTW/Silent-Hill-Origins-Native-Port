// 0x218780 Dtor_218780(obj, flags): frees the six buffers at obj+0 .. obj+0x14 (operator delete, 0x2022E0), then obj
// itself when bit 0 of flags is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x218780, Dtor_218780, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    for (uint32_t off = 0; off <= 0x14u; off += 4)
        call(rdram, ctx, runtime, 0x2022E0u, {ld32(rdram, obj + off)});
    if ((flags & 1u) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
