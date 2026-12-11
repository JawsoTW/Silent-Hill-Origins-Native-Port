// 0x2B2B68 UpdateWorldStep (obj, time f12): stores the time in obj +0, runs the steps 0x2C2198 (obj), 0x2D5388 ([obj+0xC0], obj+0xC4),
// 0x2B15A0 (obj), 0x2D50D8 ([obj+0xC0], obj+0xC4), 0x2B1B88 (obj), 0x2B2808 (obj); then, if a DMA is still running on channel 8
// (bit 8 of 0x1000D000), clears its status bit (D_STAT 0x1000E020 = 0x100) and waits on the COP0 condition; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2B2B68, UpdateWorldStep, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t time;
    std::memcpy(&time, &ctx->f[12], 4);
    g.st32(obj, time);
    jal(rdram, ctx, runtime, 0x2C2198u, {obj});
    jal(rdram, ctx, runtime, 0x2D5388u, {g.ld32(obj + 0xC0), obj + 0xC4});
    jal(rdram, ctx, runtime, 0x2B15A0u, {obj});
    jal(rdram, ctx, runtime, 0x2D50D8u, {g.ld32(obj + 0xC0), obj + 0xC4});
    jal(rdram, ctx, runtime, 0x2B1B88u, {obj});
    jal(rdram, ctx, runtime, 0x2B2808u, {obj});
    if ((g.ld32(0x1000D000u) & 0x100) != 0)
    {
        g.st32(0x1000E020u, 0x100);
        // sync; sync.p; then the game spins on "bc0f" until the DMA ends (the COP0 condition line).
        // PS2RECOMP-QUIRK: PS2Recomp never takes bc0f (the condition always reads true), so there is no wait here.
    }
    ret(ctx, obj);
}
