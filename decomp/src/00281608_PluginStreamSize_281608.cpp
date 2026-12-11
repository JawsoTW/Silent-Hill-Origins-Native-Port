// 0x281608 PluginStreamSize(object): 4 when the object's plugin word (object + the offset kept at gp - 0x77E0) is set,
// else 0 (a plugin's "size in the stream" callback, only reached through a pointer).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x281608, PluginStreamSize_281608, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x77E0u);
    setReg(ctx, 5, offset);
    const uint32_t slot = arg(ctx, 0) + offset;
    setReg(ctx, 4, slot);
    const uint32_t value = g.ld32(slot);
    setReg(ctx, 3, value);
    return ret(ctx, value != 0 ? 4u : 0u);
}
