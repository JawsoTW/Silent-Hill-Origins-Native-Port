// 0x1A96A0 FreeHandle_1A96A0(slot): frees *slot with 0x202350 when set, then clears it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A96A0, FreeHandle_1A96A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slot = arg(ctx, 0);
    if (const uint32_t h = g.ld32(slot))
        call(rdram, ctx, runtime, 0x202350u, {h});
    g.st32(slot, 0);
    retVoid(ctx);
}
