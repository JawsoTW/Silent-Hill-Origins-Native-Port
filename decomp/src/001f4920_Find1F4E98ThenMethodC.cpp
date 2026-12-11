// 0x1F4920 Find1F4E98ThenMethodC(): h = 0x1F4E98(word at 0x6B4144, word at 0x33EB00, 1); when h is not 0, h's method
// at (h+0x24)+0xC (this-offset the s16 at +8) is called with (h + offset, 3, h). Returns 0 when h is 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4920, Find1F4E98ThenMethodC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x1F4E98u, {g.ld32(0x6B4144u), g.ld32(0x33EB00u), 1u});
    const uint64_t h64 = reg64(ctx, 2);
    const uint32_t h = static_cast<uint32_t>(h64);
    setReg64(ctx, 6, h64);
    setReg(ctx, 5, 3);
    if (h64 == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t cls = g.ld32(h + 0x24u);
    setReg(ctx, 2, cls);
    setReg(ctx, 4, h + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(cls + 8u)))));
    call(rdram, ctx, runtime, g.ld32(cls + 0xCu));
    retVoid(ctx);
}
