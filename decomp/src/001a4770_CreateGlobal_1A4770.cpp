// 0x1A4770 CreateGlobal_1A4770(): *0x3390A0 = 0x1A2898(0x202160(0x478)) (allocate and construct).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A4770, CreateGlobal_1A4770, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mem = call(rdram, ctx, runtime, 0x202160u, {0x478u});
    g.st32(0x3390A0u, call(rdram, ctx, runtime, 0x1A2898u, {mem}));
    retVoid(ctx);
}
