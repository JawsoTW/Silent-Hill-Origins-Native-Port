// 0x1B5DE0 ResetHands_1B5DE0(actor): clears +0x20 and calls method 0xF8 (this-offset half at +0xF8, function at
// +0xFC of the vtable at +0x258) with 0 on the two held objects +0x2C8 / +0x2CC that are set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B5DE0, ResetHands_1B5DE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t actor = arg(ctx, 0);
    g.st32(actor + 0x20u, 0);
    for (uint32_t at = 0x2C8u; at <= 0x2CCu; at += 4u)
    {
        const uint32_t held = g.ld32(actor + at);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, held);
        if (held == 0)
            continue;
        const uint32_t vtable = g.ld32(held + 0x258u);
        const uint32_t self = held + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0xF8u))));
        setReg(ctx, 2, vtable);
        call(rdram, ctx, runtime, g.ld32(vtable + 0xFCu), {self, 0});
    }
    retVoid(ctx);
}
