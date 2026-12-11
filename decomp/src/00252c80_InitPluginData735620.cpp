// 0x252C80 InitPluginData735620(obj): sets up obj's plugin data (at obj + the offset in 0x735620): +0 = -1,
// +0x14 = 3, the rest (+4 .. +0x18) 0; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x252C80, InitPluginData735620, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t offset = g.ld32(0x735620u);
    const uint32_t data = obj + offset;
    g.st32(data, 0xFFFFFFFFu);
    g.st32(data + 0x14u, 3);
    g.st32(data + 0x18u, 0);
    g.st32(data + 0x10u, 0);
    g.st32(data + 0x8u, 0);
    g.st32(data + 0xCu, 0);
    g.st32(data + 0x4u, 0);
    setReg(ctx, 5, 0xFFFFFFFFu);
    setReg(ctx, 3, offset);
    setReg(ctx, 6, 3);
    setReg(ctx, 4, data);
    return ret(ctx, obj);
}
