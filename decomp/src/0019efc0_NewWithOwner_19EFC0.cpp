// 0x19EFC0 NewWithOwner_19EFC0(owner, unused, unused, d): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2))
// and constructs it: func_19CD28 (0x19CD28)(it, d, owner->+0x8); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19EFC0, NewWithOwner_19EFC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    const uint64_t d = reg64(ctx, 7);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    setReg(ctx, 6, g.ld32(owner + 8));
    setReg64(ctx, 5, d);
    call(rdram, ctx, runtime, 0x19CD28u, {memory});
    retVoid(ctx);
}
