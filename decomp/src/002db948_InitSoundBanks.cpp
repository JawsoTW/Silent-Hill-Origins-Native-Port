// 0x2DB948 InitSoundBanks (): 0x2DBFA0(0x707C98), then the five bank pools of the table at 0x6840E8 ({pool, block size}, 8 per chunk,
// alignment 0x40, flags 0x40803) with 0x2E09C0; when one fails, the ones made are freed (0x2E0B40) and it starts over
// from the second; then the channel pool at 0x707CA8 (0x28-byte blocks, 0x10 per chunk) and 0x2DBE68 must succeed
// (gp-0x7498 set meanwhile, gp-0x7020 cleared), else everything is freed and 0 returned; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2DB948, InitSoundBanks, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = 0x6BB070u, table = 0x6840E8u, channels = 0x707CA8u;
    setReg(ctx, 4, 0x707C98u);
    jal(rdram, ctx, runtime, 0x2DBFA0u);
    auto freeBanks = [&](uint32_t n) {
        while (n != 0)
        {
            n--;
            setReg(ctx, 4, g.ld32(table + n * 8));
            jal(rdram, ctx, runtime, 0x2E0B40u);
        }
    };
    uint32_t i = 0;
    while (i < 5)
    {
        jal(rdram, ctx, runtime, 0x2E09C0u, {g.ld32(table + i * 8 + 4), 8, 0x40, 0, g.ld32(table + i * 8), 0x40803});
        if (reg64(ctx, 2) == 0 && i != 0)
        {
            freeBanks(i); // the game then carries on from the second pool
            i = 0;
        }
        i++;
    }
    g.st32(gp - 0x7020u, 0);
    g.st32(gp - 0x7498u, 1);
    jal(rdram, ctx, runtime, 0x2E09C0u, {0x28, 0x10, 0x40, 0, channels, 0x40803});
    if (reg64(ctx, 2) != 0)
    {
        jal(rdram, ctx, runtime, 0x2DBE68u);
        if (reg64(ctx, 2) == 1)
        {
            ret(ctx, 1);
            return;
        }
        setReg(ctx, 4, channels);
        jal(rdram, ctx, runtime, 0x2E0B40u);
    }
    freeBanks(i);
    g.st32(gp - 0x7498u, 0);
    ret(ctx, 0);
}
