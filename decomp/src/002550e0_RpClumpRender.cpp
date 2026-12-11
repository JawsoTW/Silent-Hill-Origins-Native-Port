// 0x2550E0 RpClumpRender(clump) (RenderWare): for each atomic on the clump's list (head clump+8, link at
// atomic+0x40) whose flags (+2) have rpATOMICRENDER (4), brings its frame's matrix up to date (0x226528
// RwFrameGetLTM on atomic+4) and calls its render callback (+0x48) with the atomic. Returns clump, or NULL if any
// render callback returned NULL (it still renders the rest).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2550E0, RpClumpRender, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t clump = reg64(ctx, 4);
    uint64_t result = clump;
    const uint32_t head = static_cast<uint32_t>(clump) + 8u;
    for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link))
    {
        const uint32_t atomic = link - 0x40u;
        if ((g.ld8(atomic + 2u) & 4u) == 0)
            continue;
        call(rdram, ctx, runtime, 0x226528u, {g.ld32(atomic + 4u)});
        const uint32_t render = g.ld32(atomic + 0x48u);
        setReg(ctx, 4, atomic);
        call(rdram, ctx, runtime, render);
        if (reg64(ctx, 2) == 0)
            result = 0;
    }
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
