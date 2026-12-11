// 0x1AC060 ResetPath_1AC060(path, owner): +4 = owner, its method +0x50/+0x54, +0x1070/+0x107C = 0 and
// +0x1074/+0x1078/+0x1080 = 1; empties the float list at +0xC (count +0x4C) and fills it with sixteen 1.0s.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AC060, ResetPath_1AC060, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t path = arg(ctx, 0);
    g.st32(path + 4u, arg(ctx, 1));
    const uint32_t vt = g.ld32(path);
    call(rdram, ctx, runtime, g.ld32(vt + 0x54u), {path + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u)))});
    g.st32(path + 0x1070u, 0);
    g.st32(path + 0x1078u, 1);
    g.st32(path + 0x1080u, 1);
    g.st32(path + 0x1074u, 1);
    g.st32(path + 0x107Cu, 0);
    const uint32_t list = path + 0xCu;
    for (uint32_t i = 0; i < g.ld32(list + 0x40u); ++i)
        g.st32(list + i * 4u, 0);
    g.st32(list + 0x40u, 0);
    uint32_t slot = 0;
    for (uint32_t k = 0; k < 16; ++k)
    {
        const uint32_t n = g.ld32(path + 0x4Cu);
        slot = list + n * 4u;
        g.stf(slot, 1.0f);
        g.st32(path + 0x4Cu, n + 1u);
        setReg(ctx, 3, n + 1u);
    }
    ctx->f[0] = 1.0f;
    setReg(ctx, 4, 0xFFFFFFFFu);
    setReg(ctx, 5, list);
    ret(ctx, slot);
}
