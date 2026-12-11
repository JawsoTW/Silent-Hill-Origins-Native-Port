// 0x2DA5C0 StartSoundChannels (): empties the ring at gp-0x7038 and clears gp-0x7030, makes the 0x1C-byte pool 0x707C48 (0x2E09C0(0x1C,
// 0x10, 0x40, 0, t0 = pool, t1 = 0x4080B)), then the channel 0x2D9FD0(gp-0x6F98, 0, 0, 0, t0 = 0x2DAB50, t1 = 0) goes to
// gp-0x74AC with gp-0x74A8 = 1; 1 when both worked, else the pool is freed (0x2E0B40), gp-0x74A8 = 0 and 0
#include "decomp_d.h"

PS2X_DECOMP(0x2DA5C0, StartSoundChannels, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ring = 0x6BB070u - 0x7038u, pool = 0x707C48u;
    g.st32(0x6BB070u - 0x7034u, ring);
    g.st32(ring, ring);
    g.st32(0x6BB070u - 0x7030u, 0);
    setReg(ctx, 8, pool);
    setReg(ctx, 9, 0x4080Bu);
    jal(rdram, ctx, runtime, 0x2E09C0u, {0x1Cu, 0x10u, 0x40u, 0u});
    if (reg64(ctx, 2) == 0)
    {
        g.st32(0x6BB070u - 0x74A8u, 0);
        ret(ctx, 0);
        return;
    }
    const uint32_t owner = g.ld32(0x6BB070u - 0x6F98u);
    g.st32(0x6BB070u - 0x74A8u, 1);
    setReg(ctx, 8, 0x2DAB50u);
    setReg(ctx, 9, 0);
    const uint32_t ch = jal(rdram, ctx, runtime, 0x2D9FD0u, {owner, 0u, 0u, 0u});
    g.st32(0x6BB070u - 0x74ACu, ch);
    if (reg64(ctx, 2) != 0)
    {
        ret(ctx, 1);
        return;
    }
    jal(rdram, ctx, runtime, 0x2E0B40u, {pool});
    g.st32(0x6BB070u - 0x74A8u, 0);
    ret(ctx, 0);
}
