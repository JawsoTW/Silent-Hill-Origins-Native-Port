// 0x276868 CountPluginOpen7838(object) (reached through a pointer; its funcs2 entry 0x276828 starts with dead
// epilogues): counts one more at gp - 0x7838 and clears the word at RwEngineInstance (0x730FC8) + the offset at
// gp - 0x7834. Returns object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x276868, CountPluginOpen7838, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t count = g.ld32(gp - 0x7838u), offset = g.ld32(gp - 0x7834u);
    g.st32(gp - 0x7838u, count + 1u);
    g.st32(offset + 0x730FC8u, 0);
    return ret(ctx, arg(ctx, 0));
}
