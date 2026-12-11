// 0x22AA98 GetModuleWord20_22AA98(): the word at +0x20 of the module block at engine globals (0x730FC8) + *0x6B3EA0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22AA98, GetModuleWord20_22AA98, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(g.ld32(0x6B3EA0u) + 0x730FC8u + 0x20u));
}
