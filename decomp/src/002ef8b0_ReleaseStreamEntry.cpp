// 0x2EF8B0 ReleaseStreamEntry (i): for the entry i bytes into the table at gp-0x6F58: frees its two buffers +0 and +4 (0x24BF90) and clears them,
// then for each of its 8 voices (+8..+0x24, when set) 0x2EF678(voice->+0) and 0x276428(voice); returns i
#include "decomp_d.h"

PS2X_DECOMP(0x2EF8B0, ReleaseStreamEntry, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t i64 = reg64(ctx, 4);
    const uint32_t e = static_cast<uint32_t>(i64) + g.ld32(0x6BB070u - 0x6F58u);
    if (g.ld32(e) != 0)
        jal(rdram, ctx, runtime, 0x24BF90u, {g.ld32(e)});
    const uint32_t second = g.ld32(e + 4);
    g.st32(e, 0);
    if (second != 0)
        jal(rdram, ctx, runtime, 0x24BF90u, {second});
    g.st32(e + 4, 0);
    for (uint32_t k = 0; k < 8; ++k)
    {
        const uint32_t voice = g.ld32(e + 8 + k * 4);
        if (voice == 0)
            continue;
        jal(rdram, ctx, runtime, 0x2EF678u, {g.ld32(voice)});
        jal(rdram, ctx, runtime, 0x276428u, {voice});
    }
    setReg64(ctx, 2, i64);
    retVoid(ctx);
}
