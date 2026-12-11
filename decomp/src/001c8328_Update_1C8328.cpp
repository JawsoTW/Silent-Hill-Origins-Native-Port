// 0x1C8328 Update_1C8328(obj, on): runs 0x1AF2B8(obj, on); the parts named at +0x28C and +0x294 are looked up with
// 0x1B44D0 into +0x290 / +0x298 and a found one's count (+0x54) goes up with on set (all 64 bits), else down; then
// the sound at +0x260, if any, gets 0x1B6D90(sound, on). v0 is what the game leaves.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C8328, Update_1C8328, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t on = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1AF2B8u, {});
    for (const uint32_t at : {0x28Cu, 0x294u})
    {
        const uint32_t name = g.ld32(obj + at);
        if (name == 0)
            continue;
        const uint32_t part = call(rdram, ctx, runtime, 0x1B44D0u, {name});
        g.st32(obj + at + 4u, part);
        if (part != 0)
        {
            const uint32_t count = g.ld32(part + 0x54u) + (on != 0 ? 1u : 0xFFFFFFFFu);
            g.st32(part + 0x54u, count);
            setReg(ctx, 2, count);
        }
    }
    const uint32_t sound = g.ld32(obj + 0x260u);
    if (sound != 0)
    {
        setReg(ctx, 4, sound);
        setReg64(ctx, 5, on);
        call(rdram, ctx, runtime, 0x1B6D90u, {});
    }
    retVoid(ctx);
}
