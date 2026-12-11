// 0x297680 SetChannelBuffer(ch, size, buffer): n = 0x2972D0(size); waits for the channel to be idle (0x297258); then
// ch+0x10 = n unless it is -1, ch+0x20 = buffer, and the flags at +0 lose bits 4 / 8 and get 0x101.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x297680, SetChannelBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t ch = arg(ctx, 0), buffer = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x2972D0u, {arg(ctx, 1)});
    const uint32_t n = reg(ctx, 2);
    call(rdram, ctx, runtime, 0x297258u, {ch});
    if (g.ld32(ch + 0x10u) != 0xFFFFFFFFu)
        g.st32(ch + 0x10u, n);
    g.st32(ch + 0x20u, buffer);
    const uint32_t flags = (g.ld32(ch) & ~0xCu) | 0x101u;
    g.st32(ch, flags);
    setReg(ctx, 3, 0xFFFFFFF3u);
    return ret(ctx, flags);
}
