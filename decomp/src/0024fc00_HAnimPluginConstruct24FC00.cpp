// 0x24FC00 HAnimPluginConstruct24FC00(object): the HAnim plugin's constructor. Its extension in the object (at the
// plugin offset in 0x6B41A0) gets id -1 and no hierarchy (0). Returns object (all 64 bits).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24FC00, HAnimPluginConstruct24FC00, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    const uint32_t ext = static_cast<uint32_t>(object) + g.ld32(0x6B41A0u);
    g.st32(ext, 0xFFFFFFFFu);
    g.st32(ext + 4u, 0);
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
