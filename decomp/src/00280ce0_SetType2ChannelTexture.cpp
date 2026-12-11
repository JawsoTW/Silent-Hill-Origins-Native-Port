// 0x280CE0 SetType2ChannelTexture(object, texture): the object's plugin block (at the offset in gp-0x77E8) holds two
// channels of 0x40 bytes; the first whose type (+0x20) is 2 (with none, the game uses address 0) gets the texture
// (+4): the texture's refCount (+0x54) goes up, the channel's old texture, if any, is destroyed (0x22ADD0
// RwTextureDestroy). Returns object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x280CE0, SetType2ChannelTexture, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 4);
    const uint32_t texture = arg(ctx, 1);
    const uint32_t channels = g.ld32(static_cast<uint32_t>(object) + g.ld32(reg(ctx, 28) - 0x77E8u));
    setReg(ctx, 6, 2); // a2 holds the type looked for (callees see it)
    uint32_t channel = 0;
    for (uint32_t i = 0; i < 2; ++i)
    {
        if (g.ld32(channels + (i << 6) + 0x20u) == 2)
        {
            channel = channels + (i << 6);
            break;
        }
    }
    g.st32(texture + 0x54u, g.ld32(texture + 0x54u) + 1u);
    const uint32_t old = g.ld32(channel + 4u);
    if (old != 0)
    {
        call(rdram, ctx, runtime, 0x22ADD0u, {old});
        g.st32(channel + 4u, 0);
    }
    g.st32(channel + 4u, texture);
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
