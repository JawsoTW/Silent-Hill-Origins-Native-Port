// 0x281078 SetType4ChannelParams(object, a, b): the object's plugin block (at the offset in gp-0x77E8) holds two
// channels of 0x40 bytes; the first whose type (+0x20) is 4 gets a (+4) and b (+8) (with none, the game writes them
// to addresses 4 and 8), then 0x281820(channel, 0xA) and 0x281820(channel, 0xB), and 0x281620(object) runs.
// Returns object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x281078, SetType4ChannelParams, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 4);
    const uint32_t channels = g.ld32(static_cast<uint32_t>(object) + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t channel = 0;
    for (uint32_t i = 0; i < 2; ++i)
    {
        if (g.ld32(channels + (i << 6) + 0x20u) == 4)
        {
            channel = channels + (i << 6);
            break;
        }
    }
    g.st32(channel + 4u, arg(ctx, 1));
    g.st32(channel + 8u, arg(ctx, 2));
    call(rdram, ctx, runtime, 0x281820u, {channel, 0xAu});
    call(rdram, ctx, runtime, 0x281820u, {channel, 0xBu});
    setReg64(ctx, 4, object);
    call(rdram, ctx, runtime, 0x281620u);
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
