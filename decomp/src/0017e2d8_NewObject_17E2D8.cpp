// 0x17E2D8 NewObject_17E2D8(owner): allocates 0x54 bytes (func_2023C0 (0x2023C0)(0x54, 2)) and
// constructs it: InitObject17E310_17E310 (0x17E310)(it, owner); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17E2D8, NewObject_17E2D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x54, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x17E310u, {memory});
    retVoid(ctx);
}
