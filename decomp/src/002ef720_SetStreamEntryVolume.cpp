// 0x2EF720 SetStreamEntryVolume (i, vol): 0x275930(voice, vol) on each of the 8 voices (+8..+0x24, when set) of the entry i bytes into the table at
// gp-0x6F58; returns i
#include "decomp_d.h"

PS2X_DECOMP(0x2EF720, SetStreamEntryVolume, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t i64 = reg64(ctx, 4);
    const float vol = farg(ctx, 0);
    const uint32_t voices = static_cast<uint32_t>(i64) + g.ld32(0x6BB070u - 0x6F58u) + 8;
    for (uint32_t k = 0; k < 8; ++k)
    {
        const uint32_t voice = g.ld32(voices + k * 4);
        if (voice == 0)
            continue;
        ctx->f[12] = vol;
        jal(rdram, ctx, runtime, 0x275930u, {voice});
    }
    setReg64(ctx, 2, i64);
    retVoid(ctx);
}
