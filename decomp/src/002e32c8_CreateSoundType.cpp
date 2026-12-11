// 0x2E32C8 CreateSoundType (): t = 0x2DDEE8(0, 0x7082C0) (new); when it worked, 0x2DDE98(t, 0x6AF5C8, 0) and sets its four callbacks
// (+0xC 0x2E3378, +0x10 0x2E3408, +0x14 0x2E3430, +0x18 0x2E3468); returns t
#include "decomp_d.h"

PS2X_DECOMP(0x2E32C8, CreateSoundType, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = jal(rdram, ctx, runtime, 0x2DDEE8u, {0u, 0x7082C0u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DDE98u, {t, 0x6AF5C8u, 0u});
    g.st32(t + 0xC, 0x2E3378u);
    g.st32(t + 0x10, 0x2E3408u);
    g.st32(t + 0x14, 0x2E3430u);
    g.st32(t + 0x18, 0x2E3468u);
    ret(ctx, t);
}
