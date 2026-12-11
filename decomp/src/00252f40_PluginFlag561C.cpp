// 0x252F40 PluginFlag561C(obj): 8 when the word at obj + 0x73561C's offset is set, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x252F40, PluginFlag561C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t off = g.ld32(0x73561Cu);
    setReg(ctx, 3, off);
    const uint32_t p = arg(ctx, 0) + off;
    setReg(ctx, 4, p);
    const uint32_t v = g.ld32(p);
    setReg(ctx, 5, v);
    ret(ctx, v != 0 ? 8u : 0u);
}
