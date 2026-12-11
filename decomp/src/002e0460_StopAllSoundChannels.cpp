// 0x2E0460 StopAllSoundChannels (): 0x2D9CF0(main, 5, 1, 0) on the main channel at gp-0x73F0, 0x2D9AD0(ch, 0) on each of the gp-0x73EC
// channels in the table at gp-0x6FC8 and then on the main one, 0x2DC200(main); clears gp-0x73F4 and the count
#include "decomp_d.h"

PS2X_DECOMP(0x2E0460, StopAllSoundChannels, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x2D9CF0u, {g.ld32(0x6BB070u - 0x73F0u), 5u, 1u, 0u});
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(0x6BB070u - 0x73ECu)); ++i)
    {
        const uint32_t table = g.ld32(0x6BB070u - 0x6FC8u);
        // the game keeps the slot address in v0 and the table in v1 across the call; neither is an argument
        jal(rdram, ctx, runtime, 0x2D9AD0u, {g.ld32(table + i * 4), 0u});
    }
    const uint32_t mainCh = g.ld32(0x6BB070u - 0x73F0u);
    jal(rdram, ctx, runtime, 0x2D9AD0u, {mainCh, 0u});
    jal(rdram, ctx, runtime, 0x2DC200u, {mainCh});
    g.st32(0x6BB070u - 0x73F4u, 0);
    g.st32(0x6BB070u - 0x73ECu, 0);
    retVoid(ctx);
}
