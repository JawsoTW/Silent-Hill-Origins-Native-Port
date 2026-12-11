// 0x17E380 NewObject_17E380(owner): allocates 0x4C bytes (func_2023C0 (0x2023C0)(0x4C, 2)) and
// constructs it: InitObject697A18_17E3B8 (0x17E3B8)(it, owner); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17E380, NewObject_17E380, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x4C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x17E3B8u, {memory});
    retVoid(ctx);
}
